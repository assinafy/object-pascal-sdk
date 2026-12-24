# Assinafy Object Pascal SDK

Cliente nativo para todas as operações de integração da [API Assinafy](https://api.assinafy.com.br/v1/docs), compatível com Free Pascal/Lazarus e, experimentalmente, Delphi 12+ no Windows. A [referência da API](docs/API.md) contém cada método, parâmetro, payload, resposta, erro e modo de autenticação; [esquemas](docs/SCHEMAS.md), [tipos e helpers](docs/SDK.md) e o [contrato OpenAPI](docs/openapi.json) completam a documentação.

## Requisitos e instalação

Use o [Free Pascal 3.2.4](https://www.freepascal.org/) ou a versão 3.2.2 da sua distribuição. O compilador não tem um canal LTS separado. O SDK usa FCL, libcurl com TLS 1.2+ e OpenSSL 3 `libcrypto`; prefira OpenSSL 3.5 LTS ou os pacotes de segurança mantidos pela distribuição. Adicione `src` aos caminhos de unidades e includes:

```sh
git clone https://github.com/assinafy/object-pascal-sdk.git
cd object-pascal-sdk
mkdir -p build
fpc -Fu./src -Fi./src -FU./build -FE./build seu_programa.pas
```

Ubuntu/Debian: `sudo apt-get install fp-compiler fp-units-fcl fp-units-net libcurl4-openssl-dev libssl-dev`. macOS: `brew install fpc openssl@3` e inicie o processo com `DYLD_LIBRARY_PATH="$(brew --prefix openssl@3)/lib"`. Em programas Unix com threads, coloque `cthreads` primeiro no `uses`.

A integração Delphi usa `System.JSON`, `System.Net.HttpClient` e o armazenamento de certificados do Windows, sem libcurl, mas ainda precisa ser compilada e executada em Delphi 12+ Win32/Win64. Consulte [delphi/AssinafySDK.dproj](delphi/AssinafySDK.dproj) e [delphi/check.ps1](delphi/check.ps1). Não trate a compilação Free Pascal como validação do Delphi.

## Configuração e autenticação

| Modo | Configuração | Uso |
| --- | --- | --- |
| API key | `AAPIKey` + `AAccountID`; cabeçalho `X-Api-Key` | Automação do próprio workspace em servidor confiável. |
| OAuth2 | cliente sem API key; `AccessToken`; Bearer | Marketplace, SaaS, aplicativo móvel ou conexão de workspace de terceiro. |

Produção (`https://api.assinafy.com.br/v1`) é o padrão; para sandbox, passe `AssinafySandboxURL` (`https://sandbox.assinafy.com.br/v1`) como terceiro argumento. Os exemplos leem `ASSINAFY_BASE_URL`, `ASSINAFY_API_KEY`, `ASSINAFY_ACCOUNT_ID` e `ASSINAFY_ACCESS_TOKEN`; [.env.example](.env.example) lista também as opções OAuth. Nunca combine API key e Bearer. Em OAuth, chame `ListMyAccounts` e salve o workspace autorizado junto dos tokens. Login, senha, dois fatores, login social e gerenciamento de chaves de API ficam no aplicativo da Assinafy: a integração usa a API key ou o cliente OAuth2 já criados.

```pascal
// API key: automação do próprio workspace.
Client := TAssinafyClient.Create(
  GetEnvironmentVariable('ASSINAFY_API_KEY'),
  GetEnvironmentVariable('ASSINAFY_ACCOUNT_ID'));

// OAuth2: sem API key; o workspace vem de ListMyAccounts.
OAuthClient := TAssinafyClient.Create;
OAuthClient.AccessToken := GetEnvironmentVariable('ASSINAFY_ACCESS_TOKEN');
```

Não passe chaves ou tokens pela query. Métodos públicos omitem credenciais. Métodos de signatário enviam somente o `signer-access-code`; use `ListSignerDocumentsAsWorkspace` e `SearchSignerDocumentsAsWorkspace` quando a mesma rota precisar de credenciais do workspace.

`GetDocument`, downloads de documento/página/miniatura e validação de campos mantêm a autenticação do workspace; suas variantes `AsSigner` exigem o código e omitem credenciais do workspace. `DownloadSignerDocumentArtifact` exige `SignerAccessCode`.

## Fluxo completo do documento

1. Envie um PDF, DOC, DOCX ou ODT de até 25 MiB/2.000 páginas e guarde seu ID; arquivos Office são convertidos em PDF. `UploadDocument` aceita `ContentType` opcional, mantendo `application/pdf` por padrão. Uma atribuição `virtual` pode ser criada durante o processamento; `collect` exige `metadata_ready` para posicionar campos.
2. Crie ou reutilize signatários. Guarde seus IDs e informe CPF/CNPJ em `government_id` quando o método exigir.
3. Escolha verificação e notificação, estime o custo e confira `has_sufficient_resources`. Use `total_credits` como teto no envio, inclusive quando for zero. Se receber `409 CreditCeilingExceeded`, faça uma nova estimativa e confirme o custo antes de prosseguir.
4. Crie a atribuição com etapas contíguas. Em `signing_urls`, o link de e-mail permite solicitar o reenvio do convite. Para WhatsApp ou assinatura incorporada, `url` é nulo. O campo `signing_urls` pode faltar para membros com acesso somente de leitura. Nunca registre os links em logs.
5. Acompanhe webhooks/estado até conclusão, rejeição ou expiração; `CancelDocument` cancela um documento pendente e preserva arquivos e histórico. Baixe os artefatos disponíveis; prefira `pades` para manter assinaturas ICP-Brasil.

```pascal
Client.TimeoutMS := 180000;
Response := Client.UploadDocument(AccountID, 'contrato.pdf');
try DocumentID := JSONString(JSONFind(Response.Data, 'id')); finally Response.Free; end;

SignerBody := JSONObj(['full_name', 'Example Signer', 'email', 'signer@example.com']);
try
  Response := Client.CreateSigner(AccountID, SignerBody);
  try SignerID := JSONString(JSONFind(Response.Data, 'id')); finally Response.Free; end;
finally SignerBody.Free; end;

AssignmentBody := JSONObj(['method', 'virtual']);
try
  JSONAdd(AssignmentBody, 'signers', JSONArr([
    JSONObj(['id', SignerID, 'verification_method', 'Email',
      'notification_methods', JSONArr(['Email'])])
  ]));
  Response := Client.EstimateAssignmentCost(DocumentID, AssignmentBody);
  try
    if not JSONBoolean(JSONFind(Response.Data, 'has_sufficient_resources')) then
      raise EAssinafyInputError.Create('Recursos insuficientes');
    if JSONKind(JSONFind(Response.Data, 'total_credits')) <> jtNumber then
      raise EAssinafyProtocolError.Create('Estimativa sem total de créditos', Response);
    JSONAdd(AssignmentBody, 'max_total_credits',
      TJSONData(JSONFind(Response.Data, 'total_credits').Clone));
  finally Response.Free; end;
  Response := Client.CreateAssignment(DocumentID, AssignmentBody, DocumentID);
  try WriteLn('ID da atribuição: ', JSONString(JSONFind(Response.Data, 'id')));
  finally Response.Free; end;
finally AssignmentBody.Free; end;
```

O terceiro argumento de [CreateAssignment](docs/API.md#createassignment) é a chave opcional de idempotência. Como cada documento recebe uma única atribuição, o exemplo usa o próprio `DocumentID`. Guarde o ID e a chave antes de enviar. Se a resposta se perder, repetir **a mesma criação no mesmo documento com a mesma chave** retorna a atribuição atual, sem novo convite ou cobrança. A chave não expira e continua valendo mesmo se o corpo mudar. Sem chave, consulte `GetDocument` antes de decidir como prosseguir.

Com OAuth, peça `documents:write` para enviar e `documents:read` para recuperar a atribuição. Sem leitura, a API ignora a chave. Se receber `409 IdempotencyKeyInUse`, aguarde o término da primeira solicitação e mantenha a chave. O SDK não repete chamadas automaticamente.

Cada execução de [examples/workflow.pas](examples/workflow.pas) cria **outro documento** e envia um convite ao endereço informado. Para recuperar uma resposta perdida, use o ID já salvo.

| Verificação | Notificação permitida | Requisitos principais |
| --- | --- | --- |
| `Email` | `Email` | Código enviado ao e-mail. |
| `Whatsapp` | `Whatsapp` | Plano pago e telefone WhatsApp. |
| `DigitalCertificate` | `Email` ou `Whatsapp` | Recurso habilitado, CPF/CNPJ, `virtual` e um signatário por etapa de certificado. |
| `IdDocumentFaceMatchBasic` | `Email` ou `Whatsapp` | Recurso habilitado, CPF válido e consentimento biométrico explícito. |

Informe um único canal em `notification_methods`. Se omitir a verificação e o canal, a API usa `Email` para ambos. A assinatura A1/A3 ocorre na página da Assinafy. O SDK rejeita `collect` com certificado antes do envio. Modelos aceitam certificado somente quando não geram campos de signatário.

Para um contato assinar em duas qualidades, repita o mesmo `id` exatamente duas vezes em `signers`, com valores distintos de `sign_as` e os mesmos métodos, etapa e opção `embedded`. Inclua o mesmo ID nas duas entradas da estimativa para contar o contato uma única vez. Em `collect`, informe a qualidade de cada campo em `entries[].fields[].sign_as`. O contato recebe um convite e assina uma vez. Consulte as duas qualidades com `GetSignerCapacities`.

Antes da verificação, o signatário pode escolher o idioma com `SetSignerLanguage(SignerAccessCode, Body)` e `{"language":"en"}` ou `{"language":"pt-BR"}`. A escolha vale para a página e as próximas mensagens no workspace.

Para `collect`, crie os campos com `CreateField` e posicione os itens após `metadata_ready`. Um campo `choice` aceita de 2 a 20 opções distintas em `choices`. Use `display: "radio"` para botões ou `"menu"` para uma lista. Valide o valor com `ValidateFieldValueAsSigner` e envie em `SignAssignmentItems` o texto exato de uma opção da atribuição original. Um `checkbox` recebe um booleano JSON e exige `true` quando obrigatório. Campos numéricos aceitam números, inclusive zero. Para deixar um item opcional em branco, omita `value` ou envie `null`.

Para e-mail e WhatsApp, valide o código com `VerifySignerCode` e consulte `GetSignerWorkflow` para identificar o papel do participante. Se for signatário, confirme os dados com `ConfirmSignerData`. Após o aceite dos termos, registre-o com `AcceptTerms`.

Para exigir a imagem da assinatura em um documento `virtual`, inclua `"require_signature_image":true` ao criar ou agendar uma atribuição ou envelope, ou ao criar um documento por modelo. No envelope, a regra vale também para os documentos adicionados depois. Omitir o campo, enviar `false` ou `null` mantém o comportamento padrão. Certificado digital dispensa a imagem.

Uma assinatura já salva atende à exigência. Em caso de `400 SignatureMissing`, nenhum documento do lote foi assinado. Solicite a imagem, envie-a com [UploadSignatureImage](docs/API.md#uploadsignatureimage) e retome a assinatura. Para `collect`, envie também a rubrica (`type=initial`), mesmo sem campo de rubrica. Use PNG ou `image/jpeg`, até 25 MiB por imagem. A troca vale para assinaturas futuras.

```pascal
Query := TStringList.Create;
try
  Query.Add('type=signature');
  Response := Client.UploadSignatureImage(SignerAccessCode, 'assinatura.png', Query);
  Response.Free;
finally Query.Free; end;
```

Para exigir rolagem até o fim, envie `"require_scroll_to_end": true` no JSON de `CreateAssignment` ou `ScheduleAssignment`. Consulte `ViewDocumentToSign` com `expand=require_scroll_to_end`. Se o valor for verdadeiro, habilite a assinatura só depois que o signatário chegar ao fim. Só então envie `Query.Add('scrolled_to_end=true')` na consulta da assinatura. A declaração fica registrada no certificado. Sem ela, a API retorna `400 ScrollToEndRequired`.

Passe a consulta como último argumento de `SignAssignmentItems(DocumentID, AssignmentID, SignerAccessCode, Body, Query)`, com `[]` para `virtual` ou os itens preenchidos para `collect`. Em `SignMultipleDocuments(SignerAccessCode, Body, Query)`, envie `{"document_ids":["id1","id2"]}` apenas para documentos virtuais. A declaração vale para todos os documentos do lote.

Com o código do signatário, consulte `ListSignerDocuments` e confira `is_readable` antes de abrir o documento. Esse campo indica se a verificação permite a leitura. Durante a análise biométrica, `true` não significa aprovação. Para identificar documentos já assinados por todos que ainda aparecem como `pending_signature`, chame `SearchDocuments` com `expand=awaiting_certification` e leia o booleano de mesmo nome.

Nas listas e buscas de documentos, combine `status=pending_signature,certificated` (qualquer um dos estados), `method=virtual` ou `method=collect` e `sort=-updated_at`. Com credenciais do workspace, `tags=id1,id2` exige as duas etiquetas. Com o código do signatário, a API ignora esse filtro.

Para revalidar uma imagem privada, passe o `ETag` anterior após `Query` em `DownloadDocumentPage`, `DownloadDocumentThumbnail` ou na variante `AsSigner`. A resposta `304` vem sem corpo. Separe as imagens por usuário e respeite `Cache-Control`. Nunca guarde em cache a versão assinada (`artifact=certificated`). Veja as [opções de download](docs/SDK.md#page-and-thumbnail-downloads).

### Aprovação, transferência e substituição

Em planos pagos, você pode usar `approvers` e `allow_handoff` de forma independente. Envie as mesmas opções na estimativa e na criação da atribuição. Cada aprovador é um contato distinto do workspace, com verificação `Email` (padrão) ou `Whatsapp`. É obrigatório manter pelo menos um signatário. O exemplo abaixo exige aprovação prévia e permite transferência.

```json
{
  "method": "virtual",
  "approvers": [{"id": "aprovador", "verification_method": "Email"}],
  "signers": [{"id": "signatario", "verification_method": "Email", "notification_methods": ["Email"]}],
  "allow_handoff": true
}
```

- **Aprovador** — Depois da verificação, use `ApproveDocument(SignerAccessCode)` para aprovar sem assinar. Quando necessário, envie `{"scrolled_to_end":true}` no corpo após a leitura. Todos precisam aprovar antes da primeira etapa de assinatura. Para recusar, chame `RejectAssignment` com `decline_reason`. Uma recusa encerra o fluxo.
- **Signatário** — Se `handoff` for nulo em [GetSignerWorkflow](docs/API.md#getsignerworkflow), a transferência está indisponível. Com `allow_handoff` habilitado, um signatário verificado por e-mail ou WhatsApp pode transferir uma única vez. Envie a [HandoffDocuments](docs/API.md#handoffdocuments) a lista atual de `document_ids`, `full_name`, `reason` e o contato para o canal original (`email` ou `whatsapp_phone_number`). Os links pendentes antigos expiram. Em envelopes, a opção abrange todos os documentos elegíveis pendentes e cobra um convite pelo canal original.
- **Remetente** — Chame [PreviewSignerReplacement](docs/API.md#previewsignerreplacement) com o documento e o signatário atual. Confira documentos, canais e créditos. Chame [ReplaceSigner](docs/API.md#replacesigner) com os mesmos IDs no caminho. No corpo, envie `document_ids` na ordem recebida, o `signer_id` do novo contato, `reason` e, se desejado, `max_total_credits`. Campos e assinaturas existentes são preservados. Essas duas operações exigem credenciais do workspace e não publicam permissão para aplicativos OAuth.

Limite `reason` a 255 caracteres. Em caso de `409`, consulte novamente as pendências e confirme a mudança antes de enviar outra solicitação. Um código encerrado pode retornar `410`.

### Verificação biométrica e análise de identidade

`GetIdentityVerificationStatus` e `StartIdentityVerification` recebem apenas o código do signatário. Inicie com `{"consent":true}` somente após consentimento; siga `can_start`, preserve a URL inteira com fragmento e reinicie apenas sessões `Expired`. `InReview` permite assinatura enquanto a certificação aguarda e `pending_identity_review` não é falha terminal.

O workspace usa `GetSignerIdentityReview`, `DownloadSignerIdentityReviewImage` e `DecideSignerIdentityReview`. Evidências são temporárias e `no-store`. `Approved` libera o fluxo quando todos os requisitos terminam. `Rejected` cancela o documento ou o envelope inteiro. Os signatários já convidados e os destinatários de cópia recebem o aviso de cancelamento, sem a nota do revisor.

## Aplicativos de marketplace e OAuth2

Registre uma aplicação pública ou confidencial em **Integrações → Apps OAuth → Novo aplicativo**, com redirects HTTPS exatos e escopos mínimos. Aplicativos distribuídos/móveis são públicos e nunca armazenam `client_secret`.

1. Consulte `GetOAuthResourceMetadata`, use o emissor anunciado e mantenha API/emissor no mesmo ambiente.
2. Gere `state` e PKCE S256; salve estado, verifier, emissor e redirect na sessão local.
3. Abra `AuthorizationURL`, valide callback único com `ValidateOAuthCallback` e consuma o código uma vez.
4. Use `ExchangeCode`, confira o `scope` concedido e salve os tokens com o workspace de `ListMyAccounts`. A consulta não exige escopo específico. Confira os escopos por operação na [referência](docs/API.md#operations). `openid` pode retornar `id_token`, cuja assinatura e claims devem ser validadas pela aplicação.
5. O access token dura uma hora. Com `offline_access`, cada refresh renova o prazo de 30 dias. Serialize `RefreshToken`, persista o refresh token rotacionado antes de usar o novo access token e nunca repita resultado incerto automaticamente. Use `RevokeToken` ao desconectar.

```pascal
PKCE := GeneratePKCE;
State := GenerateState;
URL := AuthorizationURL(Config, State, PKCE.Verifier);
Code := ValidateOAuthCallback(CallbackQuery, State, Config.Issuer);
Response := ExchangeCode(OAuthClient, Config, Code, PKCE.Verifier);
try
  OAuthClient.AccessToken := JSONString(JSONFind(Response.Data, 'access_token'));
  // Salve os tokens e o escopo concedido antes de liberar a resposta.
finally Response.Free; end;
```

[examples/oauth_connect.pas](examples/oauth_connect.pas) demonstra PKCE, troca do código e leitura do ID do workspace sem persistir credenciais. O exemplo pede acesso de leitura e `offline_access`. Para enviar documentos, inclua `documents:write` no consentimento. A aplicação é responsável pelo navegador, callback, armazenamento de segredos, renovação e validação de JWT.

## Equipes e acesso aos documentos

1. Consulte `ListTeams` com `teams:read`. Em planos com equipes, o proprietário pode usar `CreateTeam`, `UpdateTeam`, `AddTeamMembers` e `RemoveTeamMember` com `teams:write`. A visibilidade `team` permite acesso aos membros. Com `sender`, só o remetente e os proprietários veem cada documento.
2. Para restringir o acesso desde o envio, use `Client.UploadDocument(AccountID, 'contrato.pdf', 'application/pdf', TeamID)`. Sem equipe, todo o workspace vê o documento.
3. Use `MoveDocumentToTeam` ou `MoveEnvelopeToTeam` com `{"team_id":"destino"}`. O envelope e seus documentos se movem juntos. Para retirar a equipe, o proprietário envia `{"team_id":null}`.
4. Com `templates:write`, use `MoveTemplateToTeam(AccountID, TemplateID, Body)` com `{"team_id":"destino"}`. O criador pode mover o modelo para uma de suas equipes. O proprietário pode escolher qualquer equipe ou removê-la com `null`. Todos os integrantes veem o modelo, inclusive com visibilidade `sender`. A mudança só afeta envios futuros.
5. `MoveTeamContents` move todo o conteúdo. `DeleteTeam` sem destino retorna `409` se a equipe ainda tiver documentos, envelopes ou modelos. Para transferi-los ao excluir, use `Query.Add('team_id=destino')`. O valor vazio em `Query.Add('team_id=')` libera o conteúdo para todo o workspace.

O proprietário usa uma chave de API existente para consultar ou alterar o alcance das credenciais de um membro com `GetMemberCredentialReach` e `SetMemberCredentialReach`. Essas operações e os dados cadastrais do workspace (`GetAccountIdentity` e `UpdateAccountIdentity`) não estão disponíveis para aplicativos OAuth. Confira os [campos exigidos no primeiro cadastro](docs/API.md#updateaccountidentity).

Em `UpdateAccount`, o proprietário pode exigir dois fatores no login dos membros com `{"require_mfa":true}`. Antes, precisa ativar a proteção na própria conta ou receberá `409 OwnerMfaRequired`. A exigência não afeta chaves de API nem tokens OAuth de terceiros.

## Envelopes e assinatura incorporada

1. Envie os PDFs e aguarde `metadata_ready`. Monte `documents` com IDs e `signer_ids`, e `signers` com os IDs, métodos de verificação e canais. O `sign_as` de cada signatário vale para todos os documentos dele, inclusive os adicionados depois. Envelopes aceitam até 20 documentos e 20 signatários, sem etapas; certificado exige documento virtual com um signatário.
2. Chame `EstimateEnvelopeCost` e depois `CreateEnvelope(AccountID, Body, IdempotencyKey)`, com uma chave única por envelope e `max_total_credits` se precisar limitar gastos. A criação envia convites; `200` não garante entrega: confira `notification_history`. `CreateDocumentFromTemplate` também aceita `IdempotencyKey` opcional.
3. Use `GetEnvelope`, `UpdateEnvelope`, `ListEnvelopeActivities` e `DownloadEnvelopeArtifacts`. Adicionar/remover documentos e cancelar podem notificar destinatários. `DeleteEnvelope` exige documentos encerrados e preserva os documentos individuais.
4. Para incorporar assinatura, configure origens HTTPS exatas com `AddEmbedOrigin` e envie `embedded: true` no signatário com verificação por e-mail ou WhatsApp. Certificado e biometria não aceitam essa opção. `signing_urls[].url` será nulo. Crie `CreateEmbedSession` e use sua URL privada no iframe; a página da Assinafy faz a troca única do token (`ExchangeEmbedSession`). Preserve a verificação do canal e as origens permitidas; não exponha a API key ao navegador.

`GetNotificationPolicy`/`UpdateNotificationPolicy` configuram avisos do workspace; `GetPushPreferences`/`UpdatePushPreferences` tratam preferências push. `SendCertifiedCopy` e `ResendCertifiedCopy` enviam novas cópias ao destinatário. Use `DownloadCertifiedCopy(Token)` para o PDF certificado e `DownloadPAdESCopy(Token)` para a versão PAdES. A chamada `DownloadCertifiedCopy(Token, True)` continua válida. Passe somente o token privado do link, com 64 caracteres hexadecimais minúsculos. Se o documento não tiver PAdES, a API retorna `404`. Em caso de `302`, leia `Response.Header('Location')`. O SDK não segue o redirecionamento. Contratos completos e restrições OAuth estão em [docs/API.md](docs/API.md).

Use `GetMyNotificationPreferences` para ler os 16 avisos por e-mail. Em `UpdateMyNotificationPreferences`, envie apenas as alterações, como `{"SignerEmailFailed":false}`. Essa opção controla o aviso de falha na entrega de um convite por e-mail. A preferência vale para o usuário em todos os workspaces. `PlanLimitNear` e `PlanLimitReached` tratam do limite mensal do plano gratuito.

Para desativar esse aviso para todos no workspace, o proprietário envia `{"events":{"SignerEmailFailed":false}}` a `UpdateNotificationPolicy`. Confira `editable` em `GetNotificationPolicy`. Essas configurações pessoais e do workspace não estão disponíveis para aplicativos OAuth.

## Retenção de documentos

O proprietário usa a chave de API do workspace. Aplicações OAuth não têm acesso a essas operações.

1. Leia `GetDocumentRetentionPeriod(AccountID)`. Em planos elegíveis, `SetDocumentRetentionPeriod` aceita `{"period":"P6M"}` ou os períodos `P3M`, `P12M`, `P24M` e `P60M`. A regra também afeta documentos já encerrados. O proprietário recebe um aviso pelo menos sete dias antes da ocultação.
2. Consulte `GetDocumentRetention(DocumentID)` para ler `deletes_on` e `kept`. Use `KeepDocument(DocumentID)` para cancelar a ocultação anunciada e preservar o documento.
3. Liste os ocultos com `ListHiddenDocuments(AccountID, Query)` e confira `erases_on`. **Desativar a regra com `{"period":null}` não salva documentos já ocultos.** Use `RestoreHiddenDocument(AccountID, DocumentID)` antes do início da eliminação, prevista para 30 dias após a ocultação. O documento volta à equipe e fica protegido.
4. Se a eliminação já começou, a restauração retorna `410`. Depois da eliminação, os arquivos deixam de estar disponíveis. A verificação por hash mantém o registro e informa `erased_at`.

Consulte as [regras de retenção](docs/API.md#setdocumentretentionperiod) para as exceções de contratos, envelopes, certificação, análise de identidade e suspensão do plano.

## Webhooks assinados

Salve o segredo retornado uma vez por `CreateWebhookEndpoint` ou ao habilitar assinatura em `UpdateWebhookEndpoint`; OAuth não recupera o segredo perdido, mas pode rotacioná-lo. Até três endpoints dependem do plano. `DeleteWebhookEndpointByURL` exige a URL exata.

```pascal
if not VerifyWebhookHeaders(EndpointSecret, RequestHeaders, RawRequestBody) then
  raise Exception.Create('Webhook inválido');
```

Verifique os bytes originais antes do JSON, rejeite timestamps fora de cinco minutos, deduplique `webhook-id`, enfileire o processamento e responda `2xx` rapidamente. Para convites e lembretes por e-mail, `signature_request_delivered` indica entrega e `signature_request_opened` indica uma possível abertura ou clique. A abertura pode ser automática. Consulte todos os eventos, headers e payloads em [Webhook deliveries](docs/API.md#webhook-deliveries).

Quando um endpoint volta a receber eventos, entregas já encerradas não voltam à fila automaticamente enquanto o histórico é mantido por sete dias. Confira `ListWebhookDeliveries` e use `RetryWebhookDelivery` para reenviar uma entrega específica.

`document_approved` registra cada aprovação. `approval_rejected` encerra o fluxo e traz o motivo com escape HTML. `signer_handoff` indica transferência pelo signatário e `signer_replaced` indica substituição pelo remetente. Em envelopes, processe um evento por documento afetado. O campo `payload` pode ser `[]` ou `null` nos eventos sem parâmetros.

## Contratos, modelos e demais recursos

Use `ListTemplates` com `status=Ready`, `tags` (IDs separados por vírgula, todos obrigatórios) e `sort=-updated_at`. Para cada papel, associe `role_id` a um `id` de signatário ou `email`. Chame `EstimateDocumentFromTemplateCost` e depois `CreateDocumentFromTemplate`. Se o modelo tiver equipe, o documento herda essa equipe. Omita `team_id` ou use a mesma equipe. A estimativa não verifica essa permissão. A criação retorna `uploaded` com `assignment: null`. Acompanhe `GetDocument` ou os eventos `assignment_created` e `document_processing_failed`.

Defina os termos com `SetDocumentContract`. Consulte `GetDocumentContract` antes de renovar e envie o `term` atual em `RenewDocumentContract` para evitar repetir a renovação. Use `ListRelatedDocumentContracts` para acompanhar aditivos e `TerminateDocumentContract` para encerrar o contrato. Veja [exemplos completos e alterações parciais](docs/API.md#setdocumentcontract).

Com chave de API, `ListAssignments` envia o workspace configurado quando a consulta omite `accountId`. Com OAuth, o token define o workspace.

`ScheduleAssignment` e `ScheduleEnvelope` guardam o payload de criação mais `send_at` (entre uma hora e 90 dias); `ListScheduledSends`, `CancelScheduledSend` e `SendScheduledSendNow` acompanham, cancelam ou enviam imediatamente. Não há cobrança ao agendar; o envio verifica novamente permissões e saldo. Agendar não aceita idempotência nem faz retry automático. Para listar agendamentos via OAuth, solicite `documents:read` e `documents:write`. `SetDocumentWatchers`/`ListDocumentWatchers` gerenciam até dez contatos notificados ao encerrar; envie `watcher_ids: []` para removê-los. `GetDocumentNotificationHistory` inclui entrega/abertura e `EstimateEnvelopeReminderCost` estima sem enviar.

`CreateAssignment` aceita `copy_receiver_ids`. Um contato sem e-mail é aceito pelo ID, mas não recebe a cópia por e-mail. Isso também vale para modelos. A criação e o agendamento de atribuições ou envelopes aceitam lembretes automáticos `daily`, `weekly` ou `null`. O signatário pode chamar `StopAutomaticReminders` com seu código de acesso, sem OTP. Lembretes manuais e o aviso anterior ao prazo continuam ativos.

Use `ResetAssignmentExpiration` com `expires_at` em ISO 8601 ou em segundos Unix. Envie `{"expires_at":null}` para remover o prazo. Só recebem o aviso os signatários pendentes convidados por e-mail cuja vez já chegou. Ao cancelar, a API avisa o proprietário e os signatários já convidados. Para excluir somente um documento ainda sem atribuição, passe `unassigned_only=true` em `DeleteDocument`.

## Respostas, erros e testes

Cada `TAssinafyResponse`, body JSON e query criados pelo chamador precisam de `Free`; a resposta possui o JSON decodificado. Clientes são síncronos e devem ser um por worker. O timeout padrão de 30 s cobre a transferência inteira; timeout de mutação é ambíguo. Não há retry automático. `EAssinafyAPIError` preserva status, body, código, `Retry-After`, desafio de escopo e rate limits; `EAssinafyProtocolError` preserva status/body quando uma resposta não pode ser interpretada.

```sh
make check
```

Esse comando verifica os contratos, compila com warnings como erros e executa testes de todas as operações, OAuth, criptografia, JSON, HTTP/TLS, multipart/binário e exemplos. `make live` usa sandbox por padrão; produção exige `ASSINAFY_TEST_PRODUCTION=1`. Mutações isoladas exigem também `ASSINAFY_TEST_MUTATIONS=1`, `ASSINAFY_TEST_PDF` e, em produção, `ASSINAFY_TEST_EMAIL` com uma caixa entregável (o teste cria e remove um contato `+sdk-…`); em produção não enviam convites e removem os recursos criados. Testes de consentimento OAuth, OTP, biometria e A1/A3 exigem pessoas/canais/dispositivos próprios e não devem ser simulados em produção.

## Licença

[MIT](LICENSE).

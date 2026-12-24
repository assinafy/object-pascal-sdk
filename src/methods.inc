function TAssinafyClient.GetAccount(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId'), aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateAccount(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.DeleteAccount(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetAccountTheme(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/theme', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetAccountUsage(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/usage', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.DownloadAccountLogo(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/logo', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UploadAccountLogo(const AAccountId: string; const FileName: string; const ContentType: string): TAssinafyResponse;
begin
  RequireValue(FileName, 'File name');
  RequireValue(ContentType, 'File content type');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/logo', aaAPI,
    nil, nil, FileName, 'file', ContentType, '');
end;

function TAssinafyClient.DeleteAccountLogo(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/logo', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListMyAccounts: TAssinafyResponse;
begin
  Result := Call('GET', '/accounts', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.CreateAccount(Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListDocumentActivities(const DocumentId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/activities', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.ListAssignments(Query: TStrings): TAssinafyResponse;
var Params: TStringList;
begin
  Params := nil;
  try
    if (FAPIKey <> '') and ((Query = nil) or (Query.IndexOfName('accountId') < 0)) then
    begin
      Params := TStringList.Create;
      if Query <> nil then Params.Assign(Query);
      Params.Values['accountId'] := FAccountID;
      Query := Params;
    end;
    Result := Call('GET', '/assignments', aaAPI,
      Query, nil, '', '', '', '');
  finally Params.Free; end;
end;

function TAssinafyClient.CreateAssignment(const DocumentId: string; Body: TJSONData; const IdempotencyKey: string): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  ValidateDigitalCertificateMethod(Body);
  Result := Call('POST', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments', aaAPI,
    nil, Body, '', '', 'application/json', '', IdempotencyKey);
end;

function TAssinafyClient.EstimateAssignmentCost(const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  ValidateDigitalCertificateMethod(Body);
  Result := Call('POST', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/estimate-cost', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ResendSignatureRequest(const DocumentId: string; const AssignmentId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/resend', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.EstimateResendCost(const DocumentId: string; const AssignmentId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('POST', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/estimate-resend-cost', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ResetAssignmentExpiration(const DocumentId: string; const AssignmentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/reset-expiration', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetSignerIdentityReview(const DocumentId: string; const AssignmentId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/identity-verification', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.DownloadSignerIdentityReviewImage(const DocumentId: string; const AssignmentId: string; const SignerId: string; const Name: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/identity-verification/images/' + PathValue(Name, 'Name'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.DecideSignerIdentityReview(const DocumentId: string; const AssignmentId: string; const SignerId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/identity-verification/review', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetSignerCapacities(const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/signer-capacities', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetAccountIdentity(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/customer', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateAccountIdentity(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/customer', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListContracts(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/contracts', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.GetDocumentContract(const AAccountId: string; const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/contract', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.SetDocumentContract(const AAccountId: string; const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/contract', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListRelatedDocumentContracts(const AAccountId: string; const DocumentId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/contract/related', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.RenewDocumentContract(const AAccountId: string; const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/contract/renew', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.TerminateDocumentContract(const AAccountId: string; const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/contract/terminate', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListDocuments(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.UploadDocument(const AAccountId: string; const FileName: string; const ContentType: string; const TeamID: string): TAssinafyResponse;
begin
  RequireValue(FileName, 'File name');
  RequireValue(ContentType, 'File content type');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents', aaAPI,
    nil, nil, FileName, 'file', ContentType, '', '', False, TeamID);
end;

function TAssinafyClient.SearchDocuments(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/search', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.ListDocumentStatuses: TAssinafyResponse;
begin
  Result := Call('GET', '/documents/statuses', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetDocument(const DocumentId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId'), aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.GetDocumentAsSigner(const DocumentId: string; const SignerAccessCode: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId'), aaSigner,
    Query, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.DeleteDocument(const DocumentId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('DELETE', '/documents/' + PathValue(DocumentId, 'DocumentId'), aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.RenameDocument(const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PATCH', '/documents/' + PathValue(DocumentId, 'DocumentId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.CancelDocument(const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/cancel', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.DownloadDocumentArtifact(const DocumentId: string; const ArtifactName: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/download/' + PathValue(ArtifactName, 'ArtifactName'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.DownloadDocumentArtifactAsSigner(const DocumentId: string; const ArtifactName: string; const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/download/' + PathValue(ArtifactName, 'ArtifactName'), aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.VerifyASignedDocument(const DocumentSignatureHash: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentSignatureHash, 'DocumentSignatureHash') + '/verify', aaPublic,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.MoveDocumentToTeam(const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/team', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetDocumentRetentionPeriod(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/document-retention', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.SetDocumentRetentionPeriod(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/document-retention', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetDocumentRetention(const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/retention', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.KeepDocument(const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/retention/keep', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListHiddenDocuments(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/document-retention/hidden', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.RestoreHiddenDocument(const AAccountId: string; const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/document-retention/hidden/' + PathValue(DocumentId, 'DocumentId') + '/restore', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListDocumentTags(const AAccountId: string; const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/tags', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ReplaceDocumentTags(const AAccountId: string; const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/tags', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.AttachDocumentTags(const AAccountId: string; const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/tags', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.DetachDocumentTag(const AAccountId: string; const DocumentId: string; const TagId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/tags/' + PathValue(TagId, 'TagId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListDocumentWatchers(const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/watchers', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.SetDocumentWatchers(const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/watchers', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListEmbedOrigins(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/embed-origins', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.AddEmbedOrigin(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/embed-origins', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.UpdateEmbedOrigin(const AAccountId: string; const OriginId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/embed-origins/' + PathValue(OriginId, 'OriginId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.RemoveEmbedOrigin(const AAccountId: string; const OriginId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/embed-origins/' + PathValue(OriginId, 'OriginId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.CreateEmbedSession(const DocumentId: string; const AssignmentId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('POST', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/embed-sessions', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ExchangeEmbedSession(const Token: string; Body: TJSONData): TAssinafyResponse;
begin
  Result := Call('POST', '/embed/sessions/' + PathValue(Token, 'Token') + '/exchange', aaPublic,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListEnvelopes(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.CreateEnvelope(const AAccountId: string; Body: TJSONData; const IdempotencyKey: string): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes', aaAPI,
    nil, Body, '', '', 'application/json', '', IdempotencyKey);
end;

function TAssinafyClient.EstimateEnvelopeCost(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/estimate-cost', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetEnvelope(const AAccountId: string; const EnvelopeId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.DeleteEnvelope(const AAccountId: string; const EnvelopeId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateEnvelope(const AAccountId: string; const EnvelopeId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PATCH', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListEnvelopeActivities(const AAccountId: string; const EnvelopeId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId') + '/activities', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.DownloadEnvelopeArtifacts(const AAccountId: string; const EnvelopeId: string; const ArtifactName: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId') + '/download/' + PathValue(ArtifactName, 'ArtifactName'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.CancelEnvelope(const AAccountId: string; const EnvelopeId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId') + '/cancel', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.RemindEnvelopeSigner(const AAccountId: string; const EnvelopeId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/resend', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.EstimateEnvelopeReminderCost(const AAccountId: string; const EnvelopeId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/estimate-resend-cost', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.AddDocumentToEnvelope(const AAccountId: string; const EnvelopeId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId') + '/documents', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.RemoveDocumentFromEnvelope(const AAccountId: string; const EnvelopeId: string; const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId') + '/documents/' + PathValue(DocumentId, 'DocumentId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.MoveEnvelopeToTeam(const AAccountId: string; const EnvelopeId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/envelopes/' + PathValue(EnvelopeId, 'EnvelopeId') + '/team', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListFields(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.CreateField(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetField(const AAccountId: string; const FieldId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields/' + PathValue(FieldId, 'FieldId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateField(const AAccountId: string; const FieldId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields/' + PathValue(FieldId, 'FieldId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.DeleteField(const AAccountId: string; const FieldId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields/' + PathValue(FieldId, 'FieldId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ValidateFieldValue(const AAccountId: string; const FieldId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields/' + PathValue(FieldId, 'FieldId') + '/validate', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ValidateFieldValueAsSigner(const AAccountId: string; const FieldId: string; Body: TJSONData; const SignerAccessCode: string): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields/' + PathValue(FieldId, 'FieldId') + '/validate', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.ValidateMultipleFieldValues(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields/validate-multiple', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ValidateMultipleFieldValuesAsSigner(const AAccountId: string; Body: TJSONData; const SignerAccessCode: string): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/fields/validate-multiple', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.ListFieldTypes: TAssinafyResponse;
begin
  Result := Call('GET', '/field-types', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetDocumentNotificationHistory(const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/notification-history', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetNotificationPolicy(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/notification-policy', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateNotificationPolicy(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/notification-policy', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetMyNotificationPreferences: TAssinafyResponse;
begin
  Result := Call('GET', '/users/self/notification-preferences', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateMyNotificationPreferences(Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/users/self/notification-preferences', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ExchangeOAuthToken(Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/oauth/token', aaPublic,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.RevokeOAuthToken(Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/oauth/revoke', aaPublic,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetOAuthUserInfo: TAssinafyResponse;
begin
  Result := Call('GET', '/oauth/userinfo', aaBearer,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.DownloadDocumentThumbnail(const DocumentId: string; Query: TStrings; const IfNoneMatch: string; const IfModifiedSince: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/thumbnail', aaAPI,
    Query, nil, '', '', '', '', '', False, '', IfNoneMatch, IfModifiedSince);
end;

function TAssinafyClient.DownloadDocumentThumbnailAsSigner(const DocumentId: string; const SignerAccessCode: string; Query: TStrings; const IfNoneMatch: string; const IfModifiedSince: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/thumbnail', aaSigner,
    Query, nil, '', '', '', SignerAccessCode, '', False, '', IfNoneMatch, IfModifiedSince);
end;

function TAssinafyClient.DownloadDocumentPage(const DocumentId: string; const PageId: string; Query: TStrings; const IfNoneMatch: string; const IfModifiedSince: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/pages/' + PathValue(PageId, 'PageId') + '/download', aaAPI,
    Query, nil, '', '', '', '', '', False, '', IfNoneMatch, IfModifiedSince);
end;

function TAssinafyClient.DownloadDocumentPageAsSigner(const DocumentId: string; const PageId: string; const SignerAccessCode: string; Query: TStrings; const IfNoneMatch: string; const IfModifiedSince: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/pages/' + PathValue(PageId, 'PageId') + '/download', aaSigner,
    Query, nil, '', '', '', SignerAccessCode, '', False, '', IfNoneMatch, IfModifiedSince);
end;

function TAssinafyClient.ViewPublicDocument(const DocumentId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/public/documents/' + PathValue(DocumentId, 'DocumentId'), aaPublic,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.SendAccessTokenForPublicDocument(const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/public/documents/' + PathValue(DocumentId, 'DocumentId') + '/send-token', aaPublic,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetPushPreferences: TAssinafyResponse;
begin
  Result := Call('GET', '/users/self/push-preferences', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdatePushPreferences(Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/users/self/push-preferences', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ScheduleAssignment(const DocumentId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  ValidateDigitalCertificateMethod(Body);
  Result := Call('POST', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/scheduled-sends', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListScheduledSends(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/scheduled-sends', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.ScheduleEnvelope(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/scheduled-sends', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.CancelScheduledSend(const AAccountId: string; const ScheduledSendId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/scheduled-sends/' + PathValue(ScheduledSendId, 'ScheduledSendId') + '/cancel', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.SendScheduledSendNow(const AAccountId: string; const ScheduledSendId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/scheduled-sends/' + PathValue(ScheduledSendId, 'ScheduledSendId') + '/send', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListSigners(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/signers', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.CreateSigner(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/signers', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetSigner(const AAccountId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/signers/' + PathValue(SignerId, 'SignerId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateSigner(const AAccountId: string; const SignerId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/signers/' + PathValue(SignerId, 'SignerId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.DeleteSigner(const AAccountId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/signers/' + PathValue(SignerId, 'SignerId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetCurrentSigner(const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/self', aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.GetSigningTheme(const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('GET', '/sign/theme', aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.GetSigningLogo(const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('GET', '/sign/logo', aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.GetIdentityVerificationStatus(const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/identity-verification', aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.StartIdentityVerification(const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/signers/identity-verification', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.GetSignerDocument(const SignerId: string; const SignerAccessCode: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/' + PathValue(SignerId, 'SignerId') + '/document', aaSigner,
    Query, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.ViewDocumentToSign(const SignerAccessCode: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/sign', aaSigner,
    Query, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.SignAssignmentItems(const DocumentId: string; const AssignmentId: string; const SignerAccessCode: string; Body: TJSONData; Query: TStrings): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId'), aaSigner,
    Query, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.RejectAssignment(const DocumentId: string; const AssignmentId: string; const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/reject', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.SignMultipleDocuments(const SignerAccessCode: string; Body: TJSONData; Query: TStrings): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/signers/documents/sign-multiple', aaSigner,
    Query, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.DeclineMultipleDocuments(const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/signers/documents/decline-multiple', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.VerifySignerCode(const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/verify', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.ConfirmSignerData(const DocumentId: string; const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/signers/confirm-data', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.AcceptTerms(const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/signers/accept-terms', aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.SetSignerLanguage(const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/signers/language', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.StopAutomaticReminders(const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/signers/stop-reminders', aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.UploadSignatureImage(const SignerAccessCode: string; const FileName: string; Query: TStrings; const ContentType: string): TAssinafyResponse;
begin
  RequireValue(FileName, 'File name');
  RequireValue(ContentType, 'File content type');
  if (ContentType <> 'image/png') and (ContentType <> 'image/jpeg') then raise EAssinafyInputError.Create('Unsupported file content type');
  Result := Call('POST', '/signature', aaSigner,
    Query, nil, FileName, '', ContentType, SignerAccessCode);
end;

function TAssinafyClient.DownloadSignatureImage(const SignatureType: string; const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('GET', '/signature/' + PathValue(SignatureType, 'SignatureType'), aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.ListSignerDocuments(const SignerId: string; const SignerAccessCode: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/' + PathValue(SignerId, 'SignerId') + '/documents', aaSignerOrAPI,
    Query, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.ListSignerDocumentsAsWorkspace(const SignerId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/' + PathValue(SignerId, 'SignerId') + '/documents', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.SearchSignerDocuments(const SignerId: string; const SignerAccessCode: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/' + PathValue(SignerId, 'SignerId') + '/documents/search', aaSignerOrAPI,
    Query, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.SearchSignerDocumentsAsWorkspace(const SignerId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/' + PathValue(SignerId, 'SignerId') + '/documents/search', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.DownloadSignerDocumentArtifact(const SignerId: string; const DocumentId: string; const ArtifactName: string; const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/' + PathValue(SignerId, 'SignerId') + '/documents/' + PathValue(DocumentId, 'DocumentId') + '/download/' + PathValue(ArtifactName, 'ArtifactName'), aaSigner,
    nil, nil, '', '', '', SignerAccessCode, '', True);
end;

function TAssinafyClient.SendCertifiedCopy(const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  Result := Call('POST', '/sign/certified-copy', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.DownloadCertifiedCopy(const Token: string; PAdES: Boolean): TAssinafyResponse;
begin
  if PAdES then
  begin
    Result := DownloadPAdESCopy(Token);
    Exit;
  end;
  Result := Call('GET', '/signers/downloads/' + PathValue(Token, 'Token'), aaPublic,
    nil, nil, '', '', '', '', '', True);
end;

function TAssinafyClient.DownloadPAdESCopy(const Token: string): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/downloads/' + PathValue(Token, 'Token') + '/pades', aaPublic,
    nil, nil, '', '', '', '', '', True);
end;

function TAssinafyClient.ResendCertifiedCopy(const Token: string): TAssinafyResponse;
begin
  Result := Call('POST', '/signers/downloads/' + PathValue(Token, 'Token') + '/resend', aaPublic,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetSignerWorkflow(const SignerAccessCode: string): TAssinafyResponse;
begin
  Result := Call('GET', '/signers/workflow', aaSigner,
    nil, nil, '', '', '', SignerAccessCode);
end;

function TAssinafyClient.HandoffDocuments(const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/signers/handoff', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.ApproveDocument(const SignerAccessCode: string; Body: TJSONData): TAssinafyResponse;
begin
  Result := Call('POST', '/signers/approve', aaSigner,
    nil, Body, '', '', 'application/json', SignerAccessCode);
end;

function TAssinafyClient.PreviewSignerReplacement(const DocumentId: string; const SignerId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/replacement', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ReplaceSigner(const DocumentId: string; const SignerId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/signers/' + PathValue(SignerId, 'SignerId') + '/replacement', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetAccountStats(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/stats', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.GetUserStats(Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/users/self/stats', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.ListTags(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/tags', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.CreateTag(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/tags', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.UpdateTag(const AAccountId: string; const TagId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/tags/' + PathValue(TagId, 'TagId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.DeleteTag(const AAccountId: string; const TagId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/tags/' + PathValue(TagId, 'TagId'), aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.ListTeams(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/teams', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.CreateTeam(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/teams', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.UpdateTeam(const AAccountId: string; const TeamId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/teams/' + PathValue(TeamId, 'TeamId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.DeleteTeam(const AAccountId: string; const TeamId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/teams/' + PathValue(TeamId, 'TeamId'), aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.MoveTeamContents(const AAccountId: string; const TeamId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/teams/' + PathValue(TeamId, 'TeamId') + '/move', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.AddTeamMembers(const AAccountId: string; const TeamId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/teams/' + PathValue(TeamId, 'TeamId') + '/members', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.RemoveTeamMember(const AAccountId: string; const TeamId: string; const UserId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/teams/' + PathValue(TeamId, 'TeamId') + '/members/' + PathValue(UserId, 'UserId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetMemberCredentialReach(const AAccountId: string; const UserId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/members/' + PathValue(UserId, 'UserId') + '/credentials', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.SetMemberCredentialReach(const AAccountId: string; const UserId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/members/' + PathValue(UserId, 'UserId') + '/credentials', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.ListTemplates(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/templates', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.MoveTemplateToTeam(const AAccountId: string; const TemplateId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/templates/' + PathValue(TemplateId, 'TemplateId') + '/team', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.CreateDocumentFromTemplate(const AAccountId: string; const TemplateId: string; Body: TJSONData; const IdempotencyKey: string): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/templates/' + PathValue(TemplateId, 'TemplateId') + '/documents', aaAPI,
    nil, Body, '', '', 'application/json', '', IdempotencyKey);
end;

function TAssinafyClient.EstimateDocumentFromTemplateCost(const AAccountId: string; const TemplateId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/templates/' + PathValue(TemplateId, 'TemplateId') + '/documents/estimate-cost', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.GetUser: TAssinafyResponse;
begin
  Result := Call('GET', '/users/self', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetWebhookSubscription(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/subscriptions', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateWebhookSubscription(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/subscriptions', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.InactivateWebhookSubscription(const AAccountId: string): TAssinafyResponse;
begin
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/inactivate', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListWebhookEventTypes: TAssinafyResponse;
begin
  Result := Call('GET', '/webhooks/event-types', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListWebhookDeliveries(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.RetryWebhookDelivery(const AAccountId: string; const HistoryId: string): TAssinafyResponse;
begin
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/' + PathValue(HistoryId, 'HistoryId') + '/retry', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListWebhookEndpoints(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.CreateWebhookEndpoint(const AAccountId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.DeleteWebhookEndpointByURL(const AAccountId: string; Query: TStrings): TAssinafyResponse;
begin
  if Query = nil then raise EAssinafyInputError.Create('Query parameter url is required');
  RequireValue(Query.Values['url'], 'Query parameter url');
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints', aaAPI,
    Query, nil, '', '', '', '');
end;

function TAssinafyClient.GetWebhookEndpoint(const AAccountId: string; const EndpointId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints/' + PathValue(EndpointId, 'EndpointId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.UpdateWebhookEndpoint(const AAccountId: string; const EndpointId: string; Body: TJSONData): TAssinafyResponse;
begin
  if Body = nil then raise EAssinafyInputError.Create('Request body is required');
  Result := Call('PUT', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints/' + PathValue(EndpointId, 'EndpointId'), aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.DeleteWebhookEndpoint(const AAccountId: string; const EndpointId: string): TAssinafyResponse;
begin
  Result := Call('DELETE', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints/' + PathValue(EndpointId, 'EndpointId'), aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetWebhookEndpointSigningSecret(const AAccountId: string; const EndpointId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints/' + PathValue(EndpointId, 'EndpointId') + '/secret', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.RotateWebhookEndpointSigningSecret(const AAccountId: string; const EndpointId: string; Body: TJSONData): TAssinafyResponse;
begin
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints/' + PathValue(EndpointId, 'EndpointId') + '/secret/rotate', aaAPI,
    nil, Body, '', '', 'application/json', '');
end;

function TAssinafyClient.SendWebhookTestDelivery(const AAccountId: string; const EndpointId: string): TAssinafyResponse;
begin
  Result := Call('POST', '/accounts/' + PathValue(AAccountId, 'AccountId') + '/webhooks/endpoints/' + PathValue(EndpointId, 'EndpointId') + '/test', aaAPI,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.GetOAuthResourceMetadata: TAssinafyResponse;
begin
  Result := Call('GET', '/.well-known/oauth-protected-resource', aaPublic,
    nil, nil, '', '', '', '');
end;

function TAssinafyClient.ListWhatsAppNotifications(const DocumentId: string; const AssignmentId: string): TAssinafyResponse;
begin
  Result := Call('GET', '/documents/' + PathValue(DocumentId, 'DocumentId') + '/assignments/' + PathValue(AssignmentId, 'AssignmentId') + '/whatsapp-notifications', aaAPI,
    nil, nil, '', '', '', '');
end;

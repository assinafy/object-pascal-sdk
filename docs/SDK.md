# SDK types and helpers

The [API reference](API.md) defines every resource method. This document defines the shared types and helper functions used with those methods.

Methods are generated from the bundled [OpenAPI contract](openapi.json). Requests retain unknown fields, including `sign_as`, schedule parameters and explicit nulls. Scheduling (`ScheduleAssignment`, `ScheduleEnvelope`) never implies an automatic retry or local background worker. The contract's Authentication group (sign-in, password reset/change, two-factor, social login and API key management) is intentionally not exposed: integrations authenticate with the API key or OAuth2 client already created in Assinafy.

## TAssinafyClient

`Create(AAPIKey = ''; AAccountID = ''; ABaseURL = AssinafyProductionURL; Transport = nil)` configures a connection. Choose API-key authentication with both `AAPIKey` and `AAccountID`, or create without an API key and set `AccessToken` for OAuth. An API key requires a workspace ID; configuring an access token on an API-key client raises `EAssinafyInputError`. For OAuth, discover the authorized workspace with `ListMyAccounts` and pass its ID to account-scoped methods. `ABaseURL` must be HTTPS and end in `/v1`, with no embedded credentials/query/fragment; loopback HTTP is permitted for tests. No network call occurs during construction. Omitted transports are owned by the client; supplied transports are borrowed.

| Property | Type/default | Behavior |
| --- | --- | --- |
| `APIKey` | Read-only string | Constructor credential for API-key calls. |
| `AccountID` | Read-only string | Used by resource methods passed an empty account ID. |
| `BaseURL` | Read-only string | Complete API URL ending in `/v1`. |
| `AccessToken` | Writable string, empty | Sends bearer authentication. Rejects a nonempty token if an API key is configured and rejects NUL/CR/LF in the token. |
| `TimeoutMS` | Writable integer, `30000` | Positive connection and overall-transfer limit, including upload and server response time. Increase before large uploads on slow connections; a timeout does not prove the server rejected a mutation. |
| `CAFile` | Writable string, empty | Optional trusted PEM CA bundle with libcurl. Delphi rejects nonempty values and uses the Windows certificate store. Verification stays enabled. |

`Free` releases only the owned transport. Clients are synchronous; use one per worker and do not modify properties concurrently. `AssinafyVersion`, `AssinafyProductionURL` and `AssinafySandboxURL` are public string constants. `TAssinafyAuth` is the resource authentication enumeration: public, API, signer, signer-or-API and bearer-only.

## Resource authentication and idempotency

`GetDocument`, `DownloadDocumentArtifact`, `DownloadDocumentThumbnail`, `DownloadDocumentPage`, `ValidateFieldValue` and `ValidateMultipleFieldValues` use workspace authentication. Their `AsSigner` variants require a signer code and omit workspace credentials. `DownloadSignerDocumentArtifact` requires a signer code. Signer credentials never fall back to an API key or bearer token. Resource queries reject `api_key`, `x-api-key`, `access_token`, `refresh_token` and `signer-access-code`, including case, hyphen and underscore variants.

These methods accept an optional final `IdempotencyKey` string. The default `''` omits the header. A nonempty value is sent as `Idempotency-Key` without changing the JSON payload. CR, LF and NUL are rejected before transport.

| Method | Key scope | Result when repeated |
| --- | --- | --- |
| [CreateAssignment(DocumentID, Body, IdempotencyKey)](API.md#createassignment) | Document | Returns the current assignment without sending or charging again. OAuth creation needs `documents:write`. Without `documents:read` the API ignores the key. |
| [CreateEnvelope(AccountID, Body, IdempotencyKey)](API.md#createenvelope) | Workspace | Returns the original envelope. An inaccessible envelope can return `409` without a code. |
| [CreateDocumentFromTemplate(AccountID, TemplateID, Body, IdempotencyKey)](API.md#createdocumentfromtemplate) | Template | Returns the original creation result, including for a failed document. Deletion leads to `404`. |

Save a case-sensitive key before sending. It does not expire. Reuse it only for the same creation, since the server can return the first result even if the body has changed. On `409 IdempotencyKeyInUse`, wait for the original request to finish. On `409 CreditCeilingExceeded`, inspect `total_credits` and `max_total_credits` in `EAssinafyAPIError.ResponseBody`, estimate again and confirm the cost. The SDK never retries automatically.

## Signature images and notifications

Pass `require_signature_image` in the JSON body of `CreateAssignment`, `ScheduleAssignment`, `CreateEnvelope`, `ScheduleEnvelope` or `CreateDocumentFromTemplate`. A boolean `true` requires a stored signature for virtual signing, including documents added to the envelope later. It does not apply to digital certificates. Omission, `false` and JSON null keep the default. Collect assignments always need both signature and initials. On `400 SignatureMissing`, [upload the signature](API.md#uploadsignatureimage) before calling [SignAssignmentItems](API.md#signassignmentitems) or [SignMultipleDocuments](API.md#signmultipledocuments) again. A refused batch signs nothing.

[UpdateMyNotificationPreferences](API.md#updatemynotificationpreferences) accepts a flat map such as `{"SignerEmailFailed":false}`. [UpdateNotificationPolicy](API.md#updatenotificationpolicy) takes `{"events":{"SignerEmailFailed":false}}` to suppress failed-invitation alerts for the workspace. Both merge supplied booleans. Read the resulting maps with `GetMyNotificationPreferences` and `GetNotificationPolicy`. Push preferences are separate. Third-party OAuth apps cannot manage these settings.

`DownloadCertifiedCopy(Token, PAdES = False)` downloads the certified PDF through its public link token. For a PAdES PDF call [`DownloadPAdESCopy(Token)`](API.md#downloadpadescopy) or pass `True` as the second argument to `DownloadCertifiedCopy`. Both downloads take the 64-character lowercase hexadecimal link token as a single path segment and omit workspace credentials. A missing PAdES artifact returns the server's `404`. Erasure under the workspace retention policy returns `410` for either format. Expired links return `302` with `Location`, without following the redirect.

## Page and thumbnail downloads

[DownloadDocumentPage](API.md#downloaddocumentpage), [DownloadDocumentThumbnail](API.md#downloaddocumentthumbnail) and their `AsSigner` forms accept two optional strings after `Query`. Pass an unchanged `ETag` (including quotes) as `IfNoneMatch`, or a `Last-Modified` value as `IfModifiedSince`. Empty strings omit the corresponding headers. A matching conditional request returns `StatusCode = 304` with no image bytes. A `200` supplies the image in `Body`.

Keep any private copy separate by caller, document, page and render. Follow `Cache-Control` on each response. A workspace may request `artifact=certificated` for a signed render, which is `no-store`. Never reuse a workspace image for a signer.

## Participant roles and pending invitations

After verification, [GetSignerWorkflow](API.md#getsignerworkflow) identifies a signer or approver. All three participant calls use only the private signer code. [ApproveDocument](API.md#approvedocument) accepts an omitted body or a JSON object with the boolean `scrolled_to_end`. [HandoffDocuments](API.md#handoffdocuments) takes a required JSON body for a one-time transfer. A null `handoff` means the action is unavailable.

The sender uses [PreviewSignerReplacement](API.md#previewsignerreplacement) and [ReplaceSigner](API.md#replacesigner) with workspace credentials. Pass the old signer ID in the path and the selected workspace contact ID as `signer_id` in the JSON body. Preserve the preview’s document order. An explicit `max_total_credits` of zero permits no charge. A `403 PlanRestricted` indicates a plan limit. On `409`, refresh the pending list and get a new decision before sending again.

All five operations return `TAssinafyResponse`. The API describes the outcome of each `200` without specifying a JSON schema. Check `JSONKind` before reading returned fields. The caller owns the request body and the response independently.

## Document retention

The six [retention operations](API.md#getdocumentretentionperiod) require owner access and have no OAuth application grant. Read the workspace period with `GetDocumentRetentionPeriod(AccountID)`. Pass a caller-owned `JSONObj(['period', 'P12M'])` to `SetDocumentRetentionPeriod(AccountID, Body)` for one year. To disable future hiding, send `JSONObj(['period', nil])`. Omitting the field is invalid. Disabling the period leaves already hidden files scheduled for erasure.

`GetDocumentRetention(DocumentID)` returns `data.deletes_on` (a date or JSON null) and `data.kept` (boolean). `KeepDocument(DocumentID)` cancels an announced hiding. `ListHiddenDocuments(AccountID, Query)` returns an array with `id`, nullable `name`, `hidden_on` and `erases_on`. Read pagination from `Response.Header('X-Pagination-Page-Count')`. `RestoreHiddenDocument(AccountID, DocumentID)` restores and keeps the document. Both keep and restore take no request body. A manual deletion cannot be restored here (`404`), and erasure in progress cannot be reversed (`410`).

## Identity verification resources

`GetIdentityVerificationStatus(SignerAccessCode)` and `StartIdentityVerification(SignerAccessCode, Body)` send only a nonempty signer code. Starting requires explicit biometric consent (`{"consent":true}`). The returned capture URL is a bearer credential; preserve its fragment and keep it out of logs and browser storage. The application obtains consent and follows the server's `can_start` state. See the complete [status](API.md#getidentityverificationstatus) and [session](API.md#startidentityverification) contracts.

`GetSignerIdentityReview(DocumentID, AssignmentID, SignerID)`, `DownloadSignerIdentityReviewImage(DocumentID, AssignmentID, SignerID, Name)` and `DecideSignerIdentityReview(DocumentID, AssignmentID, SignerID, Body)` require workspace credentials. The download returns exact image/PDF bytes, available only during an open review; preserve `Cache-Control: no-store`. Decisions use `Approved` or `Rejected` and an optional nullable note. Rejection cancels the document and notifies its recipients. The [resource reference](API.md#getsigneridentityreview) defines all evidence, statuses and errors; the [signing flow](../README.md#verificação-biométrica-e-análise-de-identidade) explains session expiry and certification holds. These methods have the same response/body ownership as every resource call.

## TAssinafyResponse

`Create` allocates an empty response and its case-insensitive header list. `Free` frees the header list and parsed JSON tree.

| Member | Meaning |
| --- | --- |
| `StatusCode: Integer` | HTTP response status. |
| `Headers: TStringList` | HTTP `name: value` lines. Names use `:` as the separator. |
| `Body: RawByteString` | Entire wire body after transport decoding, preserving binary bytes. |
| `JSON: TJSONData` | Borrowed parsed root, or nil for empty/binary responses. |
| `Data: TJSONData` | Borrowed envelope `data`, or JSON root for flat responses. |
| `ParseJSON` | Parses one strict UTF-8 JSON value; replaces existing JSON; empty body produces nil. Rejects duplicate keys, trailing data, raw control characters and nesting beyond 512 containers. Invalid JSON raises `EAssinafyProtocolError`. Free Pascal 3.2.2 discards escaped NUL (`\u0000`), so the SDK rejects that escape instead of changing values; literal escaped backslashes are preserved. `Body` retains the original bytes. |
| `Header(Name): string` | Finds a header case-insensitively and trims surrounding whitespace. Missing headers yield an empty string. |
| `SaveToStream(Destination)` | Writes exact body bytes at the stream’s current position. A nil destination is rejected. Does not close the stream. |

`Data` can be null, an object, an array or the OAuth root. Check the documented schema before casting it. To retain JSON after freeing a response, call `Clone` on the desired node and own that clone.

## JSON compatibility

`AssinafyJson` aliases `TJSONData`, `TJSONObject` and `TJSONArray` to native `fpjson` classes with Free Pascal, and to `TJSONValue`, `TJSONObject` and `TJSONArray` from `System.JSON` with Delphi. It does not wrap JSON nodes or introduce a second ownership model. Existing Free Pascal callers can continue using native constructors and accessors. Shared applications import `AssinafyJson` and use the following helpers; Delphi callers may also use native `System.JSON` methods.

| Helper | Request and result |
| --- | --- |
| `JSONObj(Values: array of const): TJSONObject` | Alternating string names and values; creates a caller-owned object. Converts strings using their declared code page. Supports strings, booleans, integers through Int64, floating-point values, nil as explicit null and native JSON children. Child nodes become owned by the object as they are added. Duplicate names are rejected before constructing or attaching the rejected value; that child stays caller-owned. Children already attached before any later constructor error are freed with the partial object. |
| `JSONArr(Values: array of const): TJSONArray` | Creates a caller-owned array from the same scalar/JSON values. Child nodes become owned by the array. |
| `JSONAdd(Obj: TJSONObject; Name: string; Value: TJSONData/string/Boolean)` | Adds one property, preserving empty strings. A JSON child becomes owned by the object after a successful addition. Duplicate names are rejected; an unattached child remains caller-owned on rejection. |
| `JSONAdd(Arr: TJSONArray; Value: TJSONData)` | Adds a child and transfers ownership to the array. |
| `JSONFind(Value: TJSONData; Path: string): TJSONData` | Returns a borrowed child for a dotted path, or nil for an absent path/root. Object property names in paths must not contain dots. |
| `JSONText(Value: TJSONData): UTF8String` | Serializes a nonnil JSON value to UTF-8 text, preserving booleans, explicit nulls and native number representation. |
| `JSONString(Value: TJSONData): UTF8String` | Returns string content; rejects non-string/nil values. Returns code-page-aware UTF-8 text on both compilers; retain `UTF8String` or convert explicitly to `UnicodeString` for a UI. |
| `JSONInteger(Value: TJSONData): Int64` | Reads a JSON number as a signed 64-bit integer without conversion through floating point. Fractional or out-of-range values are invalid. |
| `JSONBoolean(Value: TJSONData): Boolean` | Reads a JSON boolean; rejects other types/nil. |
| `JSONKind(Value: TJSONData): TJSONType` | Returns `jtNumber`, `jtString`, `jtBoolean`, `jtNull`, `jtArray`, `jtObject`, or `jtUnknown` for nil/unknown values. |
| `JSONGet(Obj: TJSONObject; Name, DefaultValue: string): UTF8String` | Returns the string at the named path or the supplied default when absent; rejects a present non-string value. |
| `ParseJSONStrict(Bytes: RawByteString): TJSONData` | Returns a caller-owned native JSON tree, or nil for an empty body. Rejects invalid UTF-8, duplicate decoded names, trailing data, comments, trailing commas, malformed numbers/escapes and nesting beyond 512 containers. Raw NUL and active Unicode NUL escapes are rejected consistently across compilers. Encoding and active NUL-escape errors raise `EAssinafyJSONEncodingError` and `EAssinafyJSONNulError`, both derived from `EConvertError`. Other parser errors propagate to direct callers; `TAssinafyResponse.ParseJSON` converts them into protocol errors with response context. |

Create integer/floating/null properties through `JSONObj` or the compiler's native JSON classes. `JSONAdd` overloads intentionally cover string, boolean and child nodes. All nonnil arguments to scalar/serialization helpers must have the documented type. Free only top-level owned objects; do not separately free children attached to their parent.

## Delphi transport

`TAssinafyDefaultTransport` names `TAssinafyCurlTransport` with Free Pascal and `TAssinafyNetTransport` with Delphi. The latter implementation targets Delphi 12+ on Windows Win32/Win64 and remains experimental until its Windows build and runtime checks pass.

`TAssinafyNetTransport.Execute(Request): TAssinafyResponse` uses `THTTPClient` directly. It disables redirects/cookies, selects TLS 1.2/1.3 and preserves Windows certificate-chain/hostname verification. `CAFile` is rejected before transfer; install trusted authorities through the Windows certificate store. There is no certificate-validation bypass. A per-request deadline cancels the native request at `TimeoutMS`; native connection and response timeouts also use that value. Direct transport callers may set zero to disable the deadline and native timeouts; negative values are invalid. Client methods continue to require a positive timeout. Automatic content decompression is disabled, preserving encoded body bytes as on libcurl. The deadline includes the upload and response transfer after the file snapshot is loaded. A complete Content-Length response survives a cancellation race; a truncated body is rejected, including encoded bodies. If the deadline fires and completion cannot be established for chunked/close-delimited bodies, `EAssinafyProtocolError` retains HTTP status and received bytes for reconciliation instead of returning partial data as success. Deadline cancellation reports `HTTP transfer exceeded TimeoutMS`. Timeout outcomes remain indeterminate for mutations.

Both transports use the same 25 MiB file snapshot loader. Delphi writes multipart framing and binary bytes to a memory stream, retaining the file-field name, filename and supplied MIME type; signature images use raw bytes. Budget up to 50 MiB per multipart upload, plus buffered responses. HTTP response bodies are copied from a memory stream without text decoding; response headers and non-2xx statuses reach the shared client error handling. Clients own default transports and borrow supplied ones on both compilers.

The Delphi package project is [AssinafySDK.dproj](../delphi/AssinafySDK.dproj). [check.ps1](../delphi/check.ps1) rebuilds both test programs and examples and compiles README snippets. It requires a matching OpenSSL 3 runtime directory and explicit permission for the temporary local test certificate. The test certificate is removed in a finally block. Abrupt process termination during that test can require removing the generated certificate manually; use an isolated Windows test environment.

## Errors

`EAssinafyError` is the SDK exception base. `EAssinafyInputError`, `EAssinafyTransportError` and `EAssinafyProtocolError` distinguish input, transport/native-library and response validation failures. `EAssinafyInputError.ErrorCode` is empty for ordinary input failures; certificate signers on a direct non-virtual assignment use `AssinafyDigitalCertificateRequiresVirtualMethodCode` (`digital_certificate_requires_virtual_method`) and are rejected before transport. Template requests are sent because only the server knows whether the selected template has placed signer fields. `EAssinafyProtocolError.Create(MessageText, Response = nil)` copies `StatusCode` and raw `ResponseBody` when a response is supplied; otherwise they are zero and empty. A `2xx` protocol error preserves the server's successful HTTP result, even if JSON decoding or token validation failed. Reconcile mutations before retrying. OAuth response bodies can contain usable access or rotated refresh tokens; inspect them securely and never automatically repeat a code exchange or refresh after a successful HTTP response. The error owns its copied values, so callers do not manage an attached response object.

`EAssinafyAPIError.Create(Response)` copies HTTP `StatusCode`, OAuth `error` or REST `code` into `ErrorCode`, raw `ResponseBody`, `RetryAfter` (`Retry-After` seconds on `429`), `Authenticate` (`WWW-Authenticate`) and the `X-Rate-Limit-Limit`, `X-Rate-Limit-Remaining` and `X-Rate-Limit-Reset` values as `RateLimitLimit`, `RateLimitRemaining` and `RateLimitReset` (empty when absent); freeing the response does not invalidate these fields. Its message contains the server’s message or OAuth error description. Per-field `errors` (`field`, `code`, `message`) stay in `ResponseBody`; parse it with `ParseJSONStrict` when a `400` needs field-level handling. SDK resource calls raise it automatically for non-2xx responses, except a conditional `304` on page or thumbnail downloads and the documented `302` from `DownloadSignerDocumentArtifact`, `DownloadCertifiedCopy` or `DownloadPAdESCopy`, which returns a response with its `Location` header without following the redirect.

## Transports and request utilities

`TAssinafyTransport.Execute(Request): TAssinafyResponse` is the abstract transport boundary. It borrows a `TAssinafyRequest` for the duration of the call and returns a newly allocated response. Custom transports must preserve status, body bytes and response headers. They must not retain borrowed header pointers or swallow failures.

`TAssinafyCurlTransport.Execute` uses libcurl’s easy/MIME APIs, HTTPS verification, TLS 1.2 minimum, transfer timeouts, disabled redirects and optional CA files. HTTPS requests honor the standard proxy environment variables; plain-HTTP requests, which the client allows only on loopback, never use a proxy, so their credentials are not forwarded. Document/logo uploads use multipart `file`; signature images use raw PNG or JPEG bytes. It reads each upload once into a bounded snapshot of at most 25 MiB; multipart bytes are copied into libcurl’s MIME storage. Budget up to 50 MiB of temporary upload memory per concurrent worker, in addition to buffered responses. The transmitted bytes remain unchanged if the source path is replaced after loading. HTTP results are returned to the client, which parses JSON and raises API errors. C callbacks handle stream failures without unwinding Pascal exceptions through C frames.

`TAssinafyRequest` contains `Method`, `URL`, borrowed `Headers`, raw `Body`, upload `FileName`/`FileField`/`ContentType`/`TeamID`, `TimeoutMS` and `CAFile`. Both native transports require the method to be an HTTP token, reject URLs containing spaces or control characters, validate header names as HTTP tokens and reject control characters in values/content types before transfer, permitting horizontal tabs and empty values. A nil header collection is rejected. Direct transport calls accept zero `TimeoutMS` for no timeout and reject negative values. Resource code builds this record; ordinary applications use named client methods with a positive timeout.

`UploadAccountLogo(AccountID, FileName, ContentType = 'application/octet-stream')` accepts an optional file-part content type such as `image/png` or `image/jpeg`. Blank types and NUL/CR/LF are rejected before transport. The server validates the image bytes and workspace permissions.

`UploadDocument(AccountID, FileName, ContentType = 'application/pdf', TeamID = '')` uploads PDF by default and accepts explicit Office media types: `application/msword` for DOC, `application/vnd.openxmlformats-officedocument.wordprocessingml.document` for DOCX, and `application/vnd.oasis.opendocument.text` for ODT. The API converts these formats to PDF. The filename and exact upload bytes are retained. For a nonempty `TeamID`, both transports add a separate UTF-8 multipart text field named `team_id`. An empty string omits the field and the whole workspace can see the document. Whitespace-only IDs and NUL/CR/LF are rejected. Custom transports must send the field or refuse the upload to preserve team visibility.

`UploadSignatureImage(SignerAccessCode, FileName, Query = nil, ContentType = 'image/png')` sends PNG by default and also accepts `image/jpeg`; other media types are rejected before transport. `Query` supports `type=signature` or `type=initial` and optional `reuse`. The SDK's 25 MiB limit also applies when the server publishes no size limit.

JSON response bytes are validated with a UTF-8 decode/encode round trip before strict parsing. Validation uses temporary decoding buffers; binary downloads are not decoded. macOS builds load Free Pascal's native `fpwidestring` Unicode manager and `cpall` code-page tables; other Unix builds use `cwstring`. These units are included with Free Pascal and loaded by `AssinafyJson`. Use `{$IFDEF FPC}{$codepage utf8}{$ENDIF}` in shared UTF-8 sources. With Delphi, save sources with a UTF-8 BOM or set the compiler's Code page option to `65001` (`--codepage:65001`); the supplied package and verification command set this option. Keep Unicode text in `UTF8String`/`UnicodeString` until converting it for a UI. `fpjson` string values use `UTF8String`.

- `RequireValue(Value, Name)` rejects blank required values and NUL/CR/LF control characters.
- `PercentEncode(Value: UTF8String)` converts code-page-aware caller strings to UTF-8, then encodes bytes using RFC 3986 unreserved characters and uppercase percent escapes.
- `EncodeQuery(Query)` encodes decoded `name=value` entries, retaining duplicates and empty values. Nil yields an empty query. Bare unnamed entries are invalid.
- `TrimURLTrailingSlash(Value)` removes trailing `/` characters independently of the operating system; empty values stay empty. It does not parse or validate a URL.

`AssinafyURI.ParseAssinafyURI(Value: string): TAssinafyURI` adapts the compiler's URI parser for client/OAuth validation. The record contains `Protocol`, `Host`, `UserName`, `Password`, `Params` (query), `Bookmark` (fragment), `Origin` (scheme, host and port, without credentials, path, query or fragment) and integer `Port`. It does not perform HTTPS, credentials or environment validation; client/OAuth methods apply those checks. Explicit numeric ports must contain decimal digits and be between 0 and 65535. Empty ports normalize to the scheme default, including bracketed IPv6 URLs; validation precedes native port conversion. Native URI parsing/conversion failures raise `EAssinafyInputError`; unrelated failures such as allocation errors propagate. Applications normally use the client constructor instead of this adapter.

## OAuth helpers

The [API reference](API.md#operations) lists the OAuth scopes for each workspace call. A bearer header alone does not imply that a third-party application can use the route. Read the granted `scope` from the token response. `ListMyAccounts` needs no particular scope. `ListScheduledSends` requires both `documents:read` and `documents:write`. On `403 InsufficientScope`, inspect `EAssinafyAPIError.Authenticate` and the response message before asking for a new grant. The SDK leaves authorization decisions to the server.

`TAssinafyPKCE` contains a private `Verifier` and its public SHA-256 `Challenge`. `TAssinafyOAuthConfig` contains `ClientID`, optional `ClientSecret`, exact HTTPS `RedirectURI`, space-separated `Scopes`, optional HTTPS `Issuer`, and optional `Resource`. An empty issuer uses `AssinafyOAuthIssuer` (`https://auth.assinafy.com.br`); choose the sandbox issuer explicitly when appropriate. `AssinafyOAuthResource` is the production API origin.

| Function | Inputs and result |
| --- | --- |
| `GeneratePKCE: TAssinafyPKCE` | Generates 32 cryptographically random bytes, a 43-character base64url verifier and its S256 challenge. |
| `GenerateState: string` | Generates 32 random bytes as unpadded base64url for CSRF state. |
| `PKCEChallenge(Verifier): string` | Validates 43–128 RFC 7636 characters and returns base64url SHA-256. |
| `AuthorizationURL(Config, State, Verifier, Nonce = ''): string` | Returns an encoded browser authorization URL with response type `code`, scopes, state and mandatory S256 PKCE. Does not make a request. The verifier is hashed and is never included in the URL. Optional nonce is passed through for OIDC. |
| `ValidateOAuthCallback(Query, ExpectedState, ExpectedIssuer = AssinafyOAuthIssuer): string` | Accepts already-decoded callback `name=value` pairs. The expected issuer is normalized like `Config.Issuer` (empty means the default, a trailing slash is ignored, HTTPS without a query is required); the callback `iss` must equal it exactly. Rejects duplicates, mismatched state/issuer, OAuth errors and the presence of both `code` and `error` even if one is empty. Returns the authorization code. Does not consume a session or authorize anything; the application must consume the stored transaction once. |
| `ExchangeCode(Client, Config, Code, Verifier): TAssinafyResponse` | Sends one JSON authorization-code request to the client’s token endpoint. JSON is a published token-request format. Public clients omit secrets. Validates a nonempty string access token and Bearer token type. Caller owns the response. |
| `RefreshToken(Client, Config, Token): TAssinafyResponse` | Sends one JSON refresh request. Validates an access token, Bearer type and nonempty replacement refresh token. Returns the flat token response; caller must save the rotated refresh token atomically. |
| `RevokeToken(Client, Config, Token, TokenTypeHint = ''): TAssinafyResponse` | Sends one JSON revocation request. Optional hint is `access_token` or `refresh_token`. A successful response does not disclose whether a token existed. |

Token request/response/error payloads are complete in [ExchangeOAuthToken](API.md#exchangeoauthtoken) and [RevokeOAuthToken](API.md#revokeoauthtoken). Authorization and callback helper usage, rotation rules, token lifetimes, OAuth workspace restrictions and OIDC validation requirements are in [README](../README.md#aplicativos-de-marketplace-e-oauth2).

`ExchangeCode`, `RefreshToken` and `RevokeToken` reject a configured resource whose scheme, host or effective port differs from the client's API origin. Issuers and APIs from different known Assinafy environments are also rejected before transport, including the production issuer used when `Issuer` is empty. Issuer URLs must use HTTPS; known environment hosts are checked after URI parsing so explicit ports, host casing and a trailing DNS dot cannot bypass the check. Resource paths do not affect the origin check. If discovery advertises a canonical resource hostname different from the discovery host, configure the OAuth client's API URL from that advertised resource, appending `/v1`.

The helpers reject ASCII spaces and control characters in required token values. The REST token schema permits a missing/null refresh token. The `RefreshToken` helper requires a nonempty replacement to support a continuing refresh connection. On missing/null refresh tokens or other token validation failures, its protocol error preserves the complete successful response, including any usable credentials. Applications must decide whether to continue with the returned access token or reconnect, and must not reuse the old refresh token blindly.

The helpers do not open a browser, host callbacks, persist secrets, schedule refreshes or validate ID-token signatures. These belong to the host application’s lifecycle and credential store.

## Webhook verification

`VerifyWebhook(Secret, MessageID, Timestamp, Signatures, RawBody, NowUnix, ToleranceSeconds = 300): Boolean` verifies a Standard Webhooks delivery at an explicit Unix time, suitable for deterministic checks. It requires a `whsec_` secret with canonical base64 content, a nonempty ID, a nonnegative decimal timestamp, a matching `v1,<base64>` HMAC-SHA256 signature and a timestamp within the tolerance. The signed bytes are `MessageID + '.' + Timestamp + '.' + RawBody`. Missing/malformed inputs return false; unavailable crypto raises a transport error and must fail the receiving request.

`VerifyWebhookHeaders(Secret, Headers, RawBody, ToleranceSeconds = 300): Boolean` reads case-insensitive `webhook-id`, `webhook-timestamp` and `webhook-signature` lines and uses the current system time. It supports `name: value` and `name=value`, merges signature headers and rejects duplicate ID/timestamp values. It borrows the headers/body; it does not parse JSON or persist deduplication state.

Header parsing splits at the first `:` or `=`, preserving separators inside values. The message ID and timestamp are encoded as UTF-8; raw body bytes are copied without code-page conversion before HMAC verification.

Use raw body bytes, verify first, deduplicate by the message ID, then enqueue processing. Endpoint creation, management and rotation payloads are in [API reference](API.md#listwebhookendpoints).

## Cryptographic utilities

`AssinafyCrypto` uses OpenSSL 3 provider APIs and secure random generation. All binary inputs/outputs use `RawByteString` so NUL bytes are retained.

- `SHA256(Value): RawByteString` returns the 32-byte digest.
- `HMACSHA256(Key, Value): RawByteString` returns a 32-byte keyed digest.
- `SecureRandom(Count): RawByteString` returns 1–1024 securely generated bytes; other counts are rejected.
- `ConstantTimeEqual(Left, Right): Boolean` compares equal-length buffers through `CRYPTO_memcmp`; unequal lengths return false.
- `Base64Encode(Value: RawByteString): string` returns canonical standard base64 without line breaks.
- `Base64URL(Value): string` produces unpadded URL-safe base64.
- `StrictBase64Decode(Value): RawByteString` accepts canonical padded standard base64; malformed values raise `EAssinafyInputError`.

Native crypto loading is synchronized. Linux loads `libcrypto.so.3`; macOS loads `libcrypto.3.dylib`; Windows loads the matching OpenSSL 3 DLL. Ensure the native library’s architecture matches the executable and configure the operating system’s library search path at deployment. With Homebrew’s keg-only OpenSSL on macOS, set `DYLD_LIBRARY_PATH` to `$(brew --prefix openssl@3)/lib` in the process environment before using OAuth or webhook verification; see the [installation commands](../README.md#requisitos-e-instalação).

Delphi loads the matching OpenSSL DLL from the executable directory using `LoadLibraryEx` with the DLL directory and default system search directories for dependencies. Place its dependent DLLs beside it. Crypto uses explicit ANSI C pointers and native-width size types; loading is protected by `TCriticalSection`.

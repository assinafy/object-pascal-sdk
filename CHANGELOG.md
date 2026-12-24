# Changelog

## [0.15.0] - 2026-12-24

- Accept an optional `IdempotencyKey` in `CreateAssignment` and use the uploaded document ID as the key in the signing example.
- Document signature image requirements, multi-status document filters, failed invitation email alerts and send conflicts.
- Include the `document_approved`, `approval_rejected`, `signer_handoff` and `signer_replaced` webhook payloads.
- Distinguish JSON numbers from strings in Delphi, including fractional credit estimates.
- Limit the OAuth example’s workspace output to its ID.
- Show separate OAuth grant requests, encoded query examples and empty signing responses.

## [0.14.0] - 2026-12-22

- Add `GetSignerWorkflow`, `ApproveDocument` and `HandoffDocuments` for verified participants.
- Add `PreviewSignerReplacement` and `ReplaceSigner` for workspace senders.
- Accept conditional headers on page and thumbnail downloads and return `304` with an empty body when the image is unchanged.
- Support approvers on assignments and optional handoff on assignments and envelopes. The signing example limits spending to the estimated credits.
- Update document response examples, copy recipient rules, validation errors and webhook delivery guidance.

## [0.13.0] - 2026-12-18

- Add workspace retention settings, document retention status, permanent retention exemptions, hidden document listing and restoration.
- Document certification waiting status, signer read access, plan email preferences and contract webhook changes.
- Show HTTP 410 responses for erased documents and omit undeclared error fields from generated examples.

## [0.12.0] - 2026-12-17

- Add `MoveTemplateToTeam` and document template filters and team inheritance.
- Accept an optional query on `SignAssignmentItems` and `SignMultipleDocuments` for the signer’s scroll declaration.
- Use the configured workspace for API-key calls to `ListAssignments` when `accountId` is omitted.
- Document workspace MFA, dual signing capacities, envelope signer roles and empty response arrays.

## [0.11.0] - 2026-12-14

- Add `DownloadPAdESCopy(Token)` for a signed PDF and keep `DownloadCertifiedCopy(Token, True)` as an equivalent call.
- Show the published OAuth scopes for each workspace operation and distinguish signer-only access.
- Document choice and checkbox fields, typed signing values, assignment expiration options and updated error responses.

## [0.10.0] - 2026-12-12

- Add workspace team management, membership, credential visibility and document and envelope moves.
- Add an optional `TeamID` to `UploadDocument` and support `team_id` on template documents.
- Add `GetAccountIdentity`, `UpdateAccountIdentity` and signer-code-only `SetSignerLanguage`.
- Document activity sorting, invitation delivery and opening events, and complete assignment and contract examples.
- Reject credentials in resource queries, ambiguous OAuth callbacks and invalid required token values.

## [0.9.0] - 2026-12-08

- Add `StopAutomaticReminders` for signer-code opt-out from automatic assignment and envelope reminders.
- Add the optional `unassigned_only` query to `DeleteDocument`, preserving existing calls.
- Support assignment and envelope reminder settings and assignment `copy_receiver_ids` in the generated payload reference.
- Document completed-signature image retention, template signer reuse and automatic-reminder webhook behavior.

## [0.8.1] - 2026-12-02

- Align the bundled contract and generated payload reference with the current production API while preserving all 143 integration operations.
- Remove retired account verification-bypass and notification-bypass fields from the generated payload reference.

## [0.8.0] - 2026-11-30

- Add `CancelDocument` to cancel a document out for signature or awaiting identity review while keeping its files and history.
- Remove the account sign-in, password, two-factor, social-login and API key methods (`Login`, `RequestPasswordReset`, `ResetPassword`, `ChangePassword`, `CompleteATwoFactorLogin`, `ListTwoFactorMethods`, `StartAuthenticatorEnrollment`, `ConfirmAuthenticatorEnrollment`, `RegenerateRecoveryCodes`, `RemoveATwoFactorMethod`, `SocialLogin`, `LinkSocialLogin`, `GetAPIKey`, `CreateAPIKey` and `DeleteAPIKey`). Integrations authenticate with the API key or OAuth2 client created in Assinafy.
- Generate every method and the payload reference from the published API contract, including scheduled sends, document watchers, signer capacities, notification delivery history, envelope reminder estimates, `sign_as`, JPEG signature images, new refusal codes and 35 webhook payloads.
- Reject invalid HTTP methods and URLs containing spaces or control characters before transfer in both transports.
- Send plain loopback HTTP requests directly, never through an environment proxy, so their credentials are not forwarded.
- Reject an OAuth issuer containing a query before token exchange, refresh or revocation, as authorization URLs already did.
- Normalize the expected issuer in `ValidateOAuthCallback` like `AuthorizationURL`: an empty value uses the default issuer, a trailing slash is ignored and a query is rejected. The callback `iss` must still match exactly.

## [0.7.0] - 2026-11-24

- Add methods for scheduled assignments/envelopes, cancellation and immediate sending, document watchers, signer capacities, notification delivery history and envelope reminder estimates.
- Allow explicit document upload media types for DOC, DOCX and ODT conversion, preserving the PDF default; support JPEG signature uploads while preserving PNG calls.
- Reject OAuth issuer mismatches between known Assinafy environments before token exchange, refresh or revocation.
- Include full payload references for all 157 operations.

## [0.6.2] - 2026-11-11

- Run macOS builds and tests on the supported macOS 15 GitHub Actions runner.

## [0.6.1] - 2026-11-11

- Add the optional `PAdES` argument to `DownloadCertifiedCopy` for the published PAdES download URL, preserving the existing default PDF behavior.
- Reject production/sandbox OAuth issuer mismatches even when the issuer URL includes an explicit port or different letter casing.

## [0.6.0] - 2026-11-11

- Add envelope, embedded-signing, usage, notification-policy, push-preference, certified-copy and webhook-test methods, covering all 147 published operations and 62 shared schemas.
- Support optional `Idempotency-Key` headers when creating envelopes and documents from templates, and return documented certified-copy redirects with their `Location` header without following them.
- Preserve workspace authentication on existing document, rendering and field-validation methods; add explicit `AsSigner` variants for their new signer-code access.
- Require `SignerAccessCode` on `DownloadSignerDocumentArtifact` because the API no longer permits public access to that route.
- Include current envelope expansions, contract renewal preconditions, notification delivery states, credit ceilings and embedded signer payloads in the generated reference.
- Apply OAuth environment validation to revocation and to the default production issuer before sending credentials.

## [0.5.1] - 2026-11-02

- Reject `DeleteWebhookEndpointByURL` before transport when its required `url` query is missing or blank.
- Add the published meanings of document-verification completion and check timestamps to the generated schema reference.
- Keep the operational guide concise while retaining installation, signing, biometric, certificate, OAuth and webhook flows.

## [0.5.0] - 2026-10-28

- Add contract listing, terms, related-document, renewal and termination methods, with all published contract schemas and lifecycle webhook payloads.
- Support inline template signers and allow `DigitalCertificate` signers when the template has no placed signer fields; direct `collect` assignments remain rejected before transport.
- Add sorting and pagination published for document activities and refresh the parameters, responses and shared schemas of existing operations.
- Preserve REST error `code` values in `EAssinafyAPIError.ErrorCode`, including optimistic-concurrency conflicts.
- Document one-time webhook secrets returned when endpoint updates enable signing.
- Include all 118 published operations, 49 shared schemas and 31 webhook event payloads in the generated reference.

## [0.4.1] - 2026-10-19

- Require `method: virtual` for `DigitalCertificate` signers and reject direct `collect` assignment creation and cost estimation before transport with the stable `digital_certificate_requires_virtual_method` input-error code.
- Temporarily reject certificate signers from template creation and cost estimation because those requests do not expose the template-derived assignment method.

## [0.4.0] - 2026-10-16

- Add signer identity-verification status and consent-based session creation for `IdDocumentFaceMatchBasic`.
- Add workspace identity-review retrieval, binary evidence downloads and approval/rejection decisions.
- Add webhook endpoint deletion by exact URL and an optional URL filter to `ListWebhookEndpoints`.
- Include all 112 published operations, identity-verification schemas and 23 webhook event payloads in the generated reference.
- Preserve endpoint-specific descriptions on referenced response schemas.
- Print only the assignment ID in the workflow example, keeping signing URLs out of console output.

## [0.3.1] - 2026-10-12

- **Behavior change (security):** `ListSignerDocuments` and `SearchSignerDocuments` now require a nonempty `SignerAccessCode` and send only that code. Previously an empty code silently fell back to the workspace API key or bearer token. Signatures are unchanged.
- Add `ListSignerDocumentsAsWorkspace` and `SearchSignerDocumentsAsWorkspace` for explicit API key or bearer token access to the signer document routes.
- Expose `X-Rate-Limit-Limit`, `X-Rate-Limit-Remaining` and `X-Rate-Limit-Reset` on `EAssinafyAPIError` as `RateLimitLimit`, `RateLimitRemaining` and `RateLimitReset`, next to `RetryAfter`.
- Document the `send-token` body (`channel: "email"` and `recipient`, both required) and clearing an assignment expiration by sending `expires_at: null`.
- Refresh the bundled API contract from the published OpenAPI document.

## 0.3.0 — 2026-10-09

- Add experimental Delphi 12+ Windows source integration and runtime-package projects, sharing all 106 resource methods with Free Pascal.
- Add native JSON aliases and shared construction/access helpers with strict cross-compiler JSON validation.
- Add a Windows HTTP transport with OS certificate verification, bounded uploads and overall-transfer cancellation.
- Provide Windows build commands and shared JSON, HTTP/TLS and example checks.
- Limit JSON response nesting to 512 containers and reject duplicate object-constructor names before allocating the rejected value.
- Preserve status and bytes when Delphi cancellation leaves response completion indeterminate; verify encoded response lengths without automatic decompression.
- Reject negative native-transport timeouts, malformed HTTP headers and out-of-range URI ports; preserve zero as unlimited for direct transport calls.

## 0.2.1 — 2026-10-09

- Use Free Pascal's native Unicode manager on macOS to preserve legacy code-page text during UTF-8 conversion.

## 0.2.0 — 2026-10-09

- Require a workspace ID with API-key authentication and reject combining an API key with an OAuth access token.
- Preserve HTTP status and response bytes in protocol errors, including rejected OAuth token responses.
- Validate UTF-8 JSON responses and encode query values and webhook identifiers as UTF-8.
- Send uploads from a bounded 25 MiB snapshot and allow explicit PNG/JPEG content types for workspace logos.
- Validate OAuth resource origins and environment selection; handle webhook header values containing colons or equals signs.
- Provide a complete Brazilian Portuguese document-signing workflow, authentication guidance and compilable examples.

## 0.1.0 — 2026-10-09

- Add a Free Pascal client for all 106 published Assinafy API v1 operations.
- Support API keys, bearer tokens, signer access codes, JSON payloads and binary uploads and downloads.
- Add OAuth authorization code flow with S256 PKCE, callback validation, token refresh and revocation.
- Add Standard Webhooks signature verification, endpoint management and signing-secret rotation.
- Document document creation, signing, templates, validation, OAuth connections and webhook delivery.

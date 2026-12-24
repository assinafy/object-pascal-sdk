  TestQuery.Clear;
  TestQuery.Add('expand=<string>');
  Response := Client.GetAccount('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetAccount verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account?expand=%3Cstring%3E', 'GetAccount URL');
  Check(Fake.LastAuth = 'bearer', 'GetAccount authentication');

  Response := Client.UpdateAccount('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateAccount verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account', 'UpdateAccount URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateAccount authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateAccount body');
  Check(Fake.LastContentType = 'application/json', 'UpdateAccount content type');

  Response := Client.DeleteAccount('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteAccount verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account', 'DeleteAccount URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteAccount authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'DeleteAccount body');
  Check(Fake.LastContentType = 'application/json', 'DeleteAccount content type');

  Response := Client.GetAccountTheme('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetAccountTheme verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/theme', 'GetAccountTheme URL');
  Check(Fake.LastAuth = 'bearer', 'GetAccountTheme authentication');

  Response := Client.GetAccountUsage('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetAccountUsage verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/usage', 'GetAccountUsage URL');
  Check(Fake.LastAuth = 'bearer', 'GetAccountUsage authentication');

  Response := Client.DownloadAccountLogo('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadAccountLogo verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/logo', 'DownloadAccountLogo URL');
  Check(Fake.LastAuth = 'bearer', 'DownloadAccountLogo authentication');

  Response := Client.UploadAccountLogo('', FixtureFile, 'application/octet-stream');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'UploadAccountLogo verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/logo', 'UploadAccountLogo URL');
  Check(Fake.LastAuth = 'bearer', 'UploadAccountLogo authentication');
  Check(Fake.LastFile = FixtureFile, 'UploadAccountLogo file');
  Check(Fake.LastFileField = 'file', 'UploadAccountLogo file field');
  Check(Fake.LastContentType = 'application/octet-stream', 'UploadAccountLogo content type');

  Response := Client.DeleteAccountLogo('');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteAccountLogo verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/logo', 'DeleteAccountLogo URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteAccountLogo authentication');

  Response := Client.ListMyAccounts;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListMyAccounts verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts', 'ListMyAccounts URL');
  Check(Fake.LastAuth = 'bearer', 'ListMyAccounts authentication');

  Response := Client.CreateAccount(TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateAccount verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts', 'CreateAccount URL');
  Check(Fake.LastAuth = 'bearer', 'CreateAccount authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateAccount body');
  Check(Fake.LastContentType = 'application/json', 'CreateAccount content type');

  TestQuery.Clear;
  TestQuery.Add('sort=<string>');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListDocumentActivities('DocumentId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListDocumentActivities verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/activities?sort=%3Cstring%3E&page=1&per-page=25', 'ListDocumentActivities URL');
  Check(Fake.LastAuth = 'bearer', 'ListDocumentActivities authentication');

  TestQuery.Clear;
  TestQuery.Add('accountId=<string>');
  TestQuery.Add('sort=-created_at');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListAssignments(TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListAssignments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/assignments?accountId=%3Cstring%3E&sort=-created_at&page=1&per-page=25', 'ListAssignments URL');
  Check(Fake.LastAuth = 'bearer', 'ListAssignments authentication');

  Response := Client.CreateAssignment('DocumentId', TestBody, 'IdempotencyKey');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateAssignment verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments', 'CreateAssignment URL');
  Check(Fake.LastAuth = 'bearer', 'CreateAssignment authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateAssignment body');
  Check(Fake.LastContentType = 'application/json', 'CreateAssignment content type');
  Check(Fake.LastIdempotencyKey = 'IdempotencyKey', 'CreateAssignment idempotency header');

  Response := Client.EstimateAssignmentCost('DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'EstimateAssignmentCost verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/estimate-cost', 'EstimateAssignmentCost URL');
  Check(Fake.LastAuth = 'bearer', 'EstimateAssignmentCost authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'EstimateAssignmentCost body');
  Check(Fake.LastContentType = 'application/json', 'EstimateAssignmentCost content type');

  Response := Client.ResendSignatureRequest('DocumentId', 'AssignmentId', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'ResendSignatureRequest verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/signers/SignerId/resend', 'ResendSignatureRequest URL');
  Check(Fake.LastAuth = 'bearer', 'ResendSignatureRequest authentication');

  Response := Client.EstimateResendCost('DocumentId', 'AssignmentId', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'EstimateResendCost verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/signers/SignerId/estimate-resend-cost', 'EstimateResendCost URL');
  Check(Fake.LastAuth = 'bearer', 'EstimateResendCost authentication');

  Response := Client.ResetAssignmentExpiration('DocumentId', 'AssignmentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'ResetAssignmentExpiration verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/reset-expiration', 'ResetAssignmentExpiration URL');
  Check(Fake.LastAuth = 'bearer', 'ResetAssignmentExpiration authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ResetAssignmentExpiration body');
  Check(Fake.LastContentType = 'application/json', 'ResetAssignmentExpiration content type');

  Response := Client.GetSignerIdentityReview('DocumentId', 'AssignmentId', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetSignerIdentityReview verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/signers/SignerId/identity-verification', 'GetSignerIdentityReview URL');
  Check(Fake.LastAuth = 'bearer', 'GetSignerIdentityReview authentication');

  Response := Client.DownloadSignerIdentityReviewImage('DocumentId', 'AssignmentId', 'SignerId', 'Name');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadSignerIdentityReviewImage verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/signers/SignerId/identity-verification/images/Name', 'DownloadSignerIdentityReviewImage URL');
  Check(Fake.LastAuth = 'bearer', 'DownloadSignerIdentityReviewImage authentication');

  Response := Client.DecideSignerIdentityReview('DocumentId', 'AssignmentId', 'SignerId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'DecideSignerIdentityReview verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/signers/SignerId/identity-verification/review', 'DecideSignerIdentityReview URL');
  Check(Fake.LastAuth = 'bearer', 'DecideSignerIdentityReview authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'DecideSignerIdentityReview body');
  Check(Fake.LastContentType = 'application/json', 'DecideSignerIdentityReview content type');

  Response := Client.GetSignerCapacities('DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetSignerCapacities verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/signer-capacities', 'GetSignerCapacities URL');
  Check(Fake.LastAuth = 'bearer', 'GetSignerCapacities authentication');

  Response := Client.GetAccountIdentity('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetAccountIdentity verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/customer', 'GetAccountIdentity URL');
  Check(Fake.LastAuth = 'bearer', 'GetAccountIdentity authentication');

  Response := Client.UpdateAccountIdentity('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateAccountIdentity verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/customer', 'UpdateAccountIdentity URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateAccountIdentity authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateAccountIdentity body');
  Check(Fake.LastContentType = 'application/json', 'UpdateAccountIdentity content type');

  TestQuery.Clear;
  TestQuery.Add('status=active,expired');
  TestQuery.Add('counterparty=<string>');
  TestQuery.Add('search=Prestação de serviços');
  TestQuery.Add('end_date_from=<string>');
  TestQuery.Add('end_date_to=<string>');
  TestQuery.Add('ending_within_days=30');
  TestQuery.Add('external_system=<string>');
  TestQuery.Add('external_id=<string>');
  TestQuery.Add('sort=end_date');
  TestQuery.Add('expand=<string>');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListContracts('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListContracts verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/contracts?status=active%2Cexpired&counterparty=%3Cstring%3E&search=Presta%C3%A7%C3%A3o%20de%20servi%C3%A7os&end_date_from=%3Cstring%3E&end_date_to=%3Cstring%3E&ending_within_days=30&external_system=%3Cstring%3E&external_id=%3Cstring%3E&sort=end_date&expand=%3Cstring%3E&page=1&per-page=25', 'ListContracts URL');
  Check(Fake.LastAuth = 'bearer', 'ListContracts authentication');

  Response := Client.GetDocumentContract('', 'DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetDocumentContract verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/contract', 'GetDocumentContract URL');
  Check(Fake.LastAuth = 'bearer', 'GetDocumentContract authentication');

  Response := Client.SetDocumentContract('', 'DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'SetDocumentContract verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/contract', 'SetDocumentContract URL');
  Check(Fake.LastAuth = 'bearer', 'SetDocumentContract authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SetDocumentContract body');
  Check(Fake.LastContentType = 'application/json', 'SetDocumentContract content type');

  TestQuery.Clear;
  TestQuery.Add('expand=document');
  Response := Client.ListRelatedDocumentContracts('', 'DocumentId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListRelatedDocumentContracts verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/contract/related?expand=document', 'ListRelatedDocumentContracts URL');
  Check(Fake.LastAuth = 'bearer', 'ListRelatedDocumentContracts authentication');

  Response := Client.RenewDocumentContract('', 'DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'RenewDocumentContract verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/contract/renew', 'RenewDocumentContract URL');
  Check(Fake.LastAuth = 'bearer', 'RenewDocumentContract authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'RenewDocumentContract body');
  Check(Fake.LastContentType = 'application/json', 'RenewDocumentContract content type');

  Response := Client.TerminateDocumentContract('', 'DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'TerminateDocumentContract verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/contract/terminate', 'TerminateDocumentContract URL');
  Check(Fake.LastAuth = 'bearer', 'TerminateDocumentContract authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'TerminateDocumentContract body');
  Check(Fake.LastContentType = 'application/json', 'TerminateDocumentContract content type');

  TestQuery.Clear;
  TestQuery.Add('status=pending_signature');
  TestQuery.Add('envelope_id=<string>');
  TestQuery.Add('method=virtual');
  TestQuery.Add('search=<string>');
  TestQuery.Add('tags=<string>');
  TestQuery.Add('sort=-updated_at');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListDocuments('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListDocuments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents?status=pending_signature&envelope_id=%3Cstring%3E&method=virtual&search=%3Cstring%3E&tags=%3Cstring%3E&sort=-updated_at&page=1&per-page=25', 'ListDocuments URL');
  Check(Fake.LastAuth = 'bearer', 'ListDocuments authentication');

  Response := Client.UploadDocument('', FixtureFile, 'application/pdf', 'TeamID');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'UploadDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents', 'UploadDocument URL');
  Check(Fake.LastAuth = 'bearer', 'UploadDocument authentication');
  Check(Fake.LastFile = FixtureFile, 'UploadDocument file');
  Check(Fake.LastFileField = 'file', 'UploadDocument file field');
  Check(Fake.LastTeamID = 'TeamID', 'UploadDocument team');
  Check(Fake.LastContentType = 'application/pdf', 'UploadDocument content type');

  TestQuery.Clear;
  TestQuery.Add('expand=awaiting_certification');
  TestQuery.Add('search=<string>');
  TestQuery.Add('status=pending_signature');
  TestQuery.Add('envelope_id=<string>');
  TestQuery.Add('method=virtual');
  TestQuery.Add('tags=<string>');
  TestQuery.Add('sort=-updated_at');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.SearchDocuments('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'SearchDocuments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/search?expand=awaiting_certification&search=%3Cstring%3E&status=pending_signature&envelope_id=%3Cstring%3E&method=virtual&tags=%3Cstring%3E&sort=-updated_at&page=1&per-page=25', 'SearchDocuments URL');
  Check(Fake.LastAuth = 'bearer', 'SearchDocuments authentication');

  Response := Client.ListDocumentStatuses;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListDocumentStatuses verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/statuses', 'ListDocumentStatuses URL');
  Check(Fake.LastAuth = 'bearer', 'ListDocumentStatuses authentication');

  TestQuery.Clear;
  TestQuery.Add('expand=envelope_id');
  Response := Client.GetDocument('DocumentId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId?expand=envelope_id', 'GetDocument URL');
  Check(Fake.LastAuth = 'bearer', 'GetDocument authentication');

  TestQuery.Clear;
  TestQuery.Add('expand=envelope_id');
  Response := Client.GetDocumentAsSigner('DocumentId', 'SignerAccessCode', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetDocumentAsSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId?expand=envelope_id&signer-access-code=SignerAccessCode', 'GetDocumentAsSigner URL');
  Check(Fake.LastAuth = 'signer', 'GetDocumentAsSigner authentication');

  TestQuery.Clear;
  TestQuery.Add('unassigned_only=false');
  Response := Client.DeleteDocument('DocumentId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId?unassigned_only=false', 'DeleteDocument URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteDocument authentication');

  Response := Client.RenameDocument('DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PATCH', 'RenameDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId', 'RenameDocument URL');
  Check(Fake.LastAuth = 'bearer', 'RenameDocument authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'RenameDocument body');
  Check(Fake.LastContentType = 'application/json', 'RenameDocument content type');

  Response := Client.CancelDocument('DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'CancelDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/cancel', 'CancelDocument URL');
  Check(Fake.LastAuth = 'bearer', 'CancelDocument authentication');

  Response := Client.DownloadDocumentArtifact('DocumentId', 'ArtifactName');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadDocumentArtifact verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/download/ArtifactName', 'DownloadDocumentArtifact URL');
  Check(Fake.LastAuth = 'bearer', 'DownloadDocumentArtifact authentication');

  Response := Client.DownloadDocumentArtifactAsSigner('DocumentId', 'ArtifactName', 'SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadDocumentArtifactAsSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/download/ArtifactName?signer-access-code=SignerAccessCode', 'DownloadDocumentArtifactAsSigner URL');
  Check(Fake.LastAuth = 'signer', 'DownloadDocumentArtifactAsSigner authentication');

  Response := Client.VerifyASignedDocument('DocumentSignatureHash');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'VerifyASignedDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentSignatureHash/verify', 'VerifyASignedDocument URL');
  Check(Fake.LastAuth = 'public', 'VerifyASignedDocument authentication');

  Response := Client.MoveDocumentToTeam('DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'MoveDocumentToTeam verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/team', 'MoveDocumentToTeam URL');
  Check(Fake.LastAuth = 'bearer', 'MoveDocumentToTeam authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'MoveDocumentToTeam body');
  Check(Fake.LastContentType = 'application/json', 'MoveDocumentToTeam content type');

  Response := Client.GetDocumentRetentionPeriod('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetDocumentRetentionPeriod verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/document-retention', 'GetDocumentRetentionPeriod URL');
  Check(Fake.LastAuth = 'bearer', 'GetDocumentRetentionPeriod authentication');

  Response := Client.SetDocumentRetentionPeriod('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'SetDocumentRetentionPeriod verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/document-retention', 'SetDocumentRetentionPeriod URL');
  Check(Fake.LastAuth = 'bearer', 'SetDocumentRetentionPeriod authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SetDocumentRetentionPeriod body');
  Check(Fake.LastContentType = 'application/json', 'SetDocumentRetentionPeriod content type');

  Response := Client.GetDocumentRetention('DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetDocumentRetention verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/retention', 'GetDocumentRetention URL');
  Check(Fake.LastAuth = 'bearer', 'GetDocumentRetention authentication');

  Response := Client.KeepDocument('DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'KeepDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/retention/keep', 'KeepDocument URL');
  Check(Fake.LastAuth = 'bearer', 'KeepDocument authentication');

  TestQuery.Clear;
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListHiddenDocuments('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListHiddenDocuments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/document-retention/hidden?page=1&per-page=25', 'ListHiddenDocuments URL');
  Check(Fake.LastAuth = 'bearer', 'ListHiddenDocuments authentication');

  Response := Client.RestoreHiddenDocument('', 'DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'RestoreHiddenDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/document-retention/hidden/DocumentId/restore', 'RestoreHiddenDocument URL');
  Check(Fake.LastAuth = 'bearer', 'RestoreHiddenDocument authentication');

  Response := Client.ListDocumentTags('', 'DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListDocumentTags verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/tags', 'ListDocumentTags URL');
  Check(Fake.LastAuth = 'bearer', 'ListDocumentTags authentication');

  Response := Client.ReplaceDocumentTags('', 'DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'ReplaceDocumentTags verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/tags', 'ReplaceDocumentTags URL');
  Check(Fake.LastAuth = 'bearer', 'ReplaceDocumentTags authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ReplaceDocumentTags body');
  Check(Fake.LastContentType = 'application/json', 'ReplaceDocumentTags content type');

  Response := Client.AttachDocumentTags('', 'DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'AttachDocumentTags verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/tags', 'AttachDocumentTags URL');
  Check(Fake.LastAuth = 'bearer', 'AttachDocumentTags authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'AttachDocumentTags body');
  Check(Fake.LastContentType = 'application/json', 'AttachDocumentTags content type');

  Response := Client.DetachDocumentTag('', 'DocumentId', 'TagId');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DetachDocumentTag verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/documents/DocumentId/tags/TagId', 'DetachDocumentTag URL');
  Check(Fake.LastAuth = 'bearer', 'DetachDocumentTag authentication');

  Response := Client.ListDocumentWatchers('DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListDocumentWatchers verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/watchers', 'ListDocumentWatchers URL');
  Check(Fake.LastAuth = 'bearer', 'ListDocumentWatchers authentication');

  Response := Client.SetDocumentWatchers('DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'SetDocumentWatchers verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/watchers', 'SetDocumentWatchers URL');
  Check(Fake.LastAuth = 'bearer', 'SetDocumentWatchers authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SetDocumentWatchers body');
  Check(Fake.LastContentType = 'application/json', 'SetDocumentWatchers content type');

  Response := Client.ListEmbedOrigins('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListEmbedOrigins verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/embed-origins', 'ListEmbedOrigins URL');
  Check(Fake.LastAuth = 'bearer', 'ListEmbedOrigins authentication');

  Response := Client.AddEmbedOrigin('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'AddEmbedOrigin verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/embed-origins', 'AddEmbedOrigin URL');
  Check(Fake.LastAuth = 'bearer', 'AddEmbedOrigin authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'AddEmbedOrigin body');
  Check(Fake.LastContentType = 'application/json', 'AddEmbedOrigin content type');

  Response := Client.UpdateEmbedOrigin('', 'OriginId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateEmbedOrigin verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/embed-origins/OriginId', 'UpdateEmbedOrigin URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateEmbedOrigin authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateEmbedOrigin body');
  Check(Fake.LastContentType = 'application/json', 'UpdateEmbedOrigin content type');

  Response := Client.RemoveEmbedOrigin('', 'OriginId');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'RemoveEmbedOrigin verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/embed-origins/OriginId', 'RemoveEmbedOrigin URL');
  Check(Fake.LastAuth = 'bearer', 'RemoveEmbedOrigin authentication');

  Response := Client.CreateEmbedSession('DocumentId', 'AssignmentId', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateEmbedSession verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/signers/SignerId/embed-sessions', 'CreateEmbedSession URL');
  Check(Fake.LastAuth = 'bearer', 'CreateEmbedSession authentication');

  Response := Client.ExchangeEmbedSession('Token', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ExchangeEmbedSession verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/embed/sessions/Token/exchange', 'ExchangeEmbedSession URL');
  Check(Fake.LastAuth = 'public', 'ExchangeEmbedSession authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ExchangeEmbedSession body');
  Check(Fake.LastContentType = 'application/json', 'ExchangeEmbedSession content type');

  TestQuery.Clear;
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  TestQuery.Add('search=Contrato');
  TestQuery.Add('status=open');
  Response := Client.ListEnvelopes('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListEnvelopes verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes?page=1&per-page=25&search=Contrato&status=open', 'ListEnvelopes URL');
  Check(Fake.LastAuth = 'bearer', 'ListEnvelopes authentication');

  Response := Client.CreateEnvelope('', TestBody, 'IdempotencyKey');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateEnvelope verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes', 'CreateEnvelope URL');
  Check(Fake.LastAuth = 'bearer', 'CreateEnvelope authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateEnvelope body');
  Check(Fake.LastContentType = 'application/json', 'CreateEnvelope content type');
  Check(Fake.LastIdempotencyKey = 'IdempotencyKey', 'CreateEnvelope idempotency header');

  Response := Client.EstimateEnvelopeCost('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'EstimateEnvelopeCost verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/estimate-cost', 'EstimateEnvelopeCost URL');
  Check(Fake.LastAuth = 'bearer', 'EstimateEnvelopeCost authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'EstimateEnvelopeCost body');
  Check(Fake.LastContentType = 'application/json', 'EstimateEnvelopeCost content type');

  Response := Client.GetEnvelope('', 'EnvelopeId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetEnvelope verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId', 'GetEnvelope URL');
  Check(Fake.LastAuth = 'bearer', 'GetEnvelope authentication');

  Response := Client.DeleteEnvelope('', 'EnvelopeId');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteEnvelope verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId', 'DeleteEnvelope URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteEnvelope authentication');

  Response := Client.UpdateEnvelope('', 'EnvelopeId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PATCH', 'UpdateEnvelope verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId', 'UpdateEnvelope URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateEnvelope authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateEnvelope body');
  Check(Fake.LastContentType = 'application/json', 'UpdateEnvelope content type');

  TestQuery.Clear;
  TestQuery.Add('sort=<string>');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListEnvelopeActivities('', 'EnvelopeId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListEnvelopeActivities verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId/activities?sort=%3Cstring%3E&page=1&per-page=25', 'ListEnvelopeActivities URL');
  Check(Fake.LastAuth = 'bearer', 'ListEnvelopeActivities authentication');

  Response := Client.DownloadEnvelopeArtifacts('', 'EnvelopeId', 'ArtifactName');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadEnvelopeArtifacts verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId/download/ArtifactName', 'DownloadEnvelopeArtifacts URL');
  Check(Fake.LastAuth = 'bearer', 'DownloadEnvelopeArtifacts authentication');

  Response := Client.CancelEnvelope('', 'EnvelopeId');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'CancelEnvelope verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId/cancel', 'CancelEnvelope URL');
  Check(Fake.LastAuth = 'bearer', 'CancelEnvelope authentication');

  Response := Client.RemindEnvelopeSigner('', 'EnvelopeId', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'RemindEnvelopeSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId/signers/SignerId/resend', 'RemindEnvelopeSigner URL');
  Check(Fake.LastAuth = 'bearer', 'RemindEnvelopeSigner authentication');

  Response := Client.EstimateEnvelopeReminderCost('', 'EnvelopeId', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'EstimateEnvelopeReminderCost verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId/signers/SignerId/estimate-resend-cost', 'EstimateEnvelopeReminderCost URL');
  Check(Fake.LastAuth = 'bearer', 'EstimateEnvelopeReminderCost authentication');

  Response := Client.AddDocumentToEnvelope('', 'EnvelopeId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'AddDocumentToEnvelope verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId/documents', 'AddDocumentToEnvelope URL');
  Check(Fake.LastAuth = 'bearer', 'AddDocumentToEnvelope authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'AddDocumentToEnvelope body');
  Check(Fake.LastContentType = 'application/json', 'AddDocumentToEnvelope content type');

  Response := Client.RemoveDocumentFromEnvelope('', 'EnvelopeId', 'DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'RemoveDocumentFromEnvelope verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId/documents/DocumentId', 'RemoveDocumentFromEnvelope URL');
  Check(Fake.LastAuth = 'bearer', 'RemoveDocumentFromEnvelope authentication');

  Response := Client.MoveEnvelopeToTeam('', 'EnvelopeId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'MoveEnvelopeToTeam verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/envelopes/EnvelopeId/team', 'MoveEnvelopeToTeam URL');
  Check(Fake.LastAuth = 'bearer', 'MoveEnvelopeToTeam authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'MoveEnvelopeToTeam body');
  Check(Fake.LastContentType = 'application/json', 'MoveEnvelopeToTeam content type');

  TestQuery.Clear;
  TestQuery.Add('include_inactive=false');
  TestQuery.Add('include_standard=false');
  Response := Client.ListFields('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListFields verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields?include_inactive=false&include_standard=false', 'ListFields URL');
  Check(Fake.LastAuth = 'bearer', 'ListFields authentication');

  Response := Client.CreateField('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateField verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields', 'CreateField URL');
  Check(Fake.LastAuth = 'bearer', 'CreateField authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateField body');
  Check(Fake.LastContentType = 'application/json', 'CreateField content type');

  Response := Client.GetField('', 'FieldId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetField verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields/FieldId', 'GetField URL');
  Check(Fake.LastAuth = 'bearer', 'GetField authentication');

  Response := Client.UpdateField('', 'FieldId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateField verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields/FieldId', 'UpdateField URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateField authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateField body');
  Check(Fake.LastContentType = 'application/json', 'UpdateField content type');

  Response := Client.DeleteField('', 'FieldId');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteField verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields/FieldId', 'DeleteField URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteField authentication');

  Response := Client.ValidateFieldValue('', 'FieldId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ValidateFieldValue verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields/FieldId/validate', 'ValidateFieldValue URL');
  Check(Fake.LastAuth = 'bearer', 'ValidateFieldValue authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ValidateFieldValue body');
  Check(Fake.LastContentType = 'application/json', 'ValidateFieldValue content type');

  Response := Client.ValidateFieldValueAsSigner('', 'FieldId', TestBody, 'SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ValidateFieldValueAsSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields/FieldId/validate?signer-access-code=SignerAccessCode', 'ValidateFieldValueAsSigner URL');
  Check(Fake.LastAuth = 'signer', 'ValidateFieldValueAsSigner authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ValidateFieldValueAsSigner body');
  Check(Fake.LastContentType = 'application/json', 'ValidateFieldValueAsSigner content type');

  Response := Client.ValidateMultipleFieldValues('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ValidateMultipleFieldValues verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields/validate-multiple', 'ValidateMultipleFieldValues URL');
  Check(Fake.LastAuth = 'bearer', 'ValidateMultipleFieldValues authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ValidateMultipleFieldValues body');
  Check(Fake.LastContentType = 'application/json', 'ValidateMultipleFieldValues content type');

  Response := Client.ValidateMultipleFieldValuesAsSigner('', TestBody, 'SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ValidateMultipleFieldValuesAsSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/fields/validate-multiple?signer-access-code=SignerAccessCode', 'ValidateMultipleFieldValuesAsSigner URL');
  Check(Fake.LastAuth = 'signer', 'ValidateMultipleFieldValuesAsSigner authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ValidateMultipleFieldValuesAsSigner body');
  Check(Fake.LastContentType = 'application/json', 'ValidateMultipleFieldValuesAsSigner content type');

  Response := Client.ListFieldTypes;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListFieldTypes verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/field-types', 'ListFieldTypes URL');
  Check(Fake.LastAuth = 'bearer', 'ListFieldTypes authentication');

  Response := Client.GetDocumentNotificationHistory('DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetDocumentNotificationHistory verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/notification-history', 'GetDocumentNotificationHistory URL');
  Check(Fake.LastAuth = 'bearer', 'GetDocumentNotificationHistory authentication');

  Response := Client.GetNotificationPolicy('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetNotificationPolicy verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/notification-policy', 'GetNotificationPolicy URL');
  Check(Fake.LastAuth = 'bearer', 'GetNotificationPolicy authentication');

  Response := Client.UpdateNotificationPolicy('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateNotificationPolicy verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/notification-policy', 'UpdateNotificationPolicy URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateNotificationPolicy authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateNotificationPolicy body');
  Check(Fake.LastContentType = 'application/json', 'UpdateNotificationPolicy content type');

  Response := Client.GetMyNotificationPreferences;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetMyNotificationPreferences verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/users/self/notification-preferences', 'GetMyNotificationPreferences URL');
  Check(Fake.LastAuth = 'bearer', 'GetMyNotificationPreferences authentication');

  Response := Client.UpdateMyNotificationPreferences(TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateMyNotificationPreferences verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/users/self/notification-preferences', 'UpdateMyNotificationPreferences URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateMyNotificationPreferences authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateMyNotificationPreferences body');
  Check(Fake.LastContentType = 'application/json', 'UpdateMyNotificationPreferences content type');

  Response := Client.ExchangeOAuthToken(TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ExchangeOAuthToken verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/oauth/token', 'ExchangeOAuthToken URL');
  Check(Fake.LastAuth = 'public', 'ExchangeOAuthToken authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ExchangeOAuthToken body');
  Check(Fake.LastContentType = 'application/json', 'ExchangeOAuthToken content type');

  Response := Client.RevokeOAuthToken(TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'RevokeOAuthToken verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/oauth/revoke', 'RevokeOAuthToken URL');
  Check(Fake.LastAuth = 'public', 'RevokeOAuthToken authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'RevokeOAuthToken body');
  Check(Fake.LastContentType = 'application/json', 'RevokeOAuthToken content type');

  Response := Client.GetOAuthUserInfo;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetOAuthUserInfo verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/oauth/userinfo', 'GetOAuthUserInfo URL');
  Check(Fake.LastAuth = 'bearer', 'GetOAuthUserInfo authentication');

  TestQuery.Clear;
  TestQuery.Add('artifact=<string>');
  Response := Client.DownloadDocumentThumbnail('DocumentId', TestQuery, '', '');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadDocumentThumbnail verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/thumbnail?artifact=%3Cstring%3E', 'DownloadDocumentThumbnail URL');
  Check(Fake.LastAuth = 'bearer', 'DownloadDocumentThumbnail authentication');

  TestQuery.Clear;
  TestQuery.Add('artifact=<string>');
  Response := Client.DownloadDocumentThumbnailAsSigner('DocumentId', 'SignerAccessCode', TestQuery, '', '');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadDocumentThumbnailAsSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/thumbnail?artifact=%3Cstring%3E&signer-access-code=SignerAccessCode', 'DownloadDocumentThumbnailAsSigner URL');
  Check(Fake.LastAuth = 'signer', 'DownloadDocumentThumbnailAsSigner authentication');

  TestQuery.Clear;
  TestQuery.Add('artifact=<string>');
  Response := Client.DownloadDocumentPage('DocumentId', 'PageId', TestQuery, '', '');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadDocumentPage verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/pages/PageId/download?artifact=%3Cstring%3E', 'DownloadDocumentPage URL');
  Check(Fake.LastAuth = 'bearer', 'DownloadDocumentPage authentication');

  TestQuery.Clear;
  TestQuery.Add('artifact=<string>');
  Response := Client.DownloadDocumentPageAsSigner('DocumentId', 'PageId', 'SignerAccessCode', TestQuery, '', '');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadDocumentPageAsSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/pages/PageId/download?artifact=%3Cstring%3E&signer-access-code=SignerAccessCode', 'DownloadDocumentPageAsSigner URL');
  Check(Fake.LastAuth = 'signer', 'DownloadDocumentPageAsSigner authentication');

  Response := Client.ViewPublicDocument('DocumentId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ViewPublicDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/public/documents/DocumentId', 'ViewPublicDocument URL');
  Check(Fake.LastAuth = 'public', 'ViewPublicDocument authentication');

  Response := Client.SendAccessTokenForPublicDocument('DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'SendAccessTokenForPublicDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/public/documents/DocumentId/send-token', 'SendAccessTokenForPublicDocument URL');
  Check(Fake.LastAuth = 'public', 'SendAccessTokenForPublicDocument authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SendAccessTokenForPublicDocument body');
  Check(Fake.LastContentType = 'application/json', 'SendAccessTokenForPublicDocument content type');

  Response := Client.GetPushPreferences;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetPushPreferences verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/users/self/push-preferences', 'GetPushPreferences URL');
  Check(Fake.LastAuth = 'bearer', 'GetPushPreferences authentication');

  Response := Client.UpdatePushPreferences(TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdatePushPreferences verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/users/self/push-preferences', 'UpdatePushPreferences URL');
  Check(Fake.LastAuth = 'bearer', 'UpdatePushPreferences authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdatePushPreferences body');
  Check(Fake.LastContentType = 'application/json', 'UpdatePushPreferences content type');

  Response := Client.ScheduleAssignment('DocumentId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ScheduleAssignment verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/scheduled-sends', 'ScheduleAssignment URL');
  Check(Fake.LastAuth = 'bearer', 'ScheduleAssignment authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ScheduleAssignment body');
  Check(Fake.LastContentType = 'application/json', 'ScheduleAssignment content type');

  TestQuery.Clear;
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  TestQuery.Add('document_id=615601fab04c0a3147bb1246');
  Response := Client.ListScheduledSends('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListScheduledSends verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/scheduled-sends?page=1&per-page=25&document_id=615601fab04c0a3147bb1246', 'ListScheduledSends URL');
  Check(Fake.LastAuth = 'bearer', 'ListScheduledSends authentication');

  Response := Client.ScheduleEnvelope('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ScheduleEnvelope verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/scheduled-sends', 'ScheduleEnvelope URL');
  Check(Fake.LastAuth = 'bearer', 'ScheduleEnvelope authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ScheduleEnvelope body');
  Check(Fake.LastContentType = 'application/json', 'ScheduleEnvelope content type');

  Response := Client.CancelScheduledSend('', 'ScheduledSendId');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'CancelScheduledSend verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/scheduled-sends/ScheduledSendId/cancel', 'CancelScheduledSend URL');
  Check(Fake.LastAuth = 'bearer', 'CancelScheduledSend authentication');

  Response := Client.SendScheduledSendNow('', 'ScheduledSendId');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'SendScheduledSendNow verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/scheduled-sends/ScheduledSendId/send', 'SendScheduledSendNow URL');
  Check(Fake.LastAuth = 'bearer', 'SendScheduledSendNow authentication');

  TestQuery.Clear;
  TestQuery.Add('search=<string>');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListSigners('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListSigners verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/signers?search=%3Cstring%3E&page=1&per-page=25', 'ListSigners URL');
  Check(Fake.LastAuth = 'bearer', 'ListSigners authentication');

  Response := Client.CreateSigner('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/signers', 'CreateSigner URL');
  Check(Fake.LastAuth = 'bearer', 'CreateSigner authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateSigner body');
  Check(Fake.LastContentType = 'application/json', 'CreateSigner content type');

  Response := Client.GetSigner('', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/signers/SignerId', 'GetSigner URL');
  Check(Fake.LastAuth = 'bearer', 'GetSigner authentication');

  Response := Client.UpdateSigner('', 'SignerId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/signers/SignerId', 'UpdateSigner URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateSigner authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateSigner body');
  Check(Fake.LastContentType = 'application/json', 'UpdateSigner content type');

  Response := Client.DeleteSigner('', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/signers/SignerId', 'DeleteSigner URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteSigner authentication');

  Response := Client.GetCurrentSigner('SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetCurrentSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/self?signer-access-code=SignerAccessCode', 'GetCurrentSigner URL');
  Check(Fake.LastAuth = 'signer', 'GetCurrentSigner authentication');

  Response := Client.GetSigningTheme('SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetSigningTheme verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/sign/theme?signer-access-code=SignerAccessCode', 'GetSigningTheme URL');
  Check(Fake.LastAuth = 'signer', 'GetSigningTheme authentication');

  Response := Client.GetSigningLogo('SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetSigningLogo verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/sign/logo?signer-access-code=SignerAccessCode', 'GetSigningLogo URL');
  Check(Fake.LastAuth = 'signer', 'GetSigningLogo authentication');

  Response := Client.GetIdentityVerificationStatus('SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetIdentityVerificationStatus verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/identity-verification?signer-access-code=SignerAccessCode', 'GetIdentityVerificationStatus URL');
  Check(Fake.LastAuth = 'signer', 'GetIdentityVerificationStatus authentication');

  Response := Client.StartIdentityVerification('SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'StartIdentityVerification verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/identity-verification?signer-access-code=SignerAccessCode', 'StartIdentityVerification URL');
  Check(Fake.LastAuth = 'signer', 'StartIdentityVerification authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'StartIdentityVerification body');
  Check(Fake.LastContentType = 'application/json', 'StartIdentityVerification content type');

  TestQuery.Clear;
  TestQuery.Add('expand=envelope');
  Response := Client.GetSignerDocument('SignerId', 'SignerAccessCode', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetSignerDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/SignerId/document?expand=envelope&signer-access-code=SignerAccessCode', 'GetSignerDocument URL');
  Check(Fake.LastAuth = 'signer', 'GetSignerDocument authentication');

  TestQuery.Clear;
  TestQuery.Add('has_accepted_terms=false');
  TestQuery.Add('expand=envelope');
  TestQuery.Add('document_id=<string>');
  Response := Client.ViewDocumentToSign('SignerAccessCode', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ViewDocumentToSign verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/sign?has_accepted_terms=false&expand=envelope&document_id=%3Cstring%3E&signer-access-code=SignerAccessCode', 'ViewDocumentToSign URL');
  Check(Fake.LastAuth = 'signer', 'ViewDocumentToSign authentication');

  TestQuery.Clear;
  TestQuery.Add('scrolled_to_end=true');
  Response := Client.SignAssignmentItems('DocumentId', 'AssignmentId', 'SignerAccessCode', TestBody, TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'SignAssignmentItems verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId?scrolled_to_end=true&signer-access-code=SignerAccessCode', 'SignAssignmentItems URL');
  Check(Fake.LastAuth = 'signer', 'SignAssignmentItems authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SignAssignmentItems body');
  Check(Fake.LastContentType = 'application/json', 'SignAssignmentItems content type');

  Response := Client.RejectAssignment('DocumentId', 'AssignmentId', 'SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'RejectAssignment verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/reject?signer-access-code=SignerAccessCode', 'RejectAssignment URL');
  Check(Fake.LastAuth = 'signer', 'RejectAssignment authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'RejectAssignment body');
  Check(Fake.LastContentType = 'application/json', 'RejectAssignment content type');

  TestQuery.Clear;
  TestQuery.Add('scrolled_to_end=true');
  Response := Client.SignMultipleDocuments('SignerAccessCode', TestBody, TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'SignMultipleDocuments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/documents/sign-multiple?scrolled_to_end=true&signer-access-code=SignerAccessCode', 'SignMultipleDocuments URL');
  Check(Fake.LastAuth = 'signer', 'SignMultipleDocuments authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SignMultipleDocuments body');
  Check(Fake.LastContentType = 'application/json', 'SignMultipleDocuments content type');

  Response := Client.DeclineMultipleDocuments('SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'DeclineMultipleDocuments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/documents/decline-multiple?signer-access-code=SignerAccessCode', 'DeclineMultipleDocuments URL');
  Check(Fake.LastAuth = 'signer', 'DeclineMultipleDocuments authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'DeclineMultipleDocuments body');
  Check(Fake.LastContentType = 'application/json', 'DeclineMultipleDocuments content type');

  Response := Client.VerifySignerCode('SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'VerifySignerCode verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/verify?signer-access-code=SignerAccessCode', 'VerifySignerCode URL');
  Check(Fake.LastAuth = 'signer', 'VerifySignerCode authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'VerifySignerCode body');
  Check(Fake.LastContentType = 'application/json', 'VerifySignerCode content type');

  Response := Client.ConfirmSignerData('DocumentId', 'SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'ConfirmSignerData verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/signers/confirm-data?signer-access-code=SignerAccessCode', 'ConfirmSignerData URL');
  Check(Fake.LastAuth = 'signer', 'ConfirmSignerData authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ConfirmSignerData body');
  Check(Fake.LastContentType = 'application/json', 'ConfirmSignerData content type');

  Response := Client.AcceptTerms('SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'AcceptTerms verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/accept-terms?signer-access-code=SignerAccessCode', 'AcceptTerms URL');
  Check(Fake.LastAuth = 'signer', 'AcceptTerms authentication');

  Response := Client.SetSignerLanguage('SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'SetSignerLanguage verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/language?signer-access-code=SignerAccessCode', 'SetSignerLanguage URL');
  Check(Fake.LastAuth = 'signer', 'SetSignerLanguage authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SetSignerLanguage body');
  Check(Fake.LastContentType = 'application/json', 'SetSignerLanguage content type');

  Response := Client.StopAutomaticReminders('SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'StopAutomaticReminders verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/stop-reminders?signer-access-code=SignerAccessCode', 'StopAutomaticReminders URL');
  Check(Fake.LastAuth = 'signer', 'StopAutomaticReminders authentication');

  TestQuery.Clear;
  TestQuery.Add('type=<string>');
  TestQuery.Add('reuse=false');
  Response := Client.UploadSignatureImage('SignerAccessCode', FixtureFile, TestQuery, 'image/png');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'UploadSignatureImage verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signature?type=%3Cstring%3E&reuse=false&signer-access-code=SignerAccessCode', 'UploadSignatureImage URL');
  Check(Fake.LastAuth = 'signer', 'UploadSignatureImage authentication');
  Check(Fake.LastFile = FixtureFile, 'UploadSignatureImage file');
  Check(Fake.LastFileField = '', 'UploadSignatureImage file field');
  Check(Fake.LastContentType = 'image/png', 'UploadSignatureImage content type');

  Response := Client.DownloadSignatureImage('SignatureType', 'SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadSignatureImage verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signature/SignatureType?signer-access-code=SignerAccessCode', 'DownloadSignatureImage URL');
  Check(Fake.LastAuth = 'signer', 'DownloadSignatureImage authentication');

  TestQuery.Clear;
  TestQuery.Add('status=pending_signature');
  TestQuery.Add('method=virtual');
  TestQuery.Add('envelope_id=<string>');
  TestQuery.Add('search=<string>');
  TestQuery.Add('tags=<string>');
  TestQuery.Add('sort=-updated_at');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListSignerDocuments('SignerId', 'SignerAccessCode', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListSignerDocuments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/SignerId/documents?status=pending_signature&method=virtual&envelope_id=%3Cstring%3E&search=%3Cstring%3E&tags=%3Cstring%3E&sort=-updated_at&page=1&per-page=25&signer-access-code=SignerAccessCode', 'ListSignerDocuments URL');
  Check(Fake.LastAuth = 'signer', 'ListSignerDocuments authentication');

  TestQuery.Clear;
  TestQuery.Add('status=pending_signature');
  TestQuery.Add('method=virtual');
  TestQuery.Add('envelope_id=<string>');
  TestQuery.Add('search=<string>');
  TestQuery.Add('tags=<string>');
  TestQuery.Add('sort=-updated_at');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListSignerDocumentsAsWorkspace('SignerId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListSignerDocumentsAsWorkspace verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/SignerId/documents?status=pending_signature&method=virtual&envelope_id=%3Cstring%3E&search=%3Cstring%3E&tags=%3Cstring%3E&sort=-updated_at&page=1&per-page=25', 'ListSignerDocumentsAsWorkspace URL');
  Check(Fake.LastAuth = 'bearer', 'ListSignerDocumentsAsWorkspace authentication');

  TestQuery.Clear;
  TestQuery.Add('status=pending_signature');
  TestQuery.Add('method=virtual');
  TestQuery.Add('envelope_id=<string>');
  TestQuery.Add('search=<string>');
  TestQuery.Add('tags=<string>');
  TestQuery.Add('sort=-updated_at');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.SearchSignerDocuments('SignerId', 'SignerAccessCode', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'SearchSignerDocuments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/SignerId/documents/search?status=pending_signature&method=virtual&envelope_id=%3Cstring%3E&search=%3Cstring%3E&tags=%3Cstring%3E&sort=-updated_at&page=1&per-page=25&signer-access-code=SignerAccessCode', 'SearchSignerDocuments URL');
  Check(Fake.LastAuth = 'signer', 'SearchSignerDocuments authentication');

  TestQuery.Clear;
  TestQuery.Add('status=pending_signature');
  TestQuery.Add('method=virtual');
  TestQuery.Add('envelope_id=<string>');
  TestQuery.Add('search=<string>');
  TestQuery.Add('tags=<string>');
  TestQuery.Add('sort=-updated_at');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.SearchSignerDocumentsAsWorkspace('SignerId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'SearchSignerDocumentsAsWorkspace verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/SignerId/documents/search?status=pending_signature&method=virtual&envelope_id=%3Cstring%3E&search=%3Cstring%3E&tags=%3Cstring%3E&sort=-updated_at&page=1&per-page=25', 'SearchSignerDocumentsAsWorkspace URL');
  Check(Fake.LastAuth = 'bearer', 'SearchSignerDocumentsAsWorkspace authentication');

  Response := Client.DownloadSignerDocumentArtifact('SignerId', 'DocumentId', 'ArtifactName', 'SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadSignerDocumentArtifact verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/SignerId/documents/DocumentId/download/ArtifactName?signer-access-code=SignerAccessCode', 'DownloadSignerDocumentArtifact URL');
  Check(Fake.LastAuth = 'signer', 'DownloadSignerDocumentArtifact authentication');

  Response := Client.SendCertifiedCopy('SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'SendCertifiedCopy verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/sign/certified-copy?signer-access-code=SignerAccessCode', 'SendCertifiedCopy URL');
  Check(Fake.LastAuth = 'signer', 'SendCertifiedCopy authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SendCertifiedCopy body');
  Check(Fake.LastContentType = 'application/json', 'SendCertifiedCopy content type');

  Response := Client.DownloadCertifiedCopy('Token', False);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadCertifiedCopy verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/downloads/Token', 'DownloadCertifiedCopy URL');
  Check(Fake.LastAuth = 'public', 'DownloadCertifiedCopy authentication');

  Response := Client.DownloadPAdESCopy('Token');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'DownloadPAdESCopy verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/downloads/Token/pades', 'DownloadPAdESCopy URL');
  Check(Fake.LastAuth = 'public', 'DownloadPAdESCopy authentication');

  Response := Client.ResendCertifiedCopy('Token');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ResendCertifiedCopy verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/downloads/Token/resend', 'ResendCertifiedCopy URL');
  Check(Fake.LastAuth = 'public', 'ResendCertifiedCopy authentication');

  Response := Client.GetSignerWorkflow('SignerAccessCode');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetSignerWorkflow verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/workflow?signer-access-code=SignerAccessCode', 'GetSignerWorkflow URL');
  Check(Fake.LastAuth = 'signer', 'GetSignerWorkflow authentication');

  Response := Client.HandoffDocuments('SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'HandoffDocuments verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/handoff?signer-access-code=SignerAccessCode', 'HandoffDocuments URL');
  Check(Fake.LastAuth = 'signer', 'HandoffDocuments authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'HandoffDocuments body');
  Check(Fake.LastContentType = 'application/json', 'HandoffDocuments content type');

  Response := Client.ApproveDocument('SignerAccessCode', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ApproveDocument verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/signers/approve?signer-access-code=SignerAccessCode', 'ApproveDocument URL');
  Check(Fake.LastAuth = 'signer', 'ApproveDocument authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ApproveDocument body');
  Check(Fake.LastContentType = 'application/json', 'ApproveDocument content type');

  Response := Client.PreviewSignerReplacement('DocumentId', 'SignerId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'PreviewSignerReplacement verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/signers/SignerId/replacement', 'PreviewSignerReplacement URL');
  Check(Fake.LastAuth = 'bearer', 'PreviewSignerReplacement authentication');

  Response := Client.ReplaceSigner('DocumentId', 'SignerId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'ReplaceSigner verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/signers/SignerId/replacement', 'ReplaceSigner URL');
  Check(Fake.LastAuth = 'bearer', 'ReplaceSigner authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'ReplaceSigner body');
  Check(Fake.LastContentType = 'application/json', 'ReplaceSigner content type');

  TestQuery.Clear;
  TestQuery.Add('granularity=monthly');
  TestQuery.Add('month=2026-06');
  Response := Client.GetAccountStats('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetAccountStats verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/stats?granularity=monthly&month=2026-06', 'GetAccountStats URL');
  Check(Fake.LastAuth = 'bearer', 'GetAccountStats authentication');

  TestQuery.Clear;
  TestQuery.Add('granularity=monthly');
  TestQuery.Add('month=2026-06');
  Response := Client.GetUserStats(TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetUserStats verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/users/self/stats?granularity=monthly&month=2026-06', 'GetUserStats URL');
  Check(Fake.LastAuth = 'bearer', 'GetUserStats authentication');

  TestQuery.Clear;
  TestQuery.Add('search=<string>');
  Response := Client.ListTags('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListTags verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/tags?search=%3Cstring%3E', 'ListTags URL');
  Check(Fake.LastAuth = 'bearer', 'ListTags authentication');

  Response := Client.CreateTag('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateTag verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/tags', 'CreateTag URL');
  Check(Fake.LastAuth = 'bearer', 'CreateTag authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateTag body');
  Check(Fake.LastContentType = 'application/json', 'CreateTag content type');

  Response := Client.UpdateTag('', 'TagId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateTag verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/tags/TagId', 'UpdateTag URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateTag authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateTag body');
  Check(Fake.LastContentType = 'application/json', 'UpdateTag content type');

  TestQuery.Clear;
  TestQuery.Add('force=false');
  Response := Client.DeleteTag('', 'TagId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteTag verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/tags/TagId?force=false', 'DeleteTag URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteTag authentication');

  Response := Client.ListTeams('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListTeams verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/teams', 'ListTeams URL');
  Check(Fake.LastAuth = 'bearer', 'ListTeams authentication');

  Response := Client.CreateTeam('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateTeam verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/teams', 'CreateTeam URL');
  Check(Fake.LastAuth = 'bearer', 'CreateTeam authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateTeam body');
  Check(Fake.LastContentType = 'application/json', 'CreateTeam content type');

  Response := Client.UpdateTeam('', 'TeamId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateTeam verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/teams/TeamId', 'UpdateTeam URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateTeam authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateTeam body');
  Check(Fake.LastContentType = 'application/json', 'UpdateTeam content type');

  TestQuery.Clear;
  TestQuery.Add('team_id=<string>');
  Response := Client.DeleteTeam('', 'TeamId', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteTeam verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/teams/TeamId?team_id=%3Cstring%3E', 'DeleteTeam URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteTeam authentication');

  Response := Client.MoveTeamContents('', 'TeamId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'MoveTeamContents verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/teams/TeamId/move', 'MoveTeamContents URL');
  Check(Fake.LastAuth = 'bearer', 'MoveTeamContents authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'MoveTeamContents body');
  Check(Fake.LastContentType = 'application/json', 'MoveTeamContents content type');

  Response := Client.AddTeamMembers('', 'TeamId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'AddTeamMembers verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/teams/TeamId/members', 'AddTeamMembers URL');
  Check(Fake.LastAuth = 'bearer', 'AddTeamMembers authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'AddTeamMembers body');
  Check(Fake.LastContentType = 'application/json', 'AddTeamMembers content type');

  Response := Client.RemoveTeamMember('', 'TeamId', 'UserId');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'RemoveTeamMember verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/teams/TeamId/members/UserId', 'RemoveTeamMember URL');
  Check(Fake.LastAuth = 'bearer', 'RemoveTeamMember authentication');

  Response := Client.GetMemberCredentialReach('', 'UserId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetMemberCredentialReach verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/members/UserId/credentials', 'GetMemberCredentialReach URL');
  Check(Fake.LastAuth = 'bearer', 'GetMemberCredentialReach authentication');

  Response := Client.SetMemberCredentialReach('', 'UserId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'SetMemberCredentialReach verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/members/UserId/credentials', 'SetMemberCredentialReach URL');
  Check(Fake.LastAuth = 'bearer', 'SetMemberCredentialReach authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'SetMemberCredentialReach body');
  Check(Fake.LastContentType = 'application/json', 'SetMemberCredentialReach content type');

  TestQuery.Clear;
  TestQuery.Add('search=<string>');
  TestQuery.Add('status=Ready');
  TestQuery.Add('tags=<string>');
  TestQuery.Add('sort=-updated_at');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListTemplates('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListTemplates verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/templates?search=%3Cstring%3E&status=Ready&tags=%3Cstring%3E&sort=-updated_at&page=1&per-page=25', 'ListTemplates URL');
  Check(Fake.LastAuth = 'bearer', 'ListTemplates authentication');

  Response := Client.MoveTemplateToTeam('', 'TemplateId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'MoveTemplateToTeam verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/templates/TemplateId/team', 'MoveTemplateToTeam URL');
  Check(Fake.LastAuth = 'bearer', 'MoveTemplateToTeam authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'MoveTemplateToTeam body');
  Check(Fake.LastContentType = 'application/json', 'MoveTemplateToTeam content type');

  Response := Client.CreateDocumentFromTemplate('', 'TemplateId', TestBody, 'IdempotencyKey');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateDocumentFromTemplate verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/templates/TemplateId/documents', 'CreateDocumentFromTemplate URL');
  Check(Fake.LastAuth = 'bearer', 'CreateDocumentFromTemplate authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateDocumentFromTemplate body');
  Check(Fake.LastContentType = 'application/json', 'CreateDocumentFromTemplate content type');
  Check(Fake.LastIdempotencyKey = 'IdempotencyKey', 'CreateDocumentFromTemplate idempotency header');

  Response := Client.EstimateDocumentFromTemplateCost('', 'TemplateId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'EstimateDocumentFromTemplateCost verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/templates/TemplateId/documents/estimate-cost', 'EstimateDocumentFromTemplateCost URL');
  Check(Fake.LastAuth = 'bearer', 'EstimateDocumentFromTemplateCost authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'EstimateDocumentFromTemplateCost body');
  Check(Fake.LastContentType = 'application/json', 'EstimateDocumentFromTemplateCost content type');

  Response := Client.GetUser;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetUser verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/users/self', 'GetUser URL');
  Check(Fake.LastAuth = 'bearer', 'GetUser authentication');

  Response := Client.GetWebhookSubscription('');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetWebhookSubscription verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/subscriptions', 'GetWebhookSubscription URL');
  Check(Fake.LastAuth = 'bearer', 'GetWebhookSubscription authentication');

  Response := Client.UpdateWebhookSubscription('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateWebhookSubscription verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/subscriptions', 'UpdateWebhookSubscription URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateWebhookSubscription authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateWebhookSubscription body');
  Check(Fake.LastContentType = 'application/json', 'UpdateWebhookSubscription content type');

  Response := Client.InactivateWebhookSubscription('');
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'InactivateWebhookSubscription verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/inactivate', 'InactivateWebhookSubscription URL');
  Check(Fake.LastAuth = 'bearer', 'InactivateWebhookSubscription authentication');

  Response := Client.ListWebhookEventTypes;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListWebhookEventTypes verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/webhooks/event-types', 'ListWebhookEventTypes URL');
  Check(Fake.LastAuth = 'bearer', 'ListWebhookEventTypes authentication');

  TestQuery.Clear;
  TestQuery.Add('endpoint_id=<string>');
  TestQuery.Add('event=<string>');
  TestQuery.Add('delivered=true');
  TestQuery.Add('from=1');
  TestQuery.Add('to=1');
  TestQuery.Add('page=1');
  TestQuery.Add('per-page=25');
  Response := Client.ListWebhookDeliveries('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListWebhookDeliveries verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks?endpoint_id=%3Cstring%3E&event=%3Cstring%3E&delivered=true&from=1&to=1&page=1&per-page=25', 'ListWebhookDeliveries URL');
  Check(Fake.LastAuth = 'bearer', 'ListWebhookDeliveries authentication');

  Response := Client.RetryWebhookDelivery('', 'HistoryId');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'RetryWebhookDelivery verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/HistoryId/retry', 'RetryWebhookDelivery URL');
  Check(Fake.LastAuth = 'bearer', 'RetryWebhookDelivery authentication');

  TestQuery.Clear;
  TestQuery.Add('url=https://example.com/webhooks/assinafy');
  Response := Client.ListWebhookEndpoints('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListWebhookEndpoints verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints?url=https%3A%2F%2Fexample.com%2Fwebhooks%2Fassinafy', 'ListWebhookEndpoints URL');
  Check(Fake.LastAuth = 'bearer', 'ListWebhookEndpoints authentication');

  Response := Client.CreateWebhookEndpoint('', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'CreateWebhookEndpoint verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints', 'CreateWebhookEndpoint URL');
  Check(Fake.LastAuth = 'bearer', 'CreateWebhookEndpoint authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'CreateWebhookEndpoint body');
  Check(Fake.LastContentType = 'application/json', 'CreateWebhookEndpoint content type');

  TestQuery.Clear;
  TestQuery.Add('url=https://example.com/webhooks/assinafy');
  Response := Client.DeleteWebhookEndpointByURL('', TestQuery);
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteWebhookEndpointByURL verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints?url=https%3A%2F%2Fexample.com%2Fwebhooks%2Fassinafy', 'DeleteWebhookEndpointByURL URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteWebhookEndpointByURL authentication');

  Response := Client.GetWebhookEndpoint('', 'EndpointId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetWebhookEndpoint verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints/EndpointId', 'GetWebhookEndpoint URL');
  Check(Fake.LastAuth = 'bearer', 'GetWebhookEndpoint authentication');

  Response := Client.UpdateWebhookEndpoint('', 'EndpointId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'PUT', 'UpdateWebhookEndpoint verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints/EndpointId', 'UpdateWebhookEndpoint URL');
  Check(Fake.LastAuth = 'bearer', 'UpdateWebhookEndpoint authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'UpdateWebhookEndpoint body');
  Check(Fake.LastContentType = 'application/json', 'UpdateWebhookEndpoint content type');

  Response := Client.DeleteWebhookEndpoint('', 'EndpointId');
  Response.Free;
  Check(Fake.LastMethod = 'DELETE', 'DeleteWebhookEndpoint verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints/EndpointId', 'DeleteWebhookEndpoint URL');
  Check(Fake.LastAuth = 'bearer', 'DeleteWebhookEndpoint authentication');

  Response := Client.GetWebhookEndpointSigningSecret('', 'EndpointId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetWebhookEndpointSigningSecret verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints/EndpointId/secret', 'GetWebhookEndpointSigningSecret URL');
  Check(Fake.LastAuth = 'bearer', 'GetWebhookEndpointSigningSecret authentication');

  Response := Client.RotateWebhookEndpointSigningSecret('', 'EndpointId', TestBody);
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'RotateWebhookEndpointSigningSecret verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints/EndpointId/secret/rotate', 'RotateWebhookEndpointSigningSecret URL');
  Check(Fake.LastAuth = 'bearer', 'RotateWebhookEndpointSigningSecret authentication');
  Check(Fake.LastBody = JSONText(TestBody), 'RotateWebhookEndpointSigningSecret body');
  Check(Fake.LastContentType = 'application/json', 'RotateWebhookEndpointSigningSecret content type');

  Response := Client.SendWebhookTestDelivery('', 'EndpointId');
  Response.Free;
  Check(Fake.LastMethod = 'POST', 'SendWebhookTestDelivery verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/accounts/default-account/webhooks/endpoints/EndpointId/test', 'SendWebhookTestDelivery URL');
  Check(Fake.LastAuth = 'bearer', 'SendWebhookTestDelivery authentication');

  Response := Client.GetOAuthResourceMetadata;
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'GetOAuthResourceMetadata verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/.well-known/oauth-protected-resource', 'GetOAuthResourceMetadata URL');
  Check(Fake.LastAuth = 'public', 'GetOAuthResourceMetadata authentication');

  Response := Client.ListWhatsAppNotifications('DocumentId', 'AssignmentId');
  Response.Free;
  Check(Fake.LastMethod = 'GET', 'ListWhatsAppNotifications verb');
  Check(Fake.LastURL = 'https://sandbox.assinafy.com.br/v1/documents/DocumentId/assignments/AssignmentId/whatsapp-notifications', 'ListWhatsAppNotifications URL');
  Check(Fake.LastAuth = 'bearer', 'ListWhatsAppNotifications authentication');

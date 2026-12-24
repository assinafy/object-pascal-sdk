program HTTPTests;

{$IFDEF FPC}{$mode objfpc}{$H+}{$ENDIF}{$ASSERTIONS ON}
{$IFDEF FPC}{$codepage utf8}{$ENDIF}
{$IFNDEF FPC}{$APPTYPE CONSOLE}{$ENDIF}

uses
  {$ifdef unix}cthreads,{$endif}
  Classes, SysUtils, AssinafyJson, Assinafy, AssinafyHttp, AssinafyCrypto;

procedure Check(Condition: Boolean; const MessageText: string);
begin
  if not Condition then raise Exception.Create(MessageText);
end;

procedure TestWorkspace(Client: TAssinafyClient; out FieldID: string);
var
  Response: TAssinafyResponse;
  Body: TJSONObject;
  TeamID: string;
  Term: Int64;
  Query: TStringList;
begin
  Body := JSONObj(['require_mfa', True]);
  try
    Response := Client.UpdateAccount('', Body);
    try Check(JSONBoolean(JSONFind(Response.Data, 'require_mfa')), 'Workspace MFA setting');
    finally Response.Free; end;
  finally Body.Free; end;
  Response := Client.GetAccountIdentity('');
  try Check(JSONKind(JSONFind(Response.Data, 'address.line1')) = jtNull, 'Identity nullable address');
  finally Response.Free; end;
  Body := JSONObj(['name', 'Example BR']);
  try Client.UpdateAccountIdentity('', Body).Free; finally Body.Free; end;
  Body := JSONObj(['name', 'Legal', 'visibility', 'sender']);
  try
    Response := Client.CreateTeam('', Body);
    try TeamID := JSONString(JSONFind(Response.Data, 'id')); finally Response.Free; end;
  finally Body.Free; end;
  Body := JSONObj(['name', 'Legal BR']);
  try Client.UpdateTeam('', TeamID, Body).Free; finally Body.Free; end;
  Response := Client.ListTeams('');
  try Check(JSONString(JSONFind(TJSONArray(Response.Data).Items[0], 'name')) = 'Legal BR', 'Renamed team');
  finally Response.Free; end;
  Body := JSONObj(['user_ids', JSONArr(['member'])]);
  try
    Response := Client.AddTeamMembers('', TeamID, Body);
    try Check(JSONString(JSONFind(Response.Data, 'team.id')) = TeamID, 'Member added to team');
    finally Response.Free; end;
  finally Body.Free; end;
  Response := Client.GetMemberCredentialReach('', 'member');
  try Check(not JSONBoolean(JSONFind(Response.Data, 'api_key')), 'Member credential scope');
  finally Response.Free; end;
  Body := JSONObj(['api_key', False, 'oauth_grants', JSONObj(['grant', False])]);
  try Client.SetMemberCredentialReach('', 'member', Body).Free; finally Body.Free; end;
  Body := JSONObj(['team_id', TeamID]);
  try
    Client.MoveDocumentToTeam('document', Body).Free;
    Response := Client.MoveTemplateToTeam('', 'template', Body);
    try Check(JSONString(JSONFind(Response.Data, 'team_id')) = TeamID, 'Template moved to team');
    finally Response.Free; end;
  finally Body.Free; end;
  Query := TStringList.Create;
  try
    Query.Add('status=Ready,Failed');
    Query.Add('tags=a,b');
    Query.Add('sort=-updated_at');
    Response := Client.ListTemplates('', Query);
    try Check(JSONString(JSONFind(TJSONArray(Response.Data).Items[0], 'team_id')) = TeamID, 'Filtered team template');
    finally Response.Free; end;
  finally Query.Free; end;
  Body := JSONObj(['team_id', nil]);
  try
    Response := Client.MoveTemplateToTeam('', 'template', Body);
    try Check(JSONKind(JSONFind(Response.Data, 'team_id')) = jtNull, 'Template released from team');
    finally Response.Free; end;
    Client.MoveEnvelopeToTeam('', 'envelope', Body).Free;
    Client.RemoveTeamMember('', TeamID, 'member').Free;
    try
      Client.DeleteTeam('', TeamID).Free;
      raise Exception.Create('Team deletion should fail without a destination');
    except on E: EAssinafyAPIError do Check(E.StatusCode = 409, 'Nonempty team conflict'); end;
    Response := Client.MoveTeamContents('', TeamID, Body);
    try Check((JSONInteger(JSONFind(Response.Data, 'documents')) = 1) and
      (JSONInteger(JSONFind(Response.Data, 'templates')) = 0), 'Team contents moved');
    finally Response.Free; end;
  finally Body.Free; end;
  Query := TStringList.Create;
  try
    Query.Add('team_id=');
    Response := Client.DeleteTeam('', TeamID, Query);
    try Check(JSONBoolean(JSONFind(Response.Data, 'deleted')), 'Team deleted');
    finally Response.Free; end;
  finally Query.Free; end;
  Response := Client.ListTeams('');
  try Check((Response.Data is TJSONArray) and (TJSONArray(Response.Data).Count = 0), 'Team absent');
  finally Response.Free; end;
  Body := JSONObj(['end_date', '2031-01-01', 'auto_renew', False]);
  try Client.SetDocumentContract('', 'document', Body).Free; finally Body.Free; end;
  Response := Client.GetDocumentContract('', 'document');
  try Term := JSONInteger(JSONFind(Response.Data, 'term')); finally Response.Free; end;
  Body := JSONObj(['term', Term, 'end_date', '2032-01-01']);
  try
    Response := Client.RenewDocumentContract('', 'document', Body);
    try Check(JSONInteger(JSONFind(Response.Data, 'term')) = Term + 1, 'Contract renewal');
    finally Response.Free; end;
  finally Body.Free; end;
  Body := JSONObj(['reason', 'Complete']);
  try
    Response := Client.TerminateDocumentContract('', 'document', Body);
    try Check(JSONString(JSONFind(Response.Data, 'status')) = 'terminated', 'Contract termination');
    finally Response.Free; end;
  finally Body.Free; end;
  Body := JSONObj(['name', 'Plano', 'type', 'choice', 'choices', JSONArr(['Mensal', 'Anual']), 'display', 'radio']);
  try
    Response := Client.CreateField('', Body);
    try FieldID := JSONString(JSONFind(Response.Data, 'id')); finally Response.Free; end;
  finally Body.Free; end;
  Body := JSONObj(['display', nil]);
  try
    Response := Client.UpdateField('', FieldID, Body);
    try Check(JSONString(JSONFind(Response.Data, 'display')) = 'menu', 'Reset field display');
    finally Response.Free; end;
  finally Body.Free; end;
  Body := JSONObj(['expires_at', Int64(4102444800)]);
  try
    Response := Client.ResetAssignmentExpiration('document', 'assignment', Body);
    try Check(JSONString(JSONFind(Response.Data, 'expires_at')) = '2100-01-01T00:00:00Z', 'Unix expiration');
    finally Response.Free; end;
  finally Body.Free; end;
  Body := JSONObj(['expires_at', nil]);
  try
    Response := Client.ResetAssignmentExpiration('document', 'assignment', Body);
    try Check(JSONKind(JSONFind(Response.Data, 'expires_at')) = jtNull, 'Remove expiration');
    finally Response.Free; end;
  finally Body.Free; end;
end;

procedure TestRetention(Client: TAssinafyClient);
var
  Response: TAssinafyResponse;
  Body: TJSONObject;
  Query: TStringList;
  DocumentID: string;
begin
  Body := JSONObj(['period', 'P6M']);
  try Client.SetDocumentRetentionPeriod('', Body).Free; finally Body.Free; end;
  Response := Client.GetDocumentRetentionPeriod('');
  try Check(JSONString(JSONFind(Response.Data, 'period')) = 'P6M', 'Workspace retention period');
  finally Response.Free; end;
  Response := Client.GetDocumentRetention('document');
  try
    Check(not JSONBoolean(JSONFind(Response.Data, 'kept')) and
      (JSONString(JSONFind(Response.Data, 'deletes_on')) = '2027-01-08'), 'Pending retention');
  finally Response.Free; end;
  Client.KeepDocument('document').Free;
  Response := Client.GetDocumentRetention('document');
  try
    Check(JSONBoolean(JSONFind(Response.Data, 'kept')) and
      (JSONKind(JSONFind(Response.Data, 'deletes_on')) = jtNull), 'Keep cancels hiding');
  finally Response.Free; end;
  Body := JSONObj(['period', nil]);
  try
    Response := Client.SetDocumentRetentionPeriod('', Body);
    try Check(JSONKind(JSONFind(Response.Data, 'period')) = jtNull, 'Disable retention');
    finally Response.Free; end;
  finally Body.Free; end;
  Query := TStringList.Create;
  try
    Query.Add('page=1');
    Query.Add('per-page=10');
    Response := Client.ListHiddenDocuments('', Query);
    try DocumentID := JSONString(JSONFind(TJSONArray(Response.Data).Items[0], 'id'));
    finally Response.Free; end;
  finally Query.Free; end;
  Response := Client.RestoreHiddenDocument('', DocumentID);
  try Check(JSONBoolean(JSONFind(Response.Data, 'kept')), 'Restored document is kept');
  finally Response.Free; end;
  Response := Client.ListHiddenDocuments('');
  try Check(TJSONArray(Response.Data).Count = 0, 'No hidden document after restore');
  finally Response.Free; end;
  try
    Client.RestoreHiddenDocument('', 'erased').Free;
    raise Exception.Create('Erased document restored');
  except
    on E: EAssinafyAPIError do
      Check((E.StatusCode = 410) and (E.ErrorCode = '') and
        (Pos('Document erased', E.ResponseBody) > 0), 'Erasure response retained');
  end;
end;

procedure TestImageDownloads(Client: TAssinafyClient);
var
  Response: TAssinafyResponse;
  Tag, Modified: string;
  Query: TStringList;
  procedure CheckUnchanged(Value: TAssinafyResponse);
  begin
    try
      Check((Value.StatusCode = 304) and (Value.Body = '') and (Value.JSON = nil) and
        (Value.Header('ETag') = Tag), 'Unchanged image retains headers without a body');
    finally Value.Free; end;
  end;
begin
  Response := Client.DownloadDocumentThumbnail('doc');
  try
    Check(Response.Body = 'image', 'Unconditional thumbnail');
    Tag := Response.Header('ETag');
    Modified := Response.Header('Last-Modified');
  finally Response.Free; end;
  CheckUnchanged(Client.DownloadDocumentThumbnail('doc', nil, Tag));
  CheckUnchanged(Client.DownloadDocumentThumbnailAsSigner('doc', 'reader', nil, '', Modified));
  CheckUnchanged(Client.DownloadDocumentPage('doc', 'page', nil, '', Modified));
  CheckUnchanged(Client.DownloadDocumentPageAsSigner('doc', 'page', 'reader', nil, Tag));
  Response := Client.DownloadDocumentPage('doc', 'page', nil, '"old"');
  try Check((Response.StatusCode = 200) and (Response.Body = 'image'), 'Changed page');
  finally Response.Free; end;
  Query := TStringList.Create;
  try
    Query.Add('artifact=certificated');
    Response := Client.DownloadDocumentPage('doc', 'page', Query);
    try Check((Response.Body = 'signed') and (Response.Header('Cache-Control') = 'no-store'), 'Signed page');
    finally Response.Free; end;
  finally Query.Free; end;
end;

procedure TestParticipants(Client: TAssinafyClient);
const
  Reviewer = 'review + code';
var
  Response: TAssinafyResponse;
  Body: TJSONObject;
  Attempt: Integer;
begin
  Body := JSONObj(['method', 'virtual', 'allow_handoff', True,
    'signers', JSONArr([JSONObj(['id', 'original', 'verification_method', 'Email',
      'notification_methods', JSONArr(['Email'])])]),
    'approvers', JSONArr([JSONObj(['id', 'reviewer', 'verification_method', 'Whatsapp'])])]);
  try
    Response := Client.EstimateAssignmentCost('proposal', Body);
    try
      Check(JSONBoolean(JSONFind(Response.Data, 'has_sufficient_resources')), 'Participant estimate');
      JSONAdd(Body, 'max_total_credits', TJSONData(JSONFind(Response.Data, 'total_credits').Clone));
    finally Response.Free; end;
    JSONAdd(Body, 'require_signature_image', True);
    for Attempt := 1 to 2 do
    begin
      Response := Client.CreateAssignment('proposal', Body, 'Proposal-1');
      try Check(JSONString(JSONFind(Response.Data, 'id')) = 'assignment', 'Same assignment on replay');
      finally Response.Free; end;
    end;
  finally Body.Free; end;
  Body := JSONObj(['verification-code', '123456']);
  try Client.VerifySignerCode(Reviewer, Body).Free; finally Body.Free; end;
  Response := Client.GetSignerWorkflow(Reviewer);
  try
    Check((JSONString(JSONFind(Response.Data, 'role')) = 'approver') and
      (JSONKind(JSONFind(Response.Data, 'handoff')) = jtNull), 'Approval without handoff');
  finally Response.Free; end;
  Body := JSONObj(['scrolled_to_end', True]);
  try Client.ApproveDocument(Reviewer, Body).Free; finally Body.Free; end;
  Client.ApproveDocument('other').Free;
  try
    Client.ApproveDocument('closed').Free;
    raise Exception.Create('Closed review accepted');
  except on E: EAssinafyAPIError do Check(E.StatusCode = 409, 'Closed review conflict'); end;
  for Attempt := 1 to 2 do
  begin
    Response := Client.GetSignerWorkflow('original');
    try
      Check(JSONString(JSONFind(Response.Data, 'role')) = 'signer', 'Signer workflow');
      Body := JSONObj(['document_ids', JSONFind(Response.Data, 'handoff.document_ids').Clone,
        'full_name', 'New Signer', 'email', 'new@example.com', 'reason', 'Substituição']);
    finally Response.Free; end;
    try
      try
        Client.HandoffDocuments('original', Body).Free;
        Check(Attempt = 2, 'Stale handoff accepted');
      except on E: EAssinafyAPIError do
        Check((Attempt = 1) and (E.StatusCode = 409) and
          (Pos('Pending documents changed', E.ResponseBody) > 0), 'Handoff conflict');
      end;
    finally Body.Free; end;
  end;
  try
    Client.GetSignerWorkflow('original').Free;
    raise Exception.Create('Closed link accepted');
  except on E: EAssinafyAPIError do Check(E.StatusCode = 410, 'Closed participant link'); end;
  Body := JSONObj(['verification-code', '654321']);
  try Client.VerifySignerCode('new', Body).Free; finally Body.Free; end;
  Response := Client.GetSignerWorkflow('new');
  try Check(JSONString(JSONFind(Response.Data, 'role')) = 'signer', 'New recipient can sign');
  finally Response.Free; end;
  Body := JSONObj(['email', 'new@example.com']);
  try Client.ConfirmSignerData('proposal', 'new', Body).Free; finally Body.Free; end;
  Response := Client.AcceptTerms('new');
  try Check(JSONBoolean(JSONFind(Response.Data, 'has_accepted_terms')), 'Signer accepted terms');
  finally Response.Free; end;
  for Attempt := 1 to 2 do
  begin
    Response := Client.PreviewSignerReplacement('annex', 'previous');
    try
      Body := JSONObj(['document_ids', JSONFind(Response.Data, 'document_ids').Clone,
        'signer_id', 'selected', 'reason', 'Unavailable', 'max_total_credits', 0]);
    finally Response.Free; end;
    try
      try
        Client.ReplaceSigner('annex', 'previous', Body).Free;
        Check(Attempt = 2, 'Stale replacement accepted');
      except on E: EAssinafyAPIError do
        Check((Attempt = 1) and (E.StatusCode = 409), 'Replacement conflict');
      end;
    finally Body.Free; end;
  end;
end;

procedure TestRequiredSignature(Client: TAssinafyClient);
var
  Items: TJSONArray;
  Batch: TJSONObject;
  Query: TStringList;
  Response: TAssinafyResponse;
  Single: Boolean;
begin
  Items := nil;
  Batch := nil;
  Query := TStringList.Create;
  try
    Items := TJSONArray.Create;
    Batch := JSONObj(['document_ids', JSONArr(['proposal', 'second'])]);
    for Single := False to True do
      try
        if Single then Client.SignAssignmentItems('proposal', 'assignment', 'new', Items).Free
        else Client.SignMultipleDocuments('new', Batch).Free;
        raise Exception.Create('Signed without a required image');
      except on E: EAssinafyAPIError do
        Check((E.StatusCode = 400) and (E.ErrorCode = 'SignatureMissing'), 'Missing signature image');
      end;
    Query.Add('type=signature');
    Query.Add('reuse=false');
    Client.UploadSignatureImage('new', ParamStr(2), Query).Free;
    Response := Client.SignAssignmentItems('proposal', 'assignment', 'new', Items);
    try Check(JSONString(JSONFind(Response.Data, 'id')) = 'assignment', 'Virtual signature with image');
    finally Response.Free; end;
    Response := Client.SignMultipleDocuments('new', Batch);
    try Check((Response.Data is TJSONArray) and (TJSONArray(Response.Data).Count = 0), 'Batch after upload');
    finally Response.Free; end;
  finally Query.Free; Batch.Free; Items.Free; end;
end;

procedure TestSigningFields(Client: TAssinafyClient; const FieldID, Code: string);
var
  Response: TAssinafyResponse;
  Body: TJSONObject;
  Items: TJSONArray;
  Query: TStringList;
begin
  Body := JSONObj(['value', 'Anual']);
  try
    Response := Client.ValidateFieldValueAsSigner('account', FieldID, Body, Code);
    try Check(JSONBoolean(JSONFind(Response.Data, 'success')), 'Validate signer choice');
    finally Response.Free; end;
  finally Body.Free; end;
  Items := JSONArr([
    JSONObj(['itemId', '1', 'fieldId', FieldID, 'pageId', 'page', 'value', 'Anual']),
    JSONObj(['itemId', '2', 'fieldId', 'agree', 'pageId', 'page', 'value', True]),
    JSONObj(['itemId', '3', 'fieldId', 'count', 'pageId', 'page', 'value', 0]),
    JSONObj(['itemId', '4', 'fieldId', 'note', 'pageId', 'page', 'value', nil]),
    JSONObj(['itemId', '5', 'fieldId', 'extra', 'pageId', 'page'])]);
  try
    Query := TStringList.Create;
    try
      Query.Add('expand=require_scroll_to_end');
      Response := Client.ViewDocumentToSign(Code, Query);
      try Check(JSONBoolean(JSONFind(Response.Data, 'require_scroll_to_end')), 'Scroll required');
      finally Response.Free; end;
      try
        Client.SignAssignmentItems('document', 'assignment', Code, Items).Free;
        raise Exception.Create('Missing scroll declaration accepted');
      except
        on E: EAssinafyAPIError do
          Check((E.StatusCode = 400) and (E.ErrorCode = 'ScrollToEndRequired'), 'Scroll refusal');
      end;
      Query.Clear;
      Query.Add('scrolled_to_end=true');
      Response := Client.SignAssignmentItems('document', 'assignment', Code, Items, Query);
      try Check(JSONBoolean(JSONFind(Response.Data, 'items[0].completed')), 'Signed fields');
      finally Response.Free; end;
      Body := JSONObj(['document_ids', JSONArr(['first', 'second'])]);
      try
        Response := Client.SignMultipleDocuments(Code, Body, Query);
        try Check((Response.Data is TJSONArray) and (TJSONArray(Response.Data).Count = 0), 'Batch signing');
        finally Response.Free; end;
      finally Body.Free; end;
    finally Query.Free; end;
  finally Items.Free; end;
end;

var
  Client, TLSClient: TAssinafyClient;
  Response: TAssinafyResponse;
  Body, IdentityBody, FlowBody: TJSONObject;
  Query: TStringList;
  Transport: TAssinafyDefaultTransport;
  Request: TAssinafyRequest;
  Headers: TStringList;
  Codes: array[0..2] of string = ('redirect', 'rate-limit', 'html-error');
  Expected: array[0..2] of Integer = (302, 429, 503);
  I: Integer;
  Media, Mode, FieldID: string;
  BinaryExpected: RawByteString;
  MediaTypes: array[0..1] of string = ('image/png', 'image/jpeg');
  CompleteModes: array[0..1] of string = ('complete-chunked', 'complete-close');
  SlowModes: array[0..2] of string = ('slow-chunked', 'slow-close', 'slow-encoded');
  IdentityImages: array[0..1] of string = ('face', 'document_pdf');
begin
  Client := TAssinafyClient.Create('test-key', 'account', ParamStr(1));
  Body := JSONObj(['name', 'João 😀 & space', 'enabled', False]);
  Query := TStringList.Create;
  try
    TestWorkspace(Client, FieldID);
    TestRetention(Client);
    Query.Add('expand=awaiting_certification');
    Query.Add('status=pending_signature,certificated');
    Query.Add('method=virtual');
    Query.Add('sort=-updated_at');
    Response := Client.SearchDocuments('', Query);
    try Check(JSONBoolean(JSONFind(TJSONArray(Response.Data).Items[0], 'awaiting_certification')),
      'Certification waiting after signing');
    finally Response.Free; end;
    Query.Delete(0);
    Response := Client.ListSignerDocuments('signer', 'reader', Query);
    try Check(JSONBoolean(JSONFind(TJSONArray(Response.Data).Items[0], 'is_readable')), 'Filtered signer list');
    finally Response.Free; end;
    Query.Add('tags=a,b');
    Response := Client.SearchSignerDocumentsAsWorkspace('signer', Query);
    try Check(Response.Data is TJSONArray, 'Workspace signer search with tags');
    finally Response.Free; Query.Clear; end;
    FlowBody := JSONObj(['PlanLimitNear', False, 'PlanLimitReached', True, 'SignerEmailFailed', False]);
    try
      Response := Client.UpdateMyNotificationPreferences(FlowBody);
      try Check((TJSONObject(Response.Data).Count = 16) and
        not JSONBoolean(JSONFind(Response.Data, 'PlanLimitNear')) and
        JSONBoolean(JSONFind(Response.Data, 'PlanLimitReached')), 'Plan email preferences');
      finally Response.Free; end;
    finally FlowBody.Free; end;
    Response := Client.GetMyNotificationPreferences;
    try Check(not JSONBoolean(JSONFind(Response.Data, 'SignerEmailFailed')) and
      JSONBoolean(JSONFind(Response.Data, 'SignerWhatsappFailed')), 'Email preference preserves other channels');
    finally Response.Free; end;
    FlowBody := JSONObj(['events', JSONObj(['SignerEmailFailed', False])]);
    try Client.UpdateNotificationPolicy('', FlowBody).Free; finally FlowBody.Free; end;
    Response := Client.GetNotificationPolicy('');
    try Check(not JSONBoolean(JSONFind(Response.Data, 'events.SignerEmailFailed')) and
      JSONBoolean(JSONFind(Response.Data, 'owners_receive_all')), 'Workspace email policy merged');
    finally Response.Free; end;
    TestParticipants(Client);
    TestRequiredSignature(Client);
    TestImageDownloads(Client);
    Response := Client.GetAccount('');
    try
      Check(JSONString(JSONFind(Response.Data, 'key')) = 'test-key', 'API key reaches HTTP server');
      Check(JSONString(JSONFind(Response.Data, 'method')) = 'GET', 'GET verb reaches HTTP server');
    finally Response.Free; end;
    Client.Free;
    Client := nil;
    Client := TAssinafyClient.Create('', '', ParamStr(1));
    Client.AccessToken := 'test-bearer';
    Response := Client.GetUser;
    try
      Check(JSONString(JSONFind(Response.Data, 'authorization')) = 'Bearer test-bearer', 'Bearer reaches HTTP server');
      Check(JSONString(JSONFind(Response.Data, 'key')) = '', 'Bearer suppresses API key');
    finally Response.Free; end;
    FlowBody := JSONObj(['send_at', '2030-01-01T12:00:00Z', 'expires_at', nil, 'require_scroll_to_end', True,
      'require_signature_image', nil,
      'signers', JSONArr([JSONObj(['id', 'signer', 'sign_as', 'Witness'])])]);
    try
      Response := Client.ScheduleAssignment('document', FlowBody);
      try
        Check(JSONString(JSONFind(Response.Data, 'status')) = 'pending', 'Scheduled assignment status');
        Check(JSONKind(JSONFind(Response.Data, 'assignment_id')) = jtNull, 'Pending assignment ID is null');
      finally Response.Free; end;
    finally FlowBody.Free; end;
    FlowBody := JSONObj(['name', 'Scheduled', 'send_at', '2030-01-01T12:00:00Z',
      'require_signature_image', False,
      'signers', JSONArr([JSONObj(['id', 'signer', 'sign_as', 'Witness'])]),
      'documents', JSONArr([JSONObj(['id', 'document', 'signer_ids', JSONArr(['signer'])])])]);
    try
      Response := Client.ScheduleEnvelope('account', FlowBody);
      try Check(JSONString(JSONFind(Response.Data, 'type')) = 'envelope', 'Scheduled envelope response');
      finally Response.Free; end;
    finally FlowBody.Free; end;
    Query.Add('document_id=doc/with space');
    Response := Client.ListScheduledSends('account', Query);
    try Check((Response.Data is TJSONArray) and (TJSONArray(Response.Data).Count = 1), 'Schedule list response');
    finally Response.Free; Query.Clear; end;
    Response := Client.CancelScheduledSend('account', 'scheduled');
    try Check(JSONString(JSONFind(Response.Data, 'status')) = 'cancelled', 'Schedule cancellation response');
    finally Response.Free; end;
    Response := Client.SendScheduledSendNow('account', 'scheduled');
    try Check(JSONString(JSONFind(Response.Data, 'assignment_id')) = 'assignment', 'Immediate send result');
    finally Response.Free; end;
    FlowBody := JSONObj(['watcher_ids', JSONArr([])]);
    try Response := Client.SetDocumentWatchers('document', FlowBody); Response.Free;
    finally FlowBody.Free; end;
    Response := Client.ListDocumentWatchers('document');
    try Check((Response.Data is TJSONArray) and (TJSONArray(Response.Data).Count = 0), 'Empty watcher list');
    finally Response.Free; end;
    Response := Client.GetSignerCapacities('document');
    try Check(JSONString(JSONFind(TJSONArray(Response.Data).Items[0], 'sign_as')) = 'Witness', 'Signer capacity retained');
    finally Response.Free; end;
    Response := Client.GetDocumentNotificationHistory('document');
    try Check(JSONKind(JSONFind(TJSONArray(Response.Data).Items[0], 'notification_history')) = jtArray, 'Notification history array');
    finally Response.Free; end;
    Response := Client.EstimateEnvelopeReminderCost('account', 'envelope', 'signer');
    try Check(JSONBoolean(JSONFind(Response.Data, 'has_sufficient_credits')), 'Reminder estimate response');
    finally Response.Free; end;
    FlowBody := JSONObj(['name', 'Envelope', 'max_total_credits', 1.5, 'allow_handoff', True,
      'require_signature_image', True,
      'signers', JSONArr([JSONObj(['id', 'signer', 'embedded', True, 'sign_as', 'Witness',
        'verification_method', 'Email', 'notification_methods', JSONArr(['Email'])])]),
      'documents', JSONArr([JSONObj(['id', 'document', 'signer_ids', JSONArr(['signer'])])])]);
    try
      Response := Client.EstimateEnvelopeCost('account', FlowBody);
      try Check(JSONBoolean(JSONFind(Response.Data, 'has_sufficient_resources')), 'Envelope estimate');
      finally Response.Free; end;
      Response := Client.CreateEnvelope('account', FlowBody, 'envelope-key');
      try Check(JSONString(JSONFind(Response.Data, 'id')) = 'envelope', 'Envelope creation response');
      finally Response.Free; end;
    finally FlowBody.Free; end;
    FlowBody := JSONObj(['name', 'Renamed', 'message', nil]);
    try
      Response := Client.UpdateEnvelope('account', 'envelope', FlowBody);
      Response.Free;
    finally FlowBody.Free; end;
    Response := Client.GetEnvelope('account', 'envelope');
    try
      Check(JSONString(JSONFind(Response.Data, 'name')) = 'Renamed', 'Envelope name parsed');
      Check(JSONKind(JSONFind(Response.Data, 'message')) = jtNull, 'Envelope explicit null parsed');
    finally Response.Free; end;
    Response := Client.DownloadEnvelopeArtifacts('account', 'envelope', 'bundle');
    try
      Check((Response.Header('Content-Type') = 'application/zip') and (Response.JSON = nil), 'Envelope ZIP stays binary');
      Check((Length(Response.Body) = 6) and (Ord(Response.Body[5]) = 0) and
        (Ord(Response.Body[6]) = 255), 'Envelope ZIP bytes retained');
    finally Response.Free; end;
    Response := Client.CreateEmbedSession('document', 'assignment', 'signer');
    try Check(JSONString(JSONFind(Response.Data, 'url')) = 'https://sign.example.com/embed/session-token', 'Embed session URL preserved');
    finally Response.Free; end;
    FlowBody := JSONObj(['parent_origin', 'https://app.example.com']);
    try
      Response := Client.ExchangeEmbedSession('session-token', FlowBody);
      try Mode := JSONString(JSONFind(Response.Data, 'signer_access_code'));
      finally Response.Free; end;
    finally FlowBody.Free; end;
    Response := Client.GetDocumentAsSigner('document', Mode);
    Response.Free;
    FlowBody := JSONObj(['language', 'en']);
    try
      Response := Client.SetSignerLanguage(Mode, FlowBody);
      try Check(JSONString(JSONFind(Response.Data, 'language')) = 'en', 'Saved signer language');
      finally Response.Free; end;
    finally FlowBody.Free; end;
    Response := Client.StopAutomaticReminders(Mode);
    try Check((Response.Data is TJSONArray) and (TJSONArray(Response.Data).Count = 0), 'Signer reminder opt-out response');
    finally Response.Free; end;
    TestSigningFields(Client, FieldID, Mode);
    FlowBody := JSONObj(['method', 'virtual', 'copy_receiver_ids', JSONArr(['receiver']),
      'reminder', 'weekly', 'require_scroll_to_end', True, 'signers', JSONArr([
        JSONObj(['id', 'signer', 'sign_as', 'LegalRepresentative']),
        JSONObj(['id', 'signer', 'sign_as', 'AttorneyInFact'])])]);
    try
      try
        Client.CreateAssignment('document', FlowBody, 'Assignment-1').Free;
        raise Exception.Create('Expected pending assignment conflict');
      except on E: EAssinafyAPIError do
        Check((E.StatusCode = 409) and (E.ErrorCode = 'IdempotencyKeyInUse'), 'Pending assignment key');
      end;
      Response := Client.CreateAssignment('document', FlowBody, 'Assignment-1');
      try Check(JSONString(JSONFind(Response.Data, 'reminder')) = 'weekly', 'Assignment reminder response');
      finally Response.Free; end;
    finally FlowBody.Free; end;
    FlowBody := JSONObj(['method', 'virtual', 'max_total_credits', 0,
      'signers', JSONArr([JSONObj(['id', 'signer', 'verification_method', 'Whatsapp',
        'notification_methods', JSONArr(['Whatsapp'])])])]);
    try
      try
        Client.CreateAssignment('paid', FlowBody, 'Assignment-2').Free;
        raise Exception.Create('Expected credit ceiling conflict');
      except on E: EAssinafyAPIError do
        Check((E.StatusCode = 409) and (E.ErrorCode = 'CreditCeilingExceeded') and
          (Pos('"total_credits":1.5', E.ResponseBody) > 0), 'Updated credits preserved');
      end;
    finally FlowBody.Free; end;
    Query.Clear;
    Query.Add('unassigned_only=true');
    Response := Client.DeleteDocument('unassigned', Query);
    try Check((Response.Data is TJSONArray) and (TJSONArray(Response.Data).Count = 0), 'Conditional document deletion response');
    finally Response.Free; end;
    FlowBody := JSONObj(['team_id', 'sales']);
    try
      Response := Client.MoveTemplateToTeam('account', 'template', FlowBody);
      try Check(JSONString(JSONFind(Response.Data, 'team_id')) = 'sales', 'Template team via OAuth');
      finally Response.Free; end;
    finally FlowBody.Free; end;
    FlowBody := JSONObj(['name', 'template document', 'require_signature_image', True,
      'signers', JSONArr([JSONObj(['role_id', 'role', 'id', 'signer'])])]);
    try
      Response := Client.CreateDocumentFromTemplate('account', 'template', FlowBody, 'template-key');
      try
        Check(JSONString(JSONFind(Response.Data, 'team_id')) = 'sales', 'Document inherits template team');
        Check(JSONKind(JSONFind(Response.Data, 'assignment')) = jtNull, 'Template assignment pending');
      finally Response.Free; end;
      JSONAdd(FlowBody, 'team_id', 'other');
      try
        Client.CreateDocumentFromTemplate('account', 'template', FlowBody, 'other-key').Free;
        raise Exception.Create('Mismatched template team accepted');
      except on E: EAssinafyAPIError do Check(E.StatusCode = 400, 'Template team mismatch'); end;
    finally FlowBody.Free; end;
    Response := Client.CancelEnvelope('account', 'envelope');
    try
      Check((Response.Data is TJSONArray) and (TJSONArray(Response.Data).Count = 1), 'Envelope cancellation returns document results');
      Check(JSONString(JSONFind(TJSONArray(Response.Data).Items[0], 'id')) = 'document', 'Cancelled document ID');
      Check(JSONString(JSONFind(TJSONArray(Response.Data).Items[0], 'status')) = 'rejected_by_user', 'Cancelled document status');
      Check(JSONBoolean(JSONFind(TJSONArray(Response.Data).Items[0], 'cancelled')), 'Cancellation result flag');
    finally Response.Free; end;
    Response := Client.DeleteEnvelope('account', 'envelope');
    try Check((Response.StatusCode = 200) and (Response.Data is TJSONArray) and
      (TJSONArray(Response.Data).Count = 0), 'Envelope deletion returns an empty array');
    finally Response.Free; end;
    Response := Client.DownloadCertifiedCopy('copy token');
    try Check((Response.Header('Content-Type') = 'application/pdf') and
      (Length(Response.Body) = 15), 'Default certified-copy PDF');
    finally Response.Free; end;
    Response := Client.DownloadCertifiedCopy('copy token', True);
    try Check((Response.JSON = nil) and (Length(Response.Body) = 21) and
      (Copy(Response.Body, 16, 6) = '-pades'), 'PAdES certified-copy path and binary response');
    finally Response.Free; end;
    Response := Client.DownloadPAdESCopy(StringOfChar('a', 64));
    try Check((Response.Header('Content-Type') = 'application/pdf') and
      (Copy(Response.Body, 16, 6) = '-pades'), 'Direct PAdES download');
    finally Response.Free; end;
    Response := Client.DownloadPAdESCopy(StringOfChar('b', 64));
    try Check((Response.StatusCode = 302) and (Response.Header('Location') <> ''), 'Expired PAdES link');
    finally Response.Free; end;
    try
      Client.DownloadPAdESCopy(StringOfChar('c', 64)).Free;
      raise Exception.Create('Missing PAdES should fail');
    except
      on E: EAssinafyAPIError do
        Check((E.StatusCode = 404) and (Pos('pades', E.ResponseBody) > 0), 'Missing PAdES artifact');
    end;
    Response := Client.DownloadCertifiedCopy('expired-token');
    try
      Check(Response.StatusCode = 302, 'Documented certified-copy redirect is returned');
      Check(Pos('/trap', Response.Header('Location')) > 0, 'Redirect destination is available');
    finally Response.Free; end;
    Response := Client.RenameDocument('document', Body);
    try Check(JSONString(JSONFind(Response.Data, 'body.name')) = UTF8String('João 😀 & space'), 'PATCH Unicode JSON payload'); finally Response.Free; end;
    Query.Add('search=Ana & Joao');
    Query.Add('page=1');
    Response := Client.ListDocuments('account', Query);
    try
      Check(Pos('search=Ana%20%26%20Joao', JSONString(JSONFind(Response.Data, 'path'))) > 0, 'Wire query encoding');
      Check(Response.Header('X-Pagination-Current-Page') = '1', 'Wire pagination header');
    finally Response.Free; end;
    Query.Values['search'] := 'João';
    Response := Client.ListDocuments('account', Query);
    try Check(Pos('search=Jo%C3%A3o', JSONString(JSONFind(Response.Data, 'path'))) > 0, 'Unicode query bytes reach server'); finally Response.Free; end;
    Response := Client.GetIdentityVerificationStatus('code & private');
    try Check(JSONString(JSONFind(Response.Data, 'status')) = 'InReview', 'Identity status through HTTP'); finally Response.Free; end;
    IdentityBody := JSONObj(['consent', True]);
    try
      Response := Client.StartIdentityVerification('code & private', IdentityBody);
      try Check(JSONString(JSONFind(Response.Data, 'url')) = 'https://verify.example.com/c/session#t=private-token', 'Biometric capture URL through HTTP'); finally Response.Free; end;
    finally IdentityBody.Free; end;
    Response := Client.GetSignerIdentityReview('review-doc', 'assignment', 'signer');
    try Check(JSONString(JSONFind(Response.Data, 'status')) = 'InReview', 'Workspace identity review through HTTP'); finally Response.Free; end;
    for Mode in IdentityImages do
    begin
      Response := Client.DownloadSignerIdentityReviewImage('review-doc', 'assignment', 'signer', Mode);
      try
        Check((Length(Response.Body) = 15) and (Response.JSON = nil), 'Identity evidence binary response through HTTP');
        Check(Base64Encode(Response.Body) = 'JVBERi0A/2ZpeHR1cmUh', 'Identity evidence bytes unchanged');
      finally Response.Free; end;
    end;
    IdentityBody := JSONObj(['decision', 'Approved', 'note', nil]);
    try
      Response := Client.DecideSignerIdentityReview('review-doc', 'assignment', 'signer', IdentityBody);
      try Check(JSONString(JSONFind(Response.Data, 'status')) = 'Approved', 'Identity review decision through HTTP'); finally Response.Free; end;
    finally IdentityBody.Free; end;
    Query.Clear;
    Query.Add('url=https://app.example.com/hook?tenant=a&next=/x');
    Response := Client.DeleteWebhookEndpointByURL('account', Query);
    Response.Free;
    Response := Client.UploadDocument('account', ParamStr(2));
    try
      Check(JSONString(JSONFind(Response.Data, 'file_field')) = 'file', 'Multipart field name');
      Check(JSONInteger(JSONFind(Response.Data, 'file_size')) = 15, 'Multipart binary file size');
      Check(JSONBoolean(JSONFind(Response.Data, 'valid_file')), 'Multipart binary bytes');
      Check(JSONString(JSONFind(Response.Data, 'file_name')) = 'fixture.pdf', 'Multipart filename retained');
      Check(JSONString(JSONFind(Response.Data, 'file_media')) = 'application/pdf', 'Document part content type');
      Check(JSONFind(Response.Data, 'team_id') = nil, 'Default upload omits team');
    finally Response.Free; end;
    Response := Client.UploadDocument('account', ParamStr(2), 'application/vnd.oasis.opendocument.text', 'team+1');
    try
      Check(JSONString(JSONFind(Response.Data, 'team_id')) = 'team+1', 'Multipart team ID');
      Check(JSONString(JSONFind(Response.Data, 'file_media')) = 'application/vnd.oasis.opendocument.text', 'Office document part content type');
      Check(JSONBoolean(JSONFind(Response.Data, 'valid_file')), 'Office media type preserves upload snapshot');
    finally Response.Free; end;
    Response := Client.UploadAccountLogo('account', ParamStr(2));
    try
      Check(JSONString(JSONFind(Response.Data, 'file_field')) = 'file', 'Logo multipart field');
      Check(JSONString(JSONFind(Response.Data, 'file_media')) = 'application/octet-stream', 'Logo part content type');
      Check(JSONBoolean(JSONFind(Response.Data, 'valid_file')), 'Logo upload bytes');
    finally Response.Free; end;
    for Media in MediaTypes do
    begin
      Response := Client.UploadAccountLogo('account', ParamStr(2), Media);
      try
        Check(JSONString(JSONFind(Response.Data, 'file_media')) = Media, 'Explicit logo part content type');
        Check(JSONBoolean(JSONFind(Response.Data, 'valid_file')), 'Explicit logo type preserves binary bytes');
      finally Response.Free; end;
    end;
    Transport := TAssinafyDefaultTransport.Create;
    Headers := TStringList.Create;
    try
      Headers.Add('Expect: 100-continue');
      Request := Default(TAssinafyRequest);
      Request.Method := 'POST';
      Request.URL := ParamStr(1) + '/snapshot';
      Request.Headers := Headers;
      Request.FileName := ParamStr(2);
      Request.FileField := 'attachment';
      Request.ContentType := 'application/pdf';
      Request.TimeoutMS := 5000;
      Response := Transport.Execute(Request);
      try
        Response.ParseJSON;
        Check(Response.StatusCode = 200, 'Snapshot fixture HTTP success');
        Check(JSONString(JSONFind(Response.Data, 'file_field')) = 'attachment', 'Custom multipart field');
        Check(JSONBoolean(JSONFind(Response.Data, 'valid_file')), 'Upload retains checked bytes after source replacement');
      finally Response.Free; end;
      Request.Method := 'GET';
      Request.URL := ParamStr(1) + '/documents/no-timeout';
      Request.FileName := '';
      Request.FileField := '';
      Request.ContentType := '';
      Request.TimeoutMS := 0;
      Headers.Clear;
      Response := Transport.Execute(Request);
      try Check(Response.StatusCode = 200, 'Direct transport retains zero as unlimited timeout');
      finally Response.Free; end;
    finally Headers.Free; Transport.Free; end;
    Response := Client.UploadSignatureImage('signer-code', ParamStr(2));
    try
      Check(JSONBoolean(JSONFind(Response.Data, 'raw_file_valid')), 'Raw signature bytes');
      Check(JSONString(JSONFind(Response.Data, 'authorization')) = '', 'Signer request omits bearer');
    finally Response.Free; end;
    Response := Client.UploadSignatureImage('signer-code', ParamStr(2), nil, 'image/jpeg');
    try Check(JSONBoolean(JSONFind(Response.Data, 'raw_file_valid')), 'Raw JPEG upload bytes');
    finally Response.Free; end;
    Response := Client.DownloadDocumentArtifact('binary', 'original');
    try
      BinaryExpected := '%PDF-xxfixture!';
      BinaryExpected[6] := AnsiChar(0);
      BinaryExpected[7] := AnsiChar(255);
      Check(Response.Body = BinaryExpected, 'Binary download through native HTTP');
    finally Response.Free; end;
    for Mode in CompleteModes do
    begin
      Response := Client.GetDocument(Mode);
      try Check(Response.Body = BinaryExpected, 'Completed non-Content-Length body is preserved');
      finally Response.Free; end;
    end;
    Response := Client.GetDocument('complete-encoded');
    try
      Check(Base64Encode(Response.Body) = 'H4sIAAAAAAAC/1MNcHHTZfiflllRUlqUqggAXGVJUQ8AAAA=', 'Encoded response retains exact wire bytes');
      Check(Response.Header('Content-Encoding') = 'gzip', 'Encoded response retains encoding header');
    finally Response.Free; end;
    Response := Client.ExchangeOAuthToken(Body);
    try Check(JSONString(JSONFind(Response.Data, 'access_token')) = 'test-access', 'Flat token response through HTTP'); finally Response.Free; end;
    Response := Client.GetOAuthResourceMetadata;
    try Check(JSONString(JSONFind(Response.Data, 'resource')) = 'mock-resource', 'Metadata uses host root'); finally Response.Free; end;
    try
      Response := Client.CreateAssignment('protocol-error', Body);
      Response.Free;
      raise Exception.Create('Malformed mutation response accepted');
    except
      on E: EAssinafyProtocolError do
      begin
        Check(E.StatusCode = 201, 'Successful mutation HTTP status survives decode failure');
        Check(E.ResponseBody = '{"data":{"id":"created-id","name":"\u0000"}}', 'Raw mutation response survives response cleanup');
      end;
    end;
    for I := 0 to High(Codes) do
    begin
      try
        Response := Client.GetDocument(Codes[I]);
        Response.Free;
        raise Exception.Create('Expected HTTP error for ' + Codes[I]);
      except
        on E: EAssinafyAPIError do
        begin
          Check(E.StatusCode = Expected[I], 'Actual HTTP error status');
          if I = 1 then
            Check((E.RetryAfter = '3') and (E.RateLimitLimit = '60') and
              (E.RateLimitRemaining = '0') and (E.RateLimitReset = '3'), 'Wire rate-limit headers');
        end;
      end;
    end;
    {$IFDEF FPC}
    TLSClient := TAssinafyClient.Create('test-key', 'account', ParamStr(3));
    {$ELSE}
    TLSClient := TAssinafyClient.Create('test-key', 'account', ParamStr(6));
    {$ENDIF}
    try
      try
        Response := TLSClient.GetUser;
        Response.Free;
        raise Exception.Create('Untrusted certificate accepted');
      except on E: EAssinafyTransportError do Check(True, 'Untrusted TLS certificate rejected'); end;
    finally TLSClient.Free; end;
    TLSClient := TAssinafyClient.Create('test-key', 'account', ParamStr(3));
    try
      {$IFDEF FPC}
      TLSClient.CAFile := ParamStr(4);
      {$ELSE}
      TLSClient.CAFile := ParamStr(4);
      try
        Response := TLSClient.GetUser;
        Response.Free;
        raise Exception.Create('Unsupported CAFile was ignored');
      except on E: EAssinafyInputError do Check(True, 'Unsupported CAFile rejected'); end;
      TLSClient.CAFile := '';
      {$ENDIF}
      Response := TLSClient.GetUser;
      Response.Free;
    finally TLSClient.Free; end;
    TLSClient := TAssinafyClient.Create('test-key', 'account', ParamStr(5));
    try
      {$IFDEF FPC}TLSClient.CAFile := ParamStr(4);{$ENDIF}
      try
        Response := TLSClient.GetUser;
        Response.Free;
        raise Exception.Create('Mismatched TLS hostname accepted');
      except on E: EAssinafyTransportError do Check(True, 'Wrong TLS hostname rejected'); end;
    finally TLSClient.Free; end;
    try
      Response := Client.GetDocument('truncated-transfer');
      Response.Free;
      raise Exception.Create('Truncated transfer accepted');
    except on E: EAssinafyTransportError do Check(True, 'Truncated response rejected'); end;
    Client.TimeoutMS := 200;
    try
      Response := Client.GetDocument('slow-transfer');
      Response.Free;
      raise Exception.Create('Whole-transfer timeout was ignored');
    except
      on E: EAssinafyTransportError do
      begin
        Check(True, 'Trickling response cannot bypass total timeout');
        {$IFNDEF FPC}Check(E.Message = 'HTTP transfer exceeded TimeoutMS', 'Deadline cancellation has a stable timeout message');{$ENDIF}
      end;
    end;
    for Mode in SlowModes do
      try
        Response := Client.GetDocument(Mode);
        Response.Free;
        raise Exception.Create('Canceled transfer accepted as a complete response');
      except
        on E: EAssinafyTransportError do Check(True, 'Cancellation rejects incomplete response framing');
        on E: EAssinafyProtocolError do
        begin
          Check(E.StatusCode = 200, 'Indeterminate framing error retains HTTP status');
          Check(E.ResponseBody <> '', 'Indeterminate framing error retains partial bytes');
          Check(E.Message = 'HTTP transfer exceeded TimeoutMS; response completion is indeterminate', 'Indeterminate framing is explicit');
        end;
      end;
    WriteLn('PASS: native HTTP JSON, multipart, binary, identity verification, webhooks, authentication, errors and TLS verification');
  finally
    Query.Free;
    Body.Free;
    Client.Free;
  end;
end.

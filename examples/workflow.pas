program Workflow;

{$IFDEF FPC}{$mode objfpc}{$H+}{$ENDIF}
{$IFDEF FPC}{$codepage utf8}{$ENDIF}
{$IFNDEF FPC}{$APPTYPE CONSOLE}{$ENDIF}

uses
  {$ifdef unix}cthreads,{$endif}
  SysUtils, AssinafyJson, Assinafy, AssinafyHttp;

var
  Client: TAssinafyClient;
  Response: TAssinafyResponse;
  SignerBody, AssignmentBody: TJSONObject;
  TotalCredits: TJSONData;
  DocumentID, SignerID, BaseURL, AccountID, APIKey, AccessToken: string;
begin
  if ParamCount <> 2 then
    raise EAssinafyInputError.Create('Usage: workflow <document.pdf> <signer-email>');
  APIKey := GetEnvironmentVariable('ASSINAFY_API_KEY');
  AccessToken := GetEnvironmentVariable('ASSINAFY_ACCESS_TOKEN');
  if (APIKey <> '') and (AccessToken <> '') then
    raise EAssinafyInputError.Create('Choose API key plus workspace ID or OAuth; do not configure both');
  AccountID := '';
  if APIKey <> '' then AccountID := GetEnvironmentVariable('ASSINAFY_ACCOUNT_ID')
  else RequireValue(AccessToken, 'ASSINAFY_ACCESS_TOKEN');
  BaseURL := GetEnvironmentVariable('ASSINAFY_BASE_URL');
  if BaseURL = '' then BaseURL := AssinafySandboxURL;
  Client := TAssinafyClient.Create(APIKey, AccountID, BaseURL);
  try
    Client.TimeoutMS := 180000;
    Client.AccessToken := AccessToken;
    if AccessToken <> '' then
    begin
      Response := Client.ListMyAccounts;
      try
        if not (Response.Data is TJSONArray) or (TJSONArray(Response.Data).Count <> 1) then
          raise EAssinafyProtocolError.Create('OAuth must return its authorized workspace', Response);
        AccountID := JSONString(JSONFind(TJSONArray(Response.Data).Items[0], 'id'));
        RequireValue(AccountID, 'Authorized workspace ID');
      finally Response.Free; end;
    end;
    Response := Client.UploadDocument(AccountID, ParamStr(1));
    try DocumentID := JSONString(JSONFind(Response.Data, 'id')); finally Response.Free; end;
    RequireValue(DocumentID, 'Uploaded document ID');
    WriteLn('Document ID: ', DocumentID);
    SignerBody := JSONObj(['full_name', 'Example Signer', 'email', ParamStr(2)]);
    try
      Response := Client.CreateSigner(AccountID, SignerBody);
      try SignerID := JSONString(JSONFind(Response.Data, 'id')); finally Response.Free; end;
      RequireValue(SignerID, 'Signer ID');
    finally SignerBody.Free; end;
    AssignmentBody := JSONObj(['method', 'virtual', 'signers', JSONArr([
      JSONObj(['id', SignerID, 'verification_method', 'Email',
        'notification_methods', JSONArr(['Email'])])])]);
    try
      Response := Client.EstimateAssignmentCost(DocumentID, AssignmentBody);
      try
        if not JSONBoolean(JSONFind(Response.Data, 'has_sufficient_resources')) then
          raise EAssinafyInputError.Create('Insufficient resources to request signatures');
        TotalCredits := JSONFind(Response.Data, 'total_credits');
        if JSONKind(TotalCredits) <> jtNumber then
          raise EAssinafyProtocolError.Create('Expected a numeric credit estimate', Response);
        WriteLn('Estimated credits: ', JSONText(TotalCredits));
        JSONAdd(AssignmentBody, 'max_total_credits', TJSONData(TotalCredits.Clone));
      finally Response.Free; end;
      Response := Client.CreateAssignment(DocumentID, AssignmentBody, DocumentID);
      try WriteLn('Assignment ID: ', JSONString(JSONFind(Response.Data, 'id'))); finally Response.Free; end;
    finally AssignmentBody.Free; end;
  finally Client.Free; end;
end.

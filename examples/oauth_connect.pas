program OAuthConnect;

{$IFDEF FPC}{$mode objfpc}{$H+}{$ENDIF}
{$IFDEF FPC}{$codepage utf8}{$ENDIF}
{$IFNDEF FPC}{$APPTYPE CONSOLE}{$ENDIF}

uses
  {$ifdef unix}cthreads,{$endif}
  Classes, SysUtils, AssinafyJson, Assinafy, AssinafyHttp, AssinafyOAuth;

var
  Config: TAssinafyOAuthConfig;
  PKCE: TAssinafyPKCE;
  State, BaseURL, Line, Code: string;
  Callback: TStringList;
  Client: TAssinafyClient;
  Response: TAssinafyResponse;
begin
  Config.ClientID := GetEnvironmentVariable('ASSINAFY_CLIENT_ID');
  Config.ClientSecret := GetEnvironmentVariable('ASSINAFY_CLIENT_SECRET');
  Config.RedirectURI := GetEnvironmentVariable('ASSINAFY_REDIRECT_URI');
  Config.Issuer := GetEnvironmentVariable('ASSINAFY_OAUTH_ISSUER');
  Config.Resource := GetEnvironmentVariable('ASSINAFY_OAUTH_RESOURCE');
  Config.Scopes := 'account:read documents:read offline_access';
  BaseURL := GetEnvironmentVariable('ASSINAFY_BASE_URL');
  if BaseURL = '' then BaseURL := AssinafySandboxURL;
  if Config.Issuer = '' then
  begin
    if BaseURL = AssinafySandboxURL then Config.Issuer := 'https://auth-sandbox.assinafy.com.br'
    else Config.Issuer := AssinafyOAuthIssuer;
  end;
  PKCE := GeneratePKCE;
  State := GenerateState;
  WriteLn('Open this URL in your browser:');
  WriteLn(AuthorizationURL(Config, State, PKCE.Verifier));
  WriteLn('Return with the decoded callback values from your registered HTTPS endpoint.');
  Client := TAssinafyClient.Create('', '', BaseURL);
  try
    Callback := TStringList.Create;
    try
      Write('state: '); ReadLn(Line); Callback.Values['state'] := Line;
      Write('iss: '); ReadLn(Line); Callback.Values['iss'] := Line;
      Write('code: '); ReadLn(Line); Callback.Values['code'] := Line;
      Code := ValidateOAuthCallback(Callback, State, Config.Issuer);
    finally Callback.Free; end;
    Response := ExchangeCode(Client, Config, Code, PKCE.Verifier);
    try
      Client.AccessToken := JSONString(JSONFind(Response.Data, 'access_token'));
      WriteLn('Connected. Returned scope: ', JSONGet(TJSONObject(Response.Data), 'scope', ''));
    finally Response.Free; end;
    Response := Client.ListMyAccounts;
    try
      if not (Response.Data is TJSONArray) or (TJSONArray(Response.Data).Count <> 1) then
        raise EAssinafyProtocolError.Create('OAuth must return its authorized workspace', Response);
      WriteLn('Workspace ID: ', JSONString(JSONFind(TJSONArray(Response.Data).Items[0], 'id')));
    finally Response.Free; end;
  finally Client.Free; end;
end.

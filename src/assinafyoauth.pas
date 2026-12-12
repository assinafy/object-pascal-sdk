unit AssinafyOAuth;

{$IFDEF FPC}{$mode objfpc}{$H+}{$ENDIF}
{$B-}

interface

uses
  Classes, Assinafy, AssinafyHttp;

const
  AssinafyOAuthIssuer = 'https://auth.assinafy.com.br';
  AssinafyOAuthResource = 'https://api.assinafy.com.br';

type
  TAssinafyPKCE = record
    Verifier: string;
    Challenge: string;
  end;

  TAssinafyOAuthConfig = record
    ClientID: string;
    ClientSecret: string;
    RedirectURI: string;
    Scopes: string;
    Issuer: string;
    Resource: string;
  end;

function GeneratePKCE: TAssinafyPKCE;
function GenerateState: string;
function PKCEChallenge(const Verifier: string): string;
function AuthorizationURL(const Config: TAssinafyOAuthConfig;
  const State, Verifier: string; const Nonce: string = ''): string;
function ValidateOAuthCallback(Query: TStrings; const ExpectedState: string;
  const ExpectedIssuer: string = AssinafyOAuthIssuer): string;
function ExchangeCode(Client: TAssinafyClient; const Config: TAssinafyOAuthConfig;
  const Code, Verifier: string): TAssinafyResponse;
function RefreshToken(Client: TAssinafyClient; const Config: TAssinafyOAuthConfig;
  const Token: string): TAssinafyResponse;
function RevokeToken(Client: TAssinafyClient; const Config: TAssinafyOAuthConfig;
  const Token: string; const TokenTypeHint: string = ''): TAssinafyResponse;

implementation

uses
  SysUtils, AssinafyJson, AssinafyURI, AssinafyCrypto;

procedure RequireHTTPS(const Value, Name: string);
var
  URI: TAssinafyURI;
begin
  RequireValue(Value, Name);
  URI := ParseAssinafyURI(Value);
  if (LowerCase(URI.Protocol) <> 'https') or (URI.Host = '') or
    (URI.UserName <> '') or (URI.Password <> '') or (URI.Bookmark <> '') then
    raise EAssinafyInputError.Create(Name + ' requires HTTPS without credentials or a fragment');
end;

function NormalizeIssuer(const Value: string): string;
begin
  Result := TrimURLTrailingSlash(Value);
  if Result = '' then Result := AssinafyOAuthIssuer;
  RequireHTTPS(Result, 'Issuer');
  if ParseAssinafyURI(Result).Params <> '' then
    raise EAssinafyInputError.Create('Issuer cannot contain a query');
end;

function PKCEChallenge(const Verifier: string): string;
var
  C: Char;
begin
  if (Length(Verifier) < 43) or (Length(Verifier) > 128) then
    raise EAssinafyInputError.Create('PKCE verifier must contain 43 to 128 characters');
  for C in Verifier do
    if not CharInSet(C, ['A'..'Z', 'a'..'z', '0'..'9', '-', '.', '_', '~']) then
      raise EAssinafyInputError.Create('PKCE verifier contains an invalid character');
  Result := Base64URL(SHA256(UTF8Encode(Verifier)));
end;

function GeneratePKCE: TAssinafyPKCE;
begin
  Result.Verifier := Base64URL(SecureRandom(32));
  Result.Challenge := PKCEChallenge(Result.Verifier);
end;

function GenerateState: string;
begin
  Result := Base64URL(SecureRandom(32));
end;

function AuthorizationURL(const Config: TAssinafyOAuthConfig;
  const State, Verifier, Nonce: string): string;
var
  Params: TStringList;
  Issuer: string;
begin
  RequireValue(Config.ClientID, 'Client ID');
  RequireHTTPS(Config.RedirectURI, 'Redirect URI');
  RequireValue(Config.Scopes, 'Scopes');
  RequireValue(State, 'State');
  Issuer := NormalizeIssuer(Config.Issuer);
  Params := TStringList.Create;
  try
    Params.Values['response_type'] := 'code';
    Params.Values['client_id'] := Config.ClientID;
    Params.Values['redirect_uri'] := Config.RedirectURI;
    Params.Values['scope'] := Config.Scopes;
    Params.Values['state'] := State;
    Params.Values['code_challenge'] := PKCEChallenge(Verifier);
    Params.Values['code_challenge_method'] := 'S256';
    if Config.Resource <> '' then
    begin
      RequireHTTPS(Config.Resource, 'Resource');
      Params.Values['resource'] := Config.Resource;
    end;
    if Nonce <> '' then Params.Values['nonce'] := Nonce;
    Result := Issuer + '/oauth/authorize?' + EncodeQuery(Params);
  finally
    Params.Free;
  end;
end;

{$IFNDEF FPC}
function StateBytes(const Value: string): RawByteString;
begin
  Result := '';
  SetLength(Result, Length(Value) * SizeOf(Char));
  if Result <> '' then Move(Value[1], Result[1], Length(Result));
end;
{$ENDIF}

function ValidateOAuthCallback(Query: TStrings; const ExpectedState, ExpectedIssuer: string): string;
var
  I: Integer;
  Seen: TStringList;
  Key, Issuer: string;
begin
  RequireValue(ExpectedState, 'Expected state');
  Issuer := NormalizeIssuer(ExpectedIssuer);
  if Query = nil then raise EAssinafyInputError.Create('OAuth callback parameters are required');
  Seen := TStringList.Create;
  Seen.CaseSensitive := True;
  try
    for I := 0 to Query.Count - 1 do
    begin
      Key := Query.Names[I];
      if Seen.IndexOfName(Key) >= 0 then
        raise EAssinafyInputError.Create('OAuth callback contains duplicate parameters');
      RequireValue(Key, 'OAuth callback parameter name');
      Seen.Add(Query[I]);
    end;
    {$IFDEF FPC}
    if not ConstantTimeEqual(Seen.Values['state'], ExpectedState) then
    {$ELSE}
    if not ConstantTimeEqual(StateBytes(Seen.Values['state']), StateBytes(ExpectedState)) then
    {$ENDIF}
      raise EAssinafyInputError.Create('OAuth callback state does not match');
    if Seen.Values['iss'] <> Issuer then
      raise EAssinafyInputError.Create('OAuth callback issuer does not match');
    if (Seen.IndexOfName('code') >= 0) = (Seen.IndexOfName('error') >= 0) then
      raise EAssinafyInputError.Create('OAuth callback requires exactly one code or error');
    if Seen.IndexOfName('error') >= 0 then
      raise EAssinafyInputError.Create('OAuth authorization failed: ' + Seen.Values['error']);
    Result := Seen.Values['code'];
    RequireValue(Result, 'Authorization code');
  finally
    Seen.Free;
  end;
end;

procedure ValidateTokenResponse(Response: TAssinafyResponse; RequireRefresh: Boolean);
var
  Obj: TJSONObject;
  Value: TJSONData;
  function ValidToken(const Name: string): Boolean;
  var Field: TJSONData; Token: UTF8String; C: AnsiChar;
  begin
    Field := JSONFind(Obj, Name);
    if JSONKind(Field) <> jtString then Exit(False);
    Token := JSONString(Field);
    for C in Token do
      if (Ord(C) <= 32) or (Ord(C) = 127) then Exit(False);
    Result := Token <> '';
  end;
begin
  if not (Response.JSON is TJSONObject) then
    raise EAssinafyProtocolError.Create('OAuth token response must be an object', Response);
  Obj := TJSONObject(Response.JSON);
  if not ValidToken('access_token') then
    raise EAssinafyProtocolError.Create('OAuth response is missing an access token', Response);
  Value := JSONFind(Obj, 'token_type');
  if (Value = nil) or (JSONKind(Value) <> jtString) or not SameText(JSONString(Value), 'Bearer') then
    raise EAssinafyProtocolError.Create('OAuth token type must be Bearer', Response);
  if RequireRefresh and not ValidToken('refresh_token') then
    raise EAssinafyProtocolError.Create('OAuth refresh response is missing its replacement refresh token', Response);
end;

function ClientBody(const Config: TAssinafyOAuthConfig): TJSONObject;
begin
  RequireValue(Config.ClientID, 'Client ID');
  Result := JSONObj(['client_id', Config.ClientID]);
  if Config.ClientSecret <> '' then JSONAdd(Result, 'client_secret', Config.ClientSecret);
end;

function TokenBody(const Config: TAssinafyOAuthConfig): TJSONObject;
begin
  Result := ClientBody(Config);
  if Config.Resource <> '' then JSONAdd(Result, 'resource', Config.Resource);
end;

procedure ValidateEnvironment(Client: TAssinafyClient; const Config: TAssinafyOAuthConfig);
var
  API, Resource, IssuerURI: TAssinafyURI;
  APIEnvironment, IssuerEnvironment: Integer;
  function Environment(const Host: string): Integer;
  var Normalized: string;
  begin
    Normalized := LowerCase(Host);
    if (Normalized <> '') and (Normalized[Length(Normalized)] = '.') then
      Delete(Normalized, Length(Normalized), 1);
    if (Normalized = 'api.assinafy.com.br') or (Normalized = 'auth.assinafy.com.br') then Exit(1);
    if (Normalized = 'sandbox.assinafy.com.br') or (Normalized = 'auth-sandbox.assinafy.com.br') then Exit(2);
    if Copy(Normalized, Length(Normalized) - Length('.stage.assinafy.com.br') + 1, MaxInt) =
      '.stage.assinafy.com.br' then Exit(3);
    Result := 0;
  end;
begin
  if Client = nil then raise EAssinafyInputError.Create('Client is required');
  API := ParseAssinafyURI(Client.BaseURL);
  if Config.Resource <> '' then
  begin
    RequireHTTPS(Config.Resource, 'Resource');
    Resource := ParseAssinafyURI(Config.Resource);
    if API.Port = 0 then
      if SameText(API.Protocol, 'https') then API.Port := 443 else API.Port := 80;
    if Resource.Port = 0 then Resource.Port := 443;
    if not SameText(API.Protocol, Resource.Protocol) or not SameText(API.Host, Resource.Host) or
      (API.Port <> Resource.Port) then
      raise EAssinafyInputError.Create('OAuth resource must match the API origin');
  end;
  IssuerURI := ParseAssinafyURI(NormalizeIssuer(Config.Issuer));
  APIEnvironment := Environment(API.Host);
  IssuerEnvironment := Environment(IssuerURI.Host);
  if (APIEnvironment <> 0) and (IssuerEnvironment <> 0) and
    (APIEnvironment <> IssuerEnvironment) then
    raise EAssinafyInputError.Create('OAuth issuer and API must use the same environment');
end;

function RequestToken(Client: TAssinafyClient; Body: TJSONObject;
  RequireRefresh: Boolean): TAssinafyResponse;
begin
  Result := Client.ExchangeOAuthToken(Body);
  try
    ValidateTokenResponse(Result, RequireRefresh);
  except
    Result.Free;
    raise;
  end;
end;

function ExchangeCode(Client: TAssinafyClient; const Config: TAssinafyOAuthConfig;
  const Code, Verifier: string): TAssinafyResponse;
var
  Body: TJSONObject;
begin
  ValidateEnvironment(Client, Config);
  RequireValue(Code, 'Authorization code');
  RequireHTTPS(Config.RedirectURI, 'Redirect URI');
  PKCEChallenge(Verifier);
  Body := TokenBody(Config);
  try
    JSONAdd(Body, 'grant_type', 'authorization_code');
    JSONAdd(Body, 'code', Code);
    JSONAdd(Body, 'code_verifier', Verifier);
    JSONAdd(Body, 'redirect_uri', Config.RedirectURI);
    Result := RequestToken(Client, Body, False);
  finally
    Body.Free;
  end;
end;

function RefreshToken(Client: TAssinafyClient; const Config: TAssinafyOAuthConfig;
  const Token: string): TAssinafyResponse;
var
  Body: TJSONObject;
begin
  ValidateEnvironment(Client, Config);
  RequireValue(Token, 'Refresh token');
  Body := TokenBody(Config);
  try
    JSONAdd(Body, 'grant_type', 'refresh_token');
    JSONAdd(Body, 'refresh_token', Token);
    Result := RequestToken(Client, Body, True);
  finally
    Body.Free;
  end;
end;

function RevokeToken(Client: TAssinafyClient; const Config: TAssinafyOAuthConfig;
  const Token, TokenTypeHint: string): TAssinafyResponse;
var
  Body: TJSONObject;
begin
  ValidateEnvironment(Client, Config);
  RequireValue(Token, 'Token');
  if (TokenTypeHint <> '') and (TokenTypeHint <> 'access_token') and (TokenTypeHint <> 'refresh_token') then
    raise EAssinafyInputError.Create('Invalid token type hint');
  Body := ClientBody(Config);
  try
    JSONAdd(Body, 'token', Token);
    if TokenTypeHint <> '' then JSONAdd(Body, 'token_type_hint', TokenTypeHint);
    Result := Client.RevokeOAuthToken(Body);
  finally
    Body.Free;
  end;
end;

end.

"""Generate Pascal resource methods and API reference from the published contract."""

import argparse
import json
import re
from pathlib import Path
from urllib.parse import quote, urlencode

ROOT = Path(__file__).resolve().parents[1]
SPEC = json.loads((ROOT / 'docs/openapi.json').read_text(encoding='utf-8'))
METHODS = {'get', 'post', 'put', 'patch', 'delete'}
# Integrations authenticate with an API key or their own OAuth2 client; sign-in, password,
# two-factor, social login and API key management stay in the Assinafy app.
EXCLUDED_TAGS = {'Authentication'}
SECURITY_MODES = {
    frozenset(): 'aaPublic',
    frozenset({'signerAccessCode'}): 'aaSigner',
    frozenset({'bearerAuth'}): 'aaBearer',
    frozenset({'bearerAuth', 'apiKeyAuth'}): 'aaAPI',
    frozenset({'signerAccessCode', 'bearerAuth', 'apiKeyAuth'}): 'aaSignerOrAPI',
}
MULTIPART_MEDIA = {'/v1/accounts/{accountId}/documents': 'application/pdf',
                   '/v1/accounts/{accountId}/logo': 'application/octet-stream'}
CERTIFICATE_METHOD_VALIDATION = {'CreateAssignment', 'EstimateAssignmentCost', 'ScheduleAssignment'}
WORKSPACE_FIRST = {'GetDocument', 'DownloadDocumentArtifact', 'ValidateFieldValue',
                   'ValidateMultipleFieldValues', 'DownloadDocumentThumbnail', 'DownloadDocumentPage'}
DIRECT_CERTIFICATE_NOTE = (
    '`DigitalCertificate` signers require `method: virtual`; certificate completion handles the '
    "signer's virtual item, while the ordinary field-signing endpoint rejects certificate signers. "
    'The SDK rejects `method: collect` before transport with '
    '`EAssinafyInputError.ErrorCode = digital_certificate_requires_virtual_method`.'
)
SDK_OPERATION_NOTES = {
    'GetSignerWorkflow': 'Check the verified participant’s role before offering approval or signing. '
    'A null `handoff` means transfer is unavailable.',
    'ApproveDocument': 'Approval records a review without a signature. If required, send '
    '`scrolled_to_end` in the JSON body after reading. To decline use [RejectAssignment](#rejectassignment).',
    'HandoffDocuments': 'Use the pending documents from [GetSignerWorkflow](#getsignerworkflow). '
    'A verified Email or Whatsapp signer may transfer once when the sender enabled `allow_handoff`. '
    'Keep the original invitation channels. On `409`, read the workflow again before confirming a new request.',
    'PreviewSignerReplacement': 'Use the pending documents in their returned order, required channels '
    'and invitation credits to prepare [ReplaceSigner](#replacesigner). A `403 PlanRestricted` '
    'means the workspace plan does not include replacement.',
    'ReplaceSigner': 'The path identifies the current signer. The body’s `signer_id` selects the new '
    'workspace contact. Use [PreviewSignerReplacement](#previewsignerreplacement) before replacing '
    'and repeat the preview on `409` before confirming any changes.',
    'ListHiddenDocuments': 'This route accepts up to 100 documents per page. Its specific limit '
    'takes precedence over the shared `per-page` schema below.',
    'ListAssignments': 'With an API key the SDK adds the configured workspace as `accountId` '
    'unless the query already specifies it. With OAuth the token selects the workspace.',
    'GetUser': 'The current user is returned as `data.user` alongside `data.accounts`. '
    "Read `JSONFind(Response.Data, 'user.id')`, falling back to `JSONFind(Response.Data, 'id')` "
    'for the flat user object. Use `ListMyAccounts` for OAuth workspace discovery.',
    'UploadDocument': 'Pass `TeamID` to send a separate `team_id` multipart field. An empty '
    'argument omits it and makes the document visible to the whole workspace.',
    'DeleteTeam': 'Omit `Query` to refuse deletion of a nonempty team. '
    "Use `Query.Add('team_id=')` only to make its contents visible to the whole workspace.",
    'CreateAssignment': DIRECT_CERTIFICATE_NOTE,
    'EstimateAssignmentCost': DIRECT_CERTIFICATE_NOTE,
    'ScheduleAssignment': DIRECT_CERTIFICATE_NOTE,
    'DownloadCertifiedCopy': 'The default downloads the certified PDF. Passing `True` as the '
    'second argument calls [DownloadPAdESCopy](#downloadpadescopy).',
    'GetOAuthUserInfo': 'Send an OAuth access token granted the `openid` scope. The API answers an '
    'API key with `403 InsufficientScope`, so the SDK requires `Client.AccessToken` and never sends the API key.',
}
OVERRIDES = {
    "Read the verified participant's role and hand-off scope": 'GetSignerWorkflow',
    'Transfer the pending documents to a new recipient once': 'HandoffDocuments',
    'Approve the current document without signing': 'ApproveDocument',
    'Preview a sender replacement and invitation credits': 'PreviewSignerReplacement',
    'Replace a pending signer with a selected workspace contact': 'ReplaceSigner',
    'Get the document retention period': 'GetDocumentRetentionPeriod',
    'Set the document retention period': 'SetDocumentRetentionPeriod',
    "Get a document's retention": 'GetDocumentRetention',
    'Keep a document': 'KeepDocument',
    'List documents hidden by retention': 'ListHiddenDocuments',
    'Restore a document hidden by retention': 'RestoreHiddenDocument',
    "Choose the signer's language": 'SetSignerLanguage',
    "Get a member's credential reach": 'GetMemberCredentialReach',
    "Set a member's credential reach": 'SetMemberCredentialReach',
    'Move everything a team holds': 'MoveTeamContents',
    'Move a document to a team': 'MoveDocumentToTeam',
    'Move an envelope to a team': 'MoveEnvelopeToTeam',
    'Move a template to a team': 'MoveTemplateToTeam',
    'Remove a team member': 'RemoveTeamMember',
    "List a document's watchers": 'ListDocumentWatchers',
    "Set a document's watchers": 'SetDocumentWatchers',
    'Get notification history with delivery times': 'GetDocumentNotificationHistory',
    'Schedule an assignment': 'ScheduleAssignment',
    'Schedule an envelope': 'ScheduleEnvelope',
    'Cancel a scheduled send': 'CancelScheduledSend',
    'Send a scheduled send now': 'SendScheduledSendNow',
    'Exchange a code, refresh token, or subject token for an access token': 'ExchangeOAuthToken',
    'Revoke a token': 'RevokeOAuthToken',
    'OpenID Connect userinfo': 'GetOAuthUserInfo',
    'OAuth 2.0 protected resource metadata': 'GetOAuthResourceMetadata',
    'Upload and create document': 'UploadDocument',
    'Upload account logo': 'UploadAccountLogo',
    'Upload signature image': 'UploadSignatureImage',
    'Get the authenticated user': 'GetUser',
    'Account document KPIs': 'GetAccountStats',
    'My cross-account document KPIs': 'GetUserStats',
    "Get signer's document": 'GetSignerDocument',
    "List signer's documents": 'ListSignerDocuments',
    "Search signer's documents": 'SearchSignerDocuments',
    'Download the document to sign': 'DownloadSignerDocumentArtifact',
    'Create an embed session': 'CreateEmbedSession',
    'Exchange an embed session': 'ExchangeEmbedSession',
    'Take document out of envelope': 'RemoveDocumentFromEnvelope',
    'Get the workspace notification policy': 'GetNotificationPolicy',
    'Update the workspace notification policy': 'UpdateNotificationPolicy',
    'Get my push notification preferences': 'GetPushPreferences',
    'Update my push notification preferences': 'UpdatePushPreferences',
    'Workspace brand for the signing page': 'GetSigningTheme',
    'Workspace logo for the signing page': 'GetSigningLogo',
    'Send the certified copy again': 'SendCertifiedCopy',
    'Download the certified copy from a sent link': 'DownloadCertifiedCopy',
    'Download the PAdES version from a sent link': 'DownloadPAdESCopy',
    'Send the certified copy again from an expired link': 'ResendCertifiedCopy',
    'Send a test delivery': 'SendWebhookTestDelivery',
    'Identity document verification status': 'GetIdentityVerificationStatus',
    'Start identity document verification': 'StartIdentityVerification',
    'Signer identity review': 'GetSignerIdentityReview',
    'Signer identity review image': 'DownloadSignerIdentityReviewImage',
    "Get a document's contract terms": 'GetDocumentContract',
    "Set a document's contract terms": 'SetDocumentContract',
    'List the contracts related to a document': 'ListRelatedDocumentContracts',
    'Renew a contract': 'RenewDocumentContract',
    'Terminate a contract': 'TerminateDocumentContract',
}


def resolve(value):
    while isinstance(value, dict) and '$ref' in value:
        reference = value['$ref']
        siblings = {key: item for key, item in value.items() if key != '$ref'}
        if not reference.startswith('#/'):
            raise ValueError(f'External reference: {reference}')
        value = SPEC
        for part in reference[2:].split('/'):
            value = value[part.replace('~1', '/').replace('~0', '~')]
        value = value | siblings
    return value


def method_name(summary):
    if summary in OVERRIDES:
        return OVERRIDES[summary]
    summary = re.sub(r'\([^)]*\)', '', summary)
    return ''.join(word[:1].upper() + word[1:] for word in re.findall(r'[A-Za-z0-9]+', summary))


def operations():
    names = set()
    for path, item in SPEC['paths'].items():
        for verb, operation in item.items():
            if verb not in METHODS or EXCLUDED_TAGS & set(operation.get('tags', [])):
                continue
            name = method_name(operation['summary'])
            if name.lower() in names:
                raise ValueError(f'Duplicate Pascal method: {name}')
            names.add(name.lower())
            parameters = list({(x['in'], x['name']): x for x in map(resolve,
                              item.get('parameters', []) + operation.get('parameters', []))}.values())
            for parameter in parameters:
                if parameter['in'] not in {'path', 'query'} and not (
                        parameter['in'] == 'header' and parameter['name'] == 'Idempotency-Key'):
                    raise ValueError(f'Unsupported parameter: {parameter["name"]}')
            idempotency = any(x['in'] == 'header' for x in parameters)
            path_names = re.findall(r'\{([^}]+)\}', path)
            if set(path_names) != {x['name'] for x in parameters if x['in'] == 'path'}:
                raise ValueError(f'Path parameters do not match URI: {path}')
            paths = [x[:1].upper() + x[1:] for x in path_names]
            security = operation.get('security', SPEC.get('security', []))
            schemes = set()
            for alternative in security:
                if len(alternative) > 1:
                    raise ValueError(f'Unsupported combined security: {path}')
                for scheme in alternative:
                    if scheme not in {'signerAccessCode', 'bearerAuth', 'apiKeyAuth', 'oauth2'}:
                        raise ValueError(f'Unsupported security scheme: {scheme}')
                    if scheme not in SPEC['components']['securitySchemes']:
                        raise ValueError(f'Undefined security scheme: {scheme}')
                    schemes.add('bearerAuth' if scheme == 'oauth2' else scheme)
            if any(not alternative for alternative in security):
                schemes.clear()
            if frozenset(schemes) not in SECURITY_MODES:
                raise ValueError(f'Unsupported security alternatives: {path}')
            auth = SECURITY_MODES[frozenset(schemes)]
            signer = auth in {'aaSigner', 'aaSignerOrAPI'}
            api = auth in {'aaAPI', 'aaBearer', 'aaSignerOrAPI'}
            body_spec = resolve(operation.get('requestBody', {}))
            content = body_spec.get('content', {})
            binary_media = bool(content) and all(
                resolve(item.get('schema', {})).get('format') == 'binary'
                for item in content.values())
            if len(content) > 1 and not binary_media and set(content) != {'application/json', 'application/x-www-form-urlencoded'}:
                raise ValueError(f'Unsupported request media alternatives: {path}')
            file_field, media_type = '', ''
            custom_media = False
            team_upload = False
            if 'multipart/form-data' in content:
                multipart = content['multipart/form-data']
                schema = resolve(multipart['schema'])
                properties = schema.get('properties', {}).copy()
                if path == '/v1/accounts/{accountId}/documents' and 'team_id' in properties:
                    if 'team_id' in schema.get('required', []) or resolve(properties.pop('team_id')).get('type') != 'string':
                        raise ValueError(f'Expected optional string team_id: {path}')
                    team_upload = True
                if len(properties) != 1:
                    raise ValueError(f'Unsupported multipart fields: {path}')
                file_field, file_schema = next(iter(properties.items()))
                if resolve(file_schema).get('format') != 'binary':
                    raise ValueError(f'Multipart field must be binary: {path}')
                media_type = multipart.get('encoding', {}).get(file_field, {}).get('contentType', '')
                media_type = media_type or resolve(file_schema).get('contentMediaType', '')
                custom_media = not media_type and path in MULTIPART_MEDIA
                media_type = media_type or MULTIPART_MEDIA.get(path, '')
                if not media_type or ',' in media_type:
                    raise ValueError(f'Explicit multipart content type required: {path}')
            elif content and 'application/json' not in content:
                if len(content) != 1 and not binary_media:
                    raise ValueError(f'Unsupported request media: {path}')
                media_type = next(iter(content))
                custom_media = len(content) > 1
                if resolve(content[media_type].get('schema', {})).get('format') != 'binary':
                    raise ValueError(f'Unsupported request body: {path}')
            is_file = bool(media_type)
            has_body = 'application/json' in content
            if has_body:
                media_type = 'application/json'
            has_query = any(x['in'] == 'query' for x in parameters)
            conditional = '304' in operation.get('responses', {})
            args = [('A' + x if x == 'AccountId' else x, 'string', None) for x in paths]
            if signer and not api:
                args.append(('SignerAccessCode', 'string', None))
            if is_file:
                args.append(('FileName', 'string', None))
            if has_body:
                default = None if body_spec.get('required') else 'nil'
                args.append(('Body', 'TJSONData', default))
            if signer and api:
                args.append(('SignerAccessCode', 'string', "''"))
            if has_query:
                args.append(('Query', 'TStrings', 'nil'))
            if custom_media:
                args.append(('ContentType', 'string', repr(media_type)))
            if team_upload:
                args.append(('TeamID', 'string', "''"))
            if idempotency:
                args.append(('IdempotencyKey', 'string', "''"))
            if conditional:
                args.extend([('IfNoneMatch', 'string', "''"), ('IfModifiedSince', 'string', "''")])
            if name == 'DownloadCertifiedCopy':
                args.append(('PAdES', 'Boolean', 'False'))
            op = {
                'name': name, 'path': path, 'verb': verb.upper(), 'op': operation,
                'parameters': parameters, 'paths': paths, 'auth': auth, 'args': args,
                'file': is_file, 'body': has_body, 'query': has_query,
                'signer': signer, 'content': content,
                'file_field': file_field, 'media_type': media_type,
                'required_body': body_spec.get('required', False),
                'custom_media': custom_media, 'team_upload': team_upload, 'workspace_of': '', 'signer_of': '',
                'idempotency': idempotency, 'redirect': '302' in operation.get('responses', {}),
                'conditional': conditional,
            }
            if signer and api and name in WORKSPACE_FIRST:
                # Preserve workspace calls when the API adds signer access to an existing route.
                yield op | {'auth': 'aaAPI', 'signer': False,
                            'args': [x for x in args if x[0] != 'SignerAccessCode']}
                variant = name + 'AsSigner'
                if variant.lower() in names:
                    raise ValueError(f'Duplicate Pascal method: {variant}')
                names.add(variant.lower())
                yield op | {'name': variant, 'auth': 'aaSigner', 'signer_of': name,
                            'args': [(n, t, None if n == 'SignerAccessCode' else d)
                                     for n, t, d in args]}
            else:
                yield op
            if signer and api and name not in WORKSPACE_FIRST:
                # Signer-code methods never fall back to workspace credentials;
                # workspace access to the same route is a separate explicit method.
                if (name + 'AsWorkspace').lower() in names:
                    raise ValueError(f'Duplicate Pascal method: {name}AsWorkspace')
                names.add((name + 'AsWorkspace').lower())
                yield op | {'name': name + 'AsWorkspace', 'auth': 'aaAPI', 'signer': False,
                            'workspace_of': name,
                            'args': [x for x in args if x[0] != 'SignerAccessCode']}


def signature(op, defaults=True):
    parts = []
    for name, kind, default in op['args']:
        part = f'{name}: {kind}'
        if kind == 'string':
            part = 'const ' + part
        if defaults and default is not None:
            part += ' = ' + default
        parts.append(part)
    return '(' + '; '.join(parts) + ')' if parts else ''


def path_expression(op):
    path = op['path'].removeprefix('/v1')
    chunks = re.split(r'(\{[^}]+\})', path)
    return ' + '.join(
        f"PathValue({'A' if x == '{accountId}' else ''}{x[1].upper() + x[2:-1]}, '{x[1].upper() + x[2:-1]}')" if x.startswith('{')
        else "'" + x + "'" for x in chunks if x
    )


def generate_methods(ops):
    declarations, implementations, checks = [], [], []
    for op in ops:
        variant = ' (workspace credentials)' if op['workspace_of'] else ' (signer credentials)' if op['signer_of'] else ''
        declarations.append(f"    // {op['verb']} {op['path']}{variant}; payloads: docs/API.md#{op['name'].lower()}")
        declarations.append(f"    function {op['name']}{signature(op)}: TAssinafyResponse;")
        impl = [f"function TAssinafyClient.{op['name']}{signature(op, False)}: TAssinafyResponse;"]
        account_query = op['name'] == 'ListAssignments'
        if account_query:
            impl += ['var Params: TStringList;', 'begin', '  Params := nil;', '  try',
                     "    if (FAPIKey <> '') and ((Query = nil) or (Query.IndexOfName('accountId') < 0)) then",
                     '    begin', '      Params := TStringList.Create;',
                     '      if Query <> nil then Params.Assign(Query);',
                     "      Params.Values['accountId'] := FAccountID;", '      Query := Params;', '    end;']
        else:
            impl.append('begin')
        if op['name'] == 'DownloadCertifiedCopy':
            impl += ['  if PAdES then', '  begin', '    Result := DownloadPAdESCopy(Token);',
                     '    Exit;', '  end;']
        if op['body'] and op['required_body']:
            impl.append("  if Body = nil then raise EAssinafyInputError.Create('Request body is required');")
        for parameter in op['parameters']:
            if parameter['in'] == 'query' and parameter.get('required'):
                name = parameter['name'].replace("'", "''")
                impl.append(f"  if Query = nil then raise EAssinafyInputError.Create('Query parameter {name} is required');")
                impl.append(f"  RequireValue(Query.Values['{name}'], 'Query parameter {name}');")
        if op['name'] in CERTIFICATE_METHOD_VALIDATION:
            impl.append('  ValidateDigitalCertificateMethod(Body);')
        if op['file']:
            impl.append("  RequireValue(FileName, 'File name');")
        if op['custom_media']:
            impl.append("  RequireValue(ContentType, 'File content type');")
            if not op['file_field']:
                allowed = ' and '.join(f"(ContentType <> '{media}')" for media in op['content'])
                impl.append(f"  if {allowed} then raise EAssinafyInputError.Create('Unsupported file content type');")
        field = "'" + op['file_field'].replace("'", "''") + "'"
        media = "'" + op['media_type'].replace("'", "''") + "'"
        request_media = 'ContentType' if op['custom_media'] else media
        indent = '    ' if account_query else '  '
        impl.append(f"{indent}Result := Call('{op['verb']}', {path_expression(op)}, {op['auth']},")
        extra = ', IdempotencyKey' if op['idempotency'] else ''
        if op['redirect'] or op['team_upload'] or op['conditional']:
            extra = (extra or ", ''") + (', True' if op['redirect'] else ', False')
        if op['team_upload'] or op['conditional']:
            extra += ', TeamID' if op['team_upload'] else ", ''"
        if op['conditional']:
            extra += ', IfNoneMatch, IfModifiedSince'
        impl.append(f"{indent}  {'Query' if op['query'] else 'nil'}, {'Body' if op['body'] else 'nil'}, {'FileName' if op['file'] else chr(39)*2}, {field}, {request_media}, {'SignerAccessCode' if op['signer'] else chr(39)*2}{extra});")
        if account_query:
            impl.append('  finally Params.Free; end;')
        impl += ['end;', '']
        implementations.extend(impl)
        args = []
        for name, kind, default in op['args']:
            if name in {'ContentType', 'IfNoneMatch', 'IfModifiedSince'} or kind == 'Boolean':
                args.append(default)
                continue
            args.append("''" if name == 'AAccountId' else "'" + name + "'" if kind == 'string' and name != 'FileName' else 'FixtureFile' if name == 'FileName' else 'TestBody' if name == 'Body' else 'TestQuery')
        call = '(' + ', '.join(args) + ')' if args else ''
        expected_path = op['path'].removeprefix('/v1')
        for key in re.findall(r'\{([^}]+)\}', expected_path):
            value = 'default-account' if key == 'accountId' else key[:1].upper() + key[1:]
            expected_path = expected_path.replace('{' + key + '}', value)
        query = {x['name']: query_value(x)
                 for x in op['parameters'] if x['in'] == 'query'}
        if query:
            checks.append('  TestQuery.Clear;')
            for key, value in query.items():
                pair = (key + '=' + value).replace("'", "''")
                checks.append(f"  TestQuery.Add('{pair}');")
        suffix = '?' + urlencode(query, quote_via=quote) if query else ''
        if op['signer']:
            suffix += ('&' if suffix else '?') + 'signer-access-code=SignerAccessCode'
        root = 'https://sandbox.assinafy.com.br' if op['path'].startswith('/.well-known') else 'https://sandbox.assinafy.com.br/v1'
        expected_auth = 'signer' if op['signer'] else 'public' if op['auth'] == 'aaPublic' else 'bearer'
        checks += [f"  Response := Client.{op['name']}{call};", '  Response.Free;', f"  Check(Fake.LastMethod = '{op['verb']}', '{op['name']} verb');", f"  Check(Fake.LastURL = '{root + expected_path + suffix}', '{op['name']} URL');", f"  Check(Fake.LastAuth = '{expected_auth}', '{op['name']} authentication');"]
        if op['body']:
            checks.append(f"  Check(Fake.LastBody = JSONText(TestBody), '{op['name']} body');")
        if op['file']:
            checks.append(f"  Check(Fake.LastFile = FixtureFile, '{op['name']} file');")
            checks.append(f"  Check(Fake.LastFileField = {field}, '{op['name']} file field');")
        if op['team_upload']:
            checks.append("  Check(Fake.LastTeamID = 'TeamID', 'UploadDocument team');")
        if op['file'] or op['body']:
            checks.append(f"  Check(Fake.LastContentType = {media}, '{op['name']} content type');")
        if op['idempotency']:
            checks.append(f"  Check(Fake.LastIdempotencyKey = 'IdempotencyKey', '{op['name']} idempotency header');")
        checks.append('')
    return {
        'src/resources.inc': '\n'.join(declarations) + '\n',
        'src/methods.inc': '\n'.join(implementations),
        'tests/operations.inc': '\n'.join(checks),
    }


def example(schema, trail=()):
    if not schema:
        return {}
    if '$ref' in schema:
        if schema['$ref'] in trail:
            return {}
        return example(resolve(schema), trail + (schema['$ref'],))
    if 'example' in schema:
        return schema['example']
    if 'const' in schema:
        return schema['const']
    if 'enum' in schema:
        return schema['enum'][0]
    if 'allOf' in schema:
        result = {}
        for part in schema['allOf']:
            value = example(part, trail)
            if isinstance(value, dict):
                result.update(value)
        return result
    for variant in ['oneOf', 'anyOf']:
        if variant in schema:
            return example(schema[variant][0], trail)
    kind = schema.get('type')
    if isinstance(kind, list):
        kind = next((x for x in kind if x != 'null'), 'null')
    if kind == 'object' or 'properties' in schema:
        return {name: example(value, trail) for name, value in schema.get('properties', {}).items()
                if not value.get('x-only_where_declared')}
    if kind == 'array':
        if not schema.get('items') or schema.get('maxItems') == 0:
            return []
        return [example(schema['items'], trail)]
    if kind in ['integer', 'number']:
        return schema.get('minimum', 1)
    if kind == 'boolean':
        return False
    if kind == 'null':
        return None
    return {'email': 'developer@example.com', 'uri': 'https://app.example.com/resource', 'date-time': '2030-01-01T12:00:00Z', 'binary': '<binary bytes>'}.get(schema.get('format'), '<string>')


def code(value, language='json'):
    text = json.dumps(value, indent=2, ensure_ascii=False) if language == 'json' else value
    return f'```{language}\n{text}\n```\n'


def query_value(parameter):
    value = parameter['example'] if 'example' in parameter else example(parameter.get('schema', {}))
    if isinstance(value, list):
        return ','.join(str(item).lower() if isinstance(item, bool) else str(item) for item in value)
    if isinstance(value, bool):
        return str(value).lower()
    return str(value)


def response_example(schema, op):
    value = example(schema)
    data = value.get('data') if isinstance(value, dict) else None
    name = op['name']
    for document in data if isinstance(data, list) else [data]:
        if not isinstance(document, dict) or document.get('resource') != 'document':
            continue
        if isinstance(data, list):
            document.pop('resource')
        if name in {'UploadDocument', 'SearchDocuments', 'RenameDocument'}:
            document.pop('assignment', None)
            if name != 'UploadDocument':
                document.pop('pages', None)
        elif name == 'CreateDocumentFromTemplate':
            document.update(status='uploaded', assignment=None)
        elif name == 'CancelDocument':
            document.update(status='rejected_by_user', is_closed=True)
        elif document.get('assignment'):
            document['status'] = 'pending_signature'
        if document['status'] != 'certificated':
            document.update(verification_code=None, verification_url=None)
        if document['status'] != 'rejected_by_signer':
            document['declined_by'] = None
        if name != 'ViewDocumentToSign':
            document.pop('require_scroll_to_end', None)
        if op['signer']:
            document.pop('team_id', None)
            document.pop('decline_reason', None)
            document['tags'] = []
            assignment = document.get('assignment')
            if isinstance(assignment, dict):
                assignment.pop('signing_urls', None)
                if name in {'GetDocumentAsSigner', 'ViewDocumentToSign', 'GetSignerDocument'}:
                    for field in ('signers', 'copy_receivers', 'summary'):
                        assignment.pop(field, None)
                elif name == 'ListSignerDocuments':
                    for signer in assignment.get('signers', []):
                        signer.update(email=None, whatsapp_phone_number=None, government_id=None,
                                      identity_verification_status=None, notification_history=[])
                        signer.pop('completed', None)
        else:
            document.pop('is_readable', None)
        if name != 'SearchDocuments':
            document.pop('awaiting_certification', None)
        if name == 'GetDocument':
            if document.get('envelope'):
                document['envelope_id'] = document['envelope']['id']
        else:
            document.pop('has_contract', None)
            document.pop('envelope_id', None)
            if name not in {'ViewDocumentToSign', 'GetSignerDocument'}:
                document.pop('envelope', None)
    return value


def payload_examples(content, op=None, status=None):
    if 'examples' in content:
        lines = []
        for name, item in content['examples'].items():
            item = resolve(item)
            lines += [f"**{item.get('summary', name)}**", '', code(item['value'])]
        return lines
    schema = content.get('schema', {})
    if 'example' in content:
        value = content['example']
    else:
        value = response_example(schema, op) if op else example(schema)
        if status and status.isdigit() and isinstance(value, dict) and isinstance(value.get('status'), int):
            if value['status'] != int(status):
                value = value | {'status': int(status), 'message': '<string>'}
    return ['**Payload shape:**', '', code(value)]


def request_examples(op, media, content):
    if 'example' in content or 'examples' in content:
        return payload_examples(content)
    if op['file']:
        if op['file_field']:
            return [f"Send the file bytes in the `{op['file_field']}` multipart part."]
        return ['Send the image bytes directly as the request body.']
    name = op['name']
    value = example(content['schema'])
    if name in {'EstimateAssignmentCost', 'ScheduleAssignment'}:
        value['signers'] = SPEC['components']['examples']['AssignmentCreateVirtualFull']['value']['signers']
        value.pop('entries', None)
    if name in {'CreateEnvelope', 'EstimateEnvelopeCost', 'ScheduleEnvelope'}:
        for document in value['documents']:
            if document['method'] == 'virtual':
                document.pop('entries', None)
    if name == 'ExchangeOAuthToken':
        bodies = [
            {key: value[key] for key in ('grant_type', 'client_id', 'code', 'redirect_uri', 'code_verifier')},
            {'grant_type': 'refresh_token', 'client_id': value['client_id'], 'refresh_token': value['refresh_token']},
        ]
    else:
        bodies = [value]
    if media == 'application/x-www-form-urlencoded':
        return ['The SDK sends JSON. The API also accepts these form-encoded fields.', '',
                *(code(urlencode(body), 'text') for body in bodies)]
    return ['**Payload shape:**', '', *(code(body) for body in bodies)]


def generate_docs(ops):
    count = len({(op['verb'], op['path']) for op in ops})
    contracts = (f'Contract: [OpenAPI](openapi.json), published at <https://api.assinafy.com.br/v1/docs>. '
                 f'The client exposes {count} operations. The Authentication group (sign-in, password, '
                 'two-factor, social login and API key management) is not exposed: integrations use '
                 'the API key or OAuth2 client created in Assinafy.')
    coverage = 'Shared request/response models are defined in [Schemas](SCHEMAS.md).'
    lines = ['# API reference', '', contracts, '', coverage, '', '## Ownership and payloads', '', 'Every call returns a caller-owned `TAssinafyResponse`; free it in `finally`. `Response.JSON` contains the entire wire response; `Response.Data` refers to the envelope’s `data`, or the entire flat OAuth response. Both are borrowed until `Response.Free`. Requests borrow `Body` and `Query`; the caller frees them. Empty account IDs use the client’s configured account. Other path parameters are required and percent-encoded.', '', '`Query` is a `TStrings` of decoded `name=value` pairs; use the exact API field names. The SDK percent-encodes names and values, preserving duplicates and empty values. Send JSON booleans, arrays, numbers and explicit nulls using `AssinafyJson` helpers or the compiler’s native JSON classes. Binary response bytes remain in `Response.Body`; use `Response.SaveToStream` to write them after a successful request.', '', 'Payload examples show the documented fields, including optional fields. They illustrate shapes; follow each schema’s `required`, `enum`, constraints and descriptions when constructing an actual request. Placeholder values and mutually exclusive variants must be replaced with valid values. `{}` denotes an open object whose fields the API does not specify.', '', '## Operations', '', '| Method | HTTP operation |', '| --- | --- |']
    lines += [f"| [{op['name']}](#{op['name'].lower()}) | `{op['verb']} {op['path']}` |" for op in ops]
    for op in ops:
        description = op['op'].get('description', op['op']['summary'])
        if op['name'] == 'GetMyNotificationPreferences':
            description = description.replace('All fifteen keys', 'All keys')
        lines += ['', f"## {op['name']}", '', code(f"function {op['name']}{signature(op)}: TAssinafyResponse;", 'pascal'), f"`{op['verb']} {op['path']}`", '', description, '']
        if op['name'] in SDK_OPERATION_NOTES:
            lines += [SDK_OPERATION_NOTES[op['name']], '']
        if op['workspace_of']:
            lines += [f"Workspace-credential form of [{op['workspace_of']}](#{op['workspace_of'].lower()}): it sends the API key or bearer token and never a signer access code.", '']
        if op['signer_of']:
            lines += [f"Signer-code form of [{op['signer_of']}](#{op['signer_of'].lower()}): workspace credentials are omitted.", '']
        if op['name'] in WORKSPACE_FIRST:
            lines += [f"For signer-code access use [{op['name']}AsSigner](#{op['name'].lower()}assigner). Existing calls keep workspace authentication.", '']
        if op['redirect']:
            lines += ['A documented `302` is returned as a response. Read `Response.Header(\'Location\')`; the SDK does not follow it or forward credentials.', '']
        if op['conditional']:
            lines += ['Pass the previous `ETag` as `IfNoneMatch` or `Last-Modified` as `IfModifiedSince` '
                      'to send `If-None-Match` or `If-Modified-Since`. Empty arguments omit the headers. '
                      'A conditional `304` returns an empty body. Respect `Cache-Control` and never store a '
                      '`no-store` render.', '']
        auth = {'aaPublic': 'Public: workspace credentials are omitted.', 'aaAPI': 'API key or bearer token.', 'aaSigner': 'Required `SignerAccessCode` as the `signer-access-code` query parameter. Workspace credentials are omitted.', 'aaSignerOrAPI': f"Required `SignerAccessCode` as the `signer-access-code` query parameter; an empty code is rejected before transport and workspace credentials are never sent. For API key or bearer token access to the same route, use [{op['name']}AsWorkspace](#{op['name'].lower()}asworkspace).", 'aaBearer': 'Required bearer access token (`Client.AccessToken`).'}[op['auth']]
        if op['auth'] in {'aaAPI', 'aaBearer'}:
            security = op['op'].get('security', SPEC.get('security', []))
            scopes = next((item['oauth2'] for item in security if 'oauth2' in item), None)
            if scopes is None:
                auth += ' No OAuth application grant is listed for this operation.'
            elif scopes:
                auth += ' Required OAuth scopes: ' + ' and '.join(f'`{scope}`' for scope in scopes) + '.'
            else:
                auth += ' No specific OAuth scope is required.'
        lines += ['**Authentication:** ' + auth, '', '**Parameters:**']
        if op['custom_media']:
            lines += ['', f"`ContentType` selects the upload media type; default `{op['media_type']}`. "
                      'It does not add a JSON field. All uploads are limited by the SDK to 25 MiB.']
        if not op['parameters']:
            lines += ['', 'No additional path or query parameters.' if op['signer'] else 'No path or query parameters.']
        for parameter in op['parameters']:
            lines += ['', f"- `{parameter['name']}` ({parameter['in']}, {'required' if parameter.get('required') else 'optional'}): {parameter.get('description', '')}", code(parameter.get('schema', {}))]
            if parameter['in'] == 'query' and 'example' in parameter:
                lines += [f"Example before encoding: `{parameter['name']}={query_value(parameter)}`."]
        if op['content']:
            for media, content in op['content'].items():
                schema = content.get('schema', {})
                lines += ['', f"**Request: `{media}` ({'required' if op['required_body'] else 'optional'})**", '', code(resolve(schema))]
                lines += request_examples(op, media, content)
        else:
            lines += ['', '**Request body:** none.']
        for status, response in op['op'].get('responses', {}).items():
            response = resolve(response)
            lines += ['', f"**Response `{status}`:** {response.get('description', '')}"]
            if status == '200' and not response.get('content'):
                lines += ['', 'The API specifies no response schema. Read the raw bytes from '
                          '`Response.Body` or the decoded JSON from `Response.JSON` when available.']
            for media, content in response.get('content', {}).items():
                schema = content.get('schema', {})
                lines += ['', f'Content type: `{media}`', '', code(schema)]
                if 'json' in media:
                    lines += payload_examples(content, op, status)
                else:
                    lines += ['Raw binary bytes; preserved without JSON decoding.']
            if response.get('headers'):
                lines += ['', '**Response headers:**', '', code(response['headers'])]
    if SPEC.get('webhooks'):
        lines += ['', '## Webhook deliveries', '',
                  'Assinafy sends these HTTP POST requests to subscribed endpoints. Verify the raw bytes with [VerifyWebhookHeaders](SDK.md#webhook-verification) before parsing, deduplicate `webhook-id`, and acknowledge with `2xx`. Headers and payload examples below come from the published contract.']
        for name, item in SPEC['webhooks'].items():
            operation = resolve(item)['post']
            lines += ['', f'### {name}', '', operation.get('description', ''), '',
                      '**Request headers:**', '', code(operation.get('parameters', []))]
            for media, content in resolve(operation['requestBody'])['content'].items():
                schema = content.get('schema', {})
                lines += ['', f'**Request: `{media}`**', '', code(schema)]
                lines += payload_examples(content)
            for status, response in operation['responses'].items():
                lines += ['', f"**Response `{status}`:** {resolve(response).get('description', '')}"]
    schemas = ['# Payload schemas', '', 'Complete shared request and response schemas from the '
               '[OpenAPI contract](openapi.json). References use the identifiers in that contract.', '']
    for name, schema in SPEC['components'].get('schemas', {}).items():
        schemas += [f'## {name}', '', code(schema), '**Payload shape:**', '', code(example(schema))]
    return {'docs/API.md': '\n'.join(lines) + '\n', 'docs/SCHEMAS.md': '\n'.join(schemas) + '\n'}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true', help='Fail if generated files differ')
    args = parser.parse_args()
    ops = list(operations())
    outputs = generate_methods(ops) | generate_docs(ops)
    outputs = {name: '\n'.join(line.rstrip() for line in content.splitlines()).rstrip() + '\n'
               for name, content in outputs.items()}
    stale = []
    for name, content in outputs.items():
        path = ROOT / name
        if args.check:
            if not path.exists() or path.read_text(encoding='utf-8') != content:
                stale.append(name)
        else:
            path.write_text(content, encoding='utf-8')
    if stale:
        raise SystemExit('Regenerate files: ' + ', '.join(stale))
    print(f"{len({(op['verb'], op['path']) for op in ops})} API operations and complete payload references verified.")


if __name__ == '__main__':
    main()

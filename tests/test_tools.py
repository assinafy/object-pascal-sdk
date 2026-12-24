"""Check contract failures independently of generated operation expectations."""

import contextlib
import copy
import importlib.util
import io
import json
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
module_spec = importlib.util.spec_from_file_location('generate', ROOT / 'scripts/generate.py')
generate = importlib.util.module_from_spec(module_spec)
module_spec.loader.exec_module(generate)


class GeneratorTests(unittest.TestCase):
    def test_document_payloads_follow_the_operation_and_participant(self):
        operations = {op['name']: op for op in generate.operations()}

        def document(name):
            op = operations[name]
            response = generate.resolve(op['op']['responses']['200'])
            schema = response['content']['application/json']['schema']
            data = generate.response_example(schema, op)['data']
            return data[0] if isinstance(data, list) else data

        self.assertNotIn('assignment', document('UploadDocument'))
        self.assertIn('pages', document('UploadDocument'))
        self.assertFalse({'pages', 'assignment'} & document('SearchDocuments').keys())
        template = document('CreateDocumentFromTemplate')
        self.assertEqual(template['status'], 'uploaded')
        self.assertIsNone(template['assignment'])
        self.assertEqual(document('CancelDocument')['status'], 'rejected_by_user')
        for name in ('GetDocument', 'UploadDocument', 'CreateDocumentFromTemplate', 'CancelDocument'):
            self.assertIsNone(document(name)['verification_url'])
            self.assertIsNone(document(name)['verification_code'])
        self.assertIsNone(document('UploadDocument')['declined_by'])
        self.assertEqual(document('GetDocument')['status'], 'pending_signature')
        self.assertEqual(document('GetDocument')['envelope_id'], document('GetDocument')['envelope']['id'])
        self.assertIn('require_scroll_to_end', document('ViewDocumentToSign'))
        self.assertNotIn('require_scroll_to_end', document('GetSignerDocument'))
        for name in ['GetDocumentAsSigner', 'GetSignerDocument', 'ViewDocumentToSign']:
            assignment = document(name)['assignment']
            self.assertIn('items', assignment)
            self.assertFalse({'signing_urls', 'signers', 'copy_receivers', 'summary'} & assignment.keys())
        listed = document('ListSignerDocuments')['assignment']
        self.assertNotIn('signing_urls', listed)
        self.assertIsNone(listed['signers'][0]['email'])
        self.assertEqual(listed['signers'][0]['notification_history'], [])
        self.assertNotIn('signing_urls', document('SearchSignerDocuments')['assignment'])
        self.assertIn('signing_urls', document('ListSignerDocumentsAsWorkspace')['assignment'])

        conditional = {'team_id', 'awaiting_certification', 'has_contract', 'envelope',
                       'envelope_id', 'is_readable'}
        for name, fields in {
            'ListDocuments': {'team_id'},
            'GetDocument': {'team_id', 'has_contract', 'envelope', 'envelope_id'},
            'GetDocumentAsSigner': set(),
            'SearchDocuments': {'team_id', 'awaiting_certification'},
            'ViewDocumentToSign': {'envelope'},
            'ListSignerDocuments': {'is_readable'},
            'ListSignerDocumentsAsWorkspace': {'team_id'},
        }.items():
            with self.subTest(operation=name):
                self.assertEqual(document(name).keys() & conditional, fields)

    def test_erased_document_example_has_no_unrelated_error_fields(self):
        response = generate.SPEC['components']['responses']['DocumentErased']
        payload = generate.example(response['content']['application/json']['schema'])
        self.assertEqual(payload['status'], 410)
        self.assertEqual(set(payload), {'status', 'data', 'message'})

    def test_empty_response_arrays_stay_empty(self):
        for path, verb in [('/v1/oauth/revoke', 'post'), ('/v1/signers/documents/sign-multiple', 'put'),
                           ('/v1/signers/documents/decline-multiple', 'put'),
                           ('/v1/documents/{documentId}/assignments/{assignmentId}/reject', 'put')]:
            with self.subTest(path=path):
                response = generate.SPEC['paths'][path][verb]['responses']['200']
                schema = response['content']['application/json']['schema']
                self.assertEqual(generate.example(schema)['data'], [])

    def test_published_payload_examples_are_in_the_reference(self):
        original = copy.deepcopy(generate.SPEC)
        operations = list(generate.operations())
        docs = generate.generate_docs(operations)['docs/API.md']
        self.assertEqual(generate.SPEC, original)
        for op in operations:
            section = docs.split('\n## ' + op['name'] + '\n', 1)[1].split('\n## ', 1)[0]
            messages = [op['op'].get('requestBody', {}), *op['op']['responses'].values()]
            for message in messages:
                for media in generate.resolve(message).get('content', {}).values():
                    if 'example' in media:
                        self.assertIn(generate.code(media['example']), section)
                    for name, item in media.get('examples', {}).items():
                        with self.subTest(operation=op['name'], example=name):
                            self.assertIn(generate.code(generate.resolve(item)['value']), section)

    def test_generated_requests_use_consistent_fields_and_wire_format(self):
        operations = {op['name']: op for op in generate.operations()}

        def bodies(name, media='application/json'):
            op = operations[name]
            lines = generate.request_examples(op, media, op['content'][media])
            return [json.loads(body) for body in re.findall(r'```json\n(.*?)\n```', '\n'.join(lines), re.S)]

        for name in ('EstimateAssignmentCost', 'ScheduleAssignment'):
            request, = bodies(name)
            self.assertNotIn('entries', request)
            for signer in request['signers']:
                self.assertTrue(signer['id'])
                self.assertEqual(signer['notification_methods'], [signer['verification_method']])
        for name in ('CreateEnvelope', 'ScheduleEnvelope', 'EstimateEnvelopeCost'):
            request, = bodies(name)
            self.assertNotIn('entries', request['documents'][0])
        exchange, refresh = bodies('ExchangeOAuthToken')
        self.assertEqual(set(exchange), {'grant_type', 'client_id', 'code', 'code_verifier', 'redirect_uri'})
        self.assertEqual(set(refresh), {'grant_type', 'client_id', 'refresh_token'})
        docs = generate.generate_docs([operations['ExchangeOAuthToken']])['docs/API.md']
        self.assertIn('grant_type=refresh_token&client_id=', docs)
        self.assertEqual(bodies('UploadSignatureImage', 'image/png'), [])

    def test_response_status_examples_match_the_operation(self):
        docs = generate.generate_docs(list(generate.operations()))['docs/API.md']
        for status, section in re.findall(r'\*\*Response `(\d+)`:\*\*(.*?)(?=\n(?:\*\*Response `|## )|\Z)', docs, re.S):
            for body in re.findall(r'```json\n(.*?)\n```', section, re.S):
                value = json.loads(body)
                if isinstance(value, dict) and isinstance(value.get('status'), int):
                    self.assertEqual(value['status'], int(status))

    def test_oauth_scopes_follow_the_workspace_operation(self):
        docs = generate.generate_docs(list(generate.operations()))['docs/API.md']
        for name, expected in {
            'ListMyAccounts': 'No specific OAuth scope',
            'GetOAuthUserInfo': 'Required OAuth scopes: `openid`',
            'GetDocument': 'Required OAuth scopes: `documents:read`',
            'GetDocumentAsSigner': 'Workspace credentials are omitted',
            'ListScheduledSends': 'Required OAuth scopes: `documents:read` and `documents:write`',
            'MoveTemplateToTeam': 'Required OAuth scopes: `templates:write`',
            'PreviewSignerReplacement': 'No OAuth application grant',
            'ReplaceSigner': 'No OAuth application grant',
            'GetSignerWorkflow': 'Required `SignerAccessCode`',
            'HandoffDocuments': 'Required `SignerAccessCode`',
            'ApproveDocument': 'Required `SignerAccessCode`',
            'RestoreHiddenDocument': 'No OAuth application grant',
            'GetAccountIdentity': 'No OAuth application grant',
        }.items():
            section = docs.split('\n## ' + name + '\n', 1)[1].split('\n## ', 1)[0]
            auth = section.split('**Authentication:** ', 1)[1].splitlines()[0]
            self.assertIn(expected, auth)
            if name == 'GetDocumentAsSigner':
                self.assertNotIn('OAuth', auth)

    def test_reference_preserves_sibling_description(self):
        value = generate.resolve({'$ref': '#/components/responses/ValidationError',
                                  'description': '`url` is missing.'})
        self.assertEqual(value['description'], '`url` is missing.')
        self.assertIn('content', value)

    def test_webhook_payloads_are_documented(self):
        docs = generate.generate_docs(list(generate.operations()))['docs/API.md']
        for name, item in generate.SPEC['webhooks'].items():
            with self.subTest(event=name):
                section = docs.split('\n### ' + name + '\n', 1)[1].split('\n### ', 1)[0]
                content = item['post']['requestBody']['content']['application/json']
                values = [content['example']] if 'example' in content else [
                    entry['value'] for entry in content['examples'].values()]
                self.assertTrue(values)
                for value in values:
                    self.assertEqual(value['event'], name)
                    self.assertIn(generate.code(value), section)

    def test_query_array_examples_use_wire_format(self):
        op = next(op for op in generate.operations() if op['name'] == 'ListContracts')
        checks = generate.generate_methods([op])['tests/operations.inc']
        self.assertIn("TestQuery.Add('status=active,expired');", checks)
        self.assertIn('status=active%2Cexpired', checks)
        self.assertIn('status=active,expired', generate.generate_docs([op])['docs/API.md'])

    def operation(self, security, **changes):
        spec = copy.deepcopy(generate.SPEC)
        operation = {'summary': 'Test operation', 'security': security, **changes}
        spec['paths'] = {'/v1/accounts/{accountId}': {
            'parameters': [{'name': 'accountId', 'in': 'path', 'required': True}],
            'get': operation,
        }}
        with patch.object(generate, 'SPEC', spec):
            return next(iter(generate.operations()))

    def test_authentication_modes(self):
        cases = [([], 'aaPublic'), ([{}], 'aaPublic'),
                 ([{'signerAccessCode': []}], 'aaSigner'),
                 ([{'bearerAuth': []}], 'aaBearer'),
                 ([{'oauth2': ['documents:read']}], 'aaBearer'),
                 ([{'bearerAuth': []}, {'apiKeyAuth': []}], 'aaAPI'),
                 ([{'signerAccessCode': []}, {'bearerAuth': []}, {'apiKeyAuth': []}],
                  'aaSignerOrAPI')]
        for security, expected in cases:
            with self.subTest(security=security):
                self.assertEqual(self.operation(security)['auth'], expected)

    def test_signer_or_workspace_routes_get_separate_workspace_method(self):
        spec = copy.deepcopy(generate.SPEC)
        spec['paths'] = {'/v1/signers/{signerId}/documents': {
            'parameters': [{'name': 'signerId', 'in': 'path', 'required': True}],
            'get': {'summary': 'Test operation', 'security': [
                {'signerAccessCode': []}, {'bearerAuth': []}, {'apiKeyAuth': []}]},
        }}
        with patch.object(generate, 'SPEC', spec):
            signer, workspace = generate.operations()
        self.assertEqual((signer['auth'], workspace['auth']), ('aaSignerOrAPI', 'aaAPI'))
        self.assertEqual(workspace['name'], 'TestOperationAsWorkspace')
        self.assertIn('SignerAccessCode', [x[0] for x in signer['args']])
        self.assertNotIn('SignerAccessCode', [x[0] for x in workspace['args']])

    def test_unknown_or_combined_security_is_rejected(self):
        for security in [[{'signer_access_code': []}],
                         [{'apiKeyAuth': [], 'signerAccessCode': []}]]:
            with self.subTest(security=security), self.assertRaises(ValueError):
                self.operation(security)

    def test_workspace_document_calls_keep_their_authentication(self):
        operations = {op['name']: op for op in generate.operations()}
        for name in ['GetDocument', 'DownloadDocumentArtifact', 'ValidateFieldValue',
                     'ValidateMultipleFieldValues', 'DownloadDocumentThumbnail', 'DownloadDocumentPage']:
            self.assertEqual(operations[name]['auth'], 'aaAPI')
            self.assertNotIn('SignerAccessCode', [x[0] for x in operations[name]['args']])
            signer = operations[name + 'AsSigner']
            self.assertEqual(signer['auth'], 'aaSigner')
            self.assertIn(('SignerAccessCode', 'string', None), signer['args'])
        self.assertIn('DownloadSignerDocumentArtifact', operations)

    def test_header_parameters_cannot_be_silently_dropped(self):
        with self.assertRaisesRegex(ValueError, 'Unsupported parameter'):
            self.operation([], parameters=[{'name': 'Unknown-Header', 'in': 'header'}])
        operations = {op['name']: op for op in generate.operations()}
        for name in ['CreateAssignment', 'CreateEnvelope', 'CreateDocumentFromTemplate']:
            self.assertIn(('IdempotencyKey', 'string', "''"), operations[name]['args'])

    def test_documented_redirect_is_returned_without_following(self):
        operation = next(op for op in generate.operations() if op['name'] == 'DownloadCertifiedCopy')
        self.assertTrue(operation['redirect'])
        self.assertIn(", '', True);", generate.generate_methods([operation])['src/methods.inc'])

    def test_certified_copy_has_an_optional_pades_suffix(self):
        operation = next(op for op in generate.operations() if op['name'] == 'DownloadCertifiedCopy')
        code = generate.generate_methods([operation])
        self.assertIn('PAdES: Boolean = False', code['src/resources.inc'])
        self.assertIn("PathValue(Token, 'Token')", code['src/methods.inc'])
        self.assertIn('DownloadPAdESCopy(Token)', code['src/methods.inc'])

    def test_path_parameter_must_exist_in_uri(self):
        with self.assertRaises(ValueError):
            self.operation([], parameters=[{'name': 'unexpected', 'in': 'path'}])

    def test_multipart_field_and_encoding_follow_contract(self):
        operation = self.operation([], requestBody={'required': True, 'content': {
            'multipart/form-data': {
                'schema': {'type': 'object', 'required': ['attachment'], 'properties': {
                    'attachment': {'type': 'string', 'format': 'binary'}}},
                'encoding': {'attachment': {'contentType': 'image/png'}},
            }}})
        code = generate.generate_methods([operation])['src/methods.inc']
        self.assertIn("FileName, 'attachment', 'image/png'", code)
        self.assertIn("RequireValue(FileName, 'File name')", code)
        self.assertFalse(operation['custom_media'])

    def test_logo_allows_explicit_part_media_type(self):
        operation = next(op for op in generate.operations() if op['name'] == 'UploadAccountLogo')
        code = generate.generate_methods([operation])
        self.assertIn("ContentType: string = 'application/octet-stream'", code['src/resources.inc'])
        self.assertIn("FileName, 'file', ContentType", code['src/methods.inc'])
        self.assertIn("RequireValue(ContentType, 'File content type')", code['src/methods.inc'])

    def test_document_team_is_optional_and_other_parts_are_rejected(self):
        spec = copy.deepcopy(generate.SPEC)
        schema = spec['paths']['/v1/accounts/{accountId}/documents']['post']['requestBody'][
            'content']['multipart/form-data']['schema']
        with patch.object(generate, 'SPEC', spec):
            upload = next(op for op in generate.operations() if op['name'] == 'UploadDocument')
            self.assertEqual(upload['args'][-1], ('TeamID', 'string', "''"))
            schema['required'].append('team_id')
            with self.assertRaisesRegex(ValueError, 'optional string team_id'):
                list(generate.operations())
            schema['required'].remove('team_id')
            schema['properties']['extra'] = {'type': 'string'}
            with self.assertRaisesRegex(ValueError, 'Unsupported multipart fields'):
                list(generate.operations())

    def test_request_media_alternatives_are_rejected(self):
        with self.assertRaises(ValueError):
            self.operation([], requestBody={'content': {
                'application/json': {'schema': {'type': 'object'}},
                'image/png': {'schema': {'type': 'string', 'format': 'binary'}},
            }})
        operation = self.operation([], requestBody={'content': {
            'application/json': {'schema': {'type': 'object'}},
            'application/x-www-form-urlencoded': {'schema': {'type': 'object'}},
        }})
        self.assertTrue(operation['body'])
        self.assertEqual(operation['media_type'], 'application/json')

    def test_referenced_required_body_is_checked(self):
        spec = copy.deepcopy(generate.SPEC)
        spec['components']['requestBodies'] = {'TestBody': {
            'required': True, 'content': {'application/json': {'schema': {'type': 'object'}}},
        }}
        with patch.object(generate, 'SPEC', spec):
            operation = self.operation([], requestBody={'$ref': '#/components/requestBodies/TestBody'})
        code = generate.generate_methods([operation])['src/methods.inc']
        self.assertIn("if Body = nil then raise EAssinafyInputError", code)

    def test_required_query_parameter_is_checked(self):
        operation = next(op for op in generate.operations()
                         if op['name'] == 'DeleteWebhookEndpointByURL')
        code = generate.generate_methods([operation])['src/methods.inc']
        self.assertIn("if Query = nil then raise EAssinafyInputError", code)
        self.assertIn("RequireValue(Query.Values['url'], 'Query parameter url')", code)

    def test_certificate_method_validation_is_generated(self):
        code = generate.generate_methods(list(generate.operations()))['src/methods.inc']
        self.assertEqual(code.count('ValidateDigitalCertificateMethod(Body);'), 3)

    def test_binary_media_alternatives_preserve_default_and_validate_type(self):
        operation = next(op for op in generate.operations() if op['name'] == 'UploadSignatureImage')
        code = generate.generate_methods([operation])
        self.assertIn("ContentType: string = 'image/png'", code['src/resources.inc'])
        self.assertIn("(ContentType <> 'image/png') and (ContentType <> 'image/jpeg')", code['src/methods.inc'])
        self.assertIn("FileName, '', ContentType, SignerAccessCode", code['src/methods.inc'])

    def test_account_authentication_routes_are_not_exposed(self):
        operations = {op['name']: op for op in generate.operations()}
        exposed = {(op['verb'], op['path']) for op in operations.values()}
        account = {(verb.upper(), path) for path, item in generate.SPEC['paths'].items()
                   for verb, operation in item.items()
                   if verb in generate.METHODS and 'Authentication' in operation.get('tags', [])}
        self.assertIn(('POST', '/v1/login'), account)
        self.assertNotIn('/v1/users/api-keys', generate.SPEC['paths'])
        self.assertFalse(account & exposed)
        docs = generate.generate_docs(list(operations.values()))['docs/API.md']
        for name in ['Login', 'ResetPassword', 'ListTwoFactorMethods', 'SocialLogin',
                     'GetAPIKey', 'CreateAPIKey', 'DeleteAPIKey']:
            self.assertNotIn(name, operations)
            self.assertNotIn('\n## ' + name + '\n', docs)
        for name in ['GetUser', 'ExchangeOAuthToken', 'RevokeOAuthToken', 'GetOAuthUserInfo']:
            self.assertIn(name, operations)
        self.assertEqual(operations['CancelDocument']['verb'], 'PUT')

    def test_assignment_reminder_operations_follow_contract(self):
        operations = {op['name']: op for op in generate.operations()}
        stop = operations['StopAutomaticReminders']
        self.assertEqual((stop['verb'], stop['path'], stop['auth']),
                         ('PUT', '/v1/signers/stop-reminders', 'aaSigner'))
        self.assertFalse(stop['body'])
        delete = operations['DeleteDocument']
        self.assertIn(('Query', 'TStrings', 'nil'), delete['args'])
        properties = generate.SPEC['paths']['/v1/documents/{documentId}/assignments'][
            'post']['requestBody']['content']['application/json']['schema']['properties']
        self.assertIn('copy_receiver_ids', properties)
        self.assertNotIn('copy_receivers', properties)
        self.assertEqual(properties['reminder']['enum'], ['daily', 'weekly', None])


class WorkflowTests(unittest.TestCase):
    def test_tag_release_waits_for_checks_and_has_scoped_write_access(self):
        workflow = (ROOT / '.github' / 'workflows' / 'ci.yml').read_text(encoding='utf-8')
        release = workflow.split('\n  release:\n', 1)[1]
        self.assertIn("if: startsWith(github.ref, 'refs/tags/v')", release)
        self.assertIn('needs: test', release)
        self.assertIn('contents: write', release)
        self.assertIn('GH_TOKEN: ${{ secrets.GITHUB_TOKEN }}', release)
        self.assertIn('gh release view', release)
        self.assertIn('--verify-tag --generate-notes', release)


class GateTests(unittest.TestCase):
    def setUp(self):
        self.folder = tempfile.TemporaryDirectory(prefix='assinafy-tools-')
        self.addCleanup(self.folder.cleanup)
        self.root = Path(self.folder.name)
        for name in ['src', 'docs', 'scripts', 'examples', 'delphi']:
            shutil.copytree(ROOT / name, self.root / name,
                            ignore=shutil.ignore_patterns('__pycache__'))
        for name in ['README.md', '.gitignore', '.env.example', 'VERSION', 'LICENSE']:
            shutil.copyfile(ROOT / name, self.root / name)

    def run_gate(self, script='check_contract.py'):
        return subprocess.run([sys.executable, '-O', str(self.root / 'scripts' / script)],
                              capture_output=True, text=True, check=False)

    def test_missing_operation_fails_with_optimization(self):
        path = self.root / 'src/resources.inc'
        path.write_text('\n'.join(path.read_text(encoding='utf-8').splitlines()[2:]) + '\n', encoding='utf-8')
        result = self.run_gate()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('Missing or extra API operations', result.stderr)

    def test_authentication_is_checked_independently(self):
        path = self.root / 'src/methods.inc'
        path.write_text(path.read_text(encoding='utf-8').replace("'/users/self', aaAPI", "'/users/self', aaPublic"), encoding='utf-8')
        result = self.run_gate()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('authentication', result.stderr)

    def test_ignored_binary_files_do_not_break_gate(self):
        (self.root / '.DS_Store').write_bytes(b'\xff\x00')
        (self.root / '.env').write_bytes(b'\xff\x00')
        result = self.run_gate()
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_encoded_contact_in_url_fails(self):
        (self.root / 'docs/contact.md').write_text('?email=person%40invalid.test', encoding='utf-8')
        result = self.run_gate()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('reserved email domain', result.stderr)

    def test_missing_readme_examples_fail_with_optimization(self):
        (self.root / 'README.md').write_text('No snippets.\n', encoding='utf-8')
        result = self.run_gate('check_examples.py')
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('README must include usage examples', result.stderr)


class ReadmeCompilerTests(unittest.TestCase):
    def test_delphi_uses_utf8_dpr_sources_and_preserves_compiler_arguments(self):
        loader = importlib.util.spec_from_file_location('check_examples', ROOT / 'scripts/check_examples.py')
        examples = importlib.util.module_from_spec(loader)
        loader.loader.exec_module(examples)
        with tempfile.TemporaryDirectory(prefix='assinafy-readme-') as folder:
            root = Path(folder)
            (root / 'README.md').write_text(
                "```pascal\nWriteLn('João 😀');\n```\n```sh\ntrue\n```\n", encoding='utf-8')
            calls = []

            def compiler(arguments, **kwargs):
                calls.append(arguments)
                self.assertEqual(arguments[:2], ['dcc32.exe', '-Udirectory with spaces'])
                source = Path(arguments[-1])
                self.assertEqual(source.suffix, '.dpr')
                self.assertTrue(source.read_bytes().startswith(b'\xef\xbb\xbf'))
                self.assertIn("WriteLn('João 😀')", source.read_text(encoding='utf-8-sig'))
                return SimpleNamespace(returncode=0, stdout='')

            with patch.object(examples, 'ROOT', root), patch.object(examples.subprocess, 'run', compiler), \
                    patch.object(sys, 'argv', ['check_examples.py', '--delphi', 'dcc32.exe', '-Udirectory with spaces']), \
                    contextlib.redirect_stdout(io.StringIO()):
                examples.main()
            self.assertEqual(len(calls), 1)


if __name__ == '__main__':
    unittest.main()

"""Exercise the native SDK against local HTTP and certificate-verifying HTTPS."""

import base64
import gzip
import hashlib
import json
import os
import re
import ssl
import subprocess
import sys
import tempfile
import threading
import time
from email import policy
from email.parser import BytesParser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlsplit

FILE_BYTES = b'%PDF-\x00\xfffixture!'
ENCODED_BYTES = base64.b64decode('H4sIAAAAAAAC/1MNcHHTZfiflllRUlqUqggAXGVJUQ8AAAA=')


def check(condition, message):
    if not condition:
        raise ValueError(message)


def workspace_flow():
    account = '/v1/accounts/account'
    teams = account + '/teams'
    team = teams + '/legal'
    credentials = account + '/members/member/credentials'
    identity = account + '/customer'
    original = {'id': 'legal', 'name': 'Legal', 'visibility': 'sender', 'member_ids': []}
    renamed = original | {'name': 'Legal BR'}
    added = renamed | {'member_ids': ['member']}
    reach = {'api_key': False, 'oauth_grants': [{'id': 'grant', 'workspace_wide': False}]}
    yield 'PUT', account, {'require_mfa': True}, {'id': 'account', 'require_mfa': True}
    yield 'GET', identity, None, {'name': 'Example', 'address': {'line1': None}}
    yield 'PUT', identity, {'name': 'Example BR'}, {'name': 'Example BR'}
    yield 'POST', teams, {'name': 'Legal', 'visibility': 'sender'}, original
    yield 'PUT', team, {'name': 'Legal BR'}, renamed
    yield 'GET', teams, None, [renamed]
    yield 'POST', team + '/members', {'user_ids': ['member']}, {'team': added, 'credentials': [reach]}
    yield 'GET', credentials, None, reach
    yield 'PUT', credentials, {'api_key': False, 'oauth_grants': {'grant': False}}, reach
    yield 'PUT', '/v1/documents/document/team', {'team_id': 'legal'}, {'team_id': 'legal'}
    templates = account + '/templates'
    template = {'id': 'template', 'status': 'Ready', 'team_id': 'legal'}
    yield 'PUT', templates + '/template/team', {'team_id': 'legal'}, template
    yield 'GET', templates + '?status=Ready%2CFailed&tags=a%2Cb&sort=-updated_at', None, [template]
    yield 'PUT', templates + '/template/team', {'team_id': None}, template | {'team_id': None}
    yield 'PUT', account + '/envelopes/envelope/team', {'team_id': None}, {'team_id': None}
    yield 'DELETE', team + '/members/member', None, renamed
    yield 'DELETE', team, None, (409, 'Team still has documents')
    yield 'PUT', team + '/move', {'team_id': None}, {'documents': 1, 'envelopes': 0, 'templates': 0}
    yield 'DELETE', team + '?team_id=', None, {'deleted': True}
    yield 'GET', teams, None, []
    contract = account + '/documents/document/contract'
    terms = {'end_date': '2031-01-01', 'auto_renew': False}
    yield 'PUT', contract, terms, terms | {'term': 1}
    yield 'GET', contract, None, terms | {'term': 1}
    yield 'POST', contract + '/renew', {'term': 1, 'end_date': '2032-01-01'}, {'term': 2}
    yield 'POST', contract + '/terminate', {'reason': 'Complete'}, {'status': 'terminated'}
    fields = account + '/fields'
    choice = {'name': 'Plano', 'type': 'choice', 'choices': ['Mensal', 'Anual'], 'display': 'radio'}
    yield 'POST', fields, choice, choice | {'id': 'plan'}
    yield 'PUT', fields + '/plan', {'display': None}, choice | {'id': 'plan', 'display': 'menu'}
    expiry = '/v1/documents/document/assignments/assignment/reset-expiration'
    yield 'PUT', expiry, {'expires_at': 4102444800}, {'expires_at': '2100-01-01T00:00:00Z'}
    yield 'PUT', expiry, {'expires_at': None}, {'expires_at': None}
    policy = account + '/document-retention'
    document = '/v1/documents/document/retention'
    hidden = policy + '/hidden'
    kept = {'deletes_on': None, 'kept': True}
    yield 'PUT', policy, {'period': 'P6M'}, {'period': 'P6M'}
    yield 'GET', policy, None, {'period': 'P6M'}
    yield 'GET', document, None, {'deletes_on': '2027-01-08', 'kept': False}
    yield 'PUT', document + '/keep', None, kept
    yield 'GET', document, None, kept
    yield 'PUT', policy, {'period': None}, {'period': None}
    yield 'GET', hidden + '?page=1&per-page=10', None, [
        {'id': 'old', 'name': None, 'hidden_on': '2027-01-08', 'erases_on': '2027-02-07'}]
    yield 'PUT', hidden + '/old/restore', None, kept
    yield 'GET', hidden, None, []
    yield 'PUT', hidden + '/erased/restore', None, (410, 'Document erased')
    filters = 'status=pending_signature%2Ccertificated&method=virtual&sort=-updated_at'
    yield 'GET', account + '/documents/search?expand=awaiting_certification&' + filters, None, [
        {'status': 'pending_signature', 'awaiting_certification': True}]
    signer_docs = '/v1/signers/signer/documents'
    yield 'GET', signer_docs + '?' + filters + '&signer-access-code=reader', None, [{'is_readable': True}]
    yield 'GET', signer_docs + '/search?' + filters + '&tags=a%2Cb', None, []
    preferences = {'PlanLimitNear': False, 'PlanLimitReached': True, 'SignerEmailFailed': False}
    spec = json.loads((Path(__file__).resolve().parents[1] / 'docs/openapi.json').read_text(encoding='utf-8'))
    schemas = spec['components']['schemas']
    keys = schemas['NotificationPreferences']['properties']
    settings = dict.fromkeys(keys, True) | preferences
    yield 'PUT', '/v1/users/self/notification-preferences', preferences, settings
    yield 'GET', '/v1/users/self/notification-preferences', None, settings
    events = dict.fromkeys(schemas['NotificationPolicyEvents']['properties'], True)
    events['SignerEmailFailed'] = False
    policy = {'editable': True, 'owners_receive_all': True, 'events': events}
    yield 'PUT', account + '/notification-policy', {'events': {'SignerEmailFailed': False}}, policy
    yield 'GET', account + '/notification-policy', None, policy
    assignments = '/v1/documents/proposal/assignments'
    request = {'method': 'virtual', 'allow_handoff': True,
               'signers': [{'id': 'original', 'verification_method': 'Email', 'notification_methods': ['Email']}],
               'approvers': [{'id': 'reviewer', 'verification_method': 'Whatsapp'}]}
    yield 'POST', assignments + '/estimate-cost', request, {'total_credits': 1.5, 'has_sufficient_resources': True}
    for _ in range(2):
        yield 'POST', assignments, request | {'max_total_credits': 1.5, 'require_signature_image': True}, {'id': 'assignment'}
    reviewer = '?signer-access-code=review%20%2B%20code'
    workflow = '/v1/signers/workflow'
    approve = '/v1/signers/approve'
    yield 'POST', '/v1/verify' + reviewer, {'verification-code': '123456'}, []
    yield 'GET', workflow + reviewer, None, {'role': 'approver', 'handoff': None}
    yield 'POST', approve + reviewer, {'scrolled_to_end': True}, []
    yield 'POST', approve + '?signer-access-code=other', None, []
    yield 'POST', approve + '?signer-access-code=closed', None, (409, 'Review is no longer pending')
    signer = '?signer-access-code=original'
    handoff = '/v1/signers/handoff' + signer
    recipient = {'full_name': 'New Signer', 'email': 'new@example.com', 'reason': 'Substituição'}
    yield 'GET', workflow + signer, None, {'role': 'signer', 'handoff': {'document_ids': ['proposal', 'annex']}}
    yield 'POST', handoff, recipient | {'document_ids': ['proposal', 'annex']}, (409, 'Pending documents changed')
    yield 'GET', workflow + signer, None, {'role': 'signer', 'handoff': {'document_ids': ['proposal']}}
    yield 'POST', handoff, recipient | {'document_ids': ['proposal']}, []
    yield 'GET', workflow + signer, None, (410, 'Signing link closed')
    new = '?signer-access-code=new'
    yield 'POST', '/v1/verify' + new, {'verification-code': '654321'}, []
    yield 'GET', workflow + new, None, {'role': 'signer', 'handoff': None}
    yield 'PUT', '/v1/documents/proposal/signers/confirm-data' + new, {'email': 'new@example.com'}, []
    yield 'PUT', '/v1/signers/accept-terms' + new, None, {
        'full_name': recipient['full_name'], 'email': recipient['email'], 'has_accepted_terms': True}
    replacement = '/v1/documents/annex/signers/previous/replacement'
    contact = {'signer_id': 'selected', 'reason': 'Unavailable', 'max_total_credits': 0}
    for ids, result in [(['annex', 'addendum'], (409, 'Recipient changed')), (['annex'], [])]:
        yield 'GET', replacement, None, {'document_ids': ids}
        yield 'POST', replacement, contact | {'document_ids': ids}, result
    single = assignments + '/assignment' + new
    batch = '/v1/signers/documents/sign-multiple' + new
    documents = {'document_ids': ['proposal', 'second']}
    missing = (400, 'Upload a signature', 'SignatureMissing')
    yield 'PUT', batch, documents, missing
    yield 'POST', single, [], missing
    yield 'POST', '/v1/signature?type=signature&reuse=false&signer-access-code=new', FILE_BYTES, []
    yield 'POST', single, [], {'id': 'assignment'}
    yield 'PUT', batch, documents, []


class Handler(BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'

    def log_message(self, *args):
        pass

    def dispatch(self):
        try:
            self.handle_request()
        except (ValueError, KeyError, TypeError, OSError) as error:
            self.respond(500, json.dumps({'message': str(error)}).encode())

    def handle_expect_100(self):
        if urlsplit(self.path).path == '/v1/snapshot':
            fixture = self.server.fixture
            replacement = fixture.with_suffix('.replacement')
            replacement.write_bytes(b'X' * len(FILE_BYTES))
            replacement.replace(fixture)
        return super().handle_expect_100()

    def respond(self, status, body, content_type='application/json', extra=None):
        self.send_response(status)
        self.send_header('Content-Type', content_type)
        self.send_header('Content-Length', str(len(body)))
        self.send_header('X-Pagination-Current-Page', '1')
        for name, value in (extra or {}).items():
            self.send_header(name, value)
        self.end_headers()
        self.wfile.write(body)

    def handle_request(self):
        path = urlsplit(self.path).path
        if path.endswith(('/complete-chunked', '/complete-close', '/complete-encoded',
                          '/slow-chunked', '/slow-close', '/slow-encoded')):
            self.close_connection = True
            chunked = path.endswith(('complete-chunked', 'slow-chunked'))
            encoded = path.endswith(('complete-encoded', 'slow-encoded'))
            slow = '/slow-' in path
            if slow:
                self.server.slow_requests += 1
            body = ENCODED_BYTES if encoded else FILE_BYTES
            self.send_response(200)
            self.send_header('Content-Type', 'application/octet-stream')
            if chunked:
                self.send_header('Transfer-Encoding', 'chunked')
            elif encoded:
                self.send_header('Content-Encoding', 'gzip')
                self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            try:
                for offset in range(0, len(body), 1 if slow else len(body)):
                    part = body[offset:offset + (1 if slow else len(body))]
                    if chunked:
                        self.wfile.write(f'{len(part):X}\r\n'.encode() + part + b'\r\n')
                    else:
                        self.wfile.write(part)
                    self.wfile.flush()
                    if slow:
                        time.sleep(0.06)
                if chunked:
                    self.wfile.write(b'0\r\n\r\n')
            except (BrokenPipeError, ConnectionResetError):
                pass
            return
        if path.endswith('/no-timeout'):
            time.sleep(0.3)
        if path.endswith('/truncated-transfer'):
            self.close_connection = True
            self.send_response(200)
            self.send_header('Content-Type', 'application/octet-stream')
            self.send_header('Content-Length', '20')
            self.end_headers()
            self.wfile.write(b'short')
            return
        if path.endswith('/slow-transfer'):
            self.close_connection = True
            self.server.slow_requests += 1
            self.send_response(200)
            self.send_header('Content-Type', 'application/octet-stream')
            self.send_header('Content-Length', '20')
            self.end_headers()
            try:
                for _ in range(20):
                    self.wfile.write(b'x')
                    self.wfile.flush()
                    time.sleep(0.06)
            except (BrokenPipeError, ConnectionResetError):
                pass
            return
        check(not self.headers.get('Transfer-Encoding'), 'Fixture requires Content-Length; chunked requests are unsupported')
        raw = self.rfile.read(int(self.headers.get('Content-Length', 0)))
        status = 200
        content_type = 'application/json'
        extra = {}
        data = {
            'method': self.command, 'path': self.path,
            'key': self.headers.get('X-Api-Key', ''),
            'authorization': self.headers.get('Authorization', ''),
            'idempotency_key': self.headers.get('Idempotency-Key', ''),
        }
        if self.server.workspace_requests:
            verb, url, payload, result = self.server.workspace_requests.pop(0)
            check((self.command, self.path) == (verb, url), f'Expected {verb} {url}')
            key = 'Proposal-1' if url == '/v1/documents/proposal/assignments' else ''
            check(data['idempotency_key'] == key, 'Unexpected assignment key')
            if 'signer-access-code=' in url:
                check(not data['key'] and not data['authorization'], 'Participant must omit workspace credentials')
            else:
                check(data['key'] == 'test-key' and not data['authorization'], 'Workspace API key')
            if isinstance(payload, bytes):
                check(self.headers['Content-Type'] == 'image/png' and raw == payload, 'Signature image bytes')
            elif payload is None:
                check(not raw, f'Unexpected body for {url}')
            else:
                check(self.headers['Content-Type'] == 'application/json', 'Workspace JSON media type')
                check(json.loads(raw) == payload, f'Unexpected body for {url}')
            reply = {'status': 200, 'message': '', 'data': result}
            if isinstance(result, tuple):
                status, message, *codes = result
                reply.update(status=status, message=message, data=None)
                if codes:
                    reply['code'] = codes[0]
            self.respond(status, json.dumps(reply).encode())
            return
        if path in {'/v1/documents/doc/thumbnail', '/v1/documents/doc/pages/page/download'}:
            check(self.command == 'GET' and not raw, 'Image download')
            query = parse_qs(urlsplit(self.path).query)
            if 'signer-access-code' in query:
                check(query == {'signer-access-code': ['reader']} and not data['authorization'] and
                      not data['key'], 'Image signer credentials')
            else:
                check(data['key'] == 'test-key' and not data['authorization'], 'Image workspace credentials')
            headers = {'ETag': '"page-v1"', 'Last-Modified': 'Tue, 01 Dec 2026 10:00:00 GMT',
                       'Cache-Control': 'private, max-age=86400'}
            if query.get('artifact') == ['certificated']:
                self.respond(200, b'signed', 'image/png', {'Cache-Control': 'no-store'})
                return
            unchanged = (self.headers.get('If-None-Match') == headers['ETag'] or
                         self.headers.get('If-Modified-Since') == headers['Last-Modified'])
            self.respond(304 if unchanged else 200, b'' if unchanged else b'image', 'image/png', headers)
            return
        if path.endswith(('/scheduled-sends', '/scheduled-sends/scheduled/cancel', '/scheduled-sends/scheduled/send')):
            check(data['authorization'] == 'Bearer test-bearer' and not data['key'], 'Schedule workspace credentials')
            check(not data['idempotency_key'], 'Schedules do not take an idempotency key')
            data = {'id': 'scheduled', 'type': 'assignment', 'document_ids': ['document'],
                    'status': 'pending', 'send_at': '2030-01-01T12:00:00Z', 'assignment_id': None,
                    'envelope_id': None, 'failure_reason': None, 'created_at': '2029-12-31T12:00:00Z',
                    'processed_at': None}
            if self.command == 'POST':
                sent = json.loads(raw)
                check(sent['send_at'] == data['send_at'], 'Schedule timestamp preserved')
                check(sent['signers'] == [{'id': 'signer', 'sign_as': 'Witness'}], 'Scheduled signer mapping')
                if path.startswith('/v1/accounts/'):
                    check(sent['documents'][0]['id'] == 'document', 'Scheduled envelope documents')
                    check(sent['require_signature_image'] is False, 'Explicit false for scheduled envelope')
                    data['type'] = 'envelope'
                else:
                    check(sent['require_signature_image'] is None, 'Explicit null for scheduled assignment')
                    check(sent['expires_at'] is None and sent['require_scroll_to_end'] is True, 'Scheduled signing options')
            elif path.endswith('/cancel') or path.endswith('/send'):
                check(self.command == 'PUT' and not raw, 'Schedule action has no body')
                data['status'] = 'cancelled' if path.endswith('/cancel') else 'sent'
                data['processed_at'] = '2029-12-31T12:01:00Z'
                if path.endswith('/send'):
                    data['assignment_id'] = 'assignment'
            else:
                check(self.command == 'GET', 'Schedule list verb')
                check(parse_qs(urlsplit(self.path).query) == {'document_id': ['doc/with space']}, 'Schedule filter encoding')
                data = [data]
            self.respond(200, json.dumps({'data': data}).encode())
            return
        if path in {'/v1/documents/document/watchers', '/v1/documents/document/signer-capacities',
                    '/v1/documents/document/notification-history',
                    '/v1/accounts/account/envelopes/envelope/signers/signer/estimate-resend-cost'}:
            check(data['authorization'] == 'Bearer test-bearer' and not data['key'], 'Document workspace credentials')
            if path.endswith('/watchers'):
                check(self.command in {'GET', 'PUT'}, 'Watcher verb')
                if self.command == 'PUT':
                    check(json.loads(raw) == {'watcher_ids': []}, 'Clear watchers with an empty array')
                data = []
            elif path.endswith('/signer-capacities'):
                check(self.command == 'GET', 'Capacity verb')
                data = [{'signer_id': 'signer', 'sign_as': 'Witness'}]
            elif path.endswith('/notification-history'):
                check(self.command == 'GET', 'Notification history verb')
                data = [{'signer_id': 'signer', 'notification_history': []}]
            else:
                check(self.command == 'POST' and not raw, 'Reminder estimate has no body')
                data = {'total': 0, 'breakdown': [], 'credit_balance': None, 'has_sufficient_credits': True}
            self.respond(200, json.dumps({'data': data}).encode())
            return
        if path == '/v1/accounts/account/envelopes/estimate-cost':
            check(self.command == 'POST' and not data['idempotency_key'], 'Envelope estimate')
            check(data['authorization'] == 'Bearer test-bearer' and not data['key'], 'Envelope estimate credentials')
            self.server.estimate = json.loads(raw)
            data = {'documents': 1, 'has_sufficient_resources': True}
        if path in {'/v1/accounts/account/envelopes', '/v1/accounts/account/envelopes/envelope',
                    '/v1/accounts/account/envelopes/envelope/cancel',
                    '/v1/accounts/account/envelopes/envelope/download/bundle'}:
            check(data['authorization'] == 'Bearer test-bearer' and not data['key'], 'Envelope workspace credentials')
            data = {'resource': 'envelope', 'id': 'envelope', 'name': 'Envelope', 'message': None,
                    'documents': [{'id': 'document', 'position': 1, 'name': 'contract.pdf',
                                   'status': 'pending_signature',
                                   'artifacts': {'original': 'https://files.example.com/original.pdf'},
                                   'signers': [{'id': 'signer', 'full_name': 'Example Signer',
                                                'email': 'signer@example.com', 'whatsapp_phone_number': None,
                                                'completed': False, 'signed_at': None}]}],
                    'counts': {'pending_signature': 1},
                    'signing_urls': [{'signer_id': 'signer', 'url': None, 'embedded': True}],
                    'created_at': '2030-01-01T12:00:00Z'}
            if self.command == 'POST' and path == '/v1/accounts/account/envelopes':
                check(self.headers.get('Idempotency-Key') == 'envelope-key', 'Envelope idempotency header')
                sent = json.loads(raw)
                check(sent == self.server.estimate, 'Create the estimated envelope')
                check(sent['documents'][0]['signer_ids'] == ['signer'], 'Envelope signer mapping')
                check(sent['signers'] == [{'id': 'signer', 'embedded': True, 'sign_as': 'Witness', 'verification_method': 'Email',
                                           'notification_methods': ['Email']}], 'Embedded signer and channel')
                check(sent['max_total_credits'] == 1.5, 'Credit ceiling preserved')
                check(sent['allow_handoff'] is True, 'Envelope handoff enabled')
                check(sent['require_signature_image'] is True, 'Envelope signature image required')
            elif path.endswith('/download/bundle'):
                check('application/zip' in self.headers.get('Accept', ''), 'Envelope ZIP media type accepted')
                self.respond(200, b'PK\x03\x04\x00\xff', 'application/zip')
                return
            elif self.command == 'PATCH':
                check(json.loads(raw) == {'name': 'Renamed', 'message': None}, 'Envelope update body')
                data['name'] = 'Renamed'
            elif path.endswith('/cancel'):
                check(self.command == 'PUT', 'Envelope cancellation verb')
                data = [{'id': 'document', 'status': 'rejected_by_user', 'cancelled': True}]
            elif self.command == 'DELETE':
                data = []
            else:
                check(self.command == 'GET', 'Envelope read verb')
                data['name'] = 'Renamed'
        if path == '/v1/documents/document/assignments/assignment/signers/signer/embed-sessions':
            check(self.command == 'POST' and data['authorization'] == 'Bearer test-bearer', 'Embed session creation')
            data = {'url': 'https://sign.example.com/embed/session-token', 'expires_at': '2030-01-01T12:00:00Z'}
        if path == '/v1/embed/sessions/session-token/exchange':
            check(self.command == 'POST' and not data['authorization'] and not data['key'], 'Public embed exchange')
            check(json.loads(raw)['parent_origin'] == 'https://app.example.com', 'Embed parent origin')
            data = {'signer_access_code': 'embedded-code', 'document_id': 'document',
                    'signer_id': 'signer', 'verification_method': 'Email',
                    'embed_origins': ['https://app.example.com']}
        if path == '/v1/documents/document' and 'signer-access-code' in parse_qs(urlsplit(self.path).query):
            check(not data['authorization'] and not data['key'], 'Signer document omits workspace authentication')
            check(parse_qs(urlsplit(self.path).query)['signer-access-code'] == ['embedded-code'], 'Exchanged code reaches document')
        if path in {'/v1/signers/stop-reminders', '/v1/signers/language'}:
            check(self.command == 'PUT' and not data['authorization'] and not data['key'], 'Signer-only PUT')
            check(parse_qs(urlsplit(self.path).query) == {'signer-access-code': ['embedded-code']}, 'Signer code')
            if path.endswith('/language'):
                data = json.loads(raw)
                check(data == {'language': 'en'}, 'Signer language')
            else:
                check(not raw, 'Empty opt-out request')
                data = []
        if path in {'/v1/accounts/account/fields/plan/validate', '/v1/documents/document/assignments/assignment',
                    '/v1/sign', '/v1/signers/documents/sign-multiple'}:
            check(not data['key'] and not data['authorization'], 'Signer-only fields')
            query = parse_qs(urlsplit(self.path).query, keep_blank_values=True)
            check(query.pop('signer-access-code') == ['embedded-code'], 'Field signer')
            if path == '/v1/sign':
                check(self.command == 'GET' and query == {'expand': ['require_scroll_to_end']}, 'Scroll expansion')
                data = {'require_scroll_to_end': True}
            elif path.endswith('/validate'):
                check(self.command == 'POST' and not query and json.loads(raw) == {'value': 'Anual'}, 'Choice text')
                data = {'type': 'choice', 'success': True, 'error_message': ''}
            elif not query:
                self.respond(400, b'{"status":400,"code":"ScrollToEndRequired","message":"Scroll to the end."}')
                return
            elif path.endswith('/sign-multiple'):
                check(self.command == 'PUT' and query == {'scrolled_to_end': ['true']}, 'Batch scroll declaration')
                check(json.loads(raw) == {'document_ids': ['first', 'second']}, 'Batch document order')
                data = []
            else:
                check(self.command == 'POST' and query == {'scrolled_to_end': ['true']}, 'Scroll declaration')
                sent = json.loads(raw)
                check([item['fieldId'] for item in sent] == ['plan', 'agree', 'count', 'note', 'extra'], 'Field order')
                check(sent[0]['value'] == 'Anual' and sent[1]['value'] is True, 'Choice and checkbox')
                check(type(sent[2]['value']) is int and sent[2]['value'] == 0, 'Numeric zero')
                check(sent[3]['value'] is None and 'value' not in sent[4], 'Null and absent field values')
                data = {'id': 'assignment', 'items': [{'completed': True}]}
        if path in {'/v1/documents/document/assignments', '/v1/documents/paid/assignments'}:
            sent = json.loads(raw)
            check(self.command == 'POST' and data['authorization'] == 'Bearer test-bearer' and not data['key'],
                  'Assignment workspace credentials')
            if path == '/v1/documents/paid/assignments':
                check(data['idempotency_key'] == 'Assignment-2' and type(sent['max_total_credits']) is int and
                      sent['max_total_credits'] == 0, 'Explicit zero credit ceiling')
                check(sent['signers'][0]['notification_methods'] == ['Whatsapp'], 'Paid invitation channel')
                self.respond(409, b'{"status":409,"code":"CreditCeilingExceeded","total_credits":1.5,"max_total_credits":0,"data":null}')
                return
            check(data['idempotency_key'] == 'Assignment-1', 'OAuth assignment key')
            if not self.server.assignment_started:
                self.server.assignment_started = True
                self.respond(409, b'{"status":409,"code":"IdempotencyKeyInUse","data":null}')
                return
            check(sent['copy_receiver_ids'] == ['receiver'] and sent['reminder'] == 'weekly', 'Assignment reminder fields')
            check(sent['require_scroll_to_end'] is True, 'Scroll option is a boolean')
            check(sent['signers'] == [{'id': 'signer', 'sign_as': 'LegalRepresentative'},
                                      {'id': 'signer', 'sign_as': 'AttorneyInFact'}], 'Two capacities for one contact')
            data = {'id': 'assignment', 'reminder': sent['reminder']}
        if path == '/v1/documents/unassigned':
            check(self.command == 'DELETE' and data['authorization'] == 'Bearer test-bearer', 'Conditional document deletion')
            check(parse_qs(urlsplit(self.path).query) == {'unassigned_only': ['true']}, 'Conditional document deletion query')
            data = []
        if path.startswith('/v1/accounts/account/templates/template/'):
            check(data['authorization'] == 'Bearer test-bearer' and not data['key'], 'Template workspace credentials')
            sent = json.loads(raw)
            if path.endswith('/team'):
                check(self.command == 'PUT' and sent == {'team_id': 'sales'}, 'Move template')
                self.server.template_team = sent['team_id']
                data = {'id': 'template', 'team_id': self.server.template_team}
            else:
                check(self.command == 'POST' and path.endswith('/documents'), 'Create from template')
                team = self.server.template_team
                if sent.get('team_id', team) != team:
                    check(data['idempotency_key'] == 'other-key', 'Separate template creation key')
                    self.respond(400, b'{"status":400,"message":"Invalid team_id"}')
                    return
                check(data['idempotency_key'] == 'template-key', 'Template idempotency header')
                check(sent == {'name': 'template document', 'require_signature_image': True,
                               'signers': [{'role_id': 'role', 'id': 'signer'}]},
                      'Template JSON body')
                data = {'status': 'uploaded', 'assignment': None, 'team_id': team}
        if path == '/v1/signers/downloads/' + 'c' * 64 + '/pades':
            self.respond(404, b"""{"status":404,"data":null,"message":"Artifact 'pades' does not exist."}""")
            return
        if path in {'/v1/signers/downloads/expired-token', '/v1/signers/downloads/' + 'b' * 64 + '/pades'}:
            check(not data['authorization'] and not data['key'], 'Certified copy omits workspace credentials')
            self.respond(302, b'', 'text/html', {'Location': f'http://127.0.0.1:{self.server.server_port}/trap'})
            return
        if path in {'/v1/signers/downloads/copy%20token', '/v1/signers/downloads/copy%20token/pades',
                    '/v1/signers/downloads/' + 'a' * 64 + '/pades'}:
            check(self.command == 'GET' and not data['authorization'] and not data['key'], 'Public certified-copy download')
            body = FILE_BYTES + (b'-pades' if path.endswith('/pades') else b'')
            self.respond(200, body, 'application/pdf')
            return
        review_path = '/v1/documents/review-doc/assignments/assignment/signers/signer/identity-verification'
        if path == '/v1/signers/identity-verification':
            check(not data['key'] and not data['authorization'], 'Identity capture must omit workspace credentials')
            check(parse_qs(urlsplit(self.path).query) == {'signer-access-code': ['code & private']}, 'Identity signer code')
            if self.command == 'POST':
                check(json.loads(raw) == {'consent': True}, 'Explicit biometric consent')
                data.update(id='session', url='https://verify.example.com/c/session#t=private-token', expires_at=None)
            else:
                check(self.command == 'GET', 'Identity status verb')
                data.update(can_start=False, status='InReview', url=None)
        elif path in {review_path, review_path + '/review'}:
            check(data['authorization'] == 'Bearer test-bearer' and not data['key'], 'Identity review workspace credentials')
            if path.endswith('/review'):
                check(self.command == 'POST' and json.loads(raw) == {'decision': 'Approved', 'note': None}, 'Identity review decision')
                data['status'] = 'Approved'
            else:
                check(self.command == 'GET', 'Identity review verb')
                data.update(status='InReview', images=['face', 'document_pdf'])
        elif path == '/v1/accounts/account/webhooks/endpoints':
            check(self.command == 'DELETE', 'Webhook deletion verb')
            check(data['authorization'] == 'Bearer test-bearer' and not data['key'], 'Webhook deletion workspace credentials')
            check(parse_qs(urlsplit(self.path).query) == {'url': ['https://app.example.com/hook?tenant=a&next=/x']}, 'Webhook URL retained exactly')
        if path == '/v1/documents/redirect':
            status = 302
            extra['Location'] = f'http://127.0.0.1:{self.server.server_port}/trap'
        elif path == '/trap':
            self.server.redirect_followed = True
        elif path == '/v1/documents/rate-limit':
            status = 429
            extra.update({'Retry-After': '3', 'X-Rate-Limit-Limit': '60',
                          'X-Rate-Limit-Remaining': '0', 'X-Rate-Limit-Reset': '3'})
        elif path == '/v1/documents/html-error':
            status = 503
            content_type = 'text/html'
        elif self.command == 'POST' and path in {'/v1/accounts/account/documents', '/v1/accounts/account/logo', '/v1/snapshot'}:
            media = self.headers['Content-Type']
            check(isinstance(media, str) and media.startswith('multipart/form-data; boundary='), 'Expected multipart body')
            message = BytesParser(policy=policy.default).parsebytes(
                ('Content-Type: ' + media + '\r\n\r\n').encode() + raw)
            boundary = message.get_boundary()
            check(isinstance(boundary, str) and
                  re.fullmatch(r"[0-9A-Za-z'()+_,./:=? -]{1,70}", boundary) and
                  not boundary.endswith(" "), 'Invalid MIME boundary')
            parts = list(message.iter_parts())
            if len(parts) == 2 and path.endswith('/documents'):
                team = parts.pop()
                check(team.get_param('name', header='content-disposition') == 'team_id' and
                      team.get_filename() is None, 'Expected a separate team_id text field')
                data['team_id'] = team.get_payload(decode=True).decode('utf-8')
            check(len(parts) == 1, 'Expected one file part')
            part = parts[0]
            value = part.get_payload(decode=True)
            data.update(file_field=part.get_param('name', header='content-disposition'),
                        file_size=len(value), valid_file=value == FILE_BYTES,
                        file_name=part.get_filename(), file_media=part.get_content_type())
            if path == '/v1/snapshot':
                self.server.fixture.write_bytes(FILE_BYTES)
        elif path == '/v1/signature':
            check(self.headers['Content-Type'] in {'image/png', 'image/jpeg'}, 'Expected raw image content type')
            check('signer-access-code=signer-code' in self.path, 'Expected signer code')
            data['raw_file_valid'] = raw == FILE_BYTES
        elif self.command == 'PATCH' and not path.startswith('/v1/accounts/account/envelopes'):
            check(self.headers['Content-Type'] == 'application/json', 'Expected JSON content type')
            data['body'] = json.loads(raw)
        if path.startswith(review_path + '/images/'):
            check(data['authorization'] == 'Bearer test-bearer' and not data['key'], 'Identity image workspace credentials')
            content_type = 'application/pdf' if path.endswith('/document_pdf') else 'image/png'
            body = FILE_BYTES
        elif path == '/v1/documents/binary/download/original':
            content_type = 'application/pdf'
            body = FILE_BYTES
        elif path == '/v1/oauth/token':
            check(not data['key'] and not data['authorization'], 'Token exchange must omit workspace credentials')
            check(json.loads(raw), 'Token request must contain a JSON body')
            body = json.dumps({'access_token': 'test-access', 'token_type': 'Bearer'}).encode()
        elif path == '/v1/documents/protocol-error/assignments':
            status = 201
            body = b'{"data":{"id":"created-id","name":"\\u0000"}}'
        elif path == '/.well-known/oauth-protected-resource':
            check(not data['key'] and not data['authorization'], 'Metadata must omit workspace credentials')
            body = json.dumps({'resource': 'mock-resource'}).encode()
        elif content_type == 'text/html':
            body = b'<html>unavailable</html>'
        else:
            body = json.dumps({'status': status, 'message': 'ok', 'data': data}).encode()
        self.respond(status, body, content_type, extra)

    do_GET = dispatch
    do_POST = dispatch
    do_PUT = dispatch
    do_PATCH = dispatch
    do_DELETE = dispatch


def main():
    check(gzip.decompress(ENCODED_BYTES) == FILE_BYTES, 'Encoded fixture must decompress to the binary fixture')
    windows_trust = '--windows-store-trust' in sys.argv[2:]
    if windows_trust and sys.platform != 'win32':
        raise SystemExit('Windows certificate-store mode requires Windows')
    with tempfile.TemporaryDirectory(prefix='assinafy-http-') as folder:
        folder = Path(folder)
        certificate, key = folder / 'cert.pem', folder / 'key.pem'
        untrusted, untrusted_key = folder / 'untrusted.pem', folder / 'untrusted-key.pem'
        for cert_path, key_path in [(certificate, key), (untrusted, untrusted_key)]:
            subprocess.run(['openssl', 'req', '-x509', '-newkey', 'rsa:2048', '-nodes',
                            '-keyout', str(key_path), '-out', str(cert_path), '-days', '1',
                            '-subj', '/CN=localhost', '-addext', 'subjectAltName=DNS:localhost'],
                           check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        fixture = folder / 'fixture.pdf'
        fixture.write_bytes(FILE_BYTES)
        servers = [ThreadingHTTPServer(('127.0.0.1', 0), Handler) for _ in range(3)]
        for server, cert_path, key_path in [(servers[1], certificate, key),
                                            (servers[2], untrusted, untrusted_key)]:
            context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
            context.minimum_version = ssl.TLSVersion.TLSv1_2
            # A client rejecting the hostname closes before the server can send TLS 1.3 tickets.
            context.num_tickets = 0
            context.load_cert_chain(cert_path, key_path)
            server.socket = context.wrap_socket(server.socket, server_side=True)
        for server in servers:
            server.workspace_requests = list(workspace_flow()) if server is servers[0] else []
            server.assignment_started = False
            server.redirect_followed = False
            server.slow_requests = 0
            server.fixture = fixture
            threading.Thread(target=server.serve_forever, daemon=True).start()
        thumbprint = hashlib.sha1(ssl.PEM_cert_to_DER_cert(certificate.read_text(encoding='utf-8'))).hexdigest()
        added = False
        try:
            if windows_trust:
                existing = subprocess.run(['certutil', '-user', '-store', 'Root', thumbprint],
                                          stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=False)
                check(existing.returncode != 0, 'Fixture certificate already exists in the trust store')
                subprocess.run(['certutil', '-user', '-addstore', 'Root', str(certificate)],
                               check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
                added = True
            port, tls_port, untrusted_port = (server.server_port for server in servers)
            # An unreachable proxy proves plain loopback HTTP never goes through the environment proxy.
            environment = os.environ | {'http_proxy': 'http://127.0.0.1:9', 'HTTP_PROXY': 'http://127.0.0.1:9',
                                        'https_proxy': '', 'HTTPS_PROXY': '', 'all_proxy': '', 'ALL_PROXY': '',
                                        'NO_PROXY': '', 'no_proxy': ''}
            subprocess.run([sys.argv[1], f'http://127.0.0.1:{port}/v1', str(fixture),
                            f'https://localhost:{tls_port}/v1', str(certificate),
                            f'https://127.0.0.1:{tls_port}/v1', f'https://localhost:{untrusted_port}/v1'],
                           check=True, env=environment, timeout=60)
            check(not servers[0].redirect_followed, 'Credentials followed an HTTP redirect')
            check(not servers[0].workspace_requests, 'Incomplete workspace flow')
            check(servers[0].slow_requests == 4, 'Each slow framing request must run once without retry')
        finally:
            try:
                if added:
                    subprocess.run(['certutil', '-user', '-delstore', 'Root', thumbprint],
                                   check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            finally:
                for server in servers:
                    server.shutdown()
                    server.server_close()


if __name__ == '__main__':
    main()

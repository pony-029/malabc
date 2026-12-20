# -*- coding: utf-8 -*-
"""Deterministic L4 manifest pilot (MCBC binary envelope + SHA-256 checksum + tamper fail-fast).

Layout (little-endian, no padding):
  magic           4 bytes  b"MCBC"
  format_version  u16      = 2
  contract_abi    u16      = 1
  schema_version  u16
  reserved        u16      = 0
  schema_hash     32 bytes raw SHA-256 of typed_schema signature
  compiler_ver    lp_str   (u32 len + utf8)
  target_profile  lp_str
  target_version  lp_str
  workspace_id    lp_str
  workspace_ver   lp_str
  rule_set_hash   32 bytes raw SHA-256
  evidence_root   32 bytes raw SHA-256
  payload_len     u32
  payload         bytes    canonical JSON (sorted keys, compact, utf8)
  checksum        32 bytes SHA-256 over all preceding bytes
"""
import hashlib, hmac, json, struct
MAGIC=b'MCBC'; FORMAT_VERSION=2; CONTRACT_ABI=1
COMPILER_VERSION='matlabc-contract-pilot-0.1'
class ManifestError(ValueError): pass
def _lp(b):
    if not isinstance(b,bytes): b=str(b).encode('utf-8')
    return struct.pack('<I',len(b))+b
def _hex32(h):
    raw=bytes.fromhex(h)
    if len(raw)!=32: raise ManifestError('MANIFEST-001 digest must be 32 bytes')
    return raw
def canonical_payload(payload):
    return json.dumps(payload,sort_keys=True,separators=(',',':'),ensure_ascii=False).encode('utf-8')
def encode(meta,payload):
    body=MAGIC+struct.pack('<HHHH',FORMAT_VERSION,CONTRACT_ABI,meta['schema_version'],0)
    body+=_hex32(meta['schema_hash'])
    body+=_lp(COMPILER_VERSION)+_lp(meta['target_profile_id'])+_lp(meta['target_profile_version'])
    body+=_lp(meta['workspace_id'])+_lp(meta['workspace_version'])
    body+=_hex32(meta['rule_set_hash'])+_hex32(meta['evidence_root'])
    raw=canonical_payload(payload)
    body+=struct.pack('<I',len(raw))+raw
    return body+hashlib.sha256(body).digest()
def decode(data):
    if len(data)<4+4+32 or data[:4]!=MAGIC: raise ManifestError('MANIFEST-002 bad magic/truncated')
    body,cs=data[:-32],data[-32:]
    if not hmac.compare_digest(cs,hashlib.sha256(body).digest()): raise ManifestError('MANIFEST-003 checksum mismatch')
    off=4; fv,abi,sv,rsv=struct.unpack_from('<HHHH',body,off); off+=8
    if fv!=FORMAT_VERSION: raise ManifestError('MANIFEST-004 format_version unsupported')
    if abi!=CONTRACT_ABI: raise ManifestError('MANIFEST-004 contract_abi unsupported')
    if off+32>len(body): raise ManifestError('MANIFEST-005 truncated schema hash')
    shash=body[off:off+32].hex(); off+=32
    def lp():
        nonlocal off
        if off+4>len(body): raise ManifestError('MANIFEST-005 truncated field')
        n=struct.unpack_from('<I',body,off)[0]; off+=4
        if off+n>len(body): raise ManifestError('MANIFEST-005 truncated field')
        b=body[off:off+n]; off+=n; return b
    comp=lp().decode('utf-8'); tpid=lp().decode('utf-8'); tpver=lp().decode('utf-8'); wsid=lp().decode('utf-8'); wsver=lp().decode('utf-8')
    if off+64>len(body): raise ManifestError('MANIFEST-005 truncated digest')
    rule=body[off:off+32].hex(); off+=32; ev=body[off:off+32].hex(); off+=32
    if off+4>len(body): raise ManifestError('MANIFEST-005 truncated payload length')
    n=struct.unpack_from('<I',body,off)[0]; off+=4
    if off+n!=len(body): raise ManifestError('MANIFEST-006 payload length mismatch')
    try: payload=json.loads(body[off:off+n].decode('utf-8'))
    except Exception as e: raise ManifestError('MANIFEST-007 payload json invalid: '+str(e))
    return {'format_version':fv,'contract_abi':abi,'schema_version':sv,'schema_hash':shash,'compiler_version':comp,'target_profile_id':tpid,'target_profile_version':tpver,'workspace_id':wsid,'workspace_version':wsver,'rule_set_hash':rule,'evidence_root':ev,'payload':payload}
def selftest():
    meta={'target_profile_id':'p','target_profile_version':'1','workspace_id':'w','workspace_version':'1','rule_set_hash':'00'*32,'evidence_root':'11'*32,'schema_version':2,'schema_hash':'22'*32}
    payload={'a':1,'b':['x',2]}
    raw=encode(meta,payload); back=decode(raw)
    ok_round=back['payload']==payload and back['rule_set_hash']==meta['rule_set_hash'] and back['workspace_id']=='w' and back['schema_version']==2 and back['schema_hash']=='22'*32
    tampered=bytearray(raw); tampered[10]^=1; tamper_rejected=False
    try: decode(bytes(tampered))
    except ManifestError as e: tamper_rejected=str(e).startswith('MANIFEST-')
    return {'roundtrip':ok_round,'tamper_rejected':tamper_rejected,'selftest_ok':ok_round and tamper_rejected}

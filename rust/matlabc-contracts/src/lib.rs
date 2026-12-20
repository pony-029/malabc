//! Rust typed contract schema v2 + deterministic MCBC manifest v2 verifier.
//! Field sets mirror contracts/typed_schema.py; schema_hash must match Python SCHEMA_HASH.
use serde::{Deserialize, Serialize};
use serde_json::{Map as JMap, Value as JVal};
use std::collections::BTreeMap;
use std::fs;

pub const SCHEMA_VERSION: u16 = 2;
pub const EXPECTED_SCHEMA_HASH: &str = "14df3265dd5df6be386bdef6869d650790e0786f3026edddf9155b58c0337af8";

pub fn sha256(data: &[u8]) -> [u8; 32] {
    const K: [u32; 64] = [
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2,
    ];
    let mut h: [u32; 8] = [0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19];
    let mut msg = data.to_vec();
    let bitlen = (data.len() as u64) * 8;
    msg.push(0x80);
    while msg.len() % 64 != 56 { msg.push(0); }
    msg.extend_from_slice(&bitlen.to_be_bytes());
    for chunk in msg.chunks(64) {
        let mut w = [0u32; 64];
        for i in 0..16 { w[i] = u32::from_be_bytes([chunk[i*4],chunk[i*4+1],chunk[i*4+2],chunk[i*4+3]]); }
        for i in 16..64 {
            let s0 = w[i-15].rotate_right(7) ^ w[i-15].rotate_right(18) ^ (w[i-15] >> 3);
            let s1 = w[i-2].rotate_right(17) ^ w[i-2].rotate_right(19) ^ (w[i-2] >> 10);
            w[i] = w[i-16].wrapping_add(s0).wrapping_add(w[i-7]).wrapping_add(s1);
        }
        let (mut a,mut b,mut c,mut d,mut e,mut f,mut g,mut hh) = (h[0],h[1],h[2],h[3],h[4],h[5],h[6],h[7]);
        for i in 0..64 {
            let s1 = e.rotate_right(6) ^ e.rotate_right(11) ^ e.rotate_right(25);
            let ch = (e & f) ^ ((!e) & g);
            let t1 = hh.wrapping_add(s1).wrapping_add(ch).wrapping_add(K[i]).wrapping_add(w[i]);
            let s0 = a.rotate_right(2) ^ a.rotate_right(13) ^ a.rotate_right(22);
            let maj = (a & b) ^ (a & c) ^ (b & c);
            let t2 = s0.wrapping_add(maj);
            hh = g; g = f; f = e; e = d.wrapping_add(t1); d = c; c = b; b = a; a = t1.wrapping_add(t2);
        }
        for (idx, val) in [a,b,c,d,e,f,g,hh].iter().enumerate() { h[idx] = h[idx].wrapping_add(*val); }
    }
    let mut out = [0u8; 32];
    for i in 0..8 { out[i*4..i*4+4].copy_from_slice(&h[i].to_be_bytes()); }
    out
}
pub fn hex(bytes: &[u8]) -> String { bytes.iter().map(|b| format!("{:02x}", b)).collect() }
pub fn unhex(s: &str) -> Result<Vec<u8>, String> {
    if s.len() % 2 != 0 { return Err("bad hex length".into()); }
    let mut out = Vec::with_capacity(s.len()/2);
    for i in (0..s.len()).step_by(2) { out.push(u8::from_str_radix(&s[i..i+2], 16).map_err(|_| "bad hex digit")?); }
    Ok(out)
}

const TARGET_KEYS: &[&str] = &["_comment","_isa_comment","abi","align_bytes","arch","custom_isa","id","isa","malloc_allowed","name","pointer_bits","schema_version","sections","tcm_max_array","version","word_bytes"];
const SECTION_KEYS: &[&str] = &["align_bytes","capacity_bytes","dma_capable","kind","max_array_bytes","name","note"];
const WS_KEYS: &[&str] = &["_comment","algorithm_id","allocations","budgets","function","heap_bytes","heap_limit_bytes","id","malloc_allowed","overflow_policy","schema_version","scratch_pools","stack_limit_bytes","stack_peak_bytes","target_profile_id","target_profile_version","units","version"];
const BUDGET_KEYS: &[&str] = &["bytes","heap_bytes","section","stack_bytes"];
const ALLOC_KEYS: &[&str] = &["align_bytes","bytes","cols","dma","dtype","dynamic","dynamic_bounds","elem_bytes","id","name","rows","section"];
const SCRATCH_KEYS: &[&str] = &["align_bytes","bytes","live_from","live_to","pool_id","reuse_group","section"];
const FUNC_KEYS: &[&str] = &["c_symbol","calling_conv","evidence","isr_safe","name","nargout_max","nargout_min","overflow_policy","reentrant","return_slot","rules","rust_symbol","source","target_profile","varargin","varargout"];

fn arr(keys: &[&str]) -> String { format!("[{}]", keys.iter().map(|k| format!("\"{}\"", k)).collect::<Vec<_>>().join(",")) }
pub fn schema_signature_json() -> String {
    format!("{{\"allocation\":{},\"budget\":{},\"function\":{},\"schema_version\":{},\"scratch\":{},\"section\":{},\"target\":{},\"workspace\":{}}}",
        arr(ALLOC_KEYS), arr(BUDGET_KEYS), arr(FUNC_KEYS), SCHEMA_VERSION, arr(SCRATCH_KEYS), arr(SECTION_KEYS), arr(TARGET_KEYS), arr(WS_KEYS))
}
pub fn schema_hash() -> String { hex(&sha256(schema_signature_json().as_bytes())) }

#[derive(Debug, Clone, Deserialize, Serialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct Section {
    pub name: String, pub capacity_bytes: i64,
    #[serde(default = "def_align")] pub align_bytes: u32,
    #[serde(default)] pub dma_capable: bool,
    #[serde(default)] pub max_array_bytes: Option<i64>,
    #[serde(default = "def_kind")] pub kind: String,
    #[serde(default)] pub note: String,
}
fn def_align() -> u32 { 8 } fn def_kind() -> String { "ram".into() }

#[derive(Debug, Clone, Deserialize, Serialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct TargetProfile {
    pub schema_version: u16, pub version: String, pub pointer_bits: u8, pub word_bytes: u8, pub malloc_allowed: bool,
    #[serde(default)] pub id: Option<String>, pub name: String,
    #[serde(default)] pub align_bytes: Option<u32>,
    #[serde(default)] pub arch: String, #[serde(default)] pub abi: String,
    #[serde(default)] pub tcm_max_array: Option<i64>,
    #[serde(default)] pub isa: Option<toml::Value>, #[serde(default)] pub custom_isa: Option<toml::Value>,
    #[serde(default)] pub _comment: Option<String>, #[serde(default)] pub _isa_comment: Option<String>,
    pub sections: Vec<Section>,
}

#[derive(Debug, Clone, Deserialize, Serialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct Budget { pub section: String, pub bytes: i64, #[serde(default)] pub stack_bytes: i64, #[serde(default)] pub heap_bytes: i64 }

#[derive(Debug, Clone, Deserialize, Serialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct Allocation {
    pub id: String, pub name: String, pub section: String, pub dtype: String,
    #[serde(default = "def_one")] pub rows: i64, #[serde(default = "def_one")] pub cols: i64,
    #[serde(default = "def_align8")] pub elem_bytes: i64, pub bytes: i64, pub align_bytes: u32,
    #[serde(default)] pub dma: bool, #[serde(default)] pub dynamic: bool,
    #[serde(default)] pub dynamic_bounds: Vec<i64>,
}
fn def_one() -> i64 { 1 } fn def_align8() -> i64 { 8 }

#[derive(Debug, Clone, Deserialize, Serialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct ScratchPool { pub pool_id: String, pub section: String, pub bytes: i64, pub align_bytes: u32, pub reuse_group: String, pub live_from: i64, pub live_to: i64 }

#[derive(Debug, Clone, Deserialize, Serialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct Workspace {
    pub schema_version: u16, pub id: String, pub version: String, pub algorithm_id: String,
    pub target_profile_id: String, pub target_profile_version: String, pub function: String, pub units: String,
    pub malloc_allowed: bool, pub stack_limit_bytes: i64, pub stack_peak_bytes: i64,
    #[serde(default)] pub heap_limit_bytes: Option<i64>, pub heap_bytes: i64,
    pub overflow_policy: String, pub budgets: Vec<Budget>, pub allocations: Vec<Allocation>,
    #[serde(default)] pub scratch_pools: Vec<ScratchPool>, #[serde(default)] pub _comment: Option<String>,
}

#[derive(Debug, Clone, Deserialize, Serialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct FunctionMapping {
    pub name: String, pub source: String, pub target_profile: String, pub c_symbol: String, pub rust_symbol: String,
    pub calling_conv: String, pub return_slot: String, pub nargout_min: u32, pub nargout_max: u32,
    pub varargin: bool, pub varargout: bool, pub reentrant: bool, pub isr_safe: bool,
    pub overflow_policy: String, pub rules: Vec<String>, pub evidence: String,
}
#[derive(Debug, Clone, Deserialize, Serialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct FunctionsFile { pub schema_version: u16, pub group: String, pub functions: Vec<FunctionMapping> }

pub fn load_target(path: &str) -> Result<TargetProfile, String> {
    let s = fs::read_to_string(path).map_err(|e| e.to_string())?;
    let d: TargetProfile = toml::from_str(&s).map_err(|e| format!("MW-SCHEMA-010 {}", e))?;
    Ok(d)
}
pub fn load_workspace(path: &str) -> Result<Workspace, String> {
    let s = fs::read_to_string(path).map_err(|e| e.to_string())?;
    let d: Workspace = toml::from_str(&s).map_err(|e| format!("MW-SCHEMA-010 {}", e))?;
    Ok(d)
}
pub fn load_functions(path: &str) -> Result<FunctionsFile, String> {
    let s = fs::read_to_string(path).map_err(|e| e.to_string())?;
    let d: FunctionsFile = toml::from_str(&s).map_err(|e| format!("MW-SCHEMA-010 {}", e))?;
    Ok(d)
}

#[derive(Debug, Clone, Serialize, PartialEq)]
pub struct ManifestV2 {
    pub format_version: u16, pub contract_abi: u16, pub schema_version: u16, pub schema_hash: String,
    pub compiler_version: String, pub target_profile_id: String, pub target_profile_version: String,
    pub workspace_id: String, pub workspace_version: String, pub rule_set_hash: String, pub evidence_root: String,
    pub payload: serde_json::Value,
}
fn lp(body: &[u8], off: &mut usize) -> Result<String, String> {
    if *off + 4 > body.len() { return Err("MANIFEST-005 truncated field".into()); }
    let n = u32::from_le_bytes([body[*off],body[*off+1],body[*off+2],body[*off+3]]) as usize; *off += 4;
    if *off + n > body.len() { return Err("MANIFEST-005 truncated field".into()); }
    let s = std::str::from_utf8(&body[*off..*off+n]).map_err(|_| "MANIFEST-007 invalid utf8")?.to_string();
    *off += n; Ok(s)
}
fn digest(body: &[u8], off: &mut usize) -> Result<String, String> {
    if *off + 32 > body.len() { return Err("MANIFEST-005 truncated digest".into()); }
    let h = hex(&body[*off..*off+32]); *off += 32; Ok(h)
}
pub fn decode_manifest(data: &[u8]) -> Result<ManifestV2, String> {
    if data.len() < 4 + 8 + 32 + 32 || &data[0..4] != b"MCBC" { return Err("MANIFEST-002 bad magic/truncated".into()); }
    let body = &data[..data.len()-32]; let cs = &data[data.len()-32..];
    if sha256(body).as_slice() != cs { return Err("MANIFEST-003 checksum mismatch".into()); }
    let fv = u16::from_le_bytes([body[4],body[5]]); let abi = u16::from_le_bytes([body[6],body[7]]);
    let sv = u16::from_le_bytes([body[8],body[9]]); let rsv = u16::from_le_bytes([body[10],body[11]]);
    if fv != 2 { return Err("MANIFEST-004 format_version unsupported".into()); }
    if abi != 1 { return Err("MANIFEST-004 contract_abi unsupported".into()); }
    if rsv != 0 { return Err("MANIFEST-004 reserved nonzero".into()); }
    let mut off = 12;
    let shash = digest(body, &mut off)?;
    let comp = lp(body, &mut off)?; let tpid = lp(body, &mut off)?; let tpver = lp(body, &mut off)?;
    let wsid = lp(body, &mut off)?; let wsver = lp(body, &mut off)?;
    let rule = digest(body, &mut off)?; let ev = digest(body, &mut off)?;
    if off + 4 > body.len() { return Err("MANIFEST-005 truncated payload length".into()); }
    let n = u32::from_le_bytes([body[off],body[off+1],body[off+2],body[off+3]]) as usize; off += 4;
    if off + n != body.len() { return Err("MANIFEST-006 payload length mismatch".into()); }
    let payload: serde_json::Value = serde_json::from_slice(&body[off..off+n]).map_err(|e| format!("MANIFEST-007 payload json invalid: {}", e))?;
    Ok(ManifestV2 { format_version: fv, contract_abi: abi, schema_version: sv, schema_hash: shash, compiler_version: comp,
        target_profile_id: tpid, target_profile_version: tpver, workspace_id: wsid, workspace_version: wsver,
        rule_set_hash: rule, evidence_root: ev, payload })
}
pub fn canonical_payload_bytes(payload: &serde_json::Value) -> Result<Vec<u8>, String> {
    serde_json::to_vec(payload).map_err(|e| format!("MANIFEST-007 payload json error: {}", e))
}
fn push_lp(out: &mut Vec<u8>, s: &str) { out.extend_from_slice(&(s.len() as u32).to_le_bytes()); out.extend_from_slice(s.as_bytes()); }
pub fn encode_manifest(m: &ManifestV2) -> Result<Vec<u8>, String> {
    let mut body = Vec::new();
    body.extend_from_slice(b"MCBC");
    body.extend_from_slice(&2u16.to_le_bytes());
    body.extend_from_slice(&1u16.to_le_bytes());
    body.extend_from_slice(&m.schema_version.to_le_bytes());
    body.extend_from_slice(&0u16.to_le_bytes());
    body.extend_from_slice(&unhex(&m.schema_hash)?);
    push_lp(&mut body, &m.compiler_version);
    push_lp(&mut body, &m.target_profile_id); push_lp(&mut body, &m.target_profile_version);
    push_lp(&mut body, &m.workspace_id); push_lp(&mut body, &m.workspace_version);
    body.extend_from_slice(&unhex(&m.rule_set_hash)?);
    body.extend_from_slice(&unhex(&m.evidence_root)?);
    let payload = canonical_payload_bytes(&m.payload)?;
    body.extend_from_slice(&(payload.len() as u32).to_le_bytes()); body.extend_from_slice(&payload);
    let checksum = sha256(&body); body.extend_from_slice(&checksum);
    Ok(body)
}
pub fn roundtrip_manifest_file(path: &str) -> Result<(ManifestV2, usize), String> {
    let orig = fs::read(path).map_err(|e| e.to_string())?;
    let m = decode_manifest(&orig)?;
    let re = encode_manifest(&m)?;
    if re != orig { return Err(format!("MANIFEST-009 reencode byte mismatch orig={} re={}", orig.len(), re.len())); }
    Ok((m, re.len()))
}
pub fn verify_manifest_file(path: &str) -> Result<ManifestV2, String> {
    let bytes = fs::read(path).map_err(|e| e.to_string())?;
    let m = decode_manifest(&bytes)?;
    if m.schema_version != SCHEMA_VERSION { return Err("MANIFEST-008 schema_version mismatch".into()); }
    if m.schema_hash != schema_hash() { return Err("MANIFEST-008 schema_hash mismatch".into()); }
    Ok(m)
}

fn toml_to_json(v: &toml::Value) -> JVal {
    match v {
        toml::Value::String(s) => JVal::String(s.clone()),
        toml::Value::Integer(i) => JVal::from(*i),
        toml::Value::Float(f) => JVal::from(*f),
        toml::Value::Boolean(b) => JVal::from(*b),
        toml::Value::Datetime(d) => JVal::String(d.to_string()),
        toml::Value::Array(a) => JVal::Array(a.iter().map(toml_to_json).collect()),
        toml::Value::Table(t) => { let mut m=JMap::new(); for (k,v) in t { m.insert(k.clone(), toml_to_json(v)); } JVal::Object(m) }
    }
}
pub fn generated_hashes(dir: &str) -> Result<JVal, String> {
    let mut m=JMap::new();
    for f in ["workspace_config.h","linker.ld","config.rs"] {
        let b=fs::read(format!("{}/{}", dir.trim_end_matches('/'), f)).map_err(|e| format!("read generated {}: {}", f, e))?;
        m.insert(f.to_string(), JVal::String(hex(&sha256(&b))[..16].to_string()));
    }
    Ok(JVal::Object(m))
}
pub fn generate_manifest(workspace_toml: &str, generated_dir: &str, rule_set_hash: &str, evidence_root: &str, c_rc: i64, rust_rc: i64) -> Result<ManifestV2, String> {
    let w = load_workspace(workspace_toml)?;
    let raw: toml::Value = toml::from_str(&fs::read_to_string(workspace_toml).map_err(|e| e.to_string())?).map_err(|e| format!("MW-SCHEMA-010 {}", e))?;
    let rt = raw.as_table().ok_or("workspace TOML root must be table")?;
    let mut used: BTreeMap<String,i64> = BTreeMap::new();
    for a in &w.allocations { *used.entry(a.section.clone()).or_insert(0) += a.bytes; }
    for p in &w.scratch_pools { *used.entry(p.section.clone()).or_insert(0) += p.bytes; }
    let mut used_j=JMap::new(); for (k,v) in &used { used_j.insert(k.clone(), JVal::from(*v)); }
    let mut bmap=JMap::new();
    if let Some(bs)=rt.get("budgets").and_then(|v| v.as_array()) {
        for b in bs {
            if let Some(t)=b.as_table() { if let Some(sec)=t.get("section").and_then(|x| x.as_str()) { bmap.insert(sec.to_string(), toml_to_json(b)); } }
        }
    }
    let allocs = rt.get("allocations").map(toml_to_json).unwrap_or_else(|| JVal::Array(vec![]));
    let scratch = rt.get("scratch_pools").map(toml_to_json).unwrap_or_else(|| JVal::Array(vec![]));
    let mut cc=JMap::new(); cc.insert("c_header_rc".into(), JVal::from(c_rc)); cc.insert("rust_config_rc".into(), JVal::from(rust_rc));
    let mut payload=JMap::new();
    payload.insert("workspace_id".into(), JVal::String(w.id.clone()));
    payload.insert("workspace_version".into(), JVal::String(w.version.clone()));
    payload.insert("unit".into(), JVal::String("bytes".into()));
    payload.insert("used_bytes".into(), JVal::Object(used_j));
    payload.insert("budgets".into(), JVal::Object(bmap));
    payload.insert("stack_peak_bytes".into(), JVal::from(w.stack_peak_bytes));
    payload.insert("stack_limit_bytes".into(), JVal::from(w.stack_limit_bytes));
    payload.insert("heap_bytes".into(), JVal::from(w.heap_bytes));
    payload.insert("malloc_allowed".into(), JVal::from(w.malloc_allowed));
    payload.insert("allocations".into(), allocs);
    payload.insert("scratch_pools".into(), scratch);
    payload.insert("generated_sha256_16".into(), generated_hashes(generated_dir)?);
    payload.insert("compile_checks".into(), JVal::Object(cc));
    Ok(ManifestV2 {
        format_version: 2, contract_abi: 1, schema_version: SCHEMA_VERSION, schema_hash: schema_hash(),
        compiler_version: "matlabc-contract-pilot-0.1".into(),
        target_profile_id: w.target_profile_id, target_profile_version: w.target_profile_version,
        workspace_id: w.id, workspace_version: w.version,
        rule_set_hash: rule_set_hash.to_string(), evidence_root: evidence_root.to_string(),
        payload: JVal::Object(payload),
    })
}

#[cfg(test)]
mod tests {
    use super::*;
    fn path(rel: &str) -> String { format!("{}/../../{}", env!("CARGO_MANIFEST_DIR"), rel) }
    #[test] fn sha256_vector_and_schema_hash_match_python() {
        assert_eq!(hex(&sha256(b"abc")), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
        assert_eq!(schema_hash(), EXPECTED_SCHEMA_HASH);
    }
    #[test] fn typed_toml_valid_and_invalid_rejected() {
        let t = load_target(&path("contracts/targets/mcu_256k.target.toml")).unwrap();
        assert_eq!(t.name, "mcu_256k"); assert_eq!(t.sections.len(), 2);
        let w = load_workspace(&path("contracts/workspaces/pilot_plus1.workspace.toml")).unwrap();
        assert_eq!(w.id, "pilot_plus1"); assert_eq!(w.allocations.len(), 4);
        let f = load_functions(&path("contracts/functions/mvp.functions.toml")).unwrap();
        assert_eq!(f.functions.len(), 3);
        assert!(load_workspace(&path("contracts/workspaces/invalid/bad_unknown.workspace.toml")).is_err());
        assert!(load_workspace(&path("contracts/workspaces/invalid/bad_type.workspace.toml")).is_err());
    }
    #[test] fn manifest_generation_from_toml_matches_python_bytes_for_all_workspaces() {
        for wid in ["pilot_hcat2","pilot_plus1","pilot_sum_by_row"] {
            let tp=path(&format!("contracts/workspaces/{}.workspace.toml",wid));
            let gdir=path(&format!("contracts/generated/{}",wid));
            let mp=path(&format!("contracts/generated/{}/manifest.mcbc",wid));
            let existing=verify_manifest_file(&mp).unwrap();
            let gen=generate_manifest(&tp,&gdir,&existing.rule_set_hash,&existing.evidence_root,0,0).unwrap();
            let ebytes=fs::read(&mp).unwrap();
            let gbytes=encode_manifest(&gen).unwrap();
            assert_eq!(gbytes, ebytes, "generated manifest bytes mismatch for {}", wid);
            assert_eq!(gen.payload, existing.payload, "payload mismatch for {}", wid);
        }
    }
    #[test] fn manifest_v2_verify_and_tamper_reject() {
        let p = path("contracts/generated/pilot_plus1/manifest.mcbc");
        let m = verify_manifest_file(&p).unwrap();
        assert_eq!(m.workspace_id, "pilot_plus1"); assert_eq!(m.schema_version, 2); assert_eq!(m.schema_hash, EXPECTED_SCHEMA_HASH);
        let (m2, n2) = roundtrip_manifest_file(&p).unwrap();
        assert_eq!(m2.workspace_id, "pilot_plus1"); assert_eq!(n2, fs::read(&p).unwrap().len());
        let mut b = fs::read(&p).unwrap(); let mid=b.len()/2; b[mid] ^= 1;
        assert!(decode_manifest(&b).unwrap_err().starts_with("MANIFEST-"));
    }
}

# -*- coding: utf-8 -*-
"""L2 typed schema (stdlib dataclasses; deterministic binary manifest remains L4 pilot).

Field sets are strict (deny unknown fields) and types are checked explicitly.
This is the interim typed contract layer until a future Cap'n Proto / serde codegen is chosen.
"""
from dataclasses import dataclass, field
from typing import Any, Dict, List, Optional
import hashlib, json

SCHEMA_VERSION=2

class SchemaError(ValueError):
    def __init__(self, msg, code='MW-SCHEMA-010'):
        super().__init__(msg)
        self.code = code

def _check_keys(d, allowed, where):
    if not isinstance(d, dict):
        raise SchemaError(where + ' must be a table')
    unknown = sorted(k for k in d if k not in allowed)
    if unknown:
        raise SchemaError(where + ' unknown fields: ' + ','.join(unknown))

def _req(d, key, where):
    if key not in d:
        raise SchemaError(where + ' missing field ' + key)
    return d[key]

def _int(v, where):
    if isinstance(v, bool) or not isinstance(v, int):
        raise SchemaError(where + ' must be integer')
    return v

def _bool(v, where):
    if not isinstance(v, bool):
        raise SchemaError(where + ' must be bool')
    return v

def _str(v, where):
    if not isinstance(v, str):
        raise SchemaError(where + ' must be string')
    return v

def _list(v, where):
    if not isinstance(v, list):
        raise SchemaError(where + ' must be array')
    return v

@dataclass(frozen=True)
class Section:
    name: str
    capacity_bytes: int
    align_bytes: int
    dma_capable: bool
    max_array_bytes: Optional[int]
    kind: str
    note: str

@dataclass(frozen=True)
class TargetProfile:
    schema_version: int
    version: str
    pointer_bits: int
    word_bytes: int
    malloc_allowed: bool
    name: str
    sections: List[Section]
    align_bytes: int
    tcm_max_array: Optional[int]
    isa: Dict[str, Any]
    custom_isa: Any
    arch: str
    abi: str

@dataclass(frozen=True)
class Budget:
    section: str
    bytes: int
    stack_bytes: int
    heap_bytes: int

@dataclass(frozen=True)
class Allocation:
    id: str
    name: str
    section: str
    dtype: str
    rows: int
    cols: int
    elem_bytes: int
    bytes: int
    align_bytes: int
    dma: bool
    dynamic: bool
    dynamic_bounds: List[int]

@dataclass(frozen=True)
class ScratchPool:
    pool_id: str
    section: str
    bytes: int
    align_bytes: int
    reuse_group: str
    live_from: int
    live_to: int

@dataclass(frozen=True)
class Workspace:
    schema_version: int
    id: str
    version: str
    algorithm_id: str
    target_profile_id: str
    target_profile_version: str
    function: str
    units: str
    malloc_allowed: bool
    stack_limit_bytes: int
    stack_peak_bytes: int
    heap_bytes: int
    overflow_policy: str
    budgets: List[Budget]
    allocations: List[Allocation]
    scratch_pools: List[ScratchPool]

@dataclass(frozen=True)
class FunctionMapping:
    name: str
    source: str
    target_profile: str
    c_symbol: str
    rust_symbol: str
    calling_conv: str
    return_slot: str
    nargout_min: int
    nargout_max: int
    varargin: bool
    varargout: bool
    reentrant: bool
    isr_safe: bool
    overflow_policy: str
    rules: List[str]
    evidence: str

_TARGET_KEYS={'schema_version','version','pointer_bits','word_bytes','malloc_allowed','align_bytes','name','id','abi','arch','tcm_max_array','isa','sections','custom_isa','_comment','_isa_comment'}
_SECTION_KEYS={'name','capacity_bytes','align_bytes','dma_capable','max_array_bytes','kind','note'}
_WS_KEYS={'schema_version','id','version','algorithm_id','target_profile_id','target_profile_version','function','units','malloc_allowed','stack_limit_bytes','stack_peak_bytes','heap_limit_bytes','heap_bytes','overflow_policy','budgets','allocations','scratch_pools','_comment'}
_BUDGET_KEYS={'section','bytes','stack_bytes','heap_bytes'}
_ALLOC_KEYS={'id','name','section','dtype','rows','cols','elem_bytes','bytes','align_bytes','dma','dynamic','dynamic_bounds'}
_SCRATCH_KEYS={'pool_id','section','bytes','align_bytes','reuse_group','live_from','live_to'}
_FUNC_KEYS={'name','source','target_profile','c_symbol','rust_symbol','calling_conv','return_slot','nargout_min','nargout_max','varargin','varargout','reentrant','isr_safe','overflow_policy','rules','evidence'}

def schema_signature():
    return {'schema_version':SCHEMA_VERSION,'target':sorted(_TARGET_KEYS),'section':sorted(_SECTION_KEYS),'workspace':sorted(_WS_KEYS),'budget':sorted(_BUDGET_KEYS),'allocation':sorted(_ALLOC_KEYS),'scratch':sorted(_SCRATCH_KEYS),'function':sorted(_FUNC_KEYS)}
def schema_hash():
    return hashlib.sha256(json.dumps(schema_signature(),sort_keys=True,separators=(',',':')).encode('utf-8')).hexdigest()
SCHEMA_HASH=schema_hash()

def validate_target_profile(d) -> TargetProfile:
    _check_keys(d, _TARGET_KEYS, 'target')
    name=_str(d.get('name', d.get('id','')), 'target.name')
    if not name: raise SchemaError('target.name missing')
    secs=[]
    for i,s in enumerate(_list(_req(d,'sections','target'),'target.sections')):
        w='target.sections[%d]'%i; _check_keys(s,_SECTION_KEYS,w)
        secs.append(Section(_str(_req(s,'name',w),w+'.name'), _int(_req(s,'capacity_bytes',w),w+'.capacity_bytes'),
            _int(s.get('align_bytes',d.get('align_bytes',8)),w+'.align_bytes'), _bool(s.get('dma_capable',False),w+'.dma_capable'),
            (_int(s['max_array_bytes'],w+'.max_array_bytes') if 'max_array_bytes' in s else None), _str(s.get('kind','ram'),w+'.kind'), _str(s.get('note',''),w+'.note')))
    return TargetProfile(_int(_req(d,'schema_version','target'),'target.schema_version'), _str(_req(d,'version','target'),'target.version'),
        _int(_req(d,'pointer_bits','target'),'target.pointer_bits'), _int(_req(d,'word_bytes','target'),'target.word_bytes'),
        _bool(_req(d,'malloc_allowed','target'),'target.malloc_allowed'), name, secs, _int(d.get('align_bytes',8),'target.align_bytes'),
        (_int(d['tcm_max_array'],'target.tcm_max_array') if 'tcm_max_array' in d else None), d.get('isa',{}), d.get('custom_isa',{}),
        _str(d.get('arch',''),'target.arch'), _str(d.get('abi',''),'target.abi'))

def validate_workspace(d) -> Workspace:
    _check_keys(d, _WS_KEYS, 'workspace')
    for k in ('schema_version','id','version','algorithm_id','target_profile_id','target_profile_version','function','units','malloc_allowed','stack_limit_bytes','stack_peak_bytes','heap_bytes','overflow_policy','budgets','allocations'):
        _req(d,k,'workspace')
    budgets=[]
    for i,b in enumerate(_list(d['budgets'],'workspace.budgets')):
        w='workspace.budgets[%d]'%i; _check_keys(b,_BUDGET_KEYS,w)
        budgets.append(Budget(_str(_req(b,'section',w),w+'.section'), _int(_req(b,'bytes',w),w+'.bytes'), _int(b.get('stack_bytes',0),w+'.stack_bytes'), _int(b.get('heap_bytes',0),w+'.heap_bytes')))
    allocs=[]
    for i,a in enumerate(_list(d['allocations'],'workspace.allocations')):
        w='workspace.allocations[%d]'%i; _check_keys(a,_ALLOC_KEYS,w)
        for k in ('id','name','section','dtype','bytes','align_bytes'):
            _req(a,k,w)
        allocs.append(Allocation(_str(a['id'],w+'.id'), _str(a['name'],w+'.name'), _str(a['section'],w+'.section'), _str(a['dtype'],w+'.dtype'),
            _int(a.get('rows',1),w+'.rows'), _int(a.get('cols',1),w+'.cols'), _int(a.get('elem_bytes',8),w+'.elem_bytes'), _int(a['bytes'],w+'.bytes'),
            _int(a['align_bytes'],w+'.align_bytes'), _bool(a.get('dma',False),w+'.dma'), _bool(a.get('dynamic',False),w+'.dynamic'), [ _int(x,w+'.dynamic_bounds') for x in _list(a.get('dynamic_bounds',[]),w+'.dynamic_bounds') ]))
    pools=[]
    for i,p in enumerate(_list(d.get('scratch_pools',[]),'workspace.scratch_pools')):
        w='workspace.scratch_pools[%d]'%i; _check_keys(p,_SCRATCH_KEYS,w)
        pools.append(ScratchPool(_str(_req(p,'pool_id',w),w+'.pool_id'), _str(_req(p,'section',w),w+'.section'), _int(_req(p,'bytes',w),w+'.bytes'), _int(_req(p,'align_bytes',w),w+'.align_bytes'), _str(_req(p,'reuse_group',w),w+'.reuse_group'), _int(_req(p,'live_from',w),w+'.live_from'), _int(_req(p,'live_to',w),w+'.live_to')))
    return Workspace(_int(d['schema_version'],'workspace.schema_version'), _str(d['id'],'workspace.id'), _str(d['version'],'workspace.version'), _str(d['algorithm_id'],'workspace.algorithm_id'),
        _str(d['target_profile_id'],'workspace.target_profile_id'), _str(d['target_profile_version'],'workspace.target_profile_version'), _str(d['function'],'workspace.function'), _str(d['units'],'workspace.units'),
        _bool(d['malloc_allowed'],'workspace.malloc_allowed'), _int(d['stack_limit_bytes'],'workspace.stack_limit_bytes'), _int(d['stack_peak_bytes'],'workspace.stack_peak_bytes'), _int(d['heap_bytes'],'workspace.heap_bytes'),
        _str(d['overflow_policy'],'workspace.overflow_policy'), budgets, allocs, pools)

def validate_function_mapping(fn) -> FunctionMapping:
    _check_keys(fn, _FUNC_KEYS, 'function')
    for k in ('name','source','target_profile','c_symbol','rust_symbol','calling_conv','return_slot','nargout_min','nargout_max','varargin','varargout','reentrant','isr_safe','overflow_policy','rules','evidence'):
        _req(fn,k,'function')
    return FunctionMapping(_str(fn['name'],'function.name'), _str(fn['source'],'function.source'), _str(fn['target_profile'],'function.target_profile'),
        _str(fn['c_symbol'],'function.c_symbol'), _str(fn['rust_symbol'],'function.rust_symbol'), _str(fn['calling_conv'],'function.calling_conv'), _str(fn['return_slot'],'function.return_slot'),
        _int(fn['nargout_min'],'function.nargout_min'), _int(fn['nargout_max'],'function.nargout_max'), _bool(fn['varargin'],'function.varargin'), _bool(fn['varargout'],'function.varargout'),
        _bool(fn['reentrant'],'function.reentrant'), _bool(fn['isr_safe'],'function.isr_safe'), _str(fn['overflow_policy'],'function.overflow_policy'), [_str(x,'function.rules') for x in _list(fn['rules'],'function.rules')], _str(fn['evidence'],'function.evidence'))

//! matlabc-runtime: MATLAB-compatible language runtime vertical slice (M1/M3).
//! Parses source text (Lexer -> Parser -> AST) and executes it on matlabc-rt kernel values.
//! Explicit Unsupported/Resolve/Index errors with identifier + line/col; no silent skip.
use matlabc_rt::{MdArray, DType};
use std::collections::HashMap;
use std::fmt;
use std::path::Path;

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum ErrKind { Syntax, Resolve, Type, Shape, Index, Unsupported, Limit, User, Internal }
#[derive(Debug, Clone)]
pub struct RtError { pub kind: ErrKind, pub identifier: String, pub message: String, pub file: String, pub line: usize, pub col: usize, pub stack: Vec<String> }
impl RtError {
    fn new(kind: ErrKind, id: &str, msg: impl Into<String>, line: usize, col: usize) -> Self {
        RtError { kind, identifier: id.into(), message: msg.into(), file: "<eval>".into(), line, col, stack: vec![format!("<eval>:{}:{}",line,col)] }
    }
    fn at(mut self, file: &str, line: usize) -> Self { if self.file == "<eval>" { self.file = file.into(); }
if self.line == 0 { self.line = line; } self.stack = vec![format!("{}:{}:{}", self.file, self.line, self.col)]; self }
}
impl fmt::Display for RtError { fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result { write!(f, "{}:{}:{}: {}: {}", self.file, self.line, self.col, self.identifier, self.message) } }
impl std::error::Error for RtError {}
pub type RtResult<T> = Result<T, RtError>;

#[derive(Debug, Clone, PartialEq)]
enum Tok { Num(f64), Ident(String), Str(String), DStr(String), Op(String), LP, RP, LB, RB, LBrace, RBrace, Comma, Semi, Newline, Colon, Dot, At, End }

fn lex(src: &str) -> RtResult<Vec<(Tok, usize, usize)>> {
    let cs: Vec<char> = src.chars().collect(); let mut i = 0; let (mut line, mut col) = (1usize, 1usize); let mut out = Vec::new();
    let two = ["&&","||","==","~=","<=",">=",".*","./",".^"];
    let mut saw_space=false; let mut in_mat:i32=0; let mut prev_operand=false;
    while i < cs.len() {
        let c = cs[i];
        if c == '\n' { out.push((Tok::Newline, line, col)); i += 1; line += 1; col = 1; saw_space=false; prev_operand=false; continue; }
        if c.is_whitespace() { saw_space=true; i += 1; col += 1; continue; }
        if c == '%' { while i < cs.len() && cs[i] != '\n' { i += 1; } continue; }
        if in_mat > 0 && saw_space && prev_operand && (c == '-' || c == '+') && i + 1 < cs.len()
            && (cs[i+1].is_ascii_digit() || cs[i+1] == '.' || cs[i+1].is_ascii_alphabetic() || cs[i+1] == '_') {
            out.push((Tok::Comma, line, col)); saw_space=false; prev_operand=false;
        }
        if c.is_ascii_digit() || (c == '.' && i + 1 < cs.len() && cs[i+1].is_ascii_digit()) {
            let st = i; while i < cs.len() && (cs[i].is_ascii_digit() || cs[i] == '.') { i += 1; }
            let t: String = cs[st..i].iter().collect(); let v: f64 = t.parse().map_err(|_| RtError::new(ErrKind::Syntax, "matlabc:LexError", format!("bad number {t}"), line, col))?;
            out.push((Tok::Num(v), line, col)); col += i - st; saw_space=false; prev_operand=true; continue;
        }
        if c.is_ascii_alphabetic() || c == '_' {
            let st = i; while i < cs.len() && (cs[i].is_ascii_alphanumeric() || cs[i] == '_') { i += 1; }
            let t: String = cs[st..i].iter().collect(); out.push((Tok::Ident(t), line, col)); col += i - st; saw_space=false; prev_operand=true; continue;
        }
        if c == '\'' {
            if prev_operand && !saw_space {
                out.push((Tok::Op("'".into()), line, col)); i += 1; col += 1; saw_space=false; prev_operand=false; continue;
            }
            i += 1; col += 1; let mut val=String::new(); let mut closed=false;
            while i < cs.len() {
                if cs[i] == '\'' { if i + 1 < cs.len() && cs[i+1] == '\'' { val.push('\''); i += 2; col += 2; continue; } i += 1; col += 1; closed=true; break; }
                if cs[i] == '\n' { break; }
                val.push(cs[i]); i += 1; col += 1;
            }
            if !closed { return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","unterminated string literal",line,col)); }
            out.push((Tok::Str(val), line, col)); saw_space=false; prev_operand=true; continue;
        }
        if c == '"' {
            i += 1; col += 1; let mut val=String::new(); let mut closed=false;
            while i < cs.len() {
                if cs[i] == '"' { if i + 1 < cs.len() && cs[i+1] == '"' { val.push('"'); i += 2; col += 2; continue; } i += 1; col += 1; closed=true; break; }
                if cs[i] == '\n' { break; }
                val.push(cs[i]); i += 1; col += 1;
            }
            if !closed { return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","unterminated string literal",line,col)); }
            out.push((Tok::DStr(val), line, col)); saw_space=false; prev_operand=true; continue;
        }
        if i + 1 < cs.len() { let s2: String = cs[i..i+2].iter().collect(); if two.contains(&s2.as_str()) { out.push((Tok::Op(s2), line, col)); i += 2; col += 2; saw_space=false; prev_operand=false; continue; } }
        let tok = match c { '(' => Some(Tok::LP), ')' => Some(Tok::RP), '[' => Some(Tok::LB), ']' => Some(Tok::RB), '{' => Some(Tok::LBrace), '}' => Some(Tok::RBrace), ',' => Some(Tok::Comma), ';' => Some(Tok::Semi), ':' => Some(Tok::Colon), '.' => Some(Tok::Dot), '@' => Some(Tok::At), '+'|'-'|'*'|'/'|'\\'|'^'|'='|'<'|'>'|'&'|'|'|'~' => Some(Tok::Op(c.to_string())), _ => None };
        if let Some(t) = tok {
            if matches!(t, Tok::LB) { in_mat += 1; }
if matches!(t, Tok::RB) { in_mat -= 1; }
            let is_operand = matches!(t, Tok::RP | Tok::RB);
            out.push((t, line, col)); i += 1; col += 1; saw_space=false; prev_operand=is_operand;
        } else { return Err(RtError::new(ErrKind::Unsupported, "matlabc:UnsupportedSyntax", format!("unsupported character {c}"), line, col)); }
    }
    out.push((Tok::End, line, col)); Ok(out)
}

#[derive(Debug, Clone)]
enum Expr { Num(f64), Str(String), StringLit(String), Var(String), FuncHandle(String), AnonHandle(Vec<String>, Box<Expr>), End, Colon, Unary(String, Box<Expr>), Transpose(Box<Expr>), Field(Box<Expr>, String), FieldIndex(Box<Expr>, Vec<Expr>), Binary(String, Box<Expr>, Box<Expr>), Apply(String, Vec<Expr>), Range(Box<Expr>, Box<Expr>), Matrix(Vec<Vec<Expr>>), CellIndex(Box<Expr>, Box<Expr>), CellLit(Vec<Expr>) }
#[derive(Debug, Clone)]
enum HandleDef { Named(String), Anon(Vec<String>, Expr, HashMap<String,Value>) }
#[derive(Debug, Clone)]
enum StmtKind { Assign(String, Expr), FieldPathAssign(String, Vec<String>, Expr), FieldIndexAssign(String, Vec<String>, Vec<Expr>, Expr), FieldCellAssign(String, Vec<String>, Expr, Expr), FieldParenCellAssign(String, Vec<String>, Vec<Expr>, Vec<Expr>), MultiAssign(Vec<String>, Expr), IdxAssign(String, Vec<Expr>, Expr), CellAssign(String, Vec<Expr>), CellIdxAssign(String, Expr, Expr), Expr(Expr), TryCatch(Vec<Stmt>, Option<String>, Vec<Stmt>), If(Vec<(Expr, Vec<Stmt>)>, Option<Vec<Stmt>>), Switch(Expr, Vec<(Expr, Vec<Stmt>)>, Option<Vec<Stmt>>), For(String, Expr, Vec<Stmt>), While(Expr, Vec<Stmt>), Break, Continue, Return }
#[derive(Debug, Clone)]
struct Stmt { kind: StmtKind, line: usize, col: usize }

#[derive(Debug, Clone)] struct FunctionDef { name:String, rets:Vec<String>, params:Vec<String>, body:Vec<Stmt>, line:usize, col:usize }
#[derive(Debug, Clone)] struct Program { functions:Vec<FunctionDef>, stmts:Vec<Stmt> }
#[derive(Debug, Clone, PartialEq, Eq)] pub struct McbcHeader { pub magic:String, pub format_version:u32, pub contract_abi:String, pub runtime_abi:String, pub compiler_version:String, pub flags:u32, pub checksum:u64 }
#[derive(Debug, Clone)] pub struct CompiledModule { pub header:McbcHeader, pub file:String, pub source_len:usize, pub function_count:usize, pub stmt_count:usize, pub cache_key:String, program:Program, source:String }
impl CompiledModule {
    pub fn to_mcbc_bytes(&self)->Vec<u8> {
        let mut out=Vec::new();
        out.extend_from_slice(format!("MCBC\t{}\t{}\t{}\t{}\t{:016x}\n", self.header.format_version,self.header.contract_abi,self.header.runtime_abi,self.header.compiler_version,self.header.checksum).as_bytes());
        out.extend_from_slice(format!("{}\t",self.file.len()).as_bytes()); out.extend_from_slice(self.file.as_bytes()); out.push(b'\n');
        out.extend_from_slice(format!("{}\t",self.source.len()).as_bytes()); out.extend_from_slice(self.source.as_bytes()); out.push(b'\n');
        out
    }
}
fn fnv1a(bytes:&[u8])->u64 { let mut h:u64=0xcbf29ce484222325; for &b in bytes { h^=b as u64; h=h.wrapping_mul(0x100000001b3); } h }
fn verify_program(p:&Program)->RtResult<()> {
    use std::collections::HashSet; let mut names=HashSet::new();
    for f in &p.functions {
        if !names.insert(f.name.clone()) { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid",format!("duplicate function {}",f.name),f.line,f.col)); }
        if f.rets.is_empty() { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid",format!("function {} has no return",f.name),f.line,f.col)); }
        let mut ps=HashSet::new(); for prm in &f.params { if !ps.insert(prm) { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid",format!("duplicate param {prm} in {}",f.name),f.line,f.col)); } }
    }
    Ok(())
}
struct Parser { ts: Vec<(Tok,usize,usize)>, p: usize }
impl Parser {
    fn new(ts: Vec<(Tok,usize,usize)>) -> Self { Parser { ts, p: 0 } }
    fn cur(&self) -> &(Tok,usize,usize) { &self.ts[self.p.min(self.ts.len()-1)] }
    fn bump(&mut self) -> (Tok,usize,usize) { let t = self.cur().clone(); if self.p < self.ts.len() { self.p += 1; } t }
    fn is_op(&self, s: &str) -> bool { matches!(&self.cur().0, Tok::Op(o) if o == s) }
    fn is_ident(&self, s: &str) -> bool { matches!(&self.cur().0, Tok::Ident(x) if x == s) }
    fn eat_sep(&mut self) { while matches!(self.cur().0, Tok::Semi | Tok::Newline) { self.bump(); } }
    fn err(&self, id: &str, msg: impl Into<String>) -> RtError { let (_,l,c)=self.cur(); RtError::new(ErrKind::Syntax, id, msg, *l, *c) }
    fn expect_ident(&mut self) -> RtResult<String> { let (t,l,c)=self.bump(); if let Tok::Ident(s)=t { Ok(s) } else { Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","expected identifier",l,c)) } }
    fn parse_program(&mut self) -> RtResult<Program> {
        let mut stmts=Vec::new(); let mut functions=Vec::new(); self.eat_sep();
        while !matches!(self.cur().0, Tok::End) {
            if self.is_ident("function") {
                let (_, line, col)=self.cur().clone(); self.bump();
                let rets = if matches!(self.cur().0, Tok::LB) { self.bump(); let mut rs=Vec::new(); loop { rs.push(self.expect_ident()?); if matches!(self.cur().0, Tok::Comma) { self.bump(); continue; } break; }
if !matches!(self.cur().0, Tok::RB) { return Err(self.err("matlabc:ParseError","function returns expect ]")); } self.bump(); rs }
                    else { vec![self.expect_ident()?] };
                if !self.is_op("=") { return Err(self.err("matlabc:ParseError","function expects =")); } self.bump();
                let name=self.expect_ident()?;
                if !matches!(self.cur().0, Tok::LP) { return Err(self.err("matlabc:ParseError","function expects (")); } self.bump();
                let mut params=Vec::new();
                if !matches!(self.cur().0, Tok::RP) { loop { params.push(self.expect_ident()?); if matches!(self.cur().0, Tok::Comma) { self.bump(); continue; } break; } }
                if !matches!(self.cur().0, Tok::RP) { return Err(self.err("matlabc:ParseError","function expects )")); } self.bump(); self.eat_sep();
                let body=self.parse_block(&["end"])?;
                if !self.is_ident("end") { return Err(self.err("matlabc:ParseError","function missing end")); } self.bump(); self.eat_sep();
                functions.push(FunctionDef{name,rets,params,body,line,col}); continue;
            }
            if let Tok::Ident(ref k)=self.cur().0 { if ["end","else","elseif","case","otherwise"].contains(&k.as_str()) { return Err(self.err("matlabc:ParseError", format!("unexpected {k}"))); } }
            stmts.push(self.parse_stmt()?); self.eat_sep();
        }
        Ok(Program{functions,stmts})
    }
    fn parse_block(&mut self, stops: &[&str]) -> RtResult<Vec<Stmt>> {
        let mut out=Vec::new(); self.eat_sep();
        loop {
            if matches!(self.cur().0, Tok::End) { break; }
            if let Tok::Ident(ref k)=self.cur().0 { if stops.contains(&k.as_str()) || ["end","else","elseif","case","otherwise"].contains(&k.as_str()) { break; } }
            out.push(self.parse_stmt()?); self.eat_sep();
        }
        Ok(out)
    }
    fn parse_stmt(&mut self) -> RtResult<Stmt> {
        let (_, line, col) = self.cur().clone();
        if self.is_ident("try") {
            self.bump(); self.eat_sep(); let body=self.parse_block(&["catch"])?;
            if !self.is_ident("catch") { return Err(self.err("matlabc:ParseError","try missing catch")); } self.bump();
            let cvar = if let Tok::Ident(ref n)=self.cur().0 { if n!="end" { Some(self.expect_ident()?) } else { None } } else { None };
            self.eat_sep(); let handler=self.parse_block(&["end"])?;
            if !self.is_ident("end") { return Err(self.err("matlabc:ParseError","try/catch missing end")); } self.bump();
            return Ok(Stmt{kind:StmtKind::TryCatch(body,cvar,handler),line,col});
        }
        if self.is_ident("if") {
            self.bump(); let c = self.parse_expr(0)?; self.eat_sep();
            let mut arms=Vec::new(); let body=self.parse_block(&["elseif","else","end"])?; arms.push((c,body));
            let mut els=None;
            loop {
                if self.is_ident("elseif") { self.bump(); let c=self.parse_expr(0)?; self.eat_sep(); let b=self.parse_block(&["elseif","else","end"])?; arms.push((c,b)); }
                else if self.is_ident("else") { self.bump(); self.eat_sep(); els=Some(self.parse_block(&["end"])?); }
                else { break; }
            }
            if !self.is_ident("end") { return Err(self.err("matlabc:ParseError","if missing end")); } self.bump();
            return Ok(Stmt{kind:StmtKind::If(arms,els),line,col});
        }
        if self.is_ident("switch") {
            self.bump(); let scrut=self.parse_expr(0)?; self.eat_sep();
            let mut arms=Vec::new(); let mut els=None;
            loop {
                if self.is_ident("case") { self.bump(); let ce=self.parse_expr(0)?; self.eat_sep(); let b=self.parse_block(&["case","otherwise","end"])?; arms.push((ce,b)); }
                else if self.is_ident("otherwise") { self.bump(); self.eat_sep(); els=Some(self.parse_block(&["case","end"])?); }
                else { break; }
            }
            if !self.is_ident("end") { return Err(self.err("matlabc:ParseError","switch missing end")); } self.bump();
            return Ok(Stmt{kind:StmtKind::Switch(scrut,arms,els),line,col});
        }
        if self.is_ident("for") {
            self.bump(); let var=self.expect_ident()?; if !self.is_op("=") { return Err(self.err("matlabc:ParseError","for expects =")); } self.bump();
            let rng=self.parse_expr(0)?; self.eat_sep(); let body=self.parse_block(&["end"])?;
            if !self.is_ident("end") { return Err(self.err("matlabc:ParseError","for missing end")); } self.bump();
            return Ok(Stmt{kind:StmtKind::For(var,rng,body),line,col});
        }
        if self.is_ident("while") {
            self.bump(); let c=self.parse_expr(0)?; self.eat_sep(); let body=self.parse_block(&["end"])?;
            if !self.is_ident("end") { return Err(self.err("matlabc:ParseError","while missing end")); } self.bump();
            return Ok(Stmt{kind:StmtKind::While(c,body),line,col});
        }
        if self.is_ident("break") { self.bump(); return Ok(Stmt{kind:StmtKind::Break,line,col}); }
        if self.is_ident("continue") { self.bump(); return Ok(Stmt{kind:StmtKind::Continue,line,col}); }
        if self.is_ident("return") { self.bump(); return Ok(Stmt{kind:StmtKind::Return,line,col}); }
        let e = self.parse_expr(0)?;
        if self.is_op("=") {
            self.bump();
            if matches!(self.cur().0, Tok::LBrace) {
                let items=self.parse_cell_literal()?;
                if let Some((root,path))=expr_field_path(&e) { return Ok(Stmt{kind:StmtKind::FieldPathAssign(root,path,Expr::CellLit(items)),line,col}); }
                match e {
                    Expr::Var(n)=>return Ok(Stmt{kind:StmtKind::CellAssign(n,items),line,col}),
                    Expr::CellIndex(base,idx)=>{ if let Expr::Var(n)=*base { return Ok(Stmt{kind:StmtKind::CellIdxAssign(n,*idx,Expr::CellLit(items)),line,col}); }
 if let Some((root,path))=expr_field_path(&base) { return Ok(Stmt{kind:StmtKind::FieldCellAssign(root,path,*idx,Expr::CellLit(items)),line,col}); } }
                    Expr::FieldIndex(base,args)=>{ if let Some((root,path))=expr_field_path(&base) { return Ok(Stmt{kind:StmtKind::FieldParenCellAssign(root,path,args,items),line,col}); } }
                    Expr::Apply(n,args)=>return Ok(Stmt{kind:StmtKind::IdxAssign(n,args,Expr::CellLit(items)),line,col}),
                    _=>{}
                }
                return Err(self.err("matlabc:ParseError","cell literal must assign to variable or cell element"));
            }
            let rhs=self.parse_expr(0)?;
            if let Some((root,path))=expr_field_path(&e) { return Ok(Stmt{kind:StmtKind::FieldPathAssign(root,path,rhs),line,col}); }
            match e { Expr::Var(n) => return Ok(Stmt{kind:StmtKind::Assign(n,rhs),line,col}), Expr::Field(..) => return Err(self.err("matlabc:ParseError","field assignment base must be variable")), Expr::FieldIndex(base,args) => { if let Some((root,path))=expr_field_path(&base) { return Ok(Stmt{kind:StmtKind::FieldIndexAssign(root,path,args,rhs),line,col}); }
 return Err(self.err("matlabc:ParseError","field index assignment base must be field path")); }, Expr::Apply(n,args) => return Ok(Stmt{kind:StmtKind::IdxAssign(n,args,rhs),line,col}), Expr::CellIndex(base,idx) => { if let Expr::Var(n)=*base { return Ok(Stmt{kind:StmtKind::CellIdxAssign(n,*idx,rhs),line,col}); }
 if let Some((root,path))=expr_field_path(&base) { return Ok(Stmt{kind:StmtKind::FieldCellAssign(root,path,*idx,rhs),line,col}); }
 return Err(self.err("matlabc:ParseError","cell index assignment base must be variable")); }, Expr::Matrix(rows) if rows.len()==1 && !rows[0].is_empty() && rows[0].iter().all(|x| matches!(x,Expr::Var(_))) => { let names=rows[0].iter().map(|x| if let Expr::Var(n)=x { n.clone() } else { unreachable!() }).collect(); return Ok(Stmt{kind:StmtKind::MultiAssign(names,rhs),line,col}); }, _ => return Err(self.err("matlabc:ParseError","invalid assignment target")) }
        }
        Ok(Stmt{kind:StmtKind::Expr(e),line,col})
    }
    fn parse_cell_literal(&mut self) -> RtResult<Vec<Expr>> {
        if !matches!(self.cur().0, Tok::LBrace) { return Err(self.err("matlabc:ParseError","cell literal expects {")); }
        self.bump(); let mut items=Vec::new();
        if matches!(self.cur().0, Tok::RBrace) { self.bump(); return Ok(items); }
        loop {
            items.push(self.parse_expr(0)?);
            if matches!(self.cur().0, Tok::Comma) || matches!(self.cur().0, Tok::Semi) || matches!(self.cur().0, Tok::Newline) { self.bump(); }
            if matches!(self.cur().0, Tok::RBrace) { self.bump(); break; }
            if matches!(self.cur().0, Tok::End) { return Err(self.err("matlabc:ParseError","cell literal missing }")); }
        }
        Ok(items)
    }
    fn prec(op: &str) -> Option<(u8, bool)> { match op { "||"=>Some((1,false)), "&&"=>Some((2,false)), "|"=>Some((3,false)), "&"=>Some((4,false)), "=="|"~="|"<"|"<="|">"|">="=>Some((5,false)), "+"|"-"=>Some((6,false)), "*"|"/"|"\\"|".*"|"./"=>Some((7,false)), "^"|".^"=>Some((8,true)), _=>None } }
    fn parse_expr(&mut self, minp: u8) -> RtResult<Expr> {
        let mut lhs = self.parse_unary()?;
        loop {
            if matches!(self.cur().0, Tok::Colon) && minp <= 5 {
                // only treat colon as range when not directly after '(' or ',' -> parser context handles primary Colon
                self.bump(); let rhs=self.parse_expr(6)?; lhs=Expr::Range(Box::new(lhs),Box::new(rhs)); continue;
            }
            let op = match &self.cur().0 { Tok::Op(o) => o.clone(), _ => break };
            let (prec, right) = match Self::prec(&op) { Some(v)=>v, None=>break };
            if prec < minp { break; }
            self.bump(); let rhs = self.parse_expr(if right { prec } else { prec+1 })?; lhs = Expr::Binary(op, Box::new(lhs), Box::new(rhs));
        }
        Ok(lhs)
    }
    fn parse_unary(&mut self) -> RtResult<Expr> {
        if let Tok::Op(o)=&self.cur().0 { if ["+","-","~"].contains(&o.as_str()) { let op=o.clone(); self.bump(); return Ok(Expr::Unary(op, Box::new(self.parse_unary()?))); } }
        self.parse_primary()
    }
    fn parse_primary(&mut self) -> RtResult<Expr> {
        let mut e = self.parse_primary_raw()?;
        loop {
            if self.is_op("'") { self.bump(); e = Expr::Transpose(Box::new(e)); }
            else if matches!(self.cur().0, Tok::Dot) { self.bump(); let f=self.expect_ident()?; e = Expr::Field(Box::new(e), f); }
            else if matches!(self.cur().0, Tok::LBrace) { self.bump(); let idx=self.parse_expr(0)?; if !matches!(self.cur().0, Tok::RBrace) { return Err(self.err("matlabc:ParseError","cell index expects }")); } self.bump(); e = Expr::CellIndex(Box::new(e), Box::new(idx)); }
            else if matches!(self.cur().0, Tok::LP) {
                if !matches!(&e, Expr::Field(_,_)|Expr::FieldIndex(_,_)|Expr::CellIndex(_,_)) { break; }
                self.bump(); let mut args=Vec::new();
                if !matches!(self.cur().0, Tok::RP) { loop { args.push(self.parse_expr(0)?); if matches!(self.cur().0, Tok::Comma) { self.bump(); continue; } break; } }
                let (t2,l2,c2)=self.bump(); if !matches!(t2,Tok::RP) { return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","expected )",l2,c2)); }
                e = Expr::FieldIndex(Box::new(e), args);
            }
            else { break; }
        }
        Ok(e)
    }
    fn parse_primary_raw(&mut self) -> RtResult<Expr> {
        let (t,l,c)=self.bump();
        match t {
            Tok::Num(v)=>Ok(Expr::Num(v)),
            Tok::Str(s)=>Ok(Expr::Str(s)),
            Tok::DStr(s)=>Ok(Expr::StringLit(s)),
            Tok::Colon=>Ok(Expr::Colon),
            Tok::At=>{
                let (t2,l2,c2)=self.bump();
                match t2 {
                    Tok::Ident(name)=>Ok(Expr::FuncHandle(name)),
                    Tok::LP=>{
                        let mut params=Vec::new();
                        if !matches!(self.cur().0,Tok::RP) { loop { params.push(self.expect_ident()?); if matches!(self.cur().0,Tok::Comma) { self.bump(); continue; } break; } }
                        if !matches!(self.cur().0,Tok::RP) { return Err(self.err("matlabc:ParseError","anonymous handle expects )")); }
                        self.bump();
                        let body=self.parse_expr(0)?;
                        Ok(Expr::AnonHandle(params,Box::new(body)))
                    }
                    _=>Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","function handle expects identifier",l2,c2)),
                }
            }
            Tok::LP=>{ let e=self.parse_expr(0)?; let (t2,l2,c2)=self.bump(); if !matches!(t2,Tok::RP){return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","expected )",l2,c2));} Ok(e) }
            Tok::LBrace=>{ let mut items=Vec::new(); loop { if matches!(self.cur().0, Tok::RBrace) { self.bump(); break; } items.push(self.parse_expr(0)?); if matches!(self.cur().0, Tok::Comma)|matches!(self.cur().0, Tok::Semi)|matches!(self.cur().0, Tok::Newline) { self.bump(); }
if matches!(self.cur().0, Tok::RBrace) { self.bump(); break; }
if matches!(self.cur().0, Tok::End) { return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","cell literal missing }",l,c)); } } Ok(Expr::CellLit(items)) }
            Tok::LB=>{ if matches!(self.cur().0, Tok::RB) { self.bump(); return Ok(Expr::Matrix(Vec::new())); } let mut rows=Vec::new(); let mut row=Vec::new(); while !matches!(self.cur().0, Tok::RB) { if matches!(self.cur().0, Tok::Semi) { self.bump(); rows.push(row); row=Vec::new(); continue; }
if matches!(self.cur().0, Tok::Comma) { self.bump(); continue; } row.push(self.parse_expr(0)?); }
                let _=self.bump(); if !row.is_empty() || rows.is_empty() { rows.push(row); }
if rows.iter().any(|r|r.is_empty()) { return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","empty matrix row",l,c)); } Ok(Expr::Matrix(rows)) }
            Tok::Ident(name)=>{
                if name=="end" { return Ok(Expr::End); }
                if matches!(self.cur().0, Tok::LP) { self.bump(); let mut args=Vec::new(); if !matches!(self.cur().0, Tok::RP) { loop { args.push(self.parse_expr(0)?); if matches!(self.cur().0, Tok::Comma) { self.bump(); continue; } break; } } let (t2,l2,c2)=self.bump(); if !matches!(t2,Tok::RP){return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","expected )",l2,c2));} return Ok(Expr::Apply(name,args)); }
                Ok(Expr::Var(name))
            }
            other => Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError",format!("unexpected token {:?}",other),l,c)),
        }
    }
}

#[derive(Debug, Clone)]
pub struct EvalOutput { pub output: String, pub last: Option<MdArray> }
#[derive(Debug, Clone)]
pub enum ReplResponse { Complete(EvalOutput), Incomplete(String) }
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct WorkspaceEntry { pub name: String, pub shape: Vec<usize> }
impl WorkspaceEntry { pub fn format(&self) -> String { format!("{}: {:?} (numel={})", self.name, self.shape, self.shape.iter().product::<usize>()) } }
#[derive(Debug, Clone, PartialEq)]
enum Flow { Next, Break, Continue, Return }

#[derive(Debug, Clone)]
pub enum Value { Numeric(MdArray), Char(MdArray), String(MdArray), Cell(Vec<MdArray>), StringArray(Vec<MdArray>), CellTree(ValueTree), Struct(Vec<(String, Value)>) }
#[derive(Debug, Clone)]
pub enum ValueTree { Numeric(MdArray), Char(MdArray), String(MdArray), Cell(Vec<ValueTree>), StringArray(Vec<MdArray>), Struct(Vec<(String, ValueTree)>) }
impl ValueTree {
    pub fn is_nested(&self) -> bool { match self { ValueTree::Cell(items)=>items.iter().any(|x| matches!(x,ValueTree::Cell(_)) || x.is_nested()), ValueTree::Struct(items)=>items.iter().any(|(_,x)| x.is_nested() || matches!(x,ValueTree::Cell(_))), _=>false } }
    pub fn node_kind(&self) -> &'static str { match self { ValueTree::Numeric(v)=>v.dtype().name(), ValueTree::Char(_)=>"char", ValueTree::String(_)=>"string", ValueTree::Cell(_)=>"cell_tree", ValueTree::StringArray(_)=>"string_array", ValueTree::Struct(_)=>"struct" } }
}
fn value_path_guard(what:&str, line:usize, col:usize)->RtError { RtError::new(ErrKind::Internal,"matlabc:ValuePathViolation",format!("{what} reached numeric core path; use Value API"),line,col) }
fn md_ref(v:&Value)->Option<&MdArray> { match v { Value::Numeric(a)|Value::Char(a)|Value::String(a)=>Some(a), Value::Cell(_)|Value::StringArray(_)|Value::CellTree(_)|Value::Struct(_)=>None } }
impl Value {
    pub fn from_mdarray(v: MdArray) -> Value { match v.dtype() { DType::Char => Value::Char(v), DType::String => Value::String(v), _ => Value::Numeric(v) } }
    #[allow(clippy::result_unit_err)]
    pub fn to_mdarray(self) -> Result<MdArray, ()> { match self { Value::Numeric(v) | Value::Char(v) | Value::String(v) => Ok(v), Value::Cell(_) | Value::StringArray(_) | Value::CellTree(_) | Value::Struct(_) => Err(()) } }
    pub fn type_name(&self) -> &'static str { match self { Value::Numeric(v) => v.dtype().name(), Value::Char(_) => "char", Value::String(_) => "string", Value::Cell(_) => "cell", Value::StringArray(_) => "string", Value::CellTree(_) => "cell", Value::Struct(_) => "struct" } }
    pub fn class_name(&self) -> &'static str { match self { Value::Numeric(v) => match v.dtype() { DType::F64=>"double", DType::F32=>"single", DType::I64=>"int64", DType::I32=>"int32", DType::U32=>"uint32", DType::Bool=>"logical", DType::Char=>"char", DType::String=>"string" }, Value::Char(_)=>"char", Value::String(_)=>"string", Value::Cell(_)=>"cell", Value::StringArray(_)=>"string", Value::CellTree(_)=>"cell", Value::Struct(_)=>"struct" } }
    pub fn is_string(&self) -> bool { matches!(self, Value::String(_) | Value::StringArray(_)) }
    pub fn is_char(&self) -> bool { matches!(self, Value::Char(_)) }
    pub fn is_cell(&self) -> bool { matches!(self, Value::Cell(_) | Value::CellTree(_)) }
    pub fn is_struct(&self) -> bool { matches!(self, Value::Struct(_)) }
    pub fn binary_op(&self, op:&str, other:&Value) -> Option<RtResult<Value>> {
        if !self.is_string() && !other.is_string() { return None; }
        if let (Value::String(a),Value::String(b))=(self,other) { match string_binary(op,a,b) { Ok(m)=>Some(Ok(Value::from_mdarray(m))), Err(e)=>Some(Err(e)) } }
        else { Some(Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string mixed with non-string in operator",0,0))) }
    }
    pub fn as_text(&self) -> Option<String> { match self { Value::Char(m)|Value::String(m)=>as_ascii_string(m), _=>None } }
    fn text_dtype(&self) -> Option<DType> { match self { Value::Char(_)=>Some(DType::Char), Value::String(_)=>Some(DType::String), _=>None } }
    pub fn strcat_with(list:&[Value]) -> RtResult<Value> {
        if list.is_empty() { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs","strcat expects at least 1 arg",0,0)); }
        let mut any_string=false; let mut txt=String::new();
        for v in list { let dt=v.text_dtype().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strcat expects char/string rows",0,0))?; if dt==DType::String { any_string=true; } let t=v.as_text().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strcat expects row char/string",0,0))?; txt.push_str(&t); }
        let dt=if any_string {DType::String} else {DType::Char}; Ok(Value::from_mdarray(text_to_md(&txt,dt)?))
    }
    pub fn strcmp_with(&self, other:&Value, insensitive:bool) -> Value {
        let ok=matches!(self,Value::Char(_)|Value::String(_)) && matches!(other,Value::Char(_)|Value::String(_));
        if !ok { return Value::Numeric(MdArray::scalar(0.0)); }
        let eq=match (self.as_text(),other.as_text()) { (Some(a),Some(b)) => if insensitive {a.to_lowercase()==b.to_lowercase()} else {a==b}, _=>false };
        Value::Numeric(MdArray::scalar(if eq {1.0} else {0.0}))
    }
    pub fn strrep_with(&self, old:&Value, newv:&Value) -> RtResult<Value> {
        let dts=self.text_dtype().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strrep expects char/string",0,0))?;
        let dto=old.text_dtype().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strrep expects char/string",0,0))?;
        let dtn=newv.text_dtype().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strrep expects char/string",0,0))?;
        let sa=self.as_text().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strrep expects row char/string",0,0))?;
        let so=old.as_text().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strrep expects row char/string",0,0))?;
        let sn=newv.as_text().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strrep expects row char/string",0,0))?;
        let txt=if so.is_empty() {sa} else {sa.replace(&so,&sn)};
        let any=dts==DType::String||dto==DType::String||dtn==DType::String;
        Ok(Value::from_mdarray(text_to_md(&txt,if any {DType::String} else {DType::Char})?))
    }
    pub fn strfind_with(&self, pat:&Value) -> RtResult<Value> {
        let _=self.text_dtype().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strfind expects char/string",0,0))?;
        let _=pat.text_dtype().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strfind expects char/string",0,0))?;
        let sa=self.as_text().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strfind expects row char/string",0,0))?;
        let sb=pat.as_text().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strfind expects row char/string",0,0))?;
        let cs:Vec<char>=sa.chars().collect(); let pp:Vec<char>=sb.chars().collect(); let mut out=Vec::new();
        if !pp.is_empty() && pp.len()<=cs.len() { for i in 0..=(cs.len()-pp.len()) { if cs[i..i+pp.len()]==pp[..] { out.push((i+1) as f64); } } }
        Ok(Value::Numeric(MdArray::from_vec(&[out.len()],out).map_err(map_kerr)?))
    }
    pub fn strtrim_with(&self) -> RtResult<Value> {
        let dt=self.text_dtype().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strtrim expects char/string",0,0))?;
        let txt=self.as_text().ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","strtrim expects row char/string",0,0))?;
        Ok(Value::from_mdarray(text_to_md(txt.trim(),dt)?))
    }
    pub fn to_tree(&self) -> ValueTree { match self {
        Value::Numeric(m)=>ValueTree::Numeric(m.clone()), Value::Char(m)=>ValueTree::Char(m.clone()), Value::String(m)=>ValueTree::String(m.clone()),
        Value::Cell(v)=>ValueTree::Cell(v.iter().cloned().map(Value::from_mdarray).map(|x|x.to_tree()).collect()), Value::StringArray(rows)=>ValueTree::StringArray(rows.clone()), Value::CellTree(t)=>t.clone(),
        Value::Struct(items)=>ValueTree::Struct(items.iter().map(|(k,v)|(k.clone(),v.to_tree())).collect()),
    } }
    pub fn from_tree(t:&ValueTree) -> Option<Value> { match t {
        ValueTree::Numeric(m)=>Some(Value::Numeric(m.clone())), ValueTree::Char(m)=>Some(Value::Char(m.clone())), ValueTree::String(m)=>Some(Value::String(m.clone())), ValueTree::StringArray(rows)=>Some(Value::StringArray(rows.clone())),
        ValueTree::Cell(_)=>Some(Value::CellTree(t.clone())),
        ValueTree::Struct(items)=>{ let mut out=Vec::new(); for (k,it) in items { out.push((k.clone(),Value::from_tree(it)?)); } Some(Value::Struct(out)) }
    } }
    pub fn index_linear(&self, idx: usize) -> Option<Value> {
        let m=md_ref(self)?;
        if idx<1 || idx>m.numel() { return None; }
        m.get_linear_i64(idx as i64).ok().map(Value::from_mdarray)
    }
    pub fn slice_linear(&self, start:usize, end:usize) -> Option<Value> {
        let m=md_ref(self)?;
        m.slice_linear(start,end).ok().map(Value::from_mdarray)
    }
    pub fn flatten_value(&self) -> Option<Value> {
        let m=md_ref(self)?;
        MdArray::from_vec_dtype(m.dtype(),&[m.numel()],m.values().to_vec()).ok().map(Value::from_mdarray)
    }
    pub fn gather_linear(&self, idx:&[usize]) -> Option<Value> {
        let m=md_ref(self)?; let mut data=Vec::with_capacity(idx.len());
        for &k in idx { if k<1 || k>m.numel() { return None; } let v=m.get_linear_i64(k as i64).ok()?; data.push(v.values()[0]); }
        MdArray::from_vec_dtype(m.dtype(),&[data.len()],data).ok().map(Value::from_mdarray)
    }
    pub fn row_value(&self, row:usize) -> Option<Value> {
        let m=md_ref(self)?; let sh=m.shape(); if sh.len()!=2 || row<1 || row>sh[0] { return None; }
        let (r,c)=(sh[0],sh[1]); let mut data=Vec::with_capacity(c);
        for j in 0..c { data.push(m.values()[row-1+j*r]); }
        MdArray::from_vec_dtype(m.dtype(),&[1,c],data).ok().map(Value::from_mdarray)
    }
    pub fn col_value(&self, col:usize) -> Option<Value> {
        let m=md_ref(self)?; let sh=m.shape(); if sh.len()!=2 || col<1 || col>sh[1] { return None; }
        let r=sh[0]; let mut data=Vec::with_capacity(r);
        for i in 0..r { data.push(m.values()[i+(col-1)*r]); }
        MdArray::from_vec_dtype(m.dtype(),&[r,1],data).ok().map(Value::from_mdarray)
    }
    pub fn index_2d(&self, row:usize, col:usize) -> Option<Value> {
        let m=md_ref(self)?; let sh=m.shape(); if sh.len()!=2 || row<1 || row>sh[0] || col<1 || col>sh[1] { return None; }
        let k=(row-1)+(col-1)*sh[0]+1; m.get_linear_i64(k as i64).ok().map(Value::from_mdarray)
    }
}
fn expr_field_path(e:&Expr)->Option<(String,Vec<String>)> {
    match e {
        Expr::Field(base,field)=>{
            let mut p=match &**base { Expr::Var(n)=>(n.clone(),Vec::new()), Expr::Field(_,_)=>expr_field_path(base)?, _=>return None };
            p.1.push(field.clone()); Some(p)
        }
        _=>None,
    }
}
fn set_struct_path(fields:&mut Vec<(String,Value)>, path:&[String], val:Value, line:usize, col:usize)->RtResult<()> {
    if path.is_empty() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","empty field path",line,col)); }
    let head=&path[0];
    if path.len()==1 {
        if let Some((_,slot))=fields.iter_mut().find(|(k,_)|k==head) { *slot=val; } else { fields.push((head.clone(),val)); }
        return Ok(());
    }
    let idx=if let Some(i)=fields.iter().position(|(k,_)|k==head) { i } else { fields.push((head.clone(),Value::Struct(Vec::new()))); fields.len()-1 };
    let child=match &mut fields[idx].1 { Value::Struct(nested)=>nested, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("field {head} is not a struct"),line,col)) };
    set_struct_path(child,&path[1..],val,line,col)
}
fn get_struct_path_mut<'a>(fields:&'a mut [(String,Value)], path:&[String], line:usize, col:usize) -> RtResult<&'a mut Value> {
    if path.is_empty() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","empty field path",line,col)); }
    let head=&path[0];
    let idx=fields.iter().position(|(k,_)|k==head).ok_or_else(|| RtError::new(ErrKind::Index,"MATLAB:nonExistentField",format!("reference to non-existent field {head}"),line,col))?;
    if path.len()==1 { return Ok(&mut fields[idx].1); }
    let child=match &mut fields[idx].1 { Value::Struct(nested)=>nested, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("field {head} is not a struct"),line,col)) };
    get_struct_path_mut(child,&path[1..],line,col)
}
pub struct Runtime { env: HashMap<String, Value>, handles: HashMap<String, HandleDef>, functions: HashMap<String, FunctionDef>, cache: HashMap<String, CompiledModule>, cache_hits: u64, cache_misses: u64, call_depth: usize, cur_nargin: usize, cur_nargout: usize, repl_buffer: String, repl_history: Vec<String>, interrupt: bool, last_error: Option<RtError>, error_vars: HashMap<String, RtError>, warnings: Vec<String>, pub output: String, file: String }
impl Default for Runtime {
    fn default() -> Self {
        Self::new()
    }
}

impl Runtime {
    pub fn new() -> Self { Runtime { env: HashMap::new(), handles: HashMap::new(), functions: HashMap::new(), cache: HashMap::new(), cache_hits: 0, cache_misses: 0, call_depth: 0, cur_nargin: 0, cur_nargout: 0, repl_buffer: String::new(), repl_history: Vec::new(), interrupt: false, last_error: None, error_vars: HashMap::new(), warnings: Vec::new(), output: String::new(), file: "<eval>".into() } }
    fn set_md(&mut self, name:&str, v:MdArray) { self.env.insert(name.to_string(), Value::from_mdarray(v)); }
    pub fn get_var(&self, name: &str) -> Option<&MdArray> { self.env.get(name).and_then(md_ref) }
    pub fn get_value(&self, name: &str) -> Option<Value> { self.env.get(name).cloned() }
    pub fn snapshot_trees(&self) -> HashMap<String,ValueTree> { self.env.iter().map(|(k,v)|(k.clone(),v.to_tree())).collect() }
    pub fn cache_stats(&self) -> (u64, u64) { (self.cache_hits, self.cache_misses) }
    pub fn compile(&self, src: &str, file: &str) -> RtResult<CompiledModule> {
        let ts=lex(src).map_err(|e| e.at(file,0))?; let mut ps=Parser::new(ts); let program=ps.parse_program().map_err(|e| e.at(file,0))?;
        verify_program(&program)?;
        let mut hb=Vec::new(); hb.extend_from_slice(b"MCBC|"); hb.extend_from_slice(file.as_bytes()); hb.push(0); hb.extend_from_slice(src.as_bytes()); hb.extend_from_slice(b"|0.2|0.1|0.1");
        let checksum=fnv1a(&hb);
        let cache_key=format!("{:016x}|{}|0.2|0.1|0.1", fnv1a(format!("{file}{src}").as_bytes()), file);
        let header=McbcHeader{magic:"MCBC".into(),format_version:1,contract_abi:"0.2".into(),runtime_abi:"0.1".into(),compiler_version:"0.1".into(),flags:0,checksum};
        let stmt_count=program.stmts.len()+program.functions.iter().map(|f|f.body.len()).sum::<usize>();
        Ok(CompiledModule{header,file:file.into(),source_len:src.len(),function_count:program.functions.len(),stmt_count,cache_key,program,source:src.to_string()})
    }
    fn compile_cached(&mut self, src:&str, file:&str)->RtResult<CompiledModule> {
        let key=format!("{:016x}|{}|0.2|0.1|0.1", fnv1a(format!("{file}{src}").as_bytes()), file);
        if let Some(m)=self.cache.get(&key) { self.cache_hits+=1; return Ok(m.clone()); }
        self.cache_misses+=1; let m=self.compile(src,file)?; self.cache.insert(key,m.clone()); Ok(m)
    }
    pub fn dump_mcbc(&self, src: &str, file: &str) -> RtResult<Vec<u8>> { let m=self.compile(src,file)?; Ok(m.to_mcbc_bytes()) }
    pub fn load_mcbc(&self, bytes: &[u8]) -> RtResult<CompiledModule> {
        let txt=std::str::from_utf8(bytes).map_err(|_| RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","non-utf8 mcbc",0,0))?;
        let (hdr,rest)=txt.split_once('\n').ok_or_else(|| RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","missing header",0,0))?;
        let hp:Vec<&str>=hdr.split('\t').collect();
        if hp.len()!=6 || hp[0]!="MCBC" { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","bad magic/header",0,0)); }
        if hp[1]!="1" || hp[2]!="0.2" || hp[3]!="0.1" { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeVersionMismatch","unsupported mcbc format/ABI",0,0)); }
        let want=u64::from_str_radix(hp[5],16).map_err(|_| RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","bad checksum field",0,0))?;
        let (flen_s,rest1)=rest.split_once('\t').ok_or_else(|| RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","missing file len",0,0))?;
        let flen:usize=flen_s.parse().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","bad file len",0,0))?;
        if rest1.len()<flen+1 || !rest1[flen..].starts_with('\n') { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","truncated file field",0,0)); }
        let file=&rest1[..flen]; let rest2=&rest1[flen+1..];
        let (slen_s,rest3)=rest2.split_once('\t').ok_or_else(|| RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","missing source len",0,0))?;
        let slen:usize=slen_s.parse().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","bad source len",0,0))?;
        if rest3.len()!=slen+1 || !rest3.ends_with('\n') { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","trailing bytes/source len mismatch",0,0)); }
        let source=&rest3[..slen];
        let mut hb=Vec::new(); hb.extend_from_slice(b"MCBC|"); hb.extend_from_slice(file.as_bytes()); hb.push(0); hb.extend_from_slice(source.as_bytes()); hb.extend_from_slice(b"|0.2|0.1|0.1");
        if fnv1a(&hb)!=want { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","checksum mismatch",0,0)); }
        self.compile(source,file)
    }
    pub fn eval_file_cached(&mut self, path: &Path, cache_dir: &Path) -> RtResult<EvalOutput> {
        let src=std::fs::read_to_string(path).map_err(|e| RtError::new(ErrKind::Internal,"matlabc:SourceRead",e.to_string(),0,0))?;
        let file=path.to_string_lossy().to_string();
        std::fs::create_dir_all(cache_dir).map_err(|e| RtError::new(ErrKind::Internal,"matlabc:CacheIO",e.to_string(),0,0))?;
        let key=format!("{:016x}", fnv1a(format!("{file}\0{src}").as_bytes())); let cp=cache_dir.join(format!("{key}.mcbc"));
        if cp.is_file() { let bytes=std::fs::read(&cp).map_err(|e| RtError::new(ErrKind::Internal,"matlabc:CacheIO",e.to_string(),0,0))?; let _m=self.load_mcbc(&bytes)?; }
        else { let bytes=self.dump_mcbc(&src,&file)?; std::fs::write(&cp,&bytes).map_err(|e| RtError::new(ErrKind::Internal,"matlabc:CacheIO",e.to_string(),0,0))?; }
        self.eval_source(&src,&file)
    }
    pub fn eval_str(&mut self, src: &str) -> RtResult<EvalOutput> { self.eval_source(src, "<eval>") }
    fn capture_handle(&self, e:&Expr) -> Option<HandleDef> {
        match e {
            Expr::FuncHandle(name)=>Some(HandleDef::Named(name.clone())),
            Expr::AnonHandle(params,body)=>Some(HandleDef::Anon(params.clone(),(**body).clone(),self.env.clone())),
            Expr::Var(name)=>self.handles.get(name).cloned(),
            _=>None,
        }
    }
    fn call_anon(&mut self, params:&[String], body:&Expr, args:&[MdArray], captured:Option<&HashMap<String,Value>>, line:usize, col:usize) -> RtResult<MdArray> {
        if params.len()!=args.len() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("anonymous handle expects {} inputs, got {}",params.len(),args.len()),line,col)); }
        if self.call_depth>=64 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","call depth > 64",line,col)); }
        let saved=self.env.clone();
        if let Some(env)=captured { self.env=env.clone(); }
        for (p,a) in params.iter().zip(args.iter()) { self.env.insert(p.clone(),Value::from_mdarray(a.clone())); }
        self.call_depth+=1;
        let res=self.eval_expr_md(body,None,line,col);
        self.call_depth-=1; self.env=saved;
        res
    }
    fn call_handle(&mut self, h:&HandleDef, args:Vec<MdArray>, line:usize, col:usize) -> RtResult<MdArray> {
        match h {
            HandleDef::Anon(params,body,env)=>self.call_anon(params,body,&args,Some(env),line,col),
            HandleDef::Named(name)=>{
                if let Some(fd)=self.functions.get(name).cloned() {
                    let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false); let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
                    if args.len()<fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs",format!("{name} expects at least {} args",fixed),line,col)); }
                    if !has_va && args.len()>fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects {} args",fixed),line,col)); }
                    let outs=self.call_user(&fd,args,1,line,col)?;
                    return outs.into_iter().next().ok_or_else(|| RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("function handle {name} returned no outputs"),line,col));
                }
                let unary=["length","numel","isempty","ischar","isstring","islogical","class","sum","mean","max","min"];
                let binary=["plus","max","min"];
                if unary.contains(&name.as_str()) && !((name=="max" || name=="min") && args.len()==2) {
                    if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} handle expects 1 arg"),line,col)); }
                    let a=&args[0];
                    return match name.as_str() {
                        "length"=>Ok(MdArray::scalar(value_tree_length(&ValueTree::Numeric(a.clone())))),
                        "numel"=>Ok(MdArray::scalar(value_tree_numel(&ValueTree::Numeric(a.clone())))),
                        "isempty"=>Ok(MdArray::scalar(if a.numel()==0 {1.0} else {0.0})),
                        "ischar"=>Ok(MdArray::scalar(if a.dtype()==DType::Char {1.0} else {0.0})),
                        "isstring"=>Ok(MdArray::scalar(if a.dtype()==DType::String {1.0} else {0.0})),
                        "islogical"=>Ok(MdArray::scalar(if a.dtype()==DType::Bool {1.0} else {0.0})),
                        "class"=>ascii_md(Value::from_mdarray(a.clone()).class_name()),
                        "sum"=>Ok(a.sum_auto()),
                        "mean"=>Ok(a.mean_auto()),
                        "max"=>Ok(a.max_auto()),
                        "min"=>Ok(a.min_auto()),
                        _=>unreachable!(),
                    };
                }
                if binary.contains(&name.as_str()) {
                    if args.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs",format!("{name} handle expects 2 args"),line,col)); }
                    return match name.as_str() {
                        "plus"=>args[0].add(&args[1]).map_err(map_kerr),
                        "max"=>map_binary(&args[0],&args[1],f64::max),
                        "min"=>map_binary(&args[0],&args[1],f64::min),
                        _=>unreachable!(),
                    };
                }
                Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("builtin function handle {name} direct call not in slice"),line,col))
            }
        }
    }
    fn call_user_values(&mut self, fd:&FunctionDef, vals:Vec<Value>, nargout:usize, line:usize, col:usize) -> RtResult<Vec<MdArray>> {
        if self.call_depth>=64 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","call depth > 64",line,col)); }
        let saved=std::mem::take(&mut self.env); let mut local:HashMap<String,Value>=HashMap::new(); let argn=vals.len();
        let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false); let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
        for (p,v) in fd.params.iter().take(fixed).zip(vals.iter()) { local.insert(p.clone(),v.clone()); }
        if has_va {
            let mut data=Vec::new();
            for v in vals[fixed..].iter() {
                match v { Value::Numeric(m) if m.numel()==1=>data.push(m.scalar_value().map_err(map_kerr)?), _=>{ self.env=saved; return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","non-numeric varargin value",line,col)); } }
            }
            local.insert("varargin".into(), Value::from_mdarray(MdArray::from_vec(&[data.len()],data).map_err(map_kerr)?));
        }
        let old_in=self.cur_nargin; let old_out=self.cur_nargout; self.cur_nargin=argn; self.cur_nargout=nargout;
        self.env=local; self.call_depth+=1;
        let mut flast=None; let rflow=self.exec_block(&fd.body,&mut flast);
        let mut outs=Vec::new(); let mut missing=None;
        for rn in &fd.rets { if let Some(v)=self.env.get(rn).and_then(md_ref) { outs.push(v.clone()); } else { missing=Some(rn.clone()); break; } }
        let curfile=self.file.clone();
        self.env=saved; self.call_depth-=1; self.cur_nargin=old_in; self.cur_nargout=old_out;
        let _fl=rflow.map_err(|mut e| { e.stack.push(format!("at {} ({}:{}:{})",fd.name,curfile,line,col)); if e.line==0 { e.at(&curfile,line) } else { e } })?;
        if let Some(rn)=missing { return Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("function {} did not set return {}",fd.name,rn),line,col)); }
        Ok(outs)
    }
    fn call_error_handler(&mut self, h:&HandleDef, err:&RtError, argv:&[MdArray], line:usize, col:usize) -> RtResult<Value> {
        let efields=vec![
            ("identifier".to_string(),Value::Char(text_to_md(&err.identifier,DType::Char)?)),
            ("message".to_string(),Value::Char(text_to_md(&err.message,DType::Char)?)),
            ("line".to_string(),Value::Numeric(MdArray::scalar(err.line as f64))),
            ("col".to_string(),Value::Numeric(MdArray::scalar(err.col as f64))),
        ];
        let errval=Value::Struct(efields);
        match h {
            HandleDef::Anon(params,body,captured)=>{
                if params.is_empty() || (params.len()!=1 && params.len()!=argv.len()+1) { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun ErrorHandler expects 1 or {} args, got {}",argv.len()+1,params.len()),line,col)); }
                if self.call_depth>=64 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","call depth > 64",line,col)); }
                let saved=self.env.clone(); self.env=captured.clone();
                self.env.insert(params[0].clone(),errval);
                if params.len()>1 { for (p,a) in params[1..].iter().zip(argv.iter()) { self.env.insert(p.clone(),Value::from_mdarray(a.clone())); } }
                self.call_depth+=1;
                let res=self.eval_value_expr(body,None,line,col);
                self.call_depth-=1; self.env=saved;
                res
            }
            HandleDef::Named(name)=>{
                let fd=self.functions.get(name).cloned().ok_or_else(|| RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("cellfun ErrorHandler unknown function handle {name}"),line,col))?;
                let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false); let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
                if fixed!=1 && fixed!=argv.len()+1 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("named ErrorHandler {name} expects 1 or {} args",argv.len()+1),line,col)); }
                let mut vals=vec![errval];
                if fixed>1 { for a in argv { vals.push(Value::from_mdarray(a.clone())); } }
                let out=self.call_user_values(&fd,vals,1,line,col)?.into_iter().next().ok_or_else(|| RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("named ErrorHandler {name} returned no outputs"),line,col))?;
                Ok(Value::from_mdarray(out))
            }
        }
    }
    fn eval_cellfun(&mut self, args:&[Expr], line:usize, col:usize) -> RtResult<Value> {
        if args.len()<2 { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs","cellfun expects at least 2 args",line,col)); }
        let unary=["length","numel","isempty","iscell","isstruct","ischar","isstring","class","sum","mean","max","min"];
        let binary=["plus","max","min"];
        let var_handle=if let Expr::Var(n)=&args[0] { self.handles.get(n).cloned() } else { None };
        let anon=if let Expr::AnonHandle(ps,b)=&args[0] { Some((ps.clone(),(**b).clone(),self.env.clone())) }
            else if let Some(HandleDef::Anon(ps,b,env))=var_handle.clone() { Some((ps,b,env)) }
            else { None };
        let handle_name=if let Expr::FuncHandle(n)=&args[0] { Some(n.clone()) }
            else if let Some(HandleDef::Named(n))=var_handle { Some(n) }
            else { None };
        let (fname,user_handle)=if anon.is_some() {
            ("<anonymous>".to_string(),false)
        } else if let Some(n)=handle_name {
            if self.functions.contains_key(&n) { (n,true) }
            else if unary.contains(&n.as_str()) || binary.contains(&n.as_str()) { (n,false) }
            else { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("cellfun function handle {n} not in slice"),line,col)); }
        } else {
            let fv=self.eval_value_expr(&args[0],None,line,col)?;
            let name=fv.as_text().ok_or_else(|| RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun function name must be char/string",line,col))?;
            if !unary.contains(&name.as_str()) && !binary.contains(&name.as_str()) {
                return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("cellfun builtin {name} not in slice"),line,col));
            }
            (name,false)
        };
        let is_binary=binary.contains(&fname.as_str());
        let mut cells:Vec<Vec<ValueTree>>=Vec::new();
        let mut uniform=true;
        let mut error_handler:Option<HandleDef>=None;
        let mut idx=1;
        while idx<args.len() {
            let av=self.eval_value_expr(&args[idx],None,line,col)?;
            if let Some(oname)=av.as_text() {
                if oname=="UniformOutput" || oname=="ErrorHandler" {
                    if idx+1>=args.len() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun option missing value",line,col)); }
                    if oname=="UniformOutput" {
                        let vv=self.eval_value_expr(&args[idx+1],None,line,col)?;
                        uniform=match vv {
                            Value::Numeric(m)=>{
                                if m.numel()!=1 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun UniformOutput expects scalar logical",line,col)); }
                                let x=m.scalar_value().map_err(map_kerr)?;
                                if x==0.0 { false } else if x==1.0 { true } else { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun UniformOutput expects 0 or 1",line,col)); }
                            }
                            _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun UniformOutput expects logical scalar",line,col)),
                        };
                    } else {
                        match self.capture_handle(&args[idx+1]) {
                            Some(h)=>{
                                let mut bad=None;
                                match &h {
                                    HandleDef::Anon(_,_,_)=>{},
                                    HandleDef::Named(n)=>{ if !self.functions.contains_key(n) { bad=Some(n.clone()); } }
                                }
                                if let Some(n)=bad { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("cellfun ErrorHandler unknown function handle {n}"),line,col)); }
                                error_handler=Some(h);
                            }
                            None=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cellfun ErrorHandler expects function handle in slice",line,col)),
                        }
                    }
                    idx+=2; continue;
                }
            }
            let items=match av {
                Value::CellTree(ValueTree::Cell(v))=>v,
                Value::Cell(v)=>v.into_iter().map(|m|Value::from_mdarray(m).to_tree()).collect(),
                _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun expects cell array",line,col)),
            };
            cells.push(items); idx+=1;
        }
        if cells.is_empty() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun expects at least 1 cell array",line,col)); }
        let ninputs=cells.len();
        if ninputs>2 && !user_handle && anon.is_none() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun supports at most 2 cell arrays in slice",line,col)); }
        if !user_handle && anon.is_none() {
            if ninputs==2 && !is_binary { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun {fname} expects 1 cell array, got 2"),line,col)); }
            if ninputs==1 && fname=="plus" { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun plus expects 2 cell arrays",line,col)); }
        }
        let len=cells[0].len();
        for c in &cells[1..] { if c.len()!=len { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun cell arrays must have same size",line,col)); } }
        if anon.is_none() && !user_handle && fname=="class" && (ninputs!=1 || uniform) { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun class requires UniformOutput false",line,col)); }
        let mut nums:Vec<f64>=Vec::new(); let mut outs:Vec<ValueTree>=Vec::new();
        if let Some((params,body,captured))=anon {
            if ninputs!=params.len() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("anonymous cellfun expects {} cell arrays, got {}",params.len(),ninputs),line,col)); }
            for i in 0..len {
                let mut argv:Vec<MdArray>=Vec::new();
                for c in &cells {
                    let md=value_tree_to_md(&c[i]).ok_or_else(|| RtError::new(ErrKind::Type,"matlabc:TypeError","anonymous cellfun expects numeric/char/string cell elements",line,col))?;
                    argv.push(md);
                }
                let rv=match self.call_anon(&params,&body,&argv,Some(&captured),line,col) {
                    Ok(r)=>Value::from_mdarray(r),
                    Err(e)=>if let Some(h)=error_handler.clone() { self.call_error_handler(&h,&e,&argv,line,col)? } else { return Err(e); },
                };
                if uniform {
                    let m=match rv { Value::Numeric(m)|Value::Char(m)=>m, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","anonymous cellfun uniform output expects scalar",line,col)) };
                    if m.numel()!=1 || m.dtype()==DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","anonymous cellfun uniform output expects scalar",line,col)); }
                    nums.push(m.scalar_value().map_err(map_kerr)?);
                } else {
                    outs.push(rv.to_tree());
                }
            }
        } else if user_handle {
            let fd=self.functions.get(&fname).cloned().ok_or_else(|| RtError::new(ErrKind::Resolve,"MATLAB:UndefinedFunction",format!("undefined function handle {fname}"),line,col))?;
            let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false);
            let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
            if ninputs<fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs",format!("{fname} expects at least {} args",fixed),line,col)); }
            if !has_va && ninputs>fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{fname} expects {} args",fixed),line,col)); }
            for i in 0..len {
                let mut argv:Vec<MdArray>=Vec::new();
                for c in &cells {
                    let md=value_tree_to_md(&c[i]).ok_or_else(|| RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun user handle {fname} expects numeric/char/string cell elements"),line,col))?;
                    argv.push(md);
                }
                let rv=match self.call_user(&fd,argv.clone(),1,line,col).and_then(|v| v.into_iter().next().ok_or_else(|| RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("cellfun user handle {fname} returned no outputs"),line,col))) {
                    Ok(r)=>Value::from_mdarray(r),
                    Err(e)=>if let Some(h)=error_handler.clone() { self.call_error_handler(&h,&e,&argv,line,col)? } else { return Err(e); },
                };
                if uniform {
                    let m=match rv { Value::Numeric(m)|Value::Char(m)=>m, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun user handle {fname} uniform output expects scalar"),line,col)) };
                    if m.numel()!=1 || m.dtype()==DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun user handle {fname} uniform output expects scalar"),line,col)); }
                    nums.push(m.scalar_value().map_err(map_kerr)?);
                } else {
                    outs.push(rv.to_tree());
                }
            }
        } else if ninputs==2 {
            for i in 0..len {
                let r: RtResult<f64> = match (value_tree_numeric_scalar(&cells[0][i]),value_tree_numeric_scalar(&cells[1][i])) {
                    (Some(a),Some(b))=>Ok(match fname.as_str() { "plus"=>a+b, "max"=>if a>b {a} else {b}, "min"=>if a<b {a} else {b}, _=>unreachable!() }),
                    _=>Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun {fname} expects numeric scalar elements"),line,col)),
                };
                let rv=match r {
                    Ok(v)=>Value::Numeric(MdArray::scalar(v)),
                    Err(e)=>if let Some(h)=error_handler.clone() {
                        let argv:Vec<MdArray>=cells.iter().filter_map(|c|value_tree_to_md(&c[i])).collect();
                        self.call_error_handler(&h,&e,&argv,line,col)?
                    } else { return Err(e); },
                };
                if uniform {
                    let m=match rv { Value::Numeric(m)|Value::Char(m)=>m, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun ErrorHandler uniform output expects scalar",line,col)) };
                    if m.numel()!=1 || m.dtype()==DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun ErrorHandler uniform output expects scalar",line,col)); }
                    nums.push(m.scalar_value().map_err(map_kerr)?);
                } else { outs.push(rv.to_tree()); }
            }
        } else {
            for t in &cells[0] {
                if fname=="class" {
                    let txt=Value::from_tree(t).map(|v|v.class_name().to_string()).unwrap_or_else(|| "unknown".to_string());
                    let m=text_to_md(&txt,DType::Char).map_err(|e| e.at(&self.file,line))?;
                    outs.push(ValueTree::Char(m)); continue;
                }
                let r: RtResult<f64> = match fname.as_str() {
                    "length"=>Ok(value_tree_length(t)),
                    "numel"=>Ok(value_tree_numel(t)),
                    "isempty"=>Ok(if value_tree_isempty(t) {1.0} else {0.0}),
                    "iscell"=>Ok(if matches!(t,ValueTree::Cell(_)) {1.0} else {0.0}),
                    "isstruct"=>Ok(if matches!(t,ValueTree::Struct(_)) {1.0} else {0.0}),
                    "ischar"=>Ok(if matches!(t,ValueTree::Char(_)) {1.0} else {0.0}),
                    "isstring"=>Ok(if matches!(t,ValueTree::String(_)|ValueTree::StringArray(_)) {1.0} else {0.0}),
                    "sum"|"mean" => match t {
                        ValueTree::Numeric(m)=> {
                            if m.numel()==0 { Ok(if fname=="mean" { f64::NAN } else { 0.0 }) }
                            else { let s:f64=m.values().iter().sum(); Ok(if fname=="mean" { s/(m.numel() as f64) } else { s }) }
                        }
                        _=>Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun {fname} expects numeric elements"),line,col)),
                    },
                    "max"|"min" => match t {
                        ValueTree::Numeric(m)=> {
                            let vals=m.values();
                            Ok(if vals.is_empty() { 0.0 }
                            else if fname=="max" { vals.iter().cloned().fold(f64::NEG_INFINITY,f64::max) }
                            else { vals.iter().cloned().fold(f64::INFINITY,f64::min) })
                        }
                        _=>Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun {fname} expects numeric elements"),line,col)),
                    },
                    _=>unreachable!(),
                };
                let rv=match r {
                    Ok(v)=>Value::Numeric(MdArray::scalar(v)),
                    Err(e)=>if let Some(h)=error_handler.clone() {
                        let argv:Vec<MdArray>=value_tree_to_md(t).into_iter().collect();
                        self.call_error_handler(&h,&e,&argv,line,col)?
                    } else { return Err(e); },
                };
                if uniform {
                    let m=match rv { Value::Numeric(m)|Value::Char(m)=>m, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun ErrorHandler uniform output expects scalar",line,col)) };
                    if m.numel()!=1 || m.dtype()==DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun ErrorHandler uniform output expects scalar",line,col)); }
                    nums.push(m.scalar_value().map_err(map_kerr)?);
                } else { outs.push(rv.to_tree()); }
            }
        }
        if fname=="class" { return Ok(Value::CellTree(ValueTree::Cell(outs))); }
        if uniform {
            let len=nums.len();
            let arr=if len==0 { MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)? } else { MdArray::from_vec(&[1,len],nums).map_err(map_kerr)? };
            Ok(Value::Numeric(arr))
        } else { Ok(Value::CellTree(ValueTree::Cell(outs))) }
    }
    fn index_md_expr_value(&mut self, v:Value, args:&[Expr], line:usize, col:usize) -> RtResult<Value> {
        if args.is_empty() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","index expects at least 1 arg",line,col)); }
        let len=md_ref(&v).map(|m|m.numel()).unwrap_or(0);
        if args.len()==1 {
            match &args[0] {
                Expr::Colon=> return v.flatten_value().ok_or_else(|| RtError::new(ErrKind::Internal,"matlabc:ValueError","colon index failed",line,col)),
                Expr::Range(lo,hi)=>{
                    let lv=self.eval_expr(lo,Some(len),line,col)?; let hv=self.eval_expr(hi,Some(len),line,col)?;
                    let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?;
                    if let Some(out)=v.slice_linear(l,h) { return Ok(out); }
                    return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("field slice {}:{} out of range",l,h),line,col));
                }
                _=>{
                    let iv=self.eval_expr(&args[0],Some(len),line,col)?;
                    if iv.numel()==1 {
                        let idx=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;
                        if let Some(out)=v.index_linear(idx) { return Ok(out); }
                        return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("field index {} out of range",idx),line,col));
                    }
                    if iv.numel()==len && len>1 {
                        let idxs:Vec<usize>=iv.values().iter().enumerate().filter(|(_,x)|**x!=0.0).map(|(i,_)|i+1).collect();
                        if let Some(out)=v.gather_linear(&idxs) { return Ok(out); }
                    }
                    return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","field vector index not in slice",line,col));
                }
            }
        }
        if args.len()==2 {
            let sh=md_ref(&v).map(|m|m.shape().to_vec()).unwrap_or_default();
            if sh.len()!=2 { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","2-d field index on non-2d value",line,col)); }
            let (r,c)=(sh[0],sh[1]);
            return match (&args[0],&args[1]) {
                (Expr::Colon,jx)=>{ let jv=self.eval_expr(jx,Some(c),line,col)?; let j=self.index_int(&jv).map_err(|e| e.at(&self.file,line))?; v.col_value(j).ok_or_else(|| RtError::new(ErrKind::Index,"MATLAB:badsubscript","field column index out of range",line,col)) }
                (ix,Expr::Colon)=>{ let iv=self.eval_expr(ix,Some(r),line,col)?; let i=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; v.row_value(i).ok_or_else(|| RtError::new(ErrKind::Index,"MATLAB:badsubscript","field row index out of range",line,col)) }
                (ix,jx)=>{ let iv=self.eval_expr(ix,Some(r),line,col)?; let jv=self.eval_expr(jx,Some(c),line,col)?; let i=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; let j=self.index_int(&jv).map_err(|e| e.at(&self.file,line))?; v.index_2d(i,j).ok_or_else(|| RtError::new(ErrKind::Index,"MATLAB:badsubscript","field 2d index out of range",line,col)) }
            };
        }
        Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","field index arity >2 not in slice",line,col))
    }
    fn index_cell_paren_items(&mut self, items:&[ValueTree], args:&[Expr], line:usize, col:usize) -> RtResult<Value> {
        if args.len()!=1 { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","field cell paren index arity not in slice",line,col)); }
        match &args[0] {
            Expr::Colon=>Ok(Value::CellTree(ValueTree::Cell(items.to_vec()))),
            Expr::Range(lo,hi)=>{
                let lv=self.eval_expr(lo,Some(items.len()),line,col)?; let hv=self.eval_expr(hi,Some(items.len()),line,col)?;
                let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?;
                if l<1 || h<l || h>items.len() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","field cell range out of range",line,col)); }
                Ok(Value::CellTree(ValueTree::Cell(items[l-1..h].to_vec())))
            }
            _=>{
                let iv=self.eval_expr(&args[0],Some(items.len()),line,col)?;
                if iv.numel()==1 { let k=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; if k>=1 && k<=items.len() { return Ok(Value::CellTree(ValueTree::Cell(vec![items[k-1].clone()]))); } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","field cell index out of range",line,col)); }
                if iv.numel()==items.len() && items.len()>1 { let selected:Vec<ValueTree>=items.iter().enumerate().filter(|(i,_)| iv.values()[*i]!=0.0).map(|(_,it)|it.clone()).collect(); return Ok(Value::CellTree(ValueTree::Cell(selected))); }
                Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","field cell vector index not in slice",line,col))
            }
        }
    }
    fn eval_field_index_value(&mut self, base:&Expr, args:&[Expr], line:usize, col:usize) -> RtResult<Value> {
        let bv=self.eval_value_expr(base,None,line,col)?;
        match bv {
            Value::Numeric(_)|Value::Char(_)|Value::String(_)=>self.index_md_expr_value(bv,args,line,col),
            Value::CellTree(ValueTree::Cell(items))=>self.index_cell_paren_items(&items,args,line,col),
            Value::Struct(_)=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct array indexing not in slice",line,col)),
            _=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","field index type not in slice",line,col)),
        }
    }
    fn exec_field_index_assign(&mut self, n:&str, path:&[String], args:&[Expr], rhs_e:&Expr, line:usize, col:usize) -> RtResult<()> {
            let rv=self.eval_value_expr(rhs_e,None,line,col)?;

            let scalar=match rv { Value::Numeric(m)=>m.scalar_value().map_err(map_kerr)?, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field index assignment expects numeric scalar RHS",line,col)) };

            let mut fields=match self.env.get(n).cloned() { Some(Value::Struct(f))=>f, Some(_)=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field index assignment target is not a struct",line,col)), None=>return Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("undefined variable {n}"),line,col)) };

            {

                let slot=get_struct_path_mut(&mut fields,path,line,col)?;

                let m=match slot { Value::Numeric(m)|Value::Char(m)|Value::String(m)=>m, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field index assignment target is not an array",line,col)) };

                if args.len()==1 {

                    let iv=self.eval_expr(&args[0],Some(m.numel()),line,col)?; let idx=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;

                    if idx>m.numel() { let mut d=m.values().to_vec(); d.resize(idx,0.0); *m=MdArray::from_vec(&[idx],d).map_err(map_kerr)?; }

                    m.set_linear1(idx,scalar).map_err(map_kerr)?;

                } else if args.len()==2 {

                    let sh=m.shape().to_vec(); let (r,c)=match *sh.as_slice() { [r,c] if c>0=>(r,c), [len]=>(len,1), _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator","field indexed assign dimension",line,col)) };

                    let iv=self.eval_expr(&args[0],Some(r),line,col)?; let jv=self.eval_expr(&args[1],Some(c),line,col)?; let i=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; let j=self.index_int(&jv).map_err(|e| e.at(&self.file,line))?;

                    if i>r || j>c { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","field indexed assignment growth not in slice",line,col)); }

                    m.set_linear1(i+(j-1)*r,scalar).map_err(map_kerr)?;

                } else { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator","field indexed assign arity not in slice",line,col)); }

            }

            self.env.insert(n.to_string(),Value::Struct(fields));
            Ok(())
    }
    fn exec_field_paren_cell_assign(&mut self, n:&str, path:&[String], args:&[Expr], items:&[Expr], line:usize, col:usize) -> RtResult<()> {
            let new_items:Vec<ValueTree>=items.iter().map(|it|self.eval_tree_expr(it,line,col)).collect::<RtResult<Vec<_>>>()?;

            let mut fields=match self.env.get(n).cloned() { Some(Value::Struct(f))=>f, Some(_)=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field cell paren assignment target is not a struct",line,col)), None=>return Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("undefined variable {n}"),line,col)) };

            {

                let slot=get_struct_path_mut(&mut fields,path,line,col)?;

                let items_mut=match slot { Value::CellTree(ValueTree::Cell(items))=>items, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field cell paren assignment target is not a cell",line,col)) };

                if args.len()!=1 { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","field cell paren assignment arity not in slice",line,col)); }

                match &args[0] {

                    Expr::Colon=>{ if new_items.len()!=items_mut.len() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field cell colon assignment count mismatch",line,col)); } *items_mut=new_items; }

                    Expr::Range(lo,hi)=>{

                        let lv=self.eval_expr(lo,Some(items_mut.len()),line,col)?; let hv=self.eval_expr(hi,Some(items_mut.len()),line,col)?;

                        let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?;

                        if l<1 || h<l { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","field cell range assignment out of bounds",line,col)); }

                        if new_items.len()!=h-l+1 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field cell range assignment count mismatch",line,col)); }

                        while items_mut.len()<h { items_mut.push(ValueTree::Numeric(MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)?)); }

                        for (k,it) in new_items.into_iter().enumerate() { items_mut[l-1+k]=it; }

                    }

                    _=>{

                        let iv=self.eval_expr(&args[0],Some(items_mut.len()),line,col)?; let k=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;

                        if k<1 { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","field cell scalar assignment out of bounds",line,col)); }

                        if new_items.len()!=1 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field cell scalar assignment expects 1 RHS element",line,col)); }

                        let it=new_items.into_iter().next().unwrap();

                        if k>items_mut.len() { while items_mut.len()<k-1 { items_mut.push(ValueTree::Numeric(MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)?)); } items_mut.push(it); } else { items_mut[k-1]=it; }

                    }

                }

            }

            self.env.insert(n.to_string(),Value::Struct(fields));
            Ok(())
    }
    fn exec_field_cell_assign(&mut self, n:&str, path:&[String], idx_e:&Expr, rhs_e:&Expr, line:usize, col:usize) -> RtResult<()> {
            let rv=self.eval_value_expr(rhs_e,None,line,col)?;

            let is_empty=match &rv { Value::Numeric(m)=>m.numel()==0, _=>false };

            let mut fields=match self.env.get(n).cloned() { Some(Value::Struct(f))=>f, Some(_)=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field cell assignment target is not a struct",line,col)), None=>return Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("undefined variable {n}"),line,col)) };

            {

                let slot=get_struct_path_mut(&mut fields,path,line,col)?;

                let items=match slot { Value::CellTree(ValueTree::Cell(items))=>items, _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field cell brace assignment target is not a cell",line,col)) };

                if is_empty {

                    match idx_e {

                        Expr::Colon=>{ items.clear(); }

                        Expr::Range(lo,hi)=>{

                            let lv=self.eval_expr(lo,Some(items.len()),line,col)?; let hv=self.eval_expr(hi,Some(items.len()),line,col)?;

                            let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?;

                            if l<1 || h<l || h>items.len() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","field cell range delete out of bounds",line,col)); }

                            items.drain(l-1..h);

                        }

                        _=>{

                            let iv=self.eval_expr(idx_e,Some(items.len()),line,col)?; let k=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;

                            if k<1 || k>items.len() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","field cell delete index out of bounds",line,col)); }

                            items.remove(k-1);

                        }

                    }

                } else {

                    if matches!(idx_e, Expr::Range(_,_)) { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell brace range assignment not in slice",line,col)); }
                    let iv=self.eval_expr(idx_e,Some(items.len()),line,col)?; let k=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;

                    if k<1 { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","field cell brace assignment out of bounds",line,col)); }

                    let item=match rv { Value::CellTree(t)=>t, Value::Cell(v)=>{ let sub:Vec<ValueTree>=v.into_iter().map(|m|Value::from_mdarray(m).to_tree()).collect(); ValueTree::Cell(sub) }, other=>other.to_tree() };

                    if k>items.len() { while items.len()<k-1 { items.push(ValueTree::Numeric(MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)?)); } items.push(item); } else { items[k-1]=item; }

                }

            }

            self.env.insert(n.to_string(),Value::Struct(fields));
            Ok(())
    }
    fn eval_struct_field(&self, e:&Expr, line:usize, col:usize) -> Option<RtResult<Value>> {
        let (root,path)=expr_field_path(e)?;
        let mut cur=self.env.get(&root)?;
        if !matches!(cur,Value::Struct(_)) { return Some(Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("field access on non-struct {root}"),line,col))); }
        for (i,f) in path.iter().enumerate() {
            match cur {
                Value::Struct(fields)=> match fields.iter().find(|(k,_)|k==f) {
                    Some((_,v))=> { if i==path.len()-1 { return Some(Ok(v.clone())); } cur=v; }
                    None=> return Some(Err(RtError::new(ErrKind::Index,"MATLAB:nonExistentField",format!("reference to non-existent field {f}"),line,col))),
                },
                _=> return Some(Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field access on non-struct value",line,col))),
            }
        }
        None
    }
    fn eval_cell_tree_items_index(&mut self, items:&[ValueTree], idx:&Expr, line:usize, col:usize) -> RtResult<Value> {
        if matches!(idx, Expr::Colon) { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","nested cell colon brace not in slice",line,col)); }
        if matches!(idx, Expr::Range(_,_)) { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell brace range read not in slice",line,col)); }
        let iv=self.eval_expr_md(idx,Some(items.len()),line,col)?; let k=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;
        let item=items.get(k-1).ok_or_else(|| RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("nested cell index {k} out of range"),line,col))?;
        Ok(match item { ValueTree::Numeric(m)=>Value::Numeric(m.clone()), ValueTree::Char(m)=>Value::Char(m.clone()), ValueTree::String(m)=>Value::String(m.clone()), ValueTree::StringArray(r)=>Value::StringArray(r.clone()), ValueTree::Cell(sub)=>Value::CellTree(ValueTree::Cell(sub.clone())), ValueTree::Struct(_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct in cell tree read not in slice",line,col)) })
    }
    fn eval_cell_tree_index(&mut self, name:&str, idx:&Expr, line:usize, col:usize) -> RtResult<Value> {
        let items=if let Some(Value::CellTree(ValueTree::Cell(v)))=self.env.get(name) { v.clone() } else { return Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("undefined nested cell {name}"),line,col)); };
        self.eval_cell_tree_items_index(&items,idx,line,col)
    }
    fn eval_cell_index_md(&mut self, base:&Expr, idx:&Expr, line:usize, col:usize) -> RtResult<MdArray> {
        let name = if let Expr::Var(n)=base { n.clone() } else { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell index base must be variable",line,col)); };
        if matches!(idx, Expr::Colon) { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","comma-separated list c{:} only inside matrix literal",line,col)); }
        let cells=match self.env.get(&name) { Some(Value::Cell(v))=>v.clone(), Some(Value::CellTree(_))=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","nested cell indexing not in slice",line,col)), _=>return Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("undefined cell {name}"),line,col)) };
        let iv=self.eval_expr(idx,Some(cells.len()),line,col)?; let k=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;
        cells.get(k-1).cloned().ok_or_else(|| RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("cell index {k} out of range"),line,col))
    }
    pub fn eval_value(&mut self, src:&str) -> RtResult<Value> {
        let ts=lex(src)?; let mut p=Parser::new(ts); let e=p.parse_expr(0)?;
        if !matches!(p.cur().0, Tok::End|Tok::Semi|Tok::Newline) { let (l,c)=(p.cur().1,p.cur().2); return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","trailing tokens in value expression",l,c)); }
        self.eval_value_expr(&e,None,1,1)
    }
    pub fn eval_tree(&mut self, src:&str) -> RtResult<ValueTree> {
        let ts=lex(src)?; let mut p=Parser::new(ts); let e=p.parse_expr(0)?;
        if !matches!(p.cur().0, Tok::End|Tok::Semi|Tok::Newline) { let (l,c)=(p.cur().1,p.cur().2); return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","trailing tokens in tree expression",l,c)); }
        self.eval_tree_expr(&e,1,1)
    }
    fn eval_tree_expr(&mut self, e:&Expr, line:usize, col:usize) -> RtResult<ValueTree> {
        match e {
            Expr::CellLit(items)=>{ let mut out=Vec::new(); for it in items { out.push(self.eval_tree_expr(it,line,col)?); } Ok(ValueTree::Cell(out)) }
            Expr::Var(n)=>{ if let Some(v)=self.env.get(n) { return Ok(v.to_tree()); } let m=self.eval_expr_md(e,None,line,col)?; Ok(Value::from_mdarray(m).to_tree()) }
            Expr::CellIndex(base,idx)=>{ let v=self.eval_cell_index_md(base,idx,line,col)?; Ok(Value::from_mdarray(v).to_tree()) }
            _=>{ let v=self.eval_expr_md(e,None,line,col)?; Ok(Value::from_mdarray(v).to_tree()) }
        }
    }
    fn eval_value_expr(&mut self, e:&Expr, end_ctx: Option<usize>, line:usize, col:usize) -> RtResult<Value> {
        match e {
            Expr::CellLit(items)=>{ let mut trees=Vec::new(); for it in items { trees.push(self.eval_tree_expr(it,line,col)?); } Ok(Value::CellTree(ValueTree::Cell(trees))) }
            Expr::CellIndex(base,idx)=>{
                if let Expr::Var(n)=&**base { if matches!(self.env.get(n),Some(Value::CellTree(_))) { return self.eval_cell_tree_index(n,idx,line,col); } }
                if let Some(res)=self.eval_struct_field(base,line,col) {
                    match res? { Value::CellTree(ValueTree::Cell(items))=>return self.eval_cell_tree_items_index(&items,idx,line,col), _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","struct field is not a cell for brace index",line,col)) }
                }
                let v=self.eval_cell_index_md(base,idx,line,col)?; Ok(Value::from_mdarray(v))
            }
            Expr::Var(n)=>{ if let Some(v)=self.env.get(n) { if matches!(v,Value::Cell(_)|Value::StringArray(_)|Value::CellTree(_)|Value::Struct(_)) { return Ok(v.clone()); } } let v=self.eval_expr_md(e,end_ctx,line,col)?; Ok(Value::from_mdarray(v)) }
            Expr::FuncHandle(_)=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","function handle value not in slice",line,col)),
            Expr::AnonHandle(_,_)=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","anonymous function handle value not in slice",line,col)),
            Expr::Field(..)=>{ if let Some(res)=self.eval_struct_field(e,line,col) { return res; } let v=self.eval_expr_md(e,end_ctx,line,col)?; Ok(Value::from_mdarray(v)) }
            Expr::FieldIndex(base,args)=>self.eval_field_index_value(base,args,line,col),
            Expr::Apply(name,args) if name=="cellfun" => self.eval_cellfun(args,line,col),
            Expr::Apply(name,args) if name=="struct" => {
                if args.is_empty() { return Ok(Value::Struct(Vec::new())); }
                if args.len()%2!=0 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","struct expects field/value pairs",line,col)); }
                let mut fields:Vec<(String,Value)>=Vec::new();
                for pair in args.chunks(2) {
                    let fv=self.eval_value_expr(&pair[0],None,line,col)?;
                    let key=fv.as_text().ok_or_else(|| RtError::new(ErrKind::Type,"matlabc:TypeError","struct field name must be char/string",line,col))?;
                    if key.is_empty() || !key.chars().next().map(|c|c.is_ascii_alphabetic()||c=='_').unwrap_or(false) || !key.chars().all(|c|c.is_ascii_alphanumeric()||c=='_') {
                        return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","invalid struct field name",line,col));
                    }
                    let val=self.eval_value_expr(&pair[1],None,line,col)?;
                    if matches!(val,Value::CellTree(_)|Value::Cell(_)|Value::StringArray(_)) {
                        return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct array creation not in slice",line,col));
                    }
                    if let Some((_,slot))=fields.iter_mut().find(|(k,_)|k==&key) { *slot=val; } else { fields.push((key,val)); }
                }
                Ok(Value::Struct(fields))
            }
            Expr::Apply(name,args) if name=="fieldnames" => {
                if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","fieldnames expects 1 arg",line,col)); }
                let sv=self.eval_value_expr(&args[0],None,line,col)?;
                match sv { Value::Struct(fields)=>{ let mut out=Vec::new(); for (k,_) in fields { out.push(text_to_md(&k,DType::Char).map_err(|e| e.at(&self.file,line))?); } Ok(Value::Cell(out)) }, _=>Err(RtError::new(ErrKind::Type,"matlabc:TypeError","fieldnames expects struct",line,col)) }
            }
            Expr::Apply(name,args) if matches!(self.env.get(name),Some(Value::CellTree(_))) => {
                let items=if let Some(Value::CellTree(ValueTree::Cell(v)))=self.env.get(name) { v.clone() } else { return Err(RtError::new(ErrKind::Internal,"matlabc:ValueError","cell tree expected",line,col)); };
                if args.len()==1 {
                    match &args[0] {
                        Expr::Colon=>return Ok(Value::CellTree(ValueTree::Cell(items))),
                        Expr::Range(lo,hi)=>{ let lv=self.eval_expr_md(lo,Some(items.len()),line,col)?; let hv=self.eval_expr_md(hi,Some(items.len()),line,col)?; let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?; if l<1||h<l||h>items.len(){return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","nested cell range out of bounds",line,col));} return Ok(Value::CellTree(ValueTree::Cell(items[l-1..h].to_vec()))); }
                        _=>{ let iv=self.eval_expr_md(&args[0],Some(items.len()),line,col)?; if iv.numel()==1 { let k=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; if k>=1 && k<=items.len() { return Ok(Value::CellTree(ValueTree::Cell(vec![items[k-1].clone()]))); } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","nested cell index out of range",line,col)); }
if iv.numel()==items.len() && items.len()>1 { let selected:Vec<ValueTree>=items.iter().enumerate().filter(|(i,_)| iv.values()[*i]!=0.0).map(|(_,it)|it.clone()).collect(); return Ok(Value::CellTree(ValueTree::Cell(selected))); } return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","nested cell paren vector index not in slice",line,col)); }
                    }
                }
                Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","nested cell indexing beyond read not in slice",line,col))
            }
            Expr::Apply(name,args) if matches!(self.env.get(name),Some(Value::StringArray(_))) => {
                let rows=if let Some(Value::StringArray(v))=self.env.get(name) { v.clone() } else { unreachable!() };
                if args.len()==1 {
                    let len=rows.len();
                    match &args[0] {
                        Expr::Colon=>return Ok(Value::StringArray(rows)),
                        Expr::Range(lo,hi)=>{
                            let lv=self.eval_expr_md(lo,Some(len),line,col)?; let hv=self.eval_expr_md(hi,Some(len),line,col)?;
                            let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?;
                            if l<1 || h<l || h>len { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","string array range out of bounds",line,col)); }
                            return Ok(Value::StringArray(rows[l-1..h].to_vec()));
                        }
                        _=>{
                            let iv=self.eval_expr_md(&args[0],Some(len),line,col)?;
                            if iv.numel()==1 { let idx=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; if idx>=1 && idx<=rows.len() { return Ok(Value::String(rows[idx-1].clone())); } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("string array index {} out of range",idx),line,col)); }
                            if iv.numel()==len && len>1 { let selected:Vec<MdArray>=rows.iter().enumerate().filter(|(i,_)| iv.values()[*i]!=0.0).map(|(_,r)|r.clone()).collect(); return Ok(Value::StringArray(selected)); }
                            return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","string array vector index not in slice",line,col));
                        }
                    }
                }
                if args.len()==2 && matches!(args[1],Expr::Colon) && !matches!(args[0],Expr::Colon) {
                    let iv=self.eval_expr_md(&args[0],Some(rows.len()),line,col)?;
                    if iv.numel()==1 { let idx=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; if idx>=1 && idx<=rows.len() { return Ok(Value::String(rows[idx-1].clone())); } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("string array index {} out of range",idx),line,col)); }
                }
                Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","string array indexing beyond row scalar/range not in slice",line,col))
            }
            Expr::Apply(name,args) if matches!(self.env.get(name),Some(Value::Numeric(_)|Value::Char(_)|Value::String(_))) => {
                if args.len()==1 {
                    let len=self.env.get(name).and_then(md_ref).map(|m|m.numel()).unwrap_or(0);
                    match &args[0] {
                        Expr::Colon=>{ let v=self.env.get(name).cloned().unwrap(); if let Some(out)=v.flatten_value() { return Ok(out); } }
                        Expr::Range(lo,hi)=>{
                            let lv=self.eval_expr_md(lo,Some(len),line,col)?; let hv=self.eval_expr_md(hi,Some(len),line,col)?;
                            let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?;
                            let v=self.env.get(name).cloned().unwrap();
                            if let Some(out)=v.slice_linear(l,h) { return Ok(out); }
                            return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("slice {}:{} out of range",l,h),line,col));
                        }
                        _=>{
                            let iv=self.eval_expr_md(&args[0],Some(len),line,col)?;
                            if iv.numel()==1 {
                                let idx=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;
                                let v=self.env.get(name).cloned().unwrap();
                                if let Some(out)=v.index_linear(idx) { return Ok(out); }
                                return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("index {} out of range",idx),line,col));
                            }
                            let v=self.env.get(name).cloned().unwrap();
                            let idxs:Vec<usize>=if iv.numel()==len && len>1 { iv.values().iter().enumerate().filter(|(_,x)|**x!=0.0).map(|(i,_)|i+1).collect() } else { let mut vv=Vec::new(); for &x in iv.values() { let k=self.index_int(&MdArray::scalar(x)).map_err(|e| e.at(&self.file,line))?; vv.push(k); } vv };
                            if let Some(out)=v.gather_linear(&idxs) { return Ok(out); }
                            return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","index out of range",line,col));
                        }
                    }
                } else if args.len()==2 {
                    let sh=self.env.get(name).and_then(md_ref).map(|m|m.shape().to_vec()).unwrap_or_default();
                    if sh.len()==2 { let (r,c)=(sh[0],sh[1]); let v=self.env.get(name).cloned().unwrap();
                        match (&args[0],&args[1]) {
                            (Expr::Colon, jx)=>{ let jv=self.eval_expr_md(jx,Some(c),line,col)?; let j=self.index_int(&jv).map_err(|e| e.at(&self.file,line))?; if let Some(out)=v.col_value(j) { return Ok(out); } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","column index out of range",line,col)); }
                            (ix, Expr::Colon)=>{ let iv=self.eval_expr_md(ix,Some(r),line,col)?; let i=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; if let Some(out)=v.row_value(i) { return Ok(out); } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","row index out of range",line,col)); }
                            (ix, jx)=>{ let iv=self.eval_expr_md(ix,Some(r),line,col)?; let jv=self.eval_expr_md(jx,Some(c),line,col)?; let i=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; let j=self.index_int(&jv).map_err(|e| e.at(&self.file,line))?; if let Some(out)=v.index_2d(i,j) { return Ok(out); } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","2d index out of range",line,col)); }
                        }
                    } else if sh.len()==1 {
                        let n=sh[0]; let v=self.env.get(name).cloned().unwrap();
                        match (&args[0],&args[1]) {
                            (Expr::Colon, jx)=>{ let jv=self.eval_expr_md(jx,Some(n),line,col)?; let j=self.index_int(&jv).map_err(|e| e.at(&self.file,line))?; if j>=1 && j<=n { if let Some(out)=v.index_linear(j) { return Ok(out); } } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","row vector column index out of range",line,col)); }
                            (ix, Expr::Colon)=>{ let iv=self.eval_expr_md(ix,Some(1),line,col)?; let i=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; if i==1 { return Ok(v.clone()); } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","row vector row index out of range",line,col)); }
                            (ix, jx)=>{ let iv=self.eval_expr_md(ix,Some(1),line,col)?; let jv=self.eval_expr_md(jx,Some(n),line,col)?; let i=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; let j=self.index_int(&jv).map_err(|e| e.at(&self.file,line))?; if i==1 && j>=1 && j<=n { if let Some(out)=v.index_linear(j) { return Ok(out); } } return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","row vector 2d index out of range",line,col)); }
                        }
                    }
                }
                let v=self.eval_expr_md(e,end_ctx,line,col)?; Ok(Value::from_mdarray(v))
            }
            Expr::Apply(name,args) if name=="string" && args.len()==1 => {
                let v=self.eval_value_expr(&args[0],None,line,col)?;
                match v {
                    Value::StringArray(rows)=>Ok(Value::StringArray(rows)),
                    Value::Cell(_)=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","string(cell) not in slice",line,col)),
                    other=>{ let m=other.to_mdarray().map_err(|_| RtError::new(ErrKind::Type,"matlabc:TypeError","string conversion",line,col))?; let sh=m.shape().to_vec();
                        if m.dtype()==DType::Char && sh.len()==2 && sh[0]>1 { let (r,c)=(sh[0],sh[1]); let mut rows=Vec::new(); for i in 0..r { let mut d=Vec::with_capacity(c); for j in 0..c { d.push(m.values()[i+j*r]); } rows.push(MdArray::from_vec_dtype(DType::String,&[1,c],d).map_err(map_kerr)?); } Ok(Value::StringArray(rows)) }
                        else { Ok(Value::from_mdarray(MdArray::from_vec_dtype(DType::String,&sh,m.values().to_vec()).map_err(map_kerr)?)) }
                    }
                }
            }
            Expr::Apply(name,args) if name=="cellstr" => {
                if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","cellstr expects 1 arg",line,col)); }
                let v=self.eval_value_expr(&args[0],None,line,col)?;
                match v {
                    Value::StringArray(rows)=>{ let mut out=Vec::new(); for r in rows { out.push(MdArray::from_vec_dtype(DType::Char,r.shape(),r.values().to_vec()).map_err(map_kerr)?); } Ok(Value::Cell(out)) }
                    other=>{ let m=other.to_mdarray().map_err(|_| RtError::new(ErrKind::Type,"matlabc:TypeError","cellstr expects char/string",line,col))?; Ok(Value::Cell(cellstr_convert(&m).map_err(|e| e.at(&self.file,line))?)) }
                }
            }
            Expr::Apply(name,args) if name=="strsplit" => {
                if args.is_empty() || args.len()>2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strsplit expects 1 or 2 args",line,col)); }
                let sv=self.eval_expr_md(&args[0],None,line,col)?; let st=str_text(&sv).map_err(|e| e.at(&self.file,line))?;
                let delim=if args.len()==2 { let dv=self.eval_expr_md(&args[1],None,line,col)?; str_text(&dv).map_err(|e| e.at(&self.file,line))? } else {" ".into()};
                if delim.is_empty() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","strsplit empty delimiter not in slice",line,col)); }
                let dt=if sv.dtype()==DType::String {DType::String} else {DType::Char};
                let parts:Vec<&str>=if delim==" " { st.split_whitespace().collect() } else { st.split(delim.as_str()).collect() };
                let mut outv=Vec::new(); for p in parts { outv.push(text_to_md(p,dt).map_err(|e| e.at(&self.file,line))?); }
                Ok(Value::Cell(outv))
            }
            Expr::Binary(op,a,b) if matches!(&**a,Expr::Var(n) if matches!(self.env.get(n),Some(Value::StringArray(_)))) || matches!(&**b,Expr::Var(n) if matches!(self.env.get(n),Some(Value::StringArray(_)))) => {
                if op!="==" && op!="~=" && op!="+" { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("operator {op} not supported on string array"),line,col)); }
                let av=self.eval_value_expr(a,end_ctx,line,col)?; let bv=self.eval_value_expr(b,end_ctx,line,col)?;
                let (rows, other, flipped)=match (&av,&bv) { (Value::StringArray(r),o)=>(r,o,false), (o,Value::StringArray(r))=>(r,o,true), _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string array comparison operands",line,col)) };
                let other_texts:Vec<String>=match other {
                    Value::StringArray(orows)=>orows.iter().map(|m| as_ascii_string(m).unwrap_or_default()).collect(),
                    Value::Char(m)|Value::String(m)=>vec![as_ascii_string(m).ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","string array operator expects row text",line,col))?],
                    _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string array operator expects string/char",line,col)),
                };
                if other_texts.len()!=1 && other_texts.len()!=rows.len() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string array operator size mismatch",line,col)); }
                if op=="+" {
                    let mut out_rows=Vec::with_capacity(rows.len());
                    for (i,row) in rows.iter().enumerate() {
                        let rs=as_ascii_string(row).ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","string array row invalid",line,col))?;
                        let os=&other_texts[if other_texts.len()==1 {0} else {i}];
                        let txt=if flipped { format!("{}{}",os,rs) } else { format!("{}{}",rs,os) };
                        let n=txt.chars().count();
                        out_rows.push(MdArray::from_vec_dtype(DType::String,&[1,n],txt.chars().map(|c|c as u32 as f64).collect()).map_err(map_kerr)?);
                    }
                    return Ok(Value::StringArray(out_rows));
                }
                let mut vals=Vec::with_capacity(rows.len());
                for (i,row) in rows.iter().enumerate() {
                    let rs=as_ascii_string(row).ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","string array row invalid",line,col))?;
                    let os=&other_texts[if other_texts.len()==1 {0} else {i}];
                    let eq=rs==*os;
                    vals.push(if (op=="==")==eq {1.0} else {0.0});
                }
                MdArray::from_vec(&[vals.len()],vals).map_err(map_kerr).map(Value::from_mdarray)
            }
            _=>{ let v=self.eval_expr_md(e,end_ctx,line,col)?; Ok(Value::from_mdarray(v)) }
        }
    }
    pub fn runtime_version(&self) -> &'static str { "matlabc-runtime 0.1.0" }
    pub fn manifest(&self) -> String {
        "{\"runtime\":\"matlabc-runtime 0.1.0\",\"contract_abi\":\"0.2\",\"runtime_abi\":\"0.1\",\"compiler_version\":\"0.1\",\"bytecode_magic\":\"MCBC\",\"bytecode_format\":1,\"bytecode_payload\":\"source-backed-container\",\"interpreter\":\"AST\",\"unsupported_registry\":\"flow/fullscale_r1594/runtime_contracts/unsupported.registry.json\"}".to_string()
    }
    pub fn repl_history(&self) -> &[String] { &self.repl_history }
    pub fn save_repl_history(&self, path: &std::path::Path) -> RtResult<()> {
        std::fs::write(path, self.repl_history.join("\n") + if self.repl_history.is_empty() { "" } else { "\n" }).map_err(|e| RtError::new(ErrKind::Internal,"matlabc:CacheIO",e.to_string(),0,0))
    }
    pub fn load_repl_history(&mut self, path: &std::path::Path) -> RtResult<()> {
        if !path.is_file() { return Ok(()); }
        let txt=std::fs::read_to_string(path).map_err(|e| RtError::new(ErrKind::Internal,"matlabc:CacheIO",e.to_string(),0,0))?;
        for l in txt.lines() { if !l.is_empty() { self.repl_history.push(l.to_string()); } }
        Ok(())
    }
    pub fn workspace_json(&self) -> String {
        let vars:Vec<String>=self.workspace_snapshot().iter().map(|w|format!("{{\"name\":\"{}\",\"shape\":{:?},\"numel\":{}}}",json_escape(&w.name),w.shape,w.shape.iter().product::<usize>())).collect();
        format!("{{\"event\":\"workspace\",\"variables\":[{}]}}", vars.join(","))
    }
    /// REPL event protocol step (JSON line): value_out / incomplete / error / workspace.
    pub fn repl_event_json(&mut self, line: &str) -> String {
        if line.trim()=="workspace" { return self.workspace_json(); }
        match self.repl_submit(line) {
            Ok(ReplResponse::Complete(o)) => format!("{{\"event\":\"value_out\",\"output\":\"{}\"}}", json_escape(&o.output)),
            Ok(ReplResponse::Incomplete(b)) => format!("{{\"event\":\"incomplete\",\"buffer\":\"{}\"}}", json_escape(&b)),
            Err(e) => { let st:Vec<String>=e.stack.iter().map(|x|format!("\"{}\"",json_escape(x))).collect(); format!("{{\"event\":\"error\",\"identifier\":\"{}\",\"message\":\"{}\",\"file\":\"{}\",\"line\":{},\"col\":{},\"stack\":[{}]}}", json_escape(&e.identifier), json_escape(&e.message), json_escape(&e.file), e.line, e.col, st.join(",")) },
        }
    }
    pub fn request_interrupt(&mut self) { self.interrupt = true; }
    pub fn last_error_identifier(&self) -> Option<&str> { self.last_error.as_ref().map(|e| e.identifier.as_str()) }
    pub fn last_error(&self) -> Option<&RtError> { self.last_error.as_ref() }
    pub fn warnings(&self) -> &[String] { &self.warnings }
    pub fn clear_warnings(&mut self) { self.warnings.clear(); }
    pub fn workspace_snapshot(&self) -> Vec<WorkspaceEntry> {
        let mut v:Vec<WorkspaceEntry>=self.env.iter().filter_map(|(n,v)| match v { Value::Numeric(a)|Value::Char(a)|Value::String(a)=>Some(WorkspaceEntry{name:n.clone(),shape:a.shape().to_vec()}), Value::Cell(_)|Value::StringArray(_)|Value::CellTree(_)|Value::Struct(_)=>None }).collect();
        v.sort_by(|a,b|a.name.cmp(&b.name)); v
    }
    pub fn format_workspace(&self) -> String { self.workspace_snapshot().iter().map(|e|e.format()).collect::<Vec<_>>().join("\n") }
    /// REPL line evaluation: workspace/functions persist across calls (same as eval_str, explicit name).
    pub fn repl(&mut self, line: &str) -> RtResult<EvalOutput> { self.eval_str(line) }
    /// REPL protocol step: accumulate `...` continuation and incomplete blocks (if/for/while/try/function missing end).
    pub fn repl_submit(&mut self, line: &str) -> RtResult<ReplResponse> {
        let trimmed = line.trim_end(); self.repl_history.push(line.to_string());
        if let Some(stripped)=trimmed.strip_suffix("...") {
            self.repl_buffer.push_str(stripped); self.repl_buffer.push(' ');
            return Ok(ReplResponse::Incomplete(self.repl_buffer.clone()));
        }
        self.repl_buffer.push_str(line); self.repl_buffer.push('\n');
        let buf = self.repl_buffer.clone();
        match self.eval_str(&buf) {
            Ok(o) => { self.repl_buffer.clear(); Ok(ReplResponse::Complete(o)) }
            Err(e) if e.identifier=="matlabc:ParseError" && e.message.ends_with("missing end") => Ok(ReplResponse::Incomplete(self.repl_buffer.clone())),
            Err(e) => { self.repl_buffer.clear(); Err(e) }
        }
    }
    pub fn eval_file(&mut self, path: &Path) -> RtResult<EvalOutput> {
        let src = std::fs::read_to_string(path).map_err(|e| RtError::new(ErrKind::Internal, "matlabc:SourceRead", e.to_string(), 0, 0))?;
        self.eval_source(&src, &path.to_string_lossy())
    }
    fn eval_source(&mut self, src: &str, file: &str) -> RtResult<EvalOutput> {
        self.output.clear(); self.file = file.into();
        let module = self.compile_cached(src, file)?;
        for f in module.program.functions { self.functions.insert(f.name.clone(), f); }
        let mut last = None;
        for s in &module.program.stmts { let mut flow=Flow::Next; self.exec_stmt(s, &mut last, &mut flow).map_err(|e| e.at(file, s.line))?; if flow==Flow::Return { break; } }
        Ok(EvalOutput { output: self.output.clone(), last })
    }
    fn exec_block(&mut self, body: &[Stmt], last: &mut Option<MdArray>) -> RtResult<Flow> {
        for s in body { let mut fl=Flow::Next; self.exec_stmt(s,last,&mut fl)?; if fl!=Flow::Next { return Ok(fl); } }
        Ok(Flow::Next)
    }
    fn truth(&mut self, e: &Expr) -> RtResult<bool> { let v=self.eval_expr(e, None, 0, 0)?; let vals=v.values(); Ok(!vals.is_empty() && vals.iter().all(|&x| x != 0.0)) }
    fn exec_stmt(&mut self, s: &Stmt, last: &mut Option<MdArray>, flow: &mut Flow) -> RtResult<()> {
        match &s.kind {
            StmtKind::Assign(n,e) => {
                if let Some(h)=self.capture_handle(e) { self.handles.insert(n.clone(),h); self.env.remove(n); return Ok(()); }
                let val=self.eval_value_expr(e,None,s.line,s.col)?;
                let val=match val { Value::Cell(v)=>Value::CellTree(ValueTree::Cell(v.into_iter().map(|m|Value::from_mdarray(m).to_tree()).collect())), other=>other };
                self.env.insert(n.clone(),val);
            }
            StmtKind::FieldPathAssign(n, path, e) => {
                let val=self.eval_value_expr(e,None,s.line,s.col)?;
                let val=match val { Value::Cell(v)=>Value::CellTree(ValueTree::Cell(v.into_iter().map(|m|Value::from_mdarray(m).to_tree()).collect())), other=>other };
                let mut fields=match self.env.get(n).cloned() { None=>Vec::new(), Some(Value::Struct(f))=>f, Some(_)=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","field assignment target is not a struct",s.line,s.col)) };
                set_struct_path(&mut fields,path,val,s.line,s.col)?;
                self.env.insert(n.clone(),Value::Struct(fields));
            }
            StmtKind::FieldIndexAssign(n, path, args, rhs_e) => self.exec_field_index_assign(n,path,args,rhs_e,s.line,s.col)?,
            StmtKind::FieldParenCellAssign(n, path, args, items) => self.exec_field_paren_cell_assign(n,path,args,items,s.line,s.col)?,
            StmtKind::FieldCellAssign(n, path, idx_e, rhs_e) => self.exec_field_cell_assign(n,path,idx_e,rhs_e,s.line,s.col)?,
            StmtKind::MultiAssign(names,e) => {
                let outs=self.eval_multi(e,names.len(),s.line,s.col)?;
                if names.len()>outs.len() { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("requested {} outputs, got {}",names.len(),outs.len()),s.line,s.col)); }
                for (n,v) in names.iter().zip(outs.into_iter()) { self.env.insert(n.clone(),v); }
            }
            StmtKind::IdxAssign(n,args,e) => {
                if let Some(Value::StringArray(rows))=self.env.get(n).cloned() {
                    if args.len()!=1 { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","string array indexed assignment arity not in slice",s.line,s.col)); }
                    let iv=self.eval_expr(&args[0],Some(rows.len()),s.line,s.col)?; let idx=self.index_int(&iv).map_err(|e| e.at(&self.file,s.line))?;
                    if idx<1 || idx>rows.len() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","string array row assignment out of range",s.line,s.col)); }
                    let rv=self.eval_value_expr(e,None,s.line,s.col)?;
                    let repl=match rv { Value::String(m)|Value::Char(m)=> { let sh=m.shape(); let shape=if sh.len()==2 && sh[0]==1 { sh.to_vec() } else if sh.len()==1 { vec![1,sh[0]] } else { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string array row assignment expects 1-row string/char",s.line,s.col)); }; MdArray::from_vec_dtype(DType::String,&shape,m.values().to_vec()).map_err(map_kerr)? }, Value::StringArray(_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","nested string array assignment not in slice",s.line,s.col)), _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string array row assignment expects string/char row",s.line,s.col)) };
                    let mut rows=rows; rows[idx-1]=repl; self.env.insert(n.clone(),Value::StringArray(rows)); return Ok(());
                }
                if let Some(Value::CellTree(ValueTree::Cell(mut items)))=self.env.get(n).cloned() {
                    if args.len()!=1 { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","nested cell paren assignment arity not in slice",s.line,s.col)); }
                    let rv=self.eval_value_expr(e,None,s.line,s.col)?;
                    if let Value::Numeric(ref m)=rv { if m.numel()==0 {
                        match &args[0] {
                            Expr::Colon=>{ items.clear(); self.env.insert(n.clone(),Value::CellTree(ValueTree::Cell(items))); return Ok(()); }
                            Expr::Range(lo,hi)=>{ let lv=self.eval_expr(lo,Some(items.len()),s.line,s.col)?; let hv=self.eval_expr(hi,Some(items.len()),s.line,s.col)?; let l=self.index_int(&lv).map_err(|e| e.at(&self.file,s.line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,s.line))?; if l<1||h<l||h>items.len(){return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","nested cell delete range out of bounds",s.line,s.col));} items.drain(l-1..h); self.env.insert(n.clone(),Value::CellTree(ValueTree::Cell(items))); return Ok(()); }
                            _=>{ let iv=self.eval_expr(&args[0],Some(items.len()),s.line,s.col)?; let k=self.index_int(&iv).map_err(|e| e.at(&self.file,s.line))?; if k<1||k>items.len(){return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","nested cell delete index out of bounds",s.line,s.col));} items.remove(k-1); self.env.insert(n.clone(),Value::CellTree(ValueTree::Cell(items))); return Ok(()); }
                        }
                    }}
                    let new_items:Vec<ValueTree>=match rv { Value::CellTree(ValueTree::Cell(v))=>v, Value::Cell(v)=>v.into_iter().map(|m|Value::from_mdarray(m).to_tree()).collect(), _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","nested cell paren assignment expects cell RHS",s.line,s.col)) };
                    match &args[0] {
                        Expr::Colon=>{ if new_items.len()!=items.len(){return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","nested cell colon assignment count mismatch",s.line,s.col));} self.env.insert(n.clone(),Value::CellTree(ValueTree::Cell(new_items))); return Ok(()); }
                        Expr::Range(lo,hi)=>{ let lv=self.eval_expr(lo,Some(items.len()),s.line,s.col)?; let hv=self.eval_expr(hi,Some(items.len()),s.line,s.col)?; let l=self.index_int(&lv).map_err(|e| e.at(&self.file,s.line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,s.line))?; if l<1||h<l{return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","nested cell range assignment out of bounds",s.line,s.col));}
if new_items.len()!=h-l+1{return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","nested cell range assignment count mismatch",s.line,s.col));} while items.len()<h { items.push(ValueTree::Numeric(MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)?)); } for (k,it) in new_items.into_iter().enumerate(){ items[l-1+k]=it; } self.env.insert(n.clone(),Value::CellTree(ValueTree::Cell(items))); return Ok(()); }
                        _=>{ let iv=self.eval_expr(&args[0],Some(items.len()),s.line,s.col)?; let k=self.index_int(&iv).map_err(|e| e.at(&self.file,s.line))?; if k<1{return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","nested cell assignment out of bounds",s.line,s.col));}
if new_items.len()!=1{return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","nested cell scalar assignment expects 1 RHS element",s.line,s.col));} let it=new_items.into_iter().next().unwrap(); if k>items.len(){ while items.len()<k-1 { items.push(ValueTree::Numeric(MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)?)); } items.push(it); } else { items[k-1]=it; } self.env.insert(n.clone(),Value::CellTree(ValueTree::Cell(items))); return Ok(()); }
                    }
                }
                let val=self.eval_expr(e,None,s.line,s.col)?; let mut a=self.env.get(n).and_then(md_ref).cloned().unwrap_or_else(|| MdArray::scalar(0.0));
                if a.dtype()==DType::String {
                    if args.len()!=1 { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","string indexed assign arity",s.line,s.col)); }
                    let iv=self.eval_expr(&args[0],Some(a.numel()),s.line,s.col)?; let idx=self.index_int(&iv)?;
                    if idx>a.numel() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","string indexed growth not in slice",s.line,s.col)); }
                    if val.dtype()!=DType::String && val.dtype()!=DType::Char { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string indexed value must be char/string",s.line,s.col)); }
                    let txt=as_ascii_string(&val).ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","string indexed value must be row char/string",s.line,s.col))?;
                    if txt.chars().count()!=1 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string indexed assignment expects 1 char",s.line,s.col)); }
                    a.set_linear1(idx,txt.chars().next().unwrap() as u32 as f64).map_err(map_kerr)?;
                    self.set_md(n,a); return Ok(());
                }
                if args.len()==1 {
                    let iv=self.eval_expr(&args[0],Some(a.numel()),s.line,s.col)?; let idx=self.index_int(&iv)?;
                    if idx > a.numel() { let mut d=a.values().to_vec(); d.resize(idx,0.0); a=MdArray::from_vec(&[idx],d).map_err(map_kerr)?; }
                    a.set_linear1(idx, val.scalar_value().map_err(map_kerr)?).map_err(map_kerr)?;
                } else if args.len()==2 {
                    let sh=a.shape().to_vec(); let (r,c)=match *sh.as_slice(){ [r,c] if c>0 => (r,c), [len] => (len,1), _ => return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator","indexed assign dimension",s.line,s.col)) };
                    let iv=self.eval_expr(&args[0],Some(r),s.line,s.col)?; let jv=self.eval_expr(&args[1],Some(c),s.line,s.col)?; let i=self.index_int(&iv)?; let j=self.index_int(&jv)?;
                    if i<1 || j<1 { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","bad subscript",s.line,s.col)); }
                    let nr=if i>r {i} else {r}; let nc=if j>c {j} else {c};
                    if nr!=r || nc!=c {
                        let old=a.values().to_vec(); let dt=a.dtype(); let mut data=vec![0.0f64; nr*nc];
                        for jj in 0..c { for ii in 0..r { data[ii + jj*nr] = old[ii + jj*r]; } }
                        a=MdArray::from_vec_dtype(dt,&[nr,nc],data).map_err(map_kerr)?;
                    }
                    a.set_linear1(i+(j-1)*nr, val.scalar_value().map_err(map_kerr)?).map_err(map_kerr)?;
                } else { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator","indexed assign arity",s.line,s.col)); }
                self.set_md(n,a);
            }
            StmtKind::CellAssign(n,items) => {
                let mut trees=Vec::new(); for it in items { trees.push(self.eval_tree_expr(it,s.line,s.col)?); }
                self.env.insert(n.clone(),Value::CellTree(ValueTree::Cell(trees)));
            }
            StmtKind::CellIdxAssign(n,idx_e,rhs) => {
                if let Some(Value::CellTree(ValueTree::Cell(mut items)))=self.env.get(n).cloned() {
                    let iv=self.eval_expr(idx_e,Some(items.len()),s.line,s.col)?; let k=self.index_int(&iv).map_err(|e| e.at(&self.file,s.line))?;
                    if k<1{return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","nested cell brace assignment out of bounds",s.line,s.col));}
                    let rv=self.eval_value_expr(rhs,None,s.line,s.col)?;
                    let item=match rv { Value::CellTree(t)=>t, Value::Cell(v)=>{ let sub:Vec<ValueTree>=v.into_iter().map(|m|Value::from_mdarray(m).to_tree()).collect(); ValueTree::Cell(sub) }, other=>other.to_tree() };
                    if k>items.len(){ while items.len()<k-1 { items.push(ValueTree::Numeric(MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)?)); } items.push(item); } else { items[k-1]=item; }
                    self.env.insert(n.clone(),Value::CellTree(ValueTree::Cell(items))); return Ok(());
                }
            }
            StmtKind::Expr(e) => { let v=self.eval_expr(e,None,s.line,s.col)?; *last=Some(v); }
            StmtKind::TryCatch(body,cvar,handler) => {
                match self.exec_block(body,last) {
                    Ok(fl) => { if fl!=Flow::Next { *flow=fl; return Ok(()); } }
                    Err(e) => {
                        self.last_error=Some(e.clone());
                        if let Some(cv)=cvar { self.error_vars.insert(cv.clone(), e); }
                        let hres=self.exec_block(handler,last);
                        if let Some(cv)=cvar { self.error_vars.remove(cv); }
                        let fl=hres?; if fl!=Flow::Next { *flow=fl; }
                    }
                }
            }
            StmtKind::If(arms,els) => { let mut done=false; for (c,b) in arms { if self.truth(c)? { let fl=self.exec_block(b,last)?; if fl!=Flow::Next { *flow=fl; return Ok(()); } done=true; break; } }
if !done { if let Some(b)=els { let fl=self.exec_block(b,last)?; if fl!=Flow::Next { *flow=fl; return Ok(()); } } } }
            StmtKind::Switch(scrut,arms,els) => {
                let sv=self.eval_expr(scrut,None,s.line,s.col)?; let mut done=false;
                for (ce,body) in arms {
                    let cv=self.eval_expr(ce,None,s.line,s.col)?; let eq=sv.eq(&cv).map_err(map_kerr)?; let vals=eq.values();
                    if !vals.is_empty() && vals.iter().all(|&x| x != 0.0) {
                        let fl=self.exec_block(body,last)?; if fl!=Flow::Next { *flow=fl; return Ok(()); }
                        done=true; break;
                    }
                }
                if !done { if let Some(b)=els { let fl=self.exec_block(b,last)?; if fl!=Flow::Next { *flow=fl; return Ok(()); } } }
            }
            StmtKind::For(var,rng,body) => {
                let vals=self.eval_expr(rng,None,s.line,s.col)?; let sh=vals.shape().to_vec(); if sh.len()!=1 { return Err(RtError::new(ErrKind::Type,"matlabc:ForRange","for range must be vector",s.line,s.col)); }
                let mut guard=0usize;
                for &x in vals.values() { if self.interrupt { self.interrupt=false; return Err(RtError::new(ErrKind::Limit,"matlabc:Interrupted","interrupted",s.line,s.col)); } guard+=1; if guard>1_000_000 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","loop limit",s.line,s.col)); } self.set_md(var,MdArray::scalar(x)); let fl=self.exec_block(body,last)?; match fl { Flow::Break=>break, Flow::Continue=>continue, Flow::Return=>{*flow=Flow::Return; return Ok(());}, Flow::Next=>{} } }
            }
            StmtKind::While(c,body) => { let mut guard=0usize; while self.truth(c)? { if self.interrupt { self.interrupt=false; return Err(RtError::new(ErrKind::Limit,"matlabc:Interrupted","interrupted",s.line,s.col)); } guard+=1; if guard>1_000_000 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","loop limit",s.line,s.col)); } let fl=self.exec_block(body,last)?; match fl { Flow::Break=>break, Flow::Continue=>continue, Flow::Return=>{*flow=Flow::Return; return Ok(());}, Flow::Next=>{} } } }
            StmtKind::Break => *flow=Flow::Break,
            StmtKind::Continue => *flow=Flow::Continue,
            StmtKind::Return => *flow=Flow::Return,
        }
        Ok(())
    }
    fn index_int(&self, v: &MdArray) -> RtResult<usize> {
        let x=v.scalar_value().map_err(map_kerr)?;
        if x < 1.0 || (x - x.round()).abs() > 1e-12 { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript",format!("bad subscript {}",x),0,0)); }
        Ok(x as usize)
    }
    fn call_user(&mut self, fd: &FunctionDef, vals: Vec<MdArray>, nargout: usize, line: usize, col: usize) -> RtResult<Vec<MdArray>> {
        if self.call_depth>=64 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","call depth > 64",line,col)); }
        let saved=std::mem::take(&mut self.env); let mut local:HashMap<String,Value>=HashMap::new(); let argn=vals.len();
        let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false); let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
        for (p,v) in fd.params.iter().take(fixed).zip(vals.iter().take(fixed)) { local.insert(p.clone(), Value::from_mdarray(v.clone())); }
        if has_va {
            let mut data=Vec::new();
            for v in vals[fixed..].iter() { if v.numel()!=1 { self.env=saved; return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","non-scalar varargin element not in numeric-restricted slice",line,col)); } data.push(v.values()[0]); }
            local.insert("varargin".into(), Value::from_mdarray(MdArray::from_vec(&[data.len()],data).map_err(map_kerr)?));
        }
        let old_in=self.cur_nargin; let old_out=self.cur_nargout; self.cur_nargin=argn; self.cur_nargout=nargout;
        self.env=local; self.call_depth+=1;
        let mut flast=None; let rflow=self.exec_block(&fd.body,&mut flast);
        let mut outs=Vec::new(); let mut missing=None;
        if fd.rets.len()==1 && fd.rets[0]=="varargout" {
            if let Some(v)=self.env.get("varargout").and_then(md_ref) {
                let all=v.values().to_vec();
                if nargout>all.len() { self.env=saved; self.call_depth-=1; self.cur_nargin=old_in; self.cur_nargout=old_out; let _=rflow.map_err(|e| if e.line==0 { e.at(&self.file,line) } else { e })?; return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("requested {} outputs from varargout vector len {}",nargout,all.len()),line,col)); }
                for &x in all.iter().take(nargout) { outs.push(MdArray::scalar(x)); }
            } else { missing=Some("varargout".into()); }
        } else {
            for rn in &fd.rets { if let Some(v)=self.env.get(rn).and_then(md_ref) { outs.push(v.clone()); } else { missing=Some(rn.clone()); break; } }
        }
        let curfile=self.file.clone();
        self.env=saved; self.call_depth-=1; self.cur_nargin=old_in; self.cur_nargout=old_out;
        let _fl=rflow.map_err(|mut e| { e.stack.push(format!("at {} ({}:{}:{})",fd.name,curfile,line,col)); if e.line==0 { e.at(&curfile,line) } else { e } })?;
        if let Some(rn)=missing { return Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("function {} did not set return {}",fd.name,rn),line,col)); }
        Ok(outs)
    }
    fn call_error_handler_multi(&mut self, h:&HandleDef, err:&RtError, argv:&[MdArray], nwant:usize, line:usize, col:usize) -> RtResult<Vec<MdArray>> {
        let efields=vec![
            ("identifier".to_string(),Value::Char(text_to_md(&err.identifier,DType::Char)?)),
            ("message".to_string(),Value::Char(text_to_md(&err.message,DType::Char)?)),
            ("line".to_string(),Value::Numeric(MdArray::scalar(err.line as f64))),
            ("col".to_string(),Value::Numeric(MdArray::scalar(err.col as f64))),
        ];
        let errval=Value::Struct(efields);
        match h {
            HandleDef::Named(name)=>{
                let fd=self.functions.get(name).cloned().ok_or_else(|| RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("cellfun ErrorHandler unknown function handle {name}"),line,col))?;
                let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false); let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
                if fixed!=1 && fixed!=argv.len()+1 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("named multi-output ErrorHandler {name} expects 1 or {} args",argv.len()+1),line,col)); }
                let mut vals=vec![errval];
                if fixed>1 { for a in argv { vals.push(Value::from_mdarray(a.clone())); } }
                let outs=self.call_user_values(&fd,vals,nwant,line,col)?;
                if outs.len()!=nwant { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("named ErrorHandler {name} returned {} outputs, requested {}",outs.len(),nwant),line,col)); }
                Ok(outs)
            }
            HandleDef::Anon(params,body,captured)=>{
                if params.is_empty() || (params.len()!=1 && params.len()!=argv.len()+1) { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("cellfun multi-output ErrorHandler expects 1 or {} args, got {}",argv.len()+1,params.len()),line,col)); }
                if self.call_depth>=64 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","call depth > 64",line,col)); }
                let saved=self.env.clone(); self.env=captured.clone();
                self.env.insert(params[0].clone(),errval);
                if params.len()>1 { for (p,a) in params[1..].iter().zip(argv.iter()) { self.env.insert(p.clone(),Value::from_mdarray(a.clone())); } }
                self.call_depth+=1;
                let res=self.eval_value_expr(body,None,line,col);
                self.call_depth-=1; self.env=saved;
                let val=res?;
                match val {
                    Value::CellTree(ValueTree::Cell(items))=>{
                        if items.len()!=nwant { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("anonymous multi-output ErrorHandler cell length {}, requested {}",items.len(),nwant),line,col)); }
                        let mut outs=Vec::new();
                        for it in items { let md=value_tree_to_md(&it).ok_or_else(|| RtError::new(ErrKind::Type,"matlabc:TypeError","anonymous multi-output ErrorHandler cell elements must be arrays",line,col))?; outs.push(md); }
                        Ok(outs)
                    }
                    other if nwant==1 => other.to_mdarray().map(|m|vec![m]).map_err(|_| RtError::new(ErrKind::Type,"matlabc:TypeError","anonymous ErrorHandler result is not an array",line,col)),
                    _=>Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("anonymous multi-output ErrorHandler must return cell array of {} elements",nwant),line,col)),
                }
            }
        }
    }
    fn eval_cellfun_multi(&mut self, args:&[Expr], nwant:usize, line:usize, col:usize) -> RtResult<Vec<Value>> {
        let h=if let Expr::FuncHandle(n)=&args[0] { Some(HandleDef::Named(n.clone())) }
            else if let Expr::Var(v)=&args[0] { self.handles.get(v).cloned() }
            else { None };
        let fd=match h {
            Some(HandleDef::Named(name))=>{
                if let Some(fd)=self.functions.get(&name).cloned() { fd }
                else if ["length","numel","isempty","iscell","isstruct","ischar","isstring","class","sum","mean","max","min","plus"].contains(&name.as_str()) {
                    return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("cellfun builtin {name} has single output"),line,col));
                } else { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("cellfun multi-output unknown function handle {name}"),line,col)); }
            }
            _=>return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs","cellfun multi-output requires named user function handle",line,col)),
        };
        let mut cells:Vec<Vec<ValueTree>>=Vec::new();
        let mut uniform=true;
        let mut error_handler:Option<HandleDef>=None;
        let mut idx=1;
        while idx<args.len() {
            let av=self.eval_value_expr(&args[idx],None,line,col)?;
            if let Some(oname)=av.as_text() {
                if oname=="ErrorHandler" {
                    if idx+1>=args.len() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun option missing value",line,col)); }
                    match self.capture_handle(&args[idx+1]) {
                        Some(h)=>{
                            let bad=if let HandleDef::Named(n)=&h { !self.functions.contains_key(n) } else { false };
                            if bad { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cellfun multi-output ErrorHandler unknown function handle",line,col)); }
                            error_handler=Some(h);
                        }
                        None=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cellfun multi-output ErrorHandler expects function handle in slice",line,col)),
                    }
                    idx+=2; continue;
                }
                if oname=="UniformOutput" {
                    if idx+1>=args.len() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun option missing value",line,col)); }
                    let vv=self.eval_value_expr(&args[idx+1],None,line,col)?;
                    uniform=match vv {
                        Value::Numeric(m)=>{
                            if m.numel()!=1 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun UniformOutput expects scalar logical",line,col)); }
                            let x=m.scalar_value().map_err(map_kerr)?;
                            if x==0.0 { false } else if x==1.0 { true } else { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun UniformOutput expects 0 or 1",line,col)); }
                        }
                        _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun UniformOutput expects logical scalar",line,col)),
                    };
                    idx+=2; continue;
                }
            }
            let items=match av {
                Value::CellTree(ValueTree::Cell(v))=>v,
                Value::Cell(v)=>v.into_iter().map(|m|Value::from_mdarray(m).to_tree()).collect(),
                _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun expects cell array",line,col)),
            };
            cells.push(items); idx+=1;
        }
        if cells.is_empty() { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun expects at least 1 cell array",line,col)); }
        let ninputs=cells.len();
        let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false);
        let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
        if ninputs<fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs",format!("{} expects at least {} args",fd.name,fixed),line,col)); }
        if !has_va && ninputs>fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{} expects {} args",fd.name,fixed),line,col)); }
        let len=cells[0].len();
        for c in &cells[1..] { if c.len()!=len { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun cell arrays must have same size",line,col)); } }
        let mut cols:Vec<Vec<MdArray>>=vec![Vec::new(); nwant];
        for i in 0..len {
            let mut argv:Vec<MdArray>=Vec::new();
            for c in &cells {
                let md=value_tree_to_md(&c[i]).ok_or_else(|| RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun multi-output expects numeric/char/string cell elements",line,col))?;
                argv.push(md);
            }
            let outs=match self.call_user(&fd,argv.clone(),nwant,line,col) {
                Ok(v)=>v,
                Err(e)=>if let Some(h)=error_handler.clone() { self.call_error_handler_multi(&h,&e,&argv,nwant,line,col)? } else { return Err(e); },
            };
            if outs.len()!=nwant { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("cellfun function {} returned {} outputs, requested {}",fd.name,outs.len(),nwant),line,col)); }
            for k in 0..nwant { cols[k].push(outs[k].clone()); }
        }
        let mut res:Vec<Value>=Vec::new();
        if uniform {
            for outs in cols {
                let mut vals=Vec::new();
                for m in outs {
                    if m.numel()!=1 || m.dtype()==DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellfun multi-output uniform expects scalar numeric outputs",line,col)); }
                    vals.push(m.scalar_value().map_err(map_kerr)?);
                }
                let arr=if vals.is_empty() { MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)? } else { MdArray::from_vec(&[1,vals.len()],vals).map_err(map_kerr)? };
                res.push(Value::Numeric(arr));
            }
        } else {
            for outs in cols {
                let mut vts=Vec::new();
                for m in outs {
                    let vt=match m.dtype() { DType::Char=>ValueTree::Char(m), DType::String=>ValueTree::String(m), _=>ValueTree::Numeric(m) };
                    vts.push(vt);
                }
                res.push(Value::CellTree(ValueTree::Cell(vts)));
            }
        }
        Ok(res)
    }
    fn eval_multi(&mut self, e: &Expr, nwant: usize, line: usize, col: usize) -> RtResult<Vec<Value>> {
        if let Expr::CellIndex(base,idx)=e {
            if let Expr::Range(lo,hi)=&**idx {
                let items_opt:Option<Vec<ValueTree>>=if let Expr::Var(n)=&**base {
                    match self.env.get(n) { Some(Value::CellTree(ValueTree::Cell(v)))=>Some(v.clone()), Some(_)=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","brace range base is not a cell",line,col)), None=>None }
                } else if let Some(res)=self.eval_struct_field(base,line,col) {
                    match res? { Value::CellTree(ValueTree::Cell(v))=>Some(v), Value::Cell(v)=>Some(v.into_iter().map(|m|Value::from_mdarray(m).to_tree()).collect()), _=>return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","brace range field is not a cell",line,col)) }
                } else { None };
                if let Some(items)=items_opt {
                    let lv=self.eval_expr(lo,Some(items.len()),line,col)?; let hv=self.eval_expr(hi,Some(items.len()),line,col)?;
                    let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?;
                    if l<1 || h<l || h>items.len() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","brace range cs-list out of bounds",line,col)); }
                    let selected=&items[l-1..h];
                    if nwant!=selected.len() { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("brace range produces {} outputs, requested {}",selected.len(),nwant),line,col)); }
                    let mut outs=Vec::new();
                    for it in selected { let md=value_tree_to_md(it).ok_or_else(|| RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","brace range cs-list non-array element not in slice",line,col))?; outs.push(Value::from_mdarray(md)); }
                    return Ok(outs);
                }
            }
        }
        if let Expr::Apply(name,args)=e {
            if name=="cellfun" && nwant>1 { return self.eval_cellfun_multi(args,nwant,line,col); }
            if let Some(fd)=self.functions.get(name).cloned() {
                let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false); let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
                if args.len()<fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs",format!("{name} expects at least {} args",fixed),line,col)); }
                if !has_va && args.len()>fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects {} args",fixed),line,col)); }
                let mut vals=Vec::new(); for a in args { vals.push(self.eval_expr(a,None,line,col)?); }
                let outs=self.call_user(&fd,vals,nwant,line,col)?;
                return Ok(outs.into_iter().map(Value::from_mdarray).collect());
            }
            if name=="size" && args.len()==1 {
                let v=self.eval_expr(&args[0],None,line,col)?; let sh=v.shape();
                let dims:Vec<f64> = if sh.len()==1 { vec![1.0, sh[0] as f64] } else { sh.iter().map(|&x|x as f64).collect() };
                if nwant==1 { return Ok(vec![Value::Numeric(MdArray::from_vec(&[dims.len()],dims).map_err(map_kerr)?)]); }
                if nwant==2 { return Ok(vec![Value::Numeric(MdArray::scalar(dims[0])),Value::Numeric(MdArray::scalar(dims[1]))]); }
                return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs","size supports at most 2 outputs in slice",line,col));
            }
        }
        Ok(vec![Value::from_mdarray(self.eval_expr(e,None,line,col)?)])
    }
    fn eval_expr(&mut self, e: &Expr, end_ctx: Option<usize>, line: usize, col: usize) -> RtResult<MdArray> {
        let v=self.eval_value_expr(e,end_ctx,line,col)?;
        match v {
            Value::Struct(_)=>Err(RtError::new(ErrKind::Type,"matlabc:TypeError","struct cannot be used as numeric array",line,col)),
            other=>other.to_mdarray().map_err(|_| RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell value cannot be used as numeric array",line,col)),
        }
    }
    fn eval_expr_md(&mut self, e: &Expr, end_ctx: Option<usize>, line: usize, col: usize) -> RtResult<MdArray> {
        match e {
            Expr::Num(v)=>Ok(MdArray::scalar(*v)),
            Expr::Str(s)=>{ let n=s.chars().count(); MdArray::from_vec_dtype(DType::Char,&[n], s.chars().map(|c|c as u32 as f64).collect()).map_err(map_kerr) },
            Expr::StringLit(s)=>{ let n=s.chars().count(); MdArray::from_vec_dtype(DType::String,&[n], s.chars().map(|c|c as u32 as f64).collect()).map_err(map_kerr) },
            Expr::Transpose(a)=>{ let v=self.eval_expr(a,None,line,col)?; v.transpose().map_err(map_kerr) }
            Expr::End=>match end_ctx { Some(n)=>Ok(MdArray::scalar(n as f64)), None=>Err(RtError::new(ErrKind::Syntax,"matlabc:EndOutsideIndex","end used outside index",line,col)) },
            Expr::Colon=>Err(RtError::new(ErrKind::Syntax,"matlabc:ColonPlacement","colon not valid here",line,col)),
            Expr::FuncHandle(_)=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","function handle not in numeric expression slice",line,col)),
            Expr::AnonHandle(_,_)=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","anonymous handle not in numeric expression slice",line,col)),
            Expr::Field(base, field) => {
                if let Some(res)=self.eval_struct_field(e,line,col) { let v=res?; return match v { Value::Numeric(a)|Value::Char(a)|Value::String(a)=>Ok(a), _=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("struct field {field} non-array access not in slice"),line,col)) }; }
                if let Expr::Var(n)=&**base {
                    if let Some(er)=self.error_vars.get(n) {
                        return match field.as_str() {
                            "identifier" => ascii_md(&er.identifier),
                            "message" => ascii_md(&er.message),
                            "file" => ascii_md(&er.file),
                            "line" => Ok(MdArray::scalar(er.line as f64)),
                            "col" => Ok(MdArray::scalar(er.col as f64)),
                            "stack" => ascii_md(&if er.stack.is_empty() { format!("{}:{}:{}",er.file,er.line,er.col) } else { er.stack.join("\n") }),
                            _ => Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax",format!("MException field {field} not in slice"),line,col)),
                        };
                    }
                }
                Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","field access only supports catch err ErrorObject fields",line,col))
            }
            Expr::FieldIndex(_,_)=>{
                let v=self.eval_value_expr(e,None,line,col)?;
                match v { Value::Numeric(m)|Value::Char(m)|Value::String(m)=>Ok(m), _=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","field index result is not numeric array",line,col)) }
            }
            Expr::Var(n)=>{
                if let Some(v)=self.env.get(n) { return match v { Value::Numeric(a)|Value::Char(a)|Value::String(a)=>Ok(a.clone()), Value::Cell(_)|Value::StringArray(_)|Value::CellTree(_)=>Err(value_path_guard("cell/string-array variable",line,col)), Value::Struct(_)=>Err(RtError::new(ErrKind::Type,"matlabc:TypeError","struct cannot be used as numeric array",line,col)) }; }
                if n=="true" { return MdArray::from_vec_dtype(DType::Bool,&[1],vec![1.0]).map_err(map_kerr); }
                if n=="false" { return MdArray::from_vec_dtype(DType::Bool,&[1],vec![0.0]).map_err(map_kerr); }
                if n=="nargin" { return Ok(MdArray::scalar(self.cur_nargin as f64)); }
                if n=="nargout" { return Ok(MdArray::scalar(self.cur_nargout as f64)); }
                Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("undefined variable {n}"),line,col))
            }
            Expr::CellLit(_)=>Err(value_path_guard("cell literal",line,col)),
            Expr::CellIndex(_, _) => Err(value_path_guard("cell index",line,col)),
            Expr::Unary(op,a)=>{ let v=self.eval_expr(a,end_ctx,line,col)?; if v.dtype()==DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","numeric operator on string",line,col)); } match op.as_str() { "-"=>v.neg().map_err(map_kerr), "+"=>Ok(v), "~"=>{ let x=v.scalar_value().map_err(map_kerr)?; Ok(MdArray::scalar(if x==0.0 {1.0} else {0.0})) }, _=>Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator",op.clone(),line,col)) } }
            Expr::Binary(op,a,b)=>{
                if op=="&&" { let av=self.eval_expr(a,end_ctx,line,col)?.scalar_value().map_err(map_kerr)?; if av==0.0 { return Ok(MdArray::scalar(0.0)); } let bv=self.eval_expr(b,end_ctx,line,col)?.scalar_value().map_err(map_kerr)?; return Ok(MdArray::scalar(if bv!=0.0 {1.0} else {0.0})); }
                if op=="||" { let av=self.eval_expr(a,end_ctx,line,col)?.scalar_value().map_err(map_kerr)?; if av!=0.0 { return Ok(MdArray::scalar(1.0)); } let bv=self.eval_expr(b,end_ctx,line,col)?.scalar_value().map_err(map_kerr)?; return Ok(MdArray::scalar(if bv!=0.0 {1.0} else {0.0})); }
                let av=self.eval_expr(a,end_ctx,line,col)?; let bv=self.eval_expr(b,end_ctx,line,col)?;
                if av.dtype()==DType::String || bv.dtype()==DType::String { let avv=Value::from_mdarray(av); let bvv=Value::from_mdarray(bv); let out=avv.binary_op(op,&bvv).unwrap().map_err(|e| e.at(&self.file,line))?; return out.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","string op result not array",line,col)); }
                let r = match op.as_str() {
                    "+"|"+=" => av.add(&bv), "-"|"-=" => av.sub(&bv), ".*" => av.mul(&bv), "./" => av.div(&bv), ".^" => av.pow(&bv),
                    "*" => if av.numel()==1 || bv.numel()==1 { av.mul(&bv) } else if av.shape().len()==2 && bv.shape().len()==2 { av.matmul(&bv) } else if av.shape().len()<=1 && bv.shape().len()<=1 { av.mul(&bv) } else { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator","matrix/vector * not in vertical slice",line,col)); },
                    "/" => if av.numel()==1 || bv.numel()==1 { av.div(&bv) } else { mrdivide_ls(&av,&bv) },
                    "\\" => mldivide_solve(&av,&bv),
                    "^" => av.pow(&bv), "=="=>av.eq(&bv), "~="=>av.ne(&bv), "<"=>av.lt(&bv), "<="=>av.le(&bv), ">"=>av.gt(&bv), ">="=>av.ge(&bv), "&"=>av.and(&bv), "|"=>av.or(&bv),
                    _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator",op.clone(),line,col)),
                }; r.map_err(map_kerr)
            }
            Expr::Range(a,b)=>{ let lo=self.eval_expr(a,None,line,col)?.scalar_value().map_err(map_kerr)?; let hi=self.eval_expr(b,None,line,col)?.scalar_value().map_err(map_kerr)?; MdArray::range(lo,hi).map_err(map_kerr) }
            Expr::Matrix(rows)=>{
                if rows.is_empty() { return MdArray::from_vec(&[0], Vec::new()).map_err(map_kerr); }
                let mut row_vals=Vec::new();
                for r in rows { let mut acc: Option<MdArray>=None; for e in r {
                    if let Expr::CellIndex(base, idx)=e {
                        if matches!(&**idx, Expr::Colon) {
                            if let Expr::Var(n)=&**base {
                                if let Some(Value::Cell(cs))=self.env.get(n).cloned() {
                                    for v in cs { acc=Some(match acc { None=>v, Some(a)=>a.hcat(&v).map_err(map_kerr)? }); }
                                    continue;
                                }
                                if let Some(Value::CellTree(ValueTree::Cell(items)))=self.env.get(n).cloned() {
                                    for it in items { let v=match it { ValueTree::Numeric(m)|ValueTree::Char(m)|ValueTree::String(m)=>m, _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","nested cell unpack not in slice",line,col)) }; acc=Some(match acc { None=>v, Some(a)=>a.hcat(&v).map_err(map_kerr)? }); }
                                    continue;
                                }
                            }
                        }
                    }
                    let v=self.eval_expr(e,None,line,col)?; acc=Some(match acc { None=>v, Some(a)=>a.hcat(&v).map_err(map_kerr)? });
                } row_vals.push(acc.ok_or_else(|| RtError::new(ErrKind::Syntax,"matlabc:ParseError","empty matrix row",line,col))?); }
                let mut acc=row_vals.remove(0); for v in row_vals { acc=acc.vcat(&v).map_err(map_kerr)?; } Ok(acc)
            }
            Expr::Apply(name,args)=>{
                if matches!(self.env.get(name),Some(Value::Struct(_))) { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct array indexing not in slice",line,col)); }
                if matches!(self.env.get(name),Some(Value::Cell(_)|Value::StringArray(_)|Value::CellTree(_))) { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell/string-array indexing not in slice",line,col)); }
                if let Some(a)=self.env.get(name).and_then(md_ref).cloned() {
                    if args.len()==1 {
                        if let Expr::Range(lo,hi)=&args[0] {
                            let lv=self.eval_expr(lo,Some(a.numel()),line,col)?; let hv=self.eval_expr(hi,Some(a.numel()),line,col)?;
                            let l=self.index_int(&lv).map_err(|e| e.at(&self.file,line))?; let h=self.index_int(&hv).map_err(|e| e.at(&self.file,line))?;
                            return a.slice_linear(l,h).map_err(map_kerr);
                        }
                        if let Expr::Colon=&args[0] { return Ok(a.flatten()); }
                        let iv=self.eval_expr(&args[0],Some(a.numel()),line,col)?;
                        if iv.numel()==a.numel() && iv.numel()>1 { let mut vals=Vec::new(); for (av,mv) in a.values().iter().zip(iv.values().iter()) { if *mv!=0.0 { vals.push(*av); } } return MdArray::from_vec(&[vals.len()],vals).map_err(map_kerr); }
                        let idx=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?;
                        return a.get_linear_i64(idx as i64).map_err(map_kerr);
                    }
                    if args.len()==2 {
                        let sh=a.shape().to_vec(); let (r,c)=match *sh.as_slice(){ [r,c] => (r,c), [n] => (n,1), _=>return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","too many dims",line,col)) };
                        if let Expr::Colon=&args[0] { let _tv=self.eval_expr(&args[1],Some(c),line,col)?; let j=self.index_int(&_tv)?; let mut vals=Vec::with_capacity(r); for i in 1..=r { vals.push(a.get1(&[i,j]).map_err(map_kerr)?.scalar_value().map_err(map_kerr)?); } return MdArray::from_vec(&[r,1],vals).map_err(map_kerr); }
                        if let Expr::Colon=&args[1] { let _tv=self.eval_expr(&args[0],Some(r),line,col)?; let i=self.index_int(&_tv)?; let mut vals=Vec::with_capacity(c); for j in 1..=c { vals.push(a.get1(&[i,j]).map_err(map_kerr)?.scalar_value().map_err(map_kerr)?); } return MdArray::from_vec(&[1,c],vals).map_err(map_kerr); }
                        let iv=self.eval_expr(&args[0],Some(r),line,col)?; let jv=self.eval_expr(&args[1],Some(c),line,col)?;
                        let i=self.index_int(&iv).map_err(|e| e.at(&self.file,line))?; let j=self.index_int(&jv).map_err(|e| e.at(&self.file,line))?;
                        return a.get1(&[i,j]).map_err(map_kerr);
                    }
                    return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator","index arity not in slice",line,col));
                }
                if let Some(h)=self.handles.get(name).cloned() {
                    let mut argv=Vec::new(); for a in args { argv.push(self.eval_expr(a,None,line,col)?); }
                    return self.call_handle(&h,argv,line,col);
                }
                if let Some(fd)=self.functions.get(name).cloned() {
                    let has_va=fd.params.last().map(|s|s=="varargin").unwrap_or(false); let fixed=if has_va { fd.params.len()-1 } else { fd.params.len() };
                    if args.len()<fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs",format!("{name} expects at least {} args",fixed),line,col)); }
                    if !has_va && args.len()>fixed { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects {} args",fixed),line,col)); }
                    let mut vals=Vec::with_capacity(args.len()); for a in args { vals.push(self.eval_expr(a,None,line,col)?); }
                    let outs=self.call_user(&fd,vals,1,line,col)?;
                    return outs.into_iter().next().ok_or_else(|| RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("function {name} returned no outputs"),line,col));
                }
                // builtins
                match name.as_str() {
                    "reshape" => {
                        if args.len()!=3 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","reshape expects 3 args",line,col)); }
                        let v=self.eval_expr(&args[0],None,line,col)?; let rv=self.eval_expr(&args[1],None,line,col)?; let cv=self.eval_expr(&args[2],None,line,col)?;
                        let rows=self.index_int(&rv).map_err(|e| e.at(&self.file,line))?; let cols=self.index_int(&cv).map_err(|e| e.at(&self.file,line))?;
                        if rows==0 || cols==0 || rows*cols!=v.numel() { return Err(RtError::new(ErrKind::Shape,"MATLAB:dimagree","reshape dimension mismatch",line,col)); }
                        MdArray::from_vec_dtype(v.dtype(),&[rows,cols],v.values().to_vec()).map_err(map_kerr)
                    }
                    "hilbert" => {
                        if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","hilbert expects 1 arg",line,col)); }
                        let v=self.eval_expr(&args[0],None,line,col)?; hilbert_env_md(&v).map_err(|e| e.at(&self.file,line))
                    }
                    "true"|"false" => {
                        if args.len()>2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects at most 2 args"),line,col)); }
                        let val=if name=="true" {1.0} else {0.0};
                        let mut dims:Vec<usize>=Vec::new();
                        for a in args { let tv=self.eval_expr(a,None,line,col)?; let x=self.index_int(&tv)?; dims.push(x); }
                        let dims=if dims.is_empty() { vec![1] } else if dims.len()==1 { vec![dims[0],dims[0]] } else { dims };
                        let n:usize=dims.iter().product();
                        MdArray::from_vec_dtype(DType::Bool,&dims,vec![val;n]).map_err(map_kerr)
                    }
                    "strsplit" => Err(value_path_guard("strsplit",line,col)),
                    "strjoin" => {
                        if args.is_empty() || args.len()>2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strjoin expects 1 or 2 args",line,col)); }
                        let (vals,mut any_string)=match self.eval_value_expr(&args[0],None,line,col)? {
                            Value::Cell(v)=>(v,false), Value::StringArray(rows)=>(rows,true),
                            Value::CellTree(ValueTree::Cell(items))=>{ let mut out=Vec::new(); for it in items { match it { ValueTree::Numeric(m)|ValueTree::Char(m)|ValueTree::String(m)=>out.push(m), _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","strjoin nested cell not in slice",line,col)) } } (out,false) },
                            _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","strjoin expects cell variable or literal",line,col)) };
                        let delim=if args.len()==2 { let dv=self.eval_expr(&args[1],None,line,col)?; str_text(&dv).map_err(|e| e.at(&self.file,line))? } else {" ".into()};
                        let mut parts=Vec::new();
                        for v in &vals { if v.dtype()!=DType::Char && v.dtype()!=DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","strjoin expects char/string cell elements",line,col)); }
if v.dtype()==DType::String { any_string=true; } parts.push(str_text(v).map_err(|e| e.at(&self.file,line))?); }
                        let txt=parts.join(&delim); let dt=if any_string {DType::String} else {DType::Char};
                        text_to_md(&txt,dt).map_err(|e| e.at(&self.file,line))
                    }
                    "abs"|"sqrt"|"exp"|"log"|"log2"|"log10"|"sin"|"cos"|"tan"|"floor"|"ceil"|"round"|"fix"|"isnan"|"isinf"|"isfinite"|"sign"|"log1p"|"expm1"|"sinh"|"cosh"|"tanh"|"asin"|"acos"|"atan" => {
                        if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 1 arg"),line,col)); }
                        let v=self.eval_expr(&args[0],None,line,col)?;
                        let f: fn(f64)->f64 = match name.as_str() { "abs"=>f64::abs, "sqrt"=>f64::sqrt, "exp"=>f64::exp, "log"=>f64::ln, "log2"=>f64::log2, "log10"=>f64::log10, "sin"=>f64::sin, "cos"=>f64::cos, "tan"=>f64::tan, "floor"=>f64::floor, "ceil"=>f64::ceil, "round"=>f64::round, "isnan"=>|x: f64| if x.is_nan(){1.0}else{0.0}, "isinf"=>|x: f64| if x.is_infinite(){1.0}else{0.0}, "isfinite"=>|x: f64| if x.is_finite(){1.0}else{0.0}, "sign"=>|x: f64| if x.is_nan(){f64::NAN}else if x>0.0{1.0}else if x<0.0{-1.0}else{0.0}, "log1p"=>f64::ln_1p, "expm1"=>f64::exp_m1, "sinh"=>f64::sinh, "cosh"=>f64::cosh, "tanh"=>f64::tanh, "asin"=>f64::asin, "acos"=>f64::acos, "atan"=>f64::atan, _=>f64::trunc };
                        map_unary(&v,f)
                    }
                    "atan2"|"hypot" => {
                        if args.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 2 args"),line,col)); }
                        let a=self.eval_expr(&args[0],None,line,col)?; let b=self.eval_expr(&args[1],None,line,col)?;
                        let f: fn(f64,f64)->f64 = if name=="atan2" { f64::atan2 } else { f64::hypot };
                        map_binary(&a,&b,f)
                    }
                    "mod"|"rem" => {
                        if args.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 2 args"),line,col)); }
                        let a=self.eval_expr(&args[0],None,line,col)?; let b=self.eval_expr(&args[1],None,line,col)?;
                        // Octave semantics (mappers.cc / lo-mappers): mod = x - floor(x/y)*y (sign of divisor); rem = x - fix(x/y)*y (sign of dividend); y==0 -> x
                        let f: fn(f64,f64)->f64 = if name=="mod" { |x,y| if y==0.0 {x} else {x-(x/y).floor()*y} } else { |x,y| if y==0.0 {x} else {x-(x/y).trunc()*y} };
                        map_binary(&a,&b,f)
                    }
                    "error" => {
                        if args.is_empty() || args.len()>2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","error expects 1 or 2 args",line,col)); }
                        let v=self.eval_expr(&args[0],None,line,col)?;
                        let (ident,msg) = if let Some(txt)=if v.numel()>1 { as_ascii_string(&v) } else { None } {
                            if args.len()==2 { let m=self.eval_expr(&args[1],None,line,col)?; let ms=as_ascii_string(&m).ok_or_else(|| RtError::new(ErrKind::Type,"MATLAB:TypeError","error message must be char row",line,col))?; (if txt.contains(':') {txt} else {"matlabc:UserError".into()}, ms) }
                            else { let id=if txt.contains(':') {txt.clone()} else {"matlabc:UserError".into()}; (id, txt) }
                        } else {
                            if args.len()==2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TypeError","error(id,msg) expects char args",line,col)); }
                            let code=v.scalar_value().map_err(map_kerr)?; ("matlabc:UserError".into(), format!("error({})",fmt_num(code)))
                        };
                        Err(RtError::new(ErrKind::User,&ident,msg,line,col))
                    }
                    "warning" => {
                        if args.is_empty() || args.len()>2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","warning expects 1 or 2 args",line,col)); }
                        let v=self.eval_expr(&args[0],None,line,col)?; let vid = if let Some(txt)=if v.numel()>1 { as_ascii_string(&v) } else { None } { if args.len()==2 { let m=self.eval_expr(&args[1],None,line,col)?; let ms=as_ascii_string(&m).ok_or_else(|| RtError::new(ErrKind::Type,"MATLAB:TypeError","warning message must be char row",line,col))?; format!("{}: {}",txt,ms) } else {txt} } else { format!("matlabc:Warning({})",fmt_num(v.scalar_value().map_err(map_kerr)?)) };
                        self.warnings.push(vid); Ok(MdArray::scalar(0.0))
                    }
                    "rethrow" => {
                        if !args.is_empty() { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","rethrow expects 0 args",line,col)); }
                        match self.last_error.clone() { Some(e)=>Err(e), None=>Err(RtError::new(ErrKind::User,"matlabc:NoError","rethrow without active error",line,col)) }
                    }
                    "nargin"|"nargout" => {
                        if !args.is_empty() { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 0 args"),line,col)); }
                        Ok(MdArray::scalar(if name=="nargin" { self.cur_nargin as f64 } else { self.cur_nargout as f64 }))
                    }
                    "disp" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","disp expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; match val { Value::Cell(cs)=>self.output.push_str(&fmt_disp_cell(&cs)), Value::CellTree(t)=>{ self.output.push_str(&fmt_disp_tree(&t)); }, Value::Struct(fields)=>self.output.push_str(&fmt_disp_struct(&fields)), Value::StringArray(rows)=>{ for r in rows { let txt=as_ascii_string(&r).unwrap_or_default(); self.output.push_str(&txt); self.output.push('\n'); } }, other=> { let v=other.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","cannot convert value to array",line,col))?; self.output.push_str(&fmt_disp(&v)); } } Ok(MdArray::scalar(0.0)) }
                    "size" => { if args.is_empty() { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs","size expects arg",line,col)); } let v=self.eval_expr(&args[0],None,line,col)?; let sh=v.shape(); let dims:Vec<f64> = if sh.len()==1 { vec![1.0, sh[0] as f64] } else { sh.iter().map(|&x|x as f64).collect() };
                        if args.len()==1 { return MdArray::from_vec(&[dims.len()],dims).map_err(map_kerr); }
                        if args.len()==2 { let _tv=self.eval_expr(&args[1],None,line,col)?; let d=self.index_int(&_tv)?; let val=if d<=dims.len(){dims[d-1]}else{1.0}; return Ok(MdArray::scalar(val)); }
                        Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","size expects 1 or 2 args",line,col))}
                    "zeros"|"ones" => { let mut dims: Vec<usize>=Vec::new(); for a in args { let _tv=self.eval_expr(a,None,line,col)?; let x=self.index_int(&_tv)?; dims.push(x); }
if dims.is_empty(){dims.push(1);}
if dims.len()==1 { dims.push(dims[0]); }
                        if dims.len()>2 { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator",">2-D zeros/ones not in slice",line,col)); }
                        Ok(MdArray::filled(&dims, if name=="ones" {1.0} else {0.0}))}
                    "numel"|"length" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","numel/length expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; let r=match val { Value::Cell(cs)=>cs.len() as f64, Value::CellTree(ValueTree::Cell(items))=>items.len() as f64, Value::StringArray(rows)=>rows.len() as f64, Value::Struct(_)=>1.0, other=> { let v=other.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","cannot convert value to array",line,col))?; if name=="numel" { v.numel() as f64 } else { *v.shape().iter().max().unwrap_or(&0) as f64 } } }; Ok(MdArray::scalar(r))}
                    "ischar" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","ischar expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; Ok(MdArray::scalar(if val.is_char() {1.0} else {0.0}))}
                    "isstring" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","isstring expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; Ok(MdArray::scalar(if val.is_string() {1.0} else {0.0}))}
                    "islogical" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","islogical expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; let r=match val { Value::Numeric(m)=>m.dtype()==DType::Bool, _=>false }; Ok(MdArray::scalar(if r {1.0} else {0.0}))}
                    "logical" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","logical expects 1 arg",line,col)); } let v=self.eval_expr(&args[0],None,line,col)?; let vals:Vec<f64>=v.values().iter().map(|&x| if x!=0.0 {1.0} else {0.0}).collect(); MdArray::from_vec_dtype(DType::Bool,v.shape(),vals).map_err(map_kerr)}
                    "class" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","class expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; ascii_md(val.class_name())}
                    "char" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","char expects 1 arg",line,col)); } let v=self.eval_expr(&args[0],None,line,col)?; MdArray::from_vec_dtype(DType::Char,v.shape(),v.values().to_vec()).map_err(map_kerr)}
                    "string" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","string expects 1 arg",line,col)); } let v=self.eval_expr(&args[0],None,line,col)?; string_convert(&v).map_err(|e| e.at(&self.file,line))}
                    "strcat" => { if args.is_empty() { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs","strcat expects at least 1 arg",line,col)); } let mut vals=Vec::new(); for a in args { vals.push(self.eval_value_expr(a,None,line,col)?); } Value::strcat_with(&vals)?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strcat result",line,col))}
                    "strcmp" => { if args.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strcmp expects 2 args",line,col)); } let a=self.eval_value_expr(&args[0],None,line,col)?; let b=self.eval_value_expr(&args[1],None,line,col)?; a.strcmp_with(&b,false).to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strcmp result",line,col))}
                    "strcmpi" => { if args.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strcmpi expects 2 args",line,col)); } let a=self.eval_value_expr(&args[0],None,line,col)?; let b=self.eval_value_expr(&args[1],None,line,col)?; a.strcmp_with(&b,true).to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strcmpi result",line,col))}
                    "strrep" => { if args.len()!=3 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strrep expects 3 args",line,col)); } let a=self.eval_value_expr(&args[0],None,line,col)?; let b=self.eval_value_expr(&args[1],None,line,col)?; let c=self.eval_value_expr(&args[2],None,line,col)?; a.strrep_with(&b,&c)?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strrep result",line,col))}
                    "strfind" => { if args.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strfind expects 2 args",line,col)); } let a=self.eval_value_expr(&args[0],None,line,col)?; let b=self.eval_value_expr(&args[1],None,line,col)?; a.strfind_with(&b)?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strfind result",line,col))}
                    "strtrim" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strtrim expects 1 arg",line,col)); } let a=self.eval_value_expr(&args[0],None,line,col)?; a.strtrim_with()?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strtrim result",line,col))}
                    "isrow" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","isrow expects 1 arg",line,col)); } let v=self.eval_expr(&args[0],None,line,col)?; Ok(MdArray::scalar(is_row(&v)))}
                    "iscolumn" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","iscolumn expects 1 arg",line,col)); } let v=self.eval_expr(&args[0],None,line,col)?; Ok(MdArray::scalar(is_column(&v)))}
                    "iscell" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","iscell expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; Ok(MdArray::scalar(if val.is_cell() {1.0} else {0.0}))}
                    "isstruct" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","isstruct expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; Ok(MdArray::scalar(if val.is_struct() {1.0} else {0.0}))}
                    "isfield" => { if args.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","isfield expects 2 args",line,col)); } let sv=self.eval_value_expr(&args[0],None,line,col)?; let fv=self.eval_value_expr(&args[1],None,line,col)?; let fname=fv.as_text(); let r=match (&sv,fname) { (Value::Struct(fields),Some(f))=>fields.iter().any(|(k,_)|k==&f), _=>false }; Ok(MdArray::scalar(if r {1.0} else {0.0}))}
                    "isempty" => { if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","isempty expects 1 arg",line,col)); } let val=self.eval_value_expr(&args[0],None,line,col)?; let r=match val { Value::Cell(cs)=>cs.is_empty(), Value::CellTree(ValueTree::Cell(items))=>items.is_empty(), Value::StringArray(rows)=>rows.is_empty(), Value::Struct(_)=>false, other=>other.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","cannot convert value to array",line,col))?.numel()==0 }; Ok(MdArray::scalar(if r {1.0} else {0.0}))}
                    "sum"|"mean"|"max"|"min"|"any"|"all"|"diff" => {
                        if name=="sum" { if args.is_empty() || args.len()>2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","sum expects 1 or 2 args",line,col)); } }
                        else if args.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 1 arg"),line,col)); }
                        let v=self.eval_expr(&args[0],None,line,col)?;
                        let out=match name.as_str() {
                            "sum" => if args.len()==2 { let dv=self.eval_expr(&args[1],None,line,col)?; let d=self.index_int(&dv)?; if d==2 { v.sum_dim2().map_err(map_kerr)? } else { v.sum_auto() } } else { v.sum_auto() },
                            "mean" => v.mean_auto(), "max" => v.max_auto(), "min" => v.min_auto(), "any" => v.any_all(), "all" => v.all_all(), "diff" => v.diff().map_err(map_kerr)?, _=>unreachable!() };
                        Ok(out)
                    }
                    "struct" => Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct not in slice",line,col)),
                    _=> Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedFunction",format!("undefined function {name}"),line,col)),
                }
            }
        }
    }
}
fn mldivide_solve(a:&MdArray,b:&MdArray)->Result<MdArray, matlabc_rt::MatlabError>{
    let ash=a.shape().to_vec(); let bsh=b.shape().to_vec();
    let (m,n)=match *ash.as_slice(){ [m,n]=>(m,n), [len]=>(1,len), _=>return Err(matlabc_rt::MatlabError::Unsupported("matrix left division lhs must be <=2-D".into())) };
    let (bm,bk,b_is_1d)=match *bsh.as_slice(){ [m,k]=>(m,k,false), [m]=>(m,1,true), _=>return Err(matlabc_rt::MatlabError::ShapeMismatch("matrix left division rhs must be <=2-D".into())) };
    if bm!=m { return Err(matlabc_rt::MatlabError::ShapeMismatch("matrix left division dimensions disagree".into())); }
    if m<n { return Err(matlabc_rt::MatlabError::Unsupported("matrix left division underdetermined not in slice".into())); }
    let av=a.values(); let bv=b.values();
    let mut aug=vec![vec![0.0f64; n+bk]; n];
    if m==n {
        for i in 0..n {
            for j in 0..n { aug[i][j]=av[i+j*n]; }
            for j in 0..bk { aug[i][n+j]=if b_is_1d { bv[i] } else { bv[i+j*n] }; }
        }
    } else {
        let mut g=vec![0.0f64; n*n];
        for i in 0..n { for j in 0..n { let mut acc=0.0; for k in 0..m { acc+=av[k+i*m]*av[k+j*m]; } g[i+j*n]=acc; } }
        let mut rhs=vec![0.0f64; n*bk];
        for i in 0..n { for j in 0..bk { let mut acc=0.0; for k in 0..m { let bkj=if b_is_1d { bv[k] } else { bv[k+j*m] }; acc+=av[k+i*m]*bkj; } rhs[i+j*n]=acc; } }
        for i in 0..n {
            for j in 0..n { aug[i][j]=g[i+j*n]; }
            for j in 0..bk { aug[i][n+j]=rhs[i+j*n]; }
        }
    }
    for col in 0..n {
        let mut piv=col; for r in col+1..n { if aug[r][col].abs()>aug[piv][col].abs() { piv=r; } }
        if aug[piv][col].abs()<1e-12 { return Err(matlabc_rt::MatlabError::Unsupported("matrix left division rank-deficient not in slice".into())); }
        aug.swap(col,piv);
        let pv=aug[col][col];
        for r in col+1..n { let f=aug[r][col]/pv; if f!=0.0 { for c in col..n+bk { aug[r][c]-=f*aug[col][c]; } } }
    }
    let mut x=vec![0.0f64; n*bk];
    for j in 0..bk {
        let mut y=vec![0.0f64; n];
        for i in (0..n).rev() { let mut acc=aug[i][n+j]; for (ii,yv) in y.iter().enumerate().take(n).skip(i+1) { acc-=aug[i][ii]**yv; } y[i]=acc/aug[i][i]; }
        for i in 0..n { x[i+j*n]=y[i]; }
    }
    MdArray::from_vec(&[n,bk],x)
}

fn mrdivide_ls(a:&MdArray,b:&MdArray)->Result<MdArray, matlabc_rt::MatlabError>{
    let ash=a.shape().to_vec(); let bsh=b.shape().to_vec();
    let (m,na)=match *ash.as_slice(){ [m,n]=>(m,n), [n]=>(1,n), _=>return Err(matlabc_rt::MatlabError::ShapeMismatch("matrix division lhs must be <=2-D".into())) };
    let (p,nb)=match *bsh.as_slice(){ [p,n]=>(p,n), [n]=>(1,n), _=>return Err(matlabc_rt::MatlabError::ShapeMismatch("matrix division rhs must be <=2-D".into())) };
    if na!=nb { return Err(matlabc_rt::MatlabError::ShapeMismatch("matrix division dimensions disagree".into())); }
    let av=a.values(); let bv=b.values();
    let mut g=vec![0.0f64; p*p];
    for i in 0..p { for j in 0..p { let mut acc=0.0; for k in 0..na { acc+=bv[i+k*p]*bv[j+k*p]; } g[i+j*p]=acc; } }
    let mut rhs=vec![0.0f64; m*p];
    for r in 0..m { for j in 0..p { let mut acc=0.0; for k in 0..na { acc+=av[r+k*m]*bv[j+k*p]; } rhs[r+j*m]=acc; } }
    let mut x=vec![0.0f64; m*p];
    for r in 0..m {
        let mut aug:Vec<Vec<f64>>=(0..p).map(|i|{ let mut row=(0..p).map(|j|g[i+j*p]).collect::<Vec<_>>(); row.push(rhs[r+i*m]); row }).collect();
        for col in 0..p {
            let mut piv=col; for rr in col+1..p { if aug[rr][col].abs()>aug[piv][col].abs() { piv=rr; } }
            if aug[piv][col].abs()<1e-12 { return Err(matlabc_rt::MatlabError::Unsupported("matrix division rank-deficient not in slice".into())); }
            aug.swap(col,piv);
            let pv=aug[col][col];
            for rr in col+1..p { let f=aug[rr][col]/pv; for cc in col..=p { aug[rr][cc]-=f*aug[col][cc]; } }
        }
        let mut y=vec![0.0f64; p];
        for ii in (0..p).rev() { let mut acc=aug[ii][p]; for (jj, yv) in y.iter().enumerate().take(p).skip(ii+1) { acc-=aug[ii][jj]**yv; } y[ii]=acc/aug[ii][ii]; }
        for j in 0..p { x[r+j*m]=y[j]; }
    }
    MdArray::from_vec(&[m,p],x)
}

fn hilbert_env_md(a:&MdArray)->RtResult<MdArray> {
    if a.dtype()!=DType::F64 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","hilbert expects numeric f64 array",0,0)); }
    let x=a.values(); let n=x.len();
    if n==0 { return Err(RtError::new(ErrKind::Shape,"MATLAB:dimagree","hilbert empty input",0,0)); }
    let pi=std::f64::consts::PI;
    let mut xr=vec![0.0f64;n]; let mut xi=vec![0.0f64;n];
    for k in 0..n {
        let mut re=0.0; let mut im=0.0;
        for (i, xv) in x.iter().enumerate() {
            let ang=2.0*pi*(k as f64)*(i as f64)/(n as f64);
            re+=*xv*ang.cos(); im-=*xv*ang.sin();
        }
        xr[k]=re; xi[k]=im;
    }
    let mut out=vec![0.0f64;n];
    for (i, oi) in out.iter_mut().enumerate() {
        let mut zr=0.0; let mut zi=0.0;
        for k in 0..n {
            let h=if k==0 {1.0} else if 2*k<n {2.0} else if 2*k==n {1.0} else {0.0};
            if h==0.0 { continue; }
            let ang=2.0*pi*(k as f64)*(i as f64)/(n as f64);
            let (c,sn)=(ang.cos(),ang.sin());
            zr+=h*(xr[k]*c-xi[k]*sn); zi+=h*(xr[k]*sn+xi[k]*c);
        }
        zr/=n as f64; zi/=n as f64;
        *oi=(zr*zr+zi*zi).sqrt();
    }
    MdArray::from_vec_dtype(DType::F64,a.shape(),out).map_err(map_kerr)
}

fn map_unary(v:&MdArray, f:fn(f64)->f64)->RtResult<MdArray> {
    let d=v.values().iter().map(|&x| f(x)).collect(); MdArray::from_vec(v.shape(),d).map_err(map_kerr)
}
fn map_binary(a:&MdArray, b:&MdArray, f:fn(f64,f64)->f64)->RtResult<MdArray> {
    if a.shape()==b.shape() { let d=a.values().iter().zip(b.values().iter()).map(|(&x,&y)| f(x,y)).collect(); return MdArray::from_vec(a.shape(),d).map_err(map_kerr); }
    if a.numel()==1 { let x=a.values()[0]; let d=b.values().iter().map(|&y| f(x,y)).collect(); return MdArray::from_vec(b.shape(),d).map_err(map_kerr); }
    if b.numel()==1 { let y=b.values()[0]; let d=a.values().iter().map(|&x| f(x,y)).collect(); return MdArray::from_vec(a.shape(),d).map_err(map_kerr); }
    Err(RtError::new(ErrKind::Shape,"MATLAB:dimagree","mod/rem non-broadcastable shapes",0,0))
}
fn ascii_md(s:&str)->RtResult<MdArray> { MdArray::from_vec_dtype(DType::Char,&[s.chars().count()], s.chars().map(|c|c as u32 as f64).collect()).map_err(map_kerr) }
fn as_ascii_string(v:&MdArray)->Option<String> {
    if v.shape().len()!=1 && !(v.shape().len()==2 && v.shape()[0]==1) { return None; }
    if v.values().iter().any(|&x| x<0.0 || x>0x10FFFF as f64 || (x-x.round()).abs()>1e-9) { return None; }
    let cs:Option<Vec<char>>=v.values().iter().map(|&x| char::from_u32(x.round() as u32)).collect(); cs.map(|c|c.into_iter().collect())
}
fn string_binary(op:&str,a:&MdArray,b:&MdArray)->RtResult<MdArray> {
    if a.dtype()!=DType::String || b.dtype()!=DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string mixed with non-string in operator",0,0)); }
    let sa=as_ascii_string(a).ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","invalid string payload",0,0))?;
    let sb=as_ascii_string(b).ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","invalid string payload",0,0))?;
    match op {
        "+" => { let txt=sa+&sb; let n=txt.chars().count(); MdArray::from_vec_dtype(DType::String,&[n],txt.chars().map(|c|c as u32 as f64).collect()).map_err(map_kerr) }
        "=="|"~="|"<"|"<="|">"|">=" => { let ok=match op{"=="=>sa==sb,"~="=>sa!=sb,"<"=>sa<sb,"<="=>sa<=sb,">"=>sa>sb,">="=>sa>=sb,_=>false}; Ok(MdArray::scalar(if ok {1.0} else {0.0})) }
        _ => Err(RtError::new(ErrKind::Type,"matlabc:TypeError",format!("operator {op} not supported on string"),0,0)),
    }
}
fn string_convert(v:&MdArray)->RtResult<MdArray> {
    if v.shape().len()==2 && v.shape()[0]>1 { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","string arrays >1 row not in slice",0,0)); }
    MdArray::from_vec_dtype(DType::String,v.shape(),v.values().to_vec()).map_err(map_kerr)
}
fn cellstr_convert(v:&MdArray)->RtResult<Vec<MdArray>> {
    match v.dtype() {
        DType::String => { if v.shape().len()>1 && !(v.shape().len()==2 && v.shape()[0]==1) { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cellstr multi-row string arrays not in slice",0,0)); } Ok(vec![MdArray::from_vec_dtype(DType::Char,v.shape(),v.values().to_vec()).map_err(map_kerr)?]) }
        DType::Char => { let sh=v.shape(); if sh.is_empty() || sh.len()==1 { return Ok(vec![v.clone()]); }
if sh.len()==2 { let (r,c)=(sh[0],sh[1]); if r<=1 { return Ok(vec![v.clone()]); } let mut rows=Vec::new(); for i in 0..r { let mut d=Vec::with_capacity(c); for j in 0..c { d.push(v.values()[i+j*r]); } rows.push(MdArray::from_vec_dtype(DType::Char,&[c],d).map_err(map_kerr)?); } return Ok(rows); } Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cellstr ndim not in slice",0,0)) }
        _ => Err(RtError::new(ErrKind::Type,"matlabc:TypeError","cellstr expects char/string",0,0)),
    }
}
fn str_text(v:&MdArray)->RtResult<String> {
    if v.dtype()!=DType::Char && v.dtype()!=DType::String { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","expected char/string",0,0)); }
    as_ascii_string(v).ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","expected row char/string",0,0))
}
fn text_to_md(txt:&str,dt:DType)->RtResult<MdArray> { let n=txt.chars().count(); MdArray::from_vec_dtype(dt,&[n],txt.chars().map(|c|c as u32 as f64).collect()).map_err(map_kerr) }
fn is_row(v:&MdArray)->f64 { let sh=v.shape(); if sh.len()==1 || (sh.len()==2 && sh[0]==1) {1.0} else {0.0} }
fn is_column(v:&MdArray)->f64 { let sh=v.shape(); let ok=if sh.len()==1 {sh[0]==1} else if sh.len()==2 {sh[1]==1} else {false}; if ok {1.0} else {0.0} }
fn json_escape(s:&str)->String { let mut o=String::new(); for c in s.chars() { match c { '\\'=>o.push_str("\\\\"), '"'=>o.push_str("\\\""), '\n'=>o.push_str("\\n"), '\r'=>o.push_str("\\r"), '\t'=>o.push_str("\\t"), _=>o.push(c) } } o }
fn map_kerr(e: matlabc_rt::MatlabError) -> RtError {
    use matlabc_rt::MatlabError::*;
    match e {
        ShapeMismatch(m)=>RtError::new(ErrKind::Shape,"MATLAB:dimagree",m,0,0), IndexOutOfBounds(m)=>RtError::new(ErrKind::Index,"MATLAB:badsubscript",m,0,0),
        TypeError(m)=>RtError::new(ErrKind::Type,"MATLAB:TypeError",m,0,0), Undefined(m)=>RtError::new(ErrKind::Resolve,"MATLAB:Undefined",m,0,0),
        Unsupported(m)=>RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator",m,0,0), Infra(m)=>RtError::new(ErrKind::Internal,"matlabc:Internal",m,0,0),
    }
}
fn fmt_num(x: f64) -> String { if x.is_finite() && (x - x.round()).abs() < 1e-12 { format!("{}", x.round() as i64) } else { format!("{}", x) } }
fn fmt_disp_cell(cs: &[MdArray]) -> String {
    let mut s=format!("cell({})\n", cs.len());
    for el in cs { for line in fmt_disp(el).lines() { s.push_str("  "); s.push_str(line); s.push('\n'); } }
    s
}
fn fmt_disp_tree(t:&ValueTree)->String {
    match t {
        ValueTree::Cell(items)=>{ let mut s=format!("cell({})\n",items.len()); for it in items { for line in fmt_disp_tree(it).lines() { s.push_str("  "); s.push_str(line); s.push('\n'); } } s }
        ValueTree::Numeric(m)=>fmt_disp(m),
        ValueTree::Char(m)|ValueTree::String(m)=>fmt_disp(m),
        ValueTree::StringArray(rows)=>{ let mut s=String::new(); for r in rows { s.push_str(&as_ascii_string(r).unwrap_or_default()); s.push('\n'); } s }
        ValueTree::Struct(items)=>{ let mut s=String::from("struct with fields:\n"); for (k,t) in items { let body=match t { ValueTree::Char(m)|ValueTree::String(m)=>{ let mut txt=as_ascii_string(m).unwrap_or_default(); txt.push('\n'); txt }, _=>fmt_disp_tree(t) }; let mut it=body.lines(); if let Some(first)=it.next() { s.push_str(&format!("  {}: {}\n",k,first)); } for ln in it { s.push_str(&format!("    {}\n",ln)); } } s }
    }
}
fn fmt_disp_struct(fields:&[(String,Value)]) -> String {
    let mut s=String::from("struct with fields:\n");
    for (k,v) in fields {
        let body=match v { Value::Numeric(m)=>fmt_disp(m), Value::Char(m)|Value::String(m)=>{ let mut txt=as_ascii_string(m).unwrap_or_default(); txt.push('\n'); txt }, Value::Struct(inner)=>fmt_disp_struct(inner), _=>format!("<{}>\n",v.type_name()) };
        let mut it=body.lines();
        if let Some(first)=it.next() { s.push_str(&format!("  {}: {}\n",k,first)); }
        for ln in it { s.push_str(&format!("    {}\n",ln)); }
    }
    s
}
fn value_tree_length(t:&ValueTree)->f64 {
    match t {
        ValueTree::Numeric(m)|ValueTree::Char(m)|ValueTree::String(m)=>*m.shape().iter().max().unwrap_or(&0) as f64,
        ValueTree::Cell(items)=>items.len() as f64,
        ValueTree::StringArray(rows)=>rows.len() as f64,
        ValueTree::Struct(_)=>1.0,
    }
}
fn value_tree_numel(t:&ValueTree)->f64 {
    match t {
        ValueTree::Numeric(m)|ValueTree::Char(m)|ValueTree::String(m)=>m.numel() as f64,
        ValueTree::Cell(items)=>items.len() as f64,
        ValueTree::StringArray(rows)=>rows.len() as f64,
        ValueTree::Struct(_)=>1.0,
    }
}
fn value_tree_isempty(t:&ValueTree)->bool {
    match t {
        ValueTree::Numeric(m)|ValueTree::Char(m)|ValueTree::String(m)=>m.numel()==0,
        ValueTree::Cell(items)=>items.is_empty(),
        ValueTree::StringArray(rows)=>rows.is_empty(),
        ValueTree::Struct(_)=>false,
    }
}
fn value_tree_numeric_scalar(t:&ValueTree)->Option<f64> {
    match t { ValueTree::Numeric(m) if m.numel()==1=>m.scalar_value().ok(), _=>None }
}
fn value_tree_to_md(t:&ValueTree)->Option<MdArray> {
    match t { ValueTree::Numeric(m)|ValueTree::Char(m)|ValueTree::String(m)=>Some(m.clone()), _=>None }
}
fn fmt_disp(v: &MdArray) -> String {
    if v.dtype()==DType::String { let txt:String = v.values().iter().map(|&x| char::from_u32(x.round() as u32).unwrap_or('?')).collect(); return format!("{}\n", txt); }
    let sh=v.shape(); let vals=v.values();
    if sh.len()==2 && sh[0]>1 && sh[1]>=1 { let (r,c)=(sh[0],sh[1]); let mut s=String::new(); for i in 0..r { let row: Vec<String>=(0..c).map(|j| fmt_num(vals[j*r+i])).collect(); s.push_str(&row.join(" ")); s.push('\n'); } s }
    else { let mut s=vals.iter().map(|&x|fmt_num(x)).collect::<Vec<_>>().join(" "); s.push('\n'); s }
}


#[derive(Debug, Clone, PartialEq)]
enum CoreOp { Push(f64), Load(String), Store(String), Pop, Unary(String), Binary(String), Range, MakeRow(usize), MakeCharRow(usize), MakeStringRow(usize), MakeMatrix(usize), Jump(usize), JumpFalse(usize), IndexGet, CallBuiltin(String, usize), CallUser(String, usize, usize), SetEndLinear, SetEndRows, SetEndCols, End, SliceRange, IndexGet2, IndexSet(String), IndexSet2(String), ShortOrJump(usize), ShortAndJump(usize), ColumnGet, RowGet, Flatten, Return }
impl CoreOp {
    fn to_line(&self)->String { match self { CoreOp::Push(v)=>format!("Push|{:016x}",v.to_bits()), CoreOp::Load(n)=>format!("Load|{n}"), CoreOp::Store(n)=>format!("Store|{n}"), CoreOp::Pop=>"Pop".into(), CoreOp::Unary(o)=>format!("Unary|{o}"), CoreOp::Binary(o)=>format!("Binary|{o}"), CoreOp::Range=>"Range".into(), CoreOp::MakeRow(k)=>format!("MakeRow|{k}"), CoreOp::MakeCharRow(k)=>format!("MakeCharRow|{k}"), CoreOp::MakeStringRow(k)=>format!("MakeStringRow|{k}"), CoreOp::MakeMatrix(k)=>format!("MakeMatrix|{k}"), CoreOp::Jump(t)=>format!("Jump|{t}"), CoreOp::JumpFalse(t)=>format!("JumpFalse|{t}"), CoreOp::IndexGet=>"IndexGet".into(), CoreOp::CallBuiltin(n,k)=>format!("CallBuiltin|{n}|{k}"), CoreOp::CallUser(n,a,o)=>format!("CallUser|{n}|{a}|{o}"), CoreOp::SetEndLinear=>"SetEndLinear".into(), CoreOp::SetEndRows=>"SetEndRows".into(), CoreOp::SetEndCols=>"SetEndCols".into(), CoreOp::End=>"End".into(), CoreOp::SliceRange=>"SliceRange".into(), CoreOp::IndexGet2=>"IndexGet2".into(), CoreOp::IndexSet(n)=>format!("IndexSet|{n}"), CoreOp::IndexSet2(n)=>format!("IndexSet2|{n}"), CoreOp::ShortOrJump(t)=>format!("ShortOrJump|{t}"), CoreOp::ShortAndJump(t)=>format!("ShortAndJump|{t}"), CoreOp::ColumnGet=>"ColumnGet".into(), CoreOp::RowGet=>"RowGet".into(), CoreOp::Flatten=>"Flatten".into(), CoreOp::Return=>"Return".into() } }
    fn from_line(l:&str)->RtResult<Self> {
        let p:Vec<&str>=l.split('|').collect();
        let bad=||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid",format!("invalid core op '{l}'"),0,0);
        Ok(match p[0] { "Push"=>CoreOp::Push(f64::from_bits(u64::from_str_radix(p.get(1).ok_or_else(bad)?,16).map_err(|_|bad())?)), "Load"=>CoreOp::Load(p.get(1).ok_or_else(bad)?.to_string()), "Store"=>CoreOp::Store(p.get(1).ok_or_else(bad)?.to_string()), "Pop"=>CoreOp::Pop, "Unary"=>CoreOp::Unary(p.get(1).ok_or_else(bad)?.to_string()), "Binary"=>CoreOp::Binary(p.get(1).ok_or_else(bad)?.to_string()), "Range"=>CoreOp::Range, "MakeRow"=>CoreOp::MakeRow(p.get(1).ok_or_else(bad)?.parse().map_err(|_|bad())?), "MakeCharRow"=>CoreOp::MakeCharRow(p.get(1).ok_or_else(bad)?.parse().map_err(|_|bad())?), "MakeStringRow"=>CoreOp::MakeStringRow(p.get(1).ok_or_else(bad)?.parse().map_err(|_|bad())?), "MakeMatrix"=>CoreOp::MakeMatrix(p.get(1).ok_or_else(bad)?.parse().map_err(|_|bad())?), "Jump"=>CoreOp::Jump(p.get(1).ok_or_else(bad)?.parse().map_err(|_|bad())?), "JumpFalse"=>CoreOp::JumpFalse(p.get(1).ok_or_else(bad)?.parse().map_err(|_|bad())?), "IndexGet"=>CoreOp::IndexGet, "CallBuiltin"=>CoreOp::CallBuiltin(p.get(1).ok_or_else(bad)?.to_string(), p.get(2).ok_or_else(bad)?.parse().map_err(|_|bad())?), "CallUser"=>CoreOp::CallUser(p.get(1).ok_or_else(bad)?.to_string(), p.get(2).ok_or_else(bad)?.parse().map_err(|_|bad())?, p.get(3).ok_or_else(bad)?.parse().map_err(|_|bad())?), "SetEndLinear"=>CoreOp::SetEndLinear, "SetEndRows"=>CoreOp::SetEndRows, "SetEndCols"=>CoreOp::SetEndCols, "End"=>CoreOp::End, "SliceRange"=>CoreOp::SliceRange, "IndexGet2"=>CoreOp::IndexGet2, "IndexSet"=>CoreOp::IndexSet(p.get(1).ok_or_else(bad)?.to_string()), "IndexSet2"=>CoreOp::IndexSet2(p.get(1).ok_or_else(bad)?.to_string()), "ShortOrJump"=>CoreOp::ShortOrJump(p.get(1).ok_or_else(bad)?.parse().map_err(|_|bad())?), "ShortAndJump"=>CoreOp::ShortAndJump(p.get(1).ok_or_else(bad)?.parse().map_err(|_|bad())?), "ColumnGet"=>CoreOp::ColumnGet, "RowGet"=>CoreOp::RowGet, "Flatten"=>CoreOp::Flatten, "Return"=>CoreOp::Return, _=>return Err(bad()), })
    }
}
fn decode_core_ops(lines:&[String])->RtResult<Vec<CoreOp>> { let mut v=Vec::new(); for l in lines { v.push(CoreOp::from_line(l)?); } verify_core_ops(&v)?; Ok(v) }
#[derive(Debug, Clone)]
struct CoreFunc { name:String, params:Vec<String>, rets:Vec<String>, ops:Vec<String> }
#[derive(Debug, Clone)]
pub struct CoreModule { pub header: McbcHeader, pub ops: Vec<String>, pub payload: Vec<u8>, pub bytecode_fp: String, functions:Vec<CoreFunc> }
impl CoreModule {
    pub fn to_mcbc_bytes(&self)->Vec<u8> {
        let mut body=format!("CORE1\n{}\nFUNCS|{}\n", self.ops.join("\n"), self.functions.len());
        for f in &self.functions {
            body.push_str(&format!("FUNC|{}|{}|{}|{}\n", f.name, f.params.join(","), f.rets.join(","), f.ops.len()));
            body.push_str(&f.ops.join("\n")); body.push('\n');
        }
        format!("MCBC|1|0.2|0.1|core-vm-0.1|1|{:016x}\n{}", self.header.checksum, body).into_bytes()
    }
}

fn compile_expr(e:&Expr, out:&mut Vec<CoreOp>, fns:&std::collections::HashSet<String>) -> RtResult<()> {
    match e {
        Expr::Num(v)=>out.push(CoreOp::Push(*v)),
        Expr::Str(t)=>{ for c in t.chars() { out.push(CoreOp::Push(c as u32 as f64)); } out.push(CoreOp::MakeCharRow(t.chars().count())); }
        Expr::StringLit(t)=>{ for c in t.chars() { out.push(CoreOp::Push(c as u32 as f64)); } out.push(CoreOp::MakeStringRow(t.chars().count())); }
        Expr::Var(v)=>{
            if v=="true" || v=="false" {
                out.push(CoreOp::Push(if v=="true" { 1.0 } else { 0.0 }));
                out.push(CoreOp::CallBuiltin("logical".into(),1));
                return Ok(());
            }
            if v=="nargin" || v=="nargout" { out.push(CoreOp::CallBuiltin(v.clone(),0)); return Ok(()); }
            out.push(CoreOp::Load(v.clone()))
        },
        Expr::Unary(o,a)=>{ compile_expr(a,out,fns)?; out.push(CoreOp::Unary(o.clone())); }
        Expr::Binary(o,a,b)=>{ if o=="||" { compile_expr(a,out,fns)?; let j=out.len(); out.push(CoreOp::ShortOrJump(0)); compile_expr(b,out,fns)?; let end=out.len(); if let Some(CoreOp::ShortOrJump(t))=out.get_mut(j){*t=end;} } else if o=="&&" { compile_expr(a,out,fns)?; let j=out.len(); out.push(CoreOp::ShortAndJump(0)); compile_expr(b,out,fns)?; let end=out.len(); if let Some(CoreOp::ShortAndJump(t))=out.get_mut(j){*t=end;} } else { compile_expr(a,out,fns)?; compile_expr(b,out,fns)?; out.push(CoreOp::Binary(o.clone())); } }
        Expr::Range(a,b)=>{ compile_expr(a,out,fns)?; compile_expr(b,out,fns)?; out.push(CoreOp::Range); }
        Expr::End=>out.push(CoreOp::End),
        Expr::Colon=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","colon only supported in index slice in core slice",0,0)),
        Expr::Matrix(rows)=>{ if rows.is_empty() { out.push(CoreOp::MakeRow(0)); } else { for r in rows { let len=r.len(); for e in r { compile_expr(e,out,fns)?; } out.push(CoreOp::MakeRow(len)); } out.push(CoreOp::MakeMatrix(rows.len())); } }
        Expr::Transpose(a)=>{ compile_expr(a,out,fns)?; out.push(CoreOp::Unary("'".into())); }
        Expr::Apply(name,args)=>{
            if name=="strsplit" || name=="strjoin" || name=="cellstr" { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell string builtins not in core vm slice",0,0)); }
            if name=="string" { if let Some(Expr::Matrix(rows))=args.first() { if rows.len()>1 { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","string arrays >1 row not in core vm slice",0,0)); } } }
            if name=="cellfun" { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cellfun not in core vm slice",0,0)); }
            if name=="true" || name=="false" {
                if args.is_empty() {
                    out.push(CoreOp::Push(if name=="true" { 1.0 } else { 0.0 }));
                    out.push(CoreOp::CallBuiltin("logical".into(),1));
                    return Ok(());
                }
                for a in args { compile_expr(a, out, fns)?; }
                out.push(CoreOp::CallBuiltin(if name=="true" { "ones".into() } else { "zeros".into() }, args.len()));
                out.push(CoreOp::CallBuiltin("logical".into(),1));
                return Ok(());
            }
            if name=="struct" { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct not in core vm slice",0,0)); }
            if ["disp","numel","length","zeros","ones","sum","mean","max","min","any","all","diff","log10","log2","isempty","isscalar","isvector","ischar","isstring","isfloat","ismatrix","isfinite","columns","rows","isequal","setdiff","logical","nnz","find","size","abs","sqrt","exp","log","sin","cos","floor","ceil","round","fix","tan","isnan","isinf","sign","log1p","expm1","sinh","cosh","tanh","asin","acos","atan","mod","rem","atan2","hypot","class","char","string","strcat","strcmp","strcmpi","strrep","strfind","strtrim","isrow","iscolumn","nargin","nargout","islogical","reshape","hilbert"].contains(&name.as_str()) { for a in args { compile_expr(a,out,fns)?; } out.push(CoreOp::CallBuiltin(name.clone(),args.len())); }
            else if fns.contains(name) { for a in args { compile_expr(a,out,fns)?; } out.push(CoreOp::CallUser(name.clone(),args.len(),1)); }
            else {
                out.push(CoreOp::Load(name.clone()));
                match args.as_slice() {
                    [Expr::Colon]=>{ out.push(CoreOp::Flatten); }
                    [a]=>{ out.push(CoreOp::SetEndLinear); if let Expr::Range(_,_)=a { compile_expr(a,out,fns)?; out.push(CoreOp::SliceRange); } else { compile_expr(a,out,fns)?; out.push(CoreOp::IndexGet); } }
                    [Expr::Colon,b]=>{ out.push(CoreOp::SetEndCols); compile_expr(b,out,fns)?; out.push(CoreOp::ColumnGet); }
                    [a,Expr::Colon]=>{ out.push(CoreOp::SetEndRows); compile_expr(a,out,fns)?; out.push(CoreOp::RowGet); }
                    [a,b]=>{ out.push(CoreOp::SetEndRows); compile_expr(a,out,fns)?; out.push(CoreOp::SetEndCols); compile_expr(b,out,fns)?; out.push(CoreOp::IndexGet2); }
                    _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","core vm index arity >2 or pattern unsupported",0,0)),
                }
            }
        }
        Expr::CellIndex(_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell arrays not in core vm slice",0,0)),
        Expr::FuncHandle(_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","function handle not in core vm slice",0,0)),
        Expr::AnonHandle(_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","anonymous handle not in core vm slice",0,0)),
        Expr::CellLit(_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell literal not in core vm slice",0,0)),
        Expr::Field(_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct field access not in core vm slice",0,0)),
        Expr::FieldIndex(_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct field indexing not in core vm slice",0,0)),
    }
    Ok(())
}
fn compile_stmt(s:&Stmt, out:&mut Vec<CoreOp>, n:&mut usize, loops:&mut Vec<(usize,Vec<usize>)>, fns:&std::collections::HashSet<String>) -> RtResult<()> {
    match &s.kind {
        StmtKind::Assign(v,e)=>{ compile_expr(e,out,fns)?; out.push(CoreOp::Store(v.clone())); }
        StmtKind::CellAssign(_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell arrays not in core vm slice",s.line,s.col)),
        StmtKind::CellIdxAssign(_,_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","cell arrays not in core vm slice",s.line,s.col)),
        StmtKind::FieldPathAssign(_,_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct field assignment not in core vm slice",s.line,s.col)),
        StmtKind::FieldIndexAssign(_,_,_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct field index assignment not in core vm slice",s.line,s.col)),
        StmtKind::FieldCellAssign(_,_,_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct field cell assignment not in core vm slice",s.line,s.col)),
        StmtKind::FieldParenCellAssign(_,_,_,_)=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","struct field cell paren assignment not in core vm slice",s.line,s.col)),
        StmtKind::Expr(e)=>{ compile_expr(e,out,fns)?; out.push(CoreOp::Pop); }
        StmtKind::If(arms,els)=>{ let mut ends=Vec::new(); for (c,b) in arms { compile_expr(c,out,fns)?; let jf=out.len(); out.push(CoreOp::JumpFalse(0)); for st in b { compile_stmt(st,out,n,loops,fns)?; } let j=out.len(); out.push(CoreOp::Jump(0)); ends.push(j); let next=out.len(); if let Some(CoreOp::JumpFalse(t))=out.get_mut(jf){*t=next;} }
if let Some(b)=els { for st in b { compile_stmt(st,out,n,loops,fns)?; } } let end=out.len(); for j in ends { if let Some(CoreOp::Jump(t))=out.get_mut(j){*t=end;} } }
        StmtKind::While(c,b)=>{ let start=out.len(); compile_expr(c,out,fns)?; let jf=out.len(); out.push(CoreOp::JumpFalse(0)); loops.push((start,Vec::new())); let mut inner=Vec::new(); for st in b { compile_stmt(st,out,n,loops,fns)?; if let Some(x)=loops.last_mut(){ inner.append(&mut x.1); } } let (cont,br)=loops.pop().unwrap(); out.push(CoreOp::Jump(cont)); let end=out.len(); if let Some(CoreOp::JumpFalse(t))=out.get_mut(jf){*t=end;} for k in br.into_iter().chain(inner){ if let Some(CoreOp::Jump(t))=out.get_mut(k){*t=end;} } }
        StmtKind::Switch(scrut,arms,els)=>{
            let id=*n; *n+=1; let tmp=format!("__core_sw{id}");
            compile_expr(scrut,out,fns)?; out.push(CoreOp::Store(tmp.clone()));
            let mut ends=Vec::new();
            for (ce,body) in arms {
                out.push(CoreOp::Load(tmp.clone())); compile_expr(ce,out,fns)?; out.push(CoreOp::Binary("==".into()));
                let jf=out.len(); out.push(CoreOp::JumpFalse(0));
                for st in body { compile_stmt(st,out,n,loops,fns)?; }
                let j=out.len(); out.push(CoreOp::Jump(0)); ends.push(j);
                let next=out.len(); if let Some(CoreOp::JumpFalse(t))=out.get_mut(jf){*t=next;}
            }
            if let Some(b)=els { for st in b { compile_stmt(st,out,n,loops,fns)?; } }
            let end=out.len(); for j in ends { if let Some(CoreOp::Jump(t))=out.get_mut(j){*t=end;} }
        }
        StmtKind::For(v,rng,b)=>{
            let id=*n; *n+=1; let vec=format!("__core_v{id}"); let idx=format!("__core_i{id}");
            compile_expr(rng,out,fns)?; out.push(CoreOp::Store(vec.clone())); out.push(CoreOp::Push(0.0)); out.push(CoreOp::Store(idx.clone()));
            let start=out.len(); out.push(CoreOp::Load(idx.clone())); out.push(CoreOp::Push(1.0)); out.push(CoreOp::Binary("+".into())); out.push(CoreOp::Store(idx.clone())); out.push(CoreOp::Load(idx.clone())); out.push(CoreOp::Load(vec.clone())); out.push(CoreOp::CallBuiltin("numel".into(),1)); out.push(CoreOp::Binary(">".into())); let jf=out.len(); out.push(CoreOp::JumpFalse(0)); let skip=out.len(); out.push(CoreOp::Jump(0));
            let body=out.len(); if let Some(CoreOp::JumpFalse(t))=out.get_mut(jf){*t=body;} out.push(CoreOp::Load(vec)); out.push(CoreOp::Load(idx)); out.push(CoreOp::IndexGet); out.push(CoreOp::Store(v.clone()));
            loops.push((start,Vec::new())); let mut inner=Vec::new(); for st in b { compile_stmt(st,out,n,loops,fns)?; if let Some(x)=loops.last_mut(){ inner.append(&mut x.1); } } let (cont,br)=loops.pop().unwrap(); out.push(CoreOp::Jump(cont)); let end=out.len(); if let Some(CoreOp::Jump(t))=out.get_mut(skip){*t=end;} for k in br.into_iter().chain(inner){ if let Some(CoreOp::Jump(t))=out.get_mut(k){*t=end;} }
        }
        StmtKind::Break=>{ if let Some((_,b))=loops.last_mut(){ let k=out.len(); out.push(CoreOp::Jump(0)); b.push(k); } else { return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","break outside loop",s.line,s.col)); } }
        StmtKind::Continue=>{ if let Some((cont,_))=loops.last(){ out.push(CoreOp::Jump(*cont)); } else { return Err(RtError::new(ErrKind::Syntax,"matlabc:ParseError","continue outside loop",s.line,s.col)); } }
        StmtKind::Return=>out.push(CoreOp::Return),
        StmtKind::IdxAssign(name,args,rhs)=>{
            out.push(CoreOp::Load(name.clone()));
            match args.as_slice() {
                [a]=>{ out.push(CoreOp::SetEndLinear); compile_expr(a,out,fns)?; compile_expr(rhs,out,fns)?; out.push(CoreOp::IndexSet(name.clone())); }
                [a,b]=>{ out.push(CoreOp::SetEndRows); compile_expr(a,out,fns)?; out.push(CoreOp::SetEndCols); compile_expr(b,out,fns)?; compile_expr(rhs,out,fns)?; out.push(CoreOp::IndexSet2(name.clone())); }
                _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","core vm indexed assign arity",s.line,s.col)),
            }
        }
        StmtKind::MultiAssign(names,rhs)=>{ if let Expr::Apply(fname,args)=rhs { for a in args { compile_expr(a,out,fns)?; } out.push(CoreOp::CallUser(fname.clone(),args.len(),names.len())); for n in names.iter().rev() { out.push(CoreOp::Store(n.clone())); } } else { return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","core vm multi-assign only supports user calls",s.line,s.col)); } }
        _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedSyntax","core vm stmt planned",s.line,s.col)),
    }
    Ok(())
}
fn verify_core_ops(ops:&[CoreOp]) -> RtResult<()> {
    let mut d:i64=0; let n=ops.len();
    for (i,op) in ops.iter().enumerate() {
        match op {
            CoreOp::Push(_) => d+=1, CoreOp::Load(_) => d+=1, CoreOp::Store(_)|CoreOp::Pop=>d-=1, CoreOp::Unary(_)=>{}, CoreOp::Range=>d-=1, CoreOp::Binary(_)|CoreOp::IndexGet=>d-=1,
            CoreOp::MakeRow(k)|CoreOp::MakeCharRow(k)|CoreOp::MakeStringRow(k)|CoreOp::MakeMatrix(k)|CoreOp::CallBuiltin(_,k)=>{ d-=*k as i64; d+=1; }
            CoreOp::CallUser(_,a,o)=>{ d-=*a as i64; d+=*o as i64; }
            CoreOp::SetEndLinear|CoreOp::SetEndRows|CoreOp::SetEndCols|CoreOp::Flatten=>{},
            CoreOp::End=>{ d+=1; }
            CoreOp::SliceRange=>{ d-=1; }
            CoreOp::IndexGet2=>{ d-=2; }
            CoreOp::IndexSet(_)=>{ d-=3; }
            CoreOp::IndexSet2(_)=>{ d-=4; }
            CoreOp::ColumnGet|CoreOp::RowGet=>{ d-=1; }
            CoreOp::ShortOrJump(t)|CoreOp::ShortAndJump(t)=>{ if *t>n { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","short jump out of range",0,0)); } }
            CoreOp::Jump(t)=>{ if *t>n { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid",format!("jump {} out of range",t),0,0)); } },
            CoreOp::JumpFalse(t)=>{ if *t>n { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid",format!("jump {} out of range",t),0,0)); } d-=1; },
            CoreOp::Return=>{ if d<0 { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow at return",0,0)); } }
        }
        if d<0 { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid",format!("stack underflow at op {}",i),0,0)); }
    }
    Ok(())
}
impl Runtime {
    pub fn compile_core(&self, src:&str, file:&str) -> RtResult<CoreModule> {
        let ts=lex(src).map_err(|e|e.at(file,0))?; let mut ps=Parser::new(ts); let prog=ps.parse_program().map_err(|e|e.at(file,0))?;
        let fns:std::collections::HashSet<String>=prog.functions.iter().map(|f|f.name.clone()).collect();
        let mut funcs=Vec::new();
        for fd in &prog.functions { let mut fops=Vec::new(); let mut fn_n=0usize; let mut fl=Vec::new(); for st in &fd.body { compile_stmt(st,&mut fops,&mut fn_n,&mut fl,&fns).map_err(|e|e.at(file,st.line))?; } verify_core_ops(&fops)?; funcs.push(CoreFunc{name:fd.name.clone(),params:fd.params.clone(),rets:fd.rets.clone(),ops:fops.iter().map(|o|o.to_line()).collect()}); }
        let mut ops=Vec::new(); let mut n=0usize; let mut loops=Vec::new(); for st in &prog.stmts { compile_stmt(st,&mut ops,&mut n,&mut loops,&fns).map_err(|e|e.at(file,st.line))?; }
        verify_core_ops(&ops)?;
        let opstr:Vec<String>=ops.iter().map(|o|o.to_line()).collect();
        let mut body=format!("CORE1\n{}\nFUNCS|{}\n",opstr.join("\n"),funcs.len());
        for f in &funcs { body.push_str(&format!("FUNC|{}|{}|{}|{}\n",f.name,f.params.join(","),f.rets.join(","),f.ops.len())); body.push_str(&f.ops.join("\n")); body.push('\n'); }
        let payload=body.into_bytes(); let fp=format!("{:016x}",fnv1a(&payload)); let csum=fnv1a(&payload);
        let header=McbcHeader{magic:"MCBC".into(),format_version:1,contract_abi:"0.2".into(),runtime_abi:"0.1".into(),compiler_version:"core-vm-0.1".into(),flags:1,checksum:csum};
        Ok(CoreModule{header,ops:opstr,payload,bytecode_fp:fp,functions:funcs})
    }
    pub fn dump_core_mcbc(&self, src:&str, file:&str) -> RtResult<Vec<u8>> { Ok(self.compile_core(src,file)?.to_mcbc_bytes()) }
    pub fn load_core_mcbc(&self, bytes:&[u8]) -> RtResult<CoreModule> {
        let txt=std::str::from_utf8(bytes).map_err(|_|RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","non-utf8 core mcbc",0,0))?;
        let (hdr,body)=txt.split_once('\n').ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","missing core header",0,0))?;
        let hp:Vec<&str>=hdr.split('|').collect();
        if hp.len()!=7 || hp[0]!="MCBC" { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","bad core magic/header",0,0)); }
        if hp[1]!="1" || hp[2]!="0.2" || hp[3]!="0.1" || hp[4]!="core-vm-0.1" { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeVersionMismatch","core mcbc version/ABI mismatch",0,0)); }
        let want=u64::from_str_radix(hp[6],16).map_err(|_|RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","bad core checksum",0,0))?;
        // body begins CORE1 because split header consumed MCBC line; reset via body.lines()
        let mut it=body.lines();
        if it.next()!=Some("CORE1") { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","missing CORE1 payload",0,0)); }
        let mut main_ops=Vec::new(); let mut nfuncs_line=None;
        for l in it.by_ref() { if l.starts_with("FUNCS|") { nfuncs_line=Some(l.to_string()); break; }
if l.is_empty() { continue; } main_ops.push(l.to_string()); }
        let nfuncs:usize=nfuncs_line.as_deref().and_then(|l|l.strip_prefix("FUNCS|")).and_then(|x|x.parse().ok()).ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","missing FUNCS marker",0,0))?;
        let _ops=decode_core_ops(&main_ops)?;
        let mut funcs=Vec::new();
        for _ in 0..nfuncs {
            let hdr=it.next().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","missing FUNC header",0,0))?;
            let hp:Vec<&str>=hdr.split('|').collect(); if hp.len()!=5 || hp[0]!="FUNC" { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","bad FUNC header",0,0)); }
            let params:Vec<String>=if hp[2].is_empty(){Vec::new()}else{hp[2].split(',').map(|x|x.to_string()).collect()};
            let rets:Vec<String>=if hp[3].is_empty(){Vec::new()}else{hp[3].split(',').map(|x|x.to_string()).collect()};
            let nops:usize=hp[4].parse().map_err(|_|RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","bad FUNC op count",0,0))?;
            let mut fops=Vec::new(); for _ in 0..nops { fops.push(it.next().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","truncated FUNC ops",0,0))?.to_string()); }
            let _=decode_core_ops(&fops)?; funcs.push(CoreFunc{name:hp[1].to_string(),params,rets,ops:fops});
        }
        let payload=body.as_bytes(); if fnv1a(payload)!=want { return Err(RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","core mcbc checksum mismatch",0,0)); }
        let header=McbcHeader{magic:"MCBC".into(),format_version:1,contract_abi:"0.2".into(),runtime_abi:"0.1".into(),compiler_version:"core-vm-0.1".into(),flags:1,checksum:want};
        Ok(CoreModule{header,ops:main_ops,payload:payload.to_vec(),bytecode_fp:format!("{:016x}",fnv1a(payload)),functions:funcs})
    }
    pub fn eval_core_vm(&mut self, src:&str) -> RtResult<EvalOutput> { let m=self.compile_core(src,"<eval>")?; self.run_core_module(&m) }
    pub fn run_core_module(&mut self, m:&CoreModule) -> RtResult<EvalOutput> {
        let ops=decode_core_ops(&m.ops)?;
        let mut stack:Vec<MdArray>=Vec::new(); let mut output=String::new(); let mut ip=0usize; let mut steps=0usize; let mut end_ctx:usize=0;
        while ip<ops.len() {
            steps+=1; if steps>200_000 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","core vm step limit",0,0)); }
            match &ops[ip] {
                CoreOp::Push(v)=>stack.push(MdArray::scalar(*v)),
                CoreOp::Load(name)=>stack.push(self.env.get(name).and_then(md_ref).cloned().ok_or_else(||RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("undefined variable {name}"),0,0))?),
                CoreOp::Store(name)=>{ let v=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow Store",0,0))?; self.set_md(name,v); }
                CoreOp::Pop=>{ stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow Pop",0,0))?; }
                CoreOp::Unary(op)=>{ let a=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow Unary",0,0))?; let r=match op.as_str(){"-"=>a.neg().map_err(map_kerr)?,"+"=>a,"~"=>MdArray::scalar(if a.scalar_value().map_err(map_kerr)?==0.0{1.0}else{0.0}), _=>a.transpose().map_err(map_kerr)?}; stack.push(r); }
                CoreOp::Binary(op)=>{ let b=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow Binary b",0,0))?; let a=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow Binary a",0,0))?; if a.dtype()==DType::String || b.dtype()==DType::String { let out=Value::from_mdarray(a.clone()).binary_op(op,&Value::from_mdarray(b.clone())).unwrap()?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","string op result not array",0,0))?; stack.push(out); } else { let r=match op.as_str(){"+"=>a.add(&b),"-"=>a.sub(&b),"*"=>if a.numel()==1||b.numel()==1 {a.mul(&b)} else if a.shape().len()==2&&b.shape().len()==2 {a.matmul(&b)} else if a.shape().len()<=1&&b.shape().len()<=1 {a.mul(&b)} else {return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator","matrix *",0,0));},"/"=>if a.numel()==1||b.numel()==1 {a.div(&b)} else {mrdivide_ls(&a,&b)}, "\\"=>mldivide_solve(&a,&b), "./"=>a.div(&b),".*"=>a.mul(&b),".^"|"^"=>a.pow(&b),"=="=>a.eq(&b),"~="=>a.ne(&b),"<"=>a.lt(&b),"<="=>a.le(&b),">"=>a.gt(&b),">="=>a.ge(&b),"&"|"&&"=>a.and(&b),"|"|"||"=>a.or(&b),_=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator",op.clone(),0,0))}; stack.push(r.map_err(map_kerr)?); } }
                CoreOp::Range=>{ let b=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow Range",0,0))?; let a=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow Range",0,0))?; stack.push(MdArray::range(a.scalar_value().map_err(map_kerr)?,b.scalar_value().map_err(map_kerr)?).map_err(map_kerr)?); }
                CoreOp::MakeCharRow(k)=>{ let mut vals=Vec::new(); for _ in 0..*k { vals.push(stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow MakeCharRow",0,0))?); } vals.reverse(); let mut data=Vec::with_capacity(vals.len()); for v in vals { data.push(v.scalar_value().map_err(map_kerr)?); } stack.push(MdArray::from_vec_dtype(DType::Char,&[data.len()],data).map_err(map_kerr)?); }
                CoreOp::MakeStringRow(k)=>{ let mut vals=Vec::new(); for _ in 0..*k { vals.push(stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow MakeStringRow",0,0))?); } vals.reverse(); let mut data=Vec::with_capacity(vals.len()); for v in vals { data.push(v.scalar_value().map_err(map_kerr)?); } stack.push(MdArray::from_vec_dtype(DType::String,&[data.len()],data).map_err(map_kerr)?); }
                CoreOp::MakeRow(k)=>{ if *k==0 { stack.push(MdArray::from_vec(&[0],Vec::new()).map_err(map_kerr)?); } else { let mut vals=Vec::new(); for _ in 0..*k { vals.push(stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow MakeRow",0,0))?); } vals.reverse(); let mut acc=vals.remove(0); for v in vals { acc=acc.hcat(&v).map_err(map_kerr)?; } stack.push(acc); } }
                CoreOp::MakeMatrix(k)=>{ let mut rows=Vec::new(); for _ in 0..*k { rows.push(stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow MakeMatrix",0,0))?); } rows.reverse(); if rows.len()==1 { stack.push(rows.remove(0)); } else { let dims:Vec<(usize,usize)>=rows.iter().map(|r| if r.shape().len()==1 {(1,r.shape()[0])} else if r.shape().len()==2 {(r.shape()[0],r.shape()[1])} else {(0,0)}).collect(); if dims.iter().any(|&(a,b)|a==0||b==0) { return Err(RtError::new(ErrKind::Shape,"MATLAB:dimagree","bad matrix block rank",0,0)); } let cols=dims[0].1; if dims.iter().any(|&(_,c)|c!=cols) { return Err(RtError::new(ErrKind::Shape,"MATLAB:dimagree","vcat width mismatch",0,0)); } let total_r:usize=dims.iter().map(|&(r,_)|r).sum(); let mut data=Vec::with_capacity(total_r*cols); for j in 0..cols { for (bi,r) in rows.iter().enumerate() { let br=dims[bi].0; data.extend_from_slice(&r.values()[j*br..(j+1)*br]); } } stack.push(MdArray::from_vec(&[total_r,cols],data).map_err(map_kerr)?); } }
                CoreOp::IndexGet=>{ let idx=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow idx",0,0))?; let arr=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow arr",0,0))?; if idx.numel()==arr.numel() && idx.numel()>1 { let mut vals=Vec::new(); for (av,mv) in arr.values().iter().zip(idx.values().iter()) { if *mv!=0.0 { vals.push(*av); } } stack.push(MdArray::from_vec(&[vals.len()],vals).map_err(map_kerr)?); } else if idx.numel()>1 { let mut vals=Vec::new(); for &k in idx.values() { if k<1.0||(k-k.round()).abs()>1e-12{return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","bad subscript",0,0));} vals.push(arr.get_linear_i64(k as i64).map_err(map_kerr)?.scalar_value().map_err(map_kerr)?); } stack.push(MdArray::from_vec(&[vals.len()],vals).map_err(map_kerr)?); } else { let k=idx.scalar_value().map_err(map_kerr)?; if k<1.0||(k-k.round()).abs()>1e-12{return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","bad subscript",0,0));} stack.push(arr.get_linear_i64(k as i64).map_err(map_kerr)?); } }
                CoreOp::CallBuiltin(name,k)=>{
                    let mut vals=Vec::new(); for _ in 0..*k { vals.push(stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow call",0,0))?); } vals.reverse();
                    if ["char","string","isrow","iscolumn","ischar","isstring","class"].contains(&name.as_str()) && vals.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 1 arg"),0,0)); }
                    if name=="reshape" && vals.len()!=3 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","reshape expects 3 args",0,0)); }
                    if name=="hilbert" && vals.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","hilbert expects 1 arg",0,0)); }
                    if name=="strcmp" && vals.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strcmp expects 2 args",0,0)); }
                    if name=="strcmpi" && vals.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strcmpi expects 2 args",0,0)); }
                    if name=="strrep" && vals.len()!=3 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strrep expects 3 args",0,0)); }
                    if name=="strfind" && vals.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strfind expects 2 args",0,0)); }
                    if name=="strtrim" && vals.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","strtrim expects 1 arg",0,0)); }
                    if name=="strcat" && vals.is_empty() { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs","strcat expects at least 1 arg",0,0)); }
                    if ["fix","tan","isnan","isinf","sign","log1p","expm1","sinh","cosh","tanh","asin","acos","atan"].contains(&name.as_str()) && vals.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 1 arg"),0,0)); }
                    if ["nargin","nargout"].contains(&name.as_str()) && !vals.is_empty() { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 0 args"),0,0)); }
                    if name=="islogical" && vals.len()!=1 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","islogical expects 1 arg",0,0)); }
                    if ["mod","rem","atan2","hypot"].contains(&name.as_str()) && vals.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs",format!("{name} expects 2 args"),0,0)); }
                    let r=match name.as_str() {
                        "fix"|"tan"|"isnan"|"isinf"|"sign"|"log1p"|"expm1"|"sinh"|"cosh"|"tanh"|"asin"|"acos"|"atan" => {
                            let f: fn(f64)->f64 = match name.as_str() { "fix"=>f64::trunc, "tan"=>f64::tan, "isnan"=>|x: f64| if x.is_nan(){1.0}else{0.0}, "isinf"=>|x: f64| if x.is_infinite(){1.0}else{0.0}, "sign"=>|x: f64| if x.is_nan(){f64::NAN}else if x>0.0{1.0}else if x<0.0{-1.0}else{0.0}, "log1p"=>f64::ln_1p, "expm1"=>f64::exp_m1, "sinh"=>f64::sinh, "cosh"=>f64::cosh, "tanh"=>f64::tanh, "asin"=>f64::asin, "acos"=>f64::acos, "atan"=>f64::atan, _=>f64::trunc };
                            map_unary(&vals[0],f)?
                        }
                        "mod"|"rem"|"atan2"|"hypot" => {
                            let f: fn(f64,f64)->f64 = match name.as_str() { "mod"=>|x,y| if y==0.0 {x} else {x-(x/y).floor()*y}, "rem"=>|x,y| if y==0.0 {x} else {x-(x/y).trunc()*y}, "atan2"=>f64::atan2, _=>f64::hypot };
                            map_binary(&vals[0],&vals[1],f)?
                        }
                        "nargin"=>MdArray::scalar(self.cur_nargin as f64), "nargout"=>MdArray::scalar(self.cur_nargout as f64),
                        "disp"=>{ output.push_str(&fmt_disp(&vals[0])); MdArray::scalar(0.0) }
                        "numel"=>MdArray::scalar(vals[0].numel() as f64), "length"=>MdArray::scalar(*vals[0].shape().iter().max().unwrap_or(&0) as f64),
                        "sum"=>{ if vals.len()==2 { let d=vals[1].scalar_value().map_err(map_kerr)? as usize; if d==2 { vals[0].sum_dim2().map_err(map_kerr)? } else { vals[0].sum_auto() } } else { vals[0].sum_auto() } }, "mean"=>vals[0].mean_auto(), "max"=>vals[0].max_auto(), "min"=>vals[0].min_auto(), "any"=>vals[0].any_all(), "all"=>vals[0].all_all(), "diff"=>vals[0].diff().map_err(map_kerr)?, "log10"=>{ let d=vals[0].values().iter().map(|&x|x.log10()).collect(); MdArray::from_vec(vals[0].shape(),d).map_err(map_kerr)? }, "log2"=>{ let d=vals[0].values().iter().map(|&x|x.log2()).collect(); MdArray::from_vec(vals[0].shape(),d).map_err(map_kerr)? },
                        "reshape"=>{ let v=&vals[0]; let rows=vals[1].scalar_value().map_err(map_kerr)? as usize; let cols=vals[2].scalar_value().map_err(map_kerr)? as usize; if rows==0||cols==0||rows*cols!=v.numel() { return Err(RtError::new(ErrKind::Shape,"MATLAB:dimagree","reshape dimension mismatch",0,0)); } MdArray::from_vec_dtype(v.dtype(),&[rows,cols],v.values().to_vec()).map_err(map_kerr)? }
                        "hilbert"=>hilbert_env_md(&vals[0])?,
                        "isempty"=>MdArray::scalar(if vals[0].numel()==0 {1.0} else {0.0}), "isscalar"=>MdArray::scalar(if vals[0].numel()==1 {1.0} else {0.0}), "isvector"=>MdArray::scalar(if vals[0].shape().iter().filter(|&&d|d>1).count()<=1 {1.0} else {0.0}),
                        "ischar"=>MdArray::scalar(if vals[0].dtype()==DType::Char {1.0} else {0.0}), "isstring"=>MdArray::scalar(if vals[0].dtype()==DType::String {1.0} else {0.0}), "isfloat"=>MdArray::scalar(1.0), "ismatrix"=>MdArray::scalar(1.0),
                        "class"=>ascii_md(match vals[0].dtype(){DType::F64=>"double",DType::F32=>"single",DType::I64=>"int64",DType::I32=>"int32",DType::U32=>"uint32",DType::Bool=>"logical",DType::Char=>"char",DType::String=>"string"})?,
                        "char"=>MdArray::from_vec_dtype(DType::Char,vals[0].shape(),vals[0].values().to_vec()).map_err(map_kerr)?,
                        "string"=>string_convert(&vals[0])?,
                        "strcat"=>Value::strcat_with(&vals.iter().cloned().map(Value::from_mdarray).collect::<Vec<_>>())?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strcat result",0,0))?,
                        "strcmp"=>Value::from_mdarray(vals[0].clone()).strcmp_with(&Value::from_mdarray(vals[1].clone()),false).to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strcmp result",0,0))?,
                        "strcmpi"=>Value::from_mdarray(vals[0].clone()).strcmp_with(&Value::from_mdarray(vals[1].clone()),true).to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strcmpi result",0,0))?,
                        "strrep"=>Value::from_mdarray(vals[0].clone()).strrep_with(&Value::from_mdarray(vals[1].clone()),&Value::from_mdarray(vals[2].clone()))?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strrep result",0,0))?,
                        "strfind"=>Value::from_mdarray(vals[0].clone()).strfind_with(&Value::from_mdarray(vals[1].clone()))?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strfind result",0,0))?,
                        "strtrim"=>Value::from_mdarray(vals[0].clone()).strtrim_with()?.to_mdarray().map_err(|_| RtError::new(ErrKind::Internal,"matlabc:ValueError","strtrim result",0,0))?,
                        "isrow"=>MdArray::scalar(is_row(&vals[0])), "iscolumn"=>MdArray::scalar(is_column(&vals[0])),
                        "isfinite"=>MdArray::from_vec(vals[0].shape(), vals[0].values().iter().map(|&x|if x.is_finite(){1.0}else{0.0}).collect()).map_err(map_kerr)?,
                        "columns"=>MdArray::scalar(if vals[0].shape().len()==1 {vals[0].shape()[0] as f64} else {vals[0].shape()[1] as f64}),
                        "rows"=>MdArray::scalar(if vals[0].shape().len()==1 {1.0} else {vals[0].shape()[0] as f64}),
                        "isequal"=>{ if vals.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","isequal expects 2 args",0,0)); } let ok=vals[0].shape()==vals[1].shape() && vals[0].values()==vals[1].values(); MdArray::scalar(if ok {1.0} else {0.0}) },
                        "setdiff"=>{ if vals.len()!=2 { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyInputs","setdiff expects 2 args",0,0)); } let mut a:Vec<f64>=vals[0].values().to_vec(); a.sort_by(|x,y|x.partial_cmp(y).unwrap_or(std::cmp::Ordering::Equal)); a.dedup(); let b=vals[1].values(); let outv:Vec<f64>=a.into_iter().filter(|x|!b.iter().any(|y|y==x)).collect(); MdArray::from_vec(&[outv.len()],outv).map_err(map_kerr)? },
                        "islogical"=>MdArray::scalar(if vals[0].dtype()==DType::Bool {1.0} else {0.0}),
                        "logical"=>MdArray::from_vec_dtype(DType::Bool, vals[0].shape(), vals[0].values().iter().map(|&x|if x!=0.0 {1.0} else {0.0}).collect()).map_err(map_kerr)?,
                        "nnz"=>MdArray::scalar(vals[0].values().iter().filter(|&&x|x!=0.0).count() as f64),
                        "find"=>{ let lim=if vals.len()==2 { vals[1].scalar_value().map_err(map_kerr)?.max(0.0).round() as usize } else { usize::MAX }; let idx:Vec<f64>=vals[0].values().iter().enumerate().filter(|(_,&x)|x!=0.0).map(|(i,_)|(i+1) as f64).take(lim).collect(); MdArray::from_vec(&[idx.len()],idx).map_err(map_kerr)? },
                        "size"=>{ if vals.len()==2 { let d=vals[1].scalar_value().map_err(map_kerr)? as usize; let sh=vals[0].shape(); let v=if sh.len()==1 { if d==1 {1.0} else if d==2 {sh[0] as f64} else {1.0} } else {*sh.get(d-1).unwrap_or(&1) as f64}; MdArray::scalar(v) } else { let sh=vals[0].shape(); let dims:Vec<f64>=if sh.len()==1 {vec![1.0,sh[0] as f64]} else {sh.iter().map(|&x|x as f64).collect()}; MdArray::from_vec(&[dims.len()],dims).map_err(map_kerr)? } },
                        "zeros"|"ones"=>{ let mut dims=Vec::new(); for v in &vals { let d=v.scalar_value().map_err(map_kerr)? as usize; dims.push(d); }
if dims.is_empty(){dims.push(1);}
if dims.len()==1 {dims.push(dims[0]);} MdArray::filled(&dims, if name=="ones" {1.0} else {0.0}) },
                        "abs"=>vals[0].abs().map_err(map_kerr)?,"sqrt"=>vals[0].sqrt().map_err(map_kerr)?,"exp"=>vals[0].exp().map_err(map_kerr)?,"log"=>vals[0].log().map_err(map_kerr)?,"sin"=>vals[0].sin().map_err(map_kerr)?,"cos"=>vals[0].cos().map_err(map_kerr)?,"floor"=>vals[0].floor().map_err(map_kerr)?,"ceil"=>vals[0].ceil().map_err(map_kerr)?,"round"=>vals[0].round().map_err(map_kerr)?,
                        _=>return Err(RtError::new(ErrKind::Unsupported,"matlabc:UnsupportedOperator",format!("core builtin {name}"),0,0)),
                    };
                    stack.push(r);
                }
                CoreOp::SetEndLinear=>{ if let Some(a)=stack.last(){ end_ctx=a.numel(); } }
                CoreOp::SetEndRows=>{ if let Some(a)=stack.last(){ end_ctx=if a.shape().len()==1 {1} else {a.shape()[0]}; } }
                CoreOp::SetEndCols=>{ let idx=if stack.len()>=2 {stack.len()-2} else {stack.len().saturating_sub(1)}; if let Some(a)=stack.get(idx){ end_ctx=if a.shape().len()==1 {a.shape()[0]} else {a.shape()[1]}; } }
                CoreOp::End=>stack.push(MdArray::scalar(end_ctx as f64)),
                CoreOp::Flatten=>{ let a=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow Flatten",0,0))?; stack.push(a.flatten()); }
                CoreOp::SliceRange=>{ let rng=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow SliceRange rng",0,0))?; let arr=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow SliceRange arr",0,0))?; let rv=rng.values(); if rv.is_empty() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","empty slice range",0,0)); } let lo=rv[0].round() as usize; let hi=rv[rv.len()-1].round() as usize; stack.push(arr.slice_linear(lo,hi).map_err(map_kerr)?); }
                CoreOp::IndexGet2=>{ let jv=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexGet2 j",0,0))?; let iv=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexGet2 i",0,0))?; let arr=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexGet2 arr",0,0))?; let i=iv.scalar_value().map_err(map_kerr)?.round() as usize; let j=jv.scalar_value().map_err(map_kerr)?.round() as usize; if i==0||j==0 { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","bad subscript",0,0)); } stack.push(arr.get1(&[i,j]).map_err(map_kerr)?); }
                CoreOp::IndexSet(name)=>{ let val=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexSet val",0,0))?; let iv=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexSet idx",0,0))?; let mut arr=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexSet arr",0,0))?; let k=iv.scalar_value().map_err(map_kerr)?.round() as i64; if k<1 { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","bad subscript",0,0)); }
if arr.dtype()==DType::String { if k as usize>arr.numel() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","string indexed growth not in slice",0,0)); }
if val.dtype()!=DType::String && val.dtype()!=DType::Char { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string indexed value must be char/string",0,0)); } let txt=as_ascii_string(&val).ok_or_else(||RtError::new(ErrKind::Type,"matlabc:TypeError","string indexed value must be row char/string",0,0))?; if txt.chars().count()!=1 { return Err(RtError::new(ErrKind::Type,"matlabc:TypeError","string indexed assignment expects 1 char",0,0)); } arr.set_linear1(k as usize,txt.chars().next().unwrap() as u32 as f64).map_err(map_kerr)?; } else { arr.set_linear1(k as usize,val.scalar_value().map_err(map_kerr)?).map_err(map_kerr)?; } self.set_md(name,arr); }
                CoreOp::IndexSet2(name)=>{ let val=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexSet2 val",0,0))?; let jv=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexSet2 j",0,0))?; let iv=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexSet2 i",0,0))?; let mut arr=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow IndexSet2 arr",0,0))?; let sh=arr.shape().to_vec(); let (r,c)=match *sh.as_slice(){ [r,c] if c>0 => (r,c), [len] => (len,1), _ => return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","bad subscript",0,0)) }; let i=iv.scalar_value().map_err(map_kerr)?.round() as usize; let j=jv.scalar_value().map_err(map_kerr)?.round() as usize; if i==0||j==0 { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","bad subscript",0,0)); } let nr=if i>r {i} else {r}; let nc=if j>c {j} else {c}; if nr!=r || nc!=c { let old=arr.values().to_vec(); let dt=arr.dtype(); let mut data=vec![0.0f64; nr*nc]; for jj in 0..c { for ii in 0..r { data[ii + jj*nr] = old[ii + jj*r]; } } arr=MdArray::from_vec_dtype(dt,&[nr,nc],data).map_err(map_kerr)?; } arr.set_linear1(i+(j-1)*nr,val.scalar_value().map_err(map_kerr)?).map_err(map_kerr)?; self.set_md(name,arr); }
                CoreOp::ShortOrJump(t)=>{ let v=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow ShortOrJump",0,0))?; let vals=v.values(); let truth=!vals.is_empty() && vals.iter().all(|&x|x!=0.0); if truth { stack.push(MdArray::scalar(1.0)); ip = *t; continue; } }
                CoreOp::ShortAndJump(t)=>{ let v=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow ShortAndJump",0,0))?; let vals=v.values(); let truth=!vals.is_empty() && vals.iter().all(|&x|x!=0.0); if !truth { stack.push(MdArray::scalar(0.0)); ip = *t; continue; } }
                CoreOp::ColumnGet=>{ let jv=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow ColumnGet j",0,0))?; let arr=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow ColumnGet arr",0,0))?; let sh=arr.shape().to_vec(); let rows=sh[0]; let js:Vec<usize>=jv.values().iter().map(|&x|x.round() as usize).collect(); if js.is_empty() { return Err(RtError::new(ErrKind::Index,"MATLAB:badsubscript","empty column index",0,0)); } let mut vals=Vec::with_capacity(rows*js.len()); for &j in &js { for r in 1..=rows { vals.push(arr.get1(&[r,j]).map_err(map_kerr)?.scalar_value().map_err(map_kerr)?); } } stack.push(MdArray::from_vec(&[rows,js.len()],vals).map_err(map_kerr)?); }
                CoreOp::RowGet=>{ let iv=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow RowGet i",0,0))?; let arr=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow RowGet arr",0,0))?; let i=iv.scalar_value().map_err(map_kerr)?.round() as usize; let sh=arr.shape().to_vec(); let cols=if sh.len()==2 {sh[1]} else {sh[0]}; let mut vals=Vec::with_capacity(cols); for c in 1..=cols { vals.push(arr.get1(&[i,c]).map_err(map_kerr)?.scalar_value().map_err(map_kerr)?); } stack.push(MdArray::from_vec(&[1,cols],vals).map_err(map_kerr)?); }
                CoreOp::CallUser(name,argc,nout)=>{
                    let mut args=Vec::new(); for _ in 0..*argc { args.push(stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow CallUser",0,0))?); } args.reverse();
                    let fd=m.functions.iter().find(|f|f.name==*name).cloned().ok_or_else(||RtError::new(ErrKind::Resolve,"MATLAB:UndefinedFunction",format!("undefined function {name}"),0,0))?;
                    if args.len()!=fd.params.len() { return Err(RtError::new(ErrKind::Type,"MATLAB:NotEnoughInputs",format!("{name} expects {} args",fd.params.len()),0,0)); }
                    if *nout>fd.rets.len() { return Err(RtError::new(ErrKind::Type,"MATLAB:TooManyOutputs",format!("{name} returns {} outputs",fd.rets.len()),0,0)); }
                    if self.call_depth>=64 { return Err(RtError::new(ErrKind::Limit,"matlabc:RuntimeLimit","call depth > 64",0,0)); }
                    let saved=std::mem::take(&mut self.env);
                    let old_in=self.cur_nargin; let old_out=self.cur_nargout;
                    self.cur_nargin = args.len();
                    self.cur_nargout = *nout;
                    for (p,v) in fd.params.iter().zip(args.into_iter()) { self.set_md(p,v); }
                    self.call_depth+=1;
                    let sub=CoreModule{header:m.header.clone(),ops:fd.ops.clone(),payload:Vec::new(),bytecode_fp:String::new(),functions:m.functions.clone()};
                    let res=self.run_core_module(&sub);
                    let mut outs=Vec::new(); let mut missing=None;
                    if res.is_ok() { for rn in &fd.rets { if let Some(v)=self.env.get(rn).and_then(md_ref) { outs.push(v.clone()); } else { missing=Some(rn.clone()); break; } } }
                    self.env=saved; self.call_depth-=1; self.cur_nargin=old_in; self.cur_nargout=old_out;
                    let out=res?; output.push_str(&out.output);
                    if let Some(rn)=missing { return Err(RtError::new(ErrKind::Resolve,"MATLAB:UndefinedVariable",format!("function {name} did not set return {rn}"),0,0)); }
                    for v in outs.into_iter().take(*nout) { stack.push(v); }
                }
                CoreOp::Jump(t)=>{ ip = *t; continue; }
                CoreOp::JumpFalse(t)=>{ let v=stack.pop().ok_or_else(||RtError::new(ErrKind::Internal,"matlabc:BytecodeInvalid","stack underflow JumpFalse",0,0))?; let vals=v.values(); let truth=!vals.is_empty() && vals.iter().all(|&x| x != 0.0); if !truth { ip = *t; continue; } }
                CoreOp::Return=>break,
            }
            ip+=1;
        }
        Ok(EvalOutput{output,last:stack.pop()})
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test] fn parses_and_executes_matrix_multiply_disp() {
        let mut rt=Runtime::new(); let o=rt.eval_str("y = [1 2; 3 4] * [1; 2]; disp(y);").unwrap();
        assert_eq!(o.output, "5\n11\n");
        assert_eq!(rt.get_var("y").unwrap().values(), &[5.0,11.0]);
    }
    #[test] fn indexing_end_and_assignment() {
        let mut rt=Runtime::new(); let _o=rt.eval_str("A = [10 20 30]; x = A(end); A(2) = 99; y = A(1) + A(2) + A(3);").unwrap();
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(), 30.0);
        assert_eq!(rt.get_var("A").unwrap().values(), &[10.0,99.0,30.0]);
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(), 139.0);
    }
    #[test] fn matrix_index_and_column_end() {
        let mut rt=Runtime::new(); rt.eval_str("A = [1 2 3; 4 5 6]; x = A(2,3); c = A(:, end);").unwrap();
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(), 6.0);
        assert_eq!(rt.get_var("c").unwrap().values(), &[3.0,6.0]);
    }
    #[test] fn if_elseif_else_comparison() {
        let mut rt=Runtime::new(); rt.eval_str("x = 3; if x < 2; y = 1; elseif x < 5; y = 2; else; y = 3; end").unwrap();
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(), 2.0);
    }
    #[test] fn for_range_accumulate() {
        let mut rt=Runtime::new(); let o=rt.eval_str("s = 0; for i = 1:4; s = s + i; end").unwrap();
        assert_eq!(rt.get_var("s").unwrap().scalar_value().unwrap(), 10.0); assert_eq!(o.output, "");
    }
    #[test] fn while_continue_break() {
        let mut rt=Runtime::new(); rt.eval_str("s = 0; i = 0; while i < 6; i = i + 1; if i == 2; continue; end; if i == 6; break; end; s = s + i; end").unwrap();
        assert_eq!(rt.get_var("s").unwrap().scalar_value().unwrap(), 13.0); // 1+3+4+5
    }
    #[test] fn undefined_var_and_bad_subscript_errors() {
        let mut rt=Runtime::new(); let e=rt.eval_str("y = nope + 1;").unwrap_err(); assert_eq!(e.identifier,"MATLAB:UndefinedVariable");
        let e2=rt.eval_str("A=[1 2]; x=A(5);").unwrap_err(); assert_eq!(e2.identifier,"MATLAB:badsubscript");
    }
    #[test] fn unsupported_and_syntax_errors_with_location() {
        let mut rt=Runtime::new(); let e=rt.eval_str("y = struct('a',{1,2});").unwrap_err(); assert_eq!(e.kind,ErrKind::Unsupported); assert_eq!(e.line,1);
        let e2=rt.eval_str("if x < 2\ny=1;\n").unwrap_err(); assert!(e2.kind==ErrKind::Syntax); assert_eq!(e2.identifier,"matlabc:ParseError");
    }
    #[test] fn user_functions_and_recursion() {
        let mut rt=Runtime::new(); let o=rt.eval_str("function y = square(x)\n y = x * x;\nend\nfunction y = fact(n)\n if n <= 1; y = 1; else; y = n * fact(n - 1); end\nend\nz = square(5); f = fact(5);").unwrap();
        assert_eq!(rt.get_var("z").unwrap().scalar_value().unwrap(), 25.0);
        assert_eq!(rt.get_var("f").unwrap().scalar_value().unwrap(), 120.0);
        assert_eq!(o.output,"");
    }
    #[test] fn multi_output_function_and_multi_assign() {
        let mut rt=Runtime::new(); let _o=rt.eval_str("function [s,p] = sp(a,b)\n s = a + b;\n p = a * b;\nend\n[x, y] = sp(2, 3);").unwrap();
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(), 5.0);
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(), 6.0);
        let e=rt.eval_str("function z = one(a)\n z=a;\nend\n[q,r]=one(1);").unwrap_err(); assert_eq!(e.identifier,"MATLAB:TooManyOutputs");
    }
    #[test] fn multi_assign_size_builtin() {
        let mut rt=Runtime::new(); rt.eval_str("A=[1 2 3; 4 5 6]; [r,c]=size(A); [d1,d2]=size([1 2 3]);").unwrap();
        assert_eq!(rt.get_var("r").unwrap().scalar_value().unwrap(), 2.0);
        assert_eq!(rt.get_var("c").unwrap().scalar_value().unwrap(), 3.0);
        assert_eq!(rt.get_var("d1").unwrap().scalar_value().unwrap(), 1.0);
        assert_eq!(rt.get_var("d2").unwrap().scalar_value().unwrap(), 3.0);
    }
    #[test] fn mcbc_compile_header_checksum_cache_and_verify() {
        let mut rt=Runtime::new(); let m=rt.compile("x = 1 + 2; disp(x);", "<mem>").unwrap();
        assert_eq!(m.header.magic,"MCBC"); assert_eq!(m.header.format_version,1); assert_eq!(m.header.contract_abi,"0.2"); assert_eq!(m.header.runtime_abi,"0.1"); assert_eq!(m.function_count,0); assert_eq!(m.stmt_count,2);
        let m2=rt.compile("x = 1 + 2; disp(x);", "<mem>").unwrap(); assert_eq!(m.header.checksum,m2.header.checksum); assert_eq!(m.cache_key,m2.cache_key);
        rt.eval_str("x = 1 + 2; disp(x);").unwrap(); rt.eval_str("x = 1 + 2; disp(x);").unwrap();
        let (h,mi)=rt.cache_stats(); assert_eq!((h,mi),(1,1));
        let e=rt.compile("function y=f(x)\n y=x;\nend\nfunction y=f(x)\n y=x;\nend\n","<mem>").unwrap_err(); assert_eq!(e.identifier,"matlabc:BytecodeInvalid");
    }
    #[test] fn octave_referenced_math_round_mod_rem() {
        let mut rt=Runtime::new();
        rt.eval_str("a=round(5.5); b=round(-2.5); c=mod(-7,3); d=rem(-7,3); e=fix(-2.7); f=log10(100); g=sqrt(9); h=abs(-3); m=mod([5, -7], 3); n=rem([5, -7], 3);").unwrap();
        assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(), 6.0);
        assert_eq!(rt.get_var("b").unwrap().scalar_value().unwrap(), -3.0);
        assert_eq!(rt.get_var("c").unwrap().scalar_value().unwrap(), 2.0);
        assert_eq!(rt.get_var("d").unwrap().scalar_value().unwrap(), -1.0);
        assert_eq!(rt.get_var("e").unwrap().scalar_value().unwrap(), -2.0);
        assert_eq!(rt.get_var("f").unwrap().scalar_value().unwrap(), 2.0);
        assert_eq!(rt.get_var("g").unwrap().scalar_value().unwrap(), 3.0);
        assert_eq!(rt.get_var("h").unwrap().scalar_value().unwrap(), 3.0);
        assert_eq!(rt.get_var("m").unwrap().values(), &[2.0,2.0]);
        assert_eq!(rt.get_var("n").unwrap().values(), &[2.0,-1.0]);
        rt.eval_str("w = [5 -7]; z = [5 - 7];").unwrap();
        assert_eq!(rt.get_var("w").unwrap().values(), &[5.0,-7.0]);
        assert_eq!(rt.get_var("z").unwrap().scalar_value().unwrap(), -2.0);
    }
    #[test] fn try_catch_control_flow_and_extra_math() {
        let mut rt=Runtime::new();
        rt.eval_str("A=[1 2]; flag=0; try; x=A(5); catch; flag=1; end; try; q=2; catch; flag=9; end;").unwrap();
        assert_eq!(rt.get_var("flag").unwrap().scalar_value().unwrap(), 1.0);
        assert_eq!(rt.get_var("q").unwrap().scalar_value().unwrap(), 2.0);
        rt.eval_str("n=isnan(0/0); i=isinf(1/0); s=sign(-2); h=hypot(3,4); a=atan2(0,1);").unwrap();
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(), 1.0);
        assert_eq!(rt.get_var("i").unwrap().scalar_value().unwrap(), 1.0);
        assert_eq!(rt.get_var("s").unwrap().scalar_value().unwrap(), -1.0);
        assert_eq!(rt.get_var("h").unwrap().scalar_value().unwrap(), 5.0);
        assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(), 0.0);
        rt.eval_str("try; x=A(9); catch err; end;").unwrap();
    }
    #[test] fn nargin_nargout_and_repl_workspace() {
        let mut rt=Runtime::new();
        rt.eval_str("function y = g(a,b)\n y = nargin() * 10 + nargout();\nend\nfunction [u,v] = h(a,b)\n u = nargin();\n v = nargout();\nend\n").unwrap();
        rt.eval_str("x = g(1,2);").unwrap(); assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(), 21.0);
        rt.eval_str("[u,v] = h(4,5);").unwrap();
        assert_eq!(rt.get_var("u").unwrap().scalar_value().unwrap(), 2.0);
        assert_eq!(rt.get_var("v").unwrap().scalar_value().unwrap(), 2.0);
        rt.repl("A = 5;").unwrap(); let _o=rt.repl("B = A + 1;").unwrap();
        assert_eq!(rt.get_var("B").unwrap().scalar_value().unwrap(), 6.0);
    }
    #[test] fn restricted_numeric_varargin_varargout() {
        let mut rt=Runtime::new();
        let _o=rt.eval_str("function y = sumvar(varargin)\n s = 0;\n for i = 1:nargin()\n  s = s + varargin(i);\n end\n y = s;\nend\nfunction varargout = multi(n)\n varargout = [10, 20, 30];\nend\nx = sumvar(1, 2, 3);\n[a, b] = multi(2);").unwrap();
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(), 6.0);
        assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(), 10.0);
        assert_eq!(rt.get_var("b").unwrap().scalar_value().unwrap(), 20.0);
        let e=rt.eval_str("function y = bad(varargin)\n y = varargin(1);\nend\nz = bad([1 2]);").unwrap_err(); assert_eq!(e.identifier,"matlabc:UnsupportedSyntax");
    }
    #[test] fn mcbc_disk_bytes_checksum_and_corruption() {
        let rt=Runtime::new(); let b=rt.dump_mcbc("x = 2 + 3; disp(x);", "<mem>").unwrap();
        assert!(String::from_utf8_lossy(&b).starts_with("MCBC\t1\t0.2\t0.1\t0.1\t"));
        let l=rt.load_mcbc(&b).unwrap(); assert_eq!(l.function_count,0); assert_eq!(l.stmt_count,2);
        let bad=String::from_utf8(b).unwrap().replace("2 + 3","2 + 4"); let e=rt.load_mcbc(bad.as_bytes()).unwrap_err(); assert_eq!(e.identifier,"matlabc:BytecodeInvalid");
        let badver=String::from_utf8(rt.dump_mcbc("x=1;","<mem>").unwrap()).unwrap().replace("MCBC\t1\t0.2","MCBC\t9\t0.2"); let e2=rt.load_mcbc(badver.as_bytes()).unwrap_err(); assert_eq!(e2.identifier,"matlabc:BytecodeVersionMismatch");
    }
    #[test] fn eval_file_cached_disk_roundtrip_and_invalidation() {
        let mut rt=Runtime::new(); let d=std::env::temp_dir().join(format!("matlabc_cache_test_{}",std::process::id())); let _=std::fs::remove_dir_all(&d); std::fs::create_dir_all(&d).unwrap();
        let src=d.join("s.m"); let cache=d.join("mcbc"); std::fs::write(&src,"x = 4; y = x + 1; disp(y);\n").unwrap();
        let o=rt.eval_file_cached(&src,&cache).unwrap(); assert_eq!(o.output,"5\n");
        let n1=std::fs::read_dir(&cache).unwrap().count(); assert_eq!(n1,1);
        let o2=rt.eval_file_cached(&src,&cache).unwrap(); assert_eq!(o2.output,"5\n");
        std::fs::write(&src,"x = 9; y = x + 1; disp(y);\n").unwrap(); let o3=rt.eval_file_cached(&src,&cache).unwrap(); assert_eq!(o3.output,"10\n");
        let n2=std::fs::read_dir(&cache).unwrap().count(); assert_eq!(n2,2);
        let _=std::fs::remove_dir_all(&d);
    }
    #[test] fn repl_protocol_multiline_and_continuation() {
        let mut rt=Runtime::new();
        assert!(matches!(rt.repl_submit("if 1 < 2").unwrap(), ReplResponse::Incomplete(_)));
        assert!(matches!(rt.repl_submit("x = 7;").unwrap(), ReplResponse::Incomplete(_)));
        let r=rt.repl_submit("end").unwrap(); assert!(matches!(r, ReplResponse::Complete(_)));
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(), 7.0);
        assert!(matches!(rt.repl_submit("y = 1 + ...").unwrap(), ReplResponse::Incomplete(_)));
        let r2=rt.repl_submit("2;").unwrap(); assert!(matches!(r2, ReplResponse::Complete(_)));
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(), 3.0);
        assert!(matches!(rt.repl_submit("for i = 1:2").unwrap(), ReplResponse::Incomplete(_)));
        let r3=rt.repl_submit("y = y + i; end").unwrap(); assert!(matches!(r3, ReplResponse::Complete(_)));
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(), 6.0);
    }
    #[test] fn workspace_snapshot_and_interrupt() {
        let mut rt=Runtime::new(); rt.eval_str("b=[1 2 3]; a=5;").unwrap();
        let w=rt.workspace_snapshot(); assert_eq!(w.len(),2); assert_eq!(w[0].name,"a"); assert_eq!(w[1].name,"b"); assert_eq!(w[1].shape,vec![3]);
        assert!(rt.format_workspace().contains("a: [1] (numel=1)")); assert!(rt.format_workspace().contains("b: [3] (numel=3)"));
        rt.request_interrupt(); let e=rt.eval_str("for i=1:10; x=i; end").unwrap_err(); assert_eq!(e.identifier,"matlabc:Interrupted");
        rt.request_interrupt(); let e2=rt.eval_str("i=0; while i<10; i=i+1; end").unwrap_err(); assert_eq!(e2.identifier,"matlabc:Interrupted");
        rt.eval_str("ok=1;").unwrap(); assert_eq!(rt.get_var("ok").unwrap().scalar_value().unwrap(),1.0);
    }
    #[test] fn manifest_repl_history_and_more_octave_math() {
        let mut rt=Runtime::new();
        let m=rt.manifest(); assert!(m.contains("matlabc-runtime 0.1.0") && m.contains("contract_abi\":\"0.2") && m.contains("MCBC"));
        rt.repl_submit("a = 1;").unwrap(); rt.repl_submit("if 1 < 2").unwrap(); let _=rt.repl_submit("end").unwrap();
        let h=rt.repl_history(); assert_eq!(h.len(),3); assert_eq!(h[0],"a = 1;");
        rt.eval_str("l=log1p(0); e=expm1(0); sh=sinh(0); ch=cosh(0); th=tanh(0); as=asin(0); ac=acos(1); at=atan(0);").unwrap();
        assert_eq!(rt.get_var("l").unwrap().scalar_value().unwrap(),0.0); assert_eq!(rt.get_var("e").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("ch").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("at").unwrap().scalar_value().unwrap(),0.0);
    }
    #[test] fn repl_history_file_and_event_json() {
        let mut rt=Runtime::new(); let hp=std::env::temp_dir().join(format!("matlabc_hist_{}.txt",std::process::id())); let _=std::fs::remove_file(&hp);
        assert!(rt.repl_event_json("x = 3;").contains("\"event\":\"value_out\""));
        assert!(rt.repl_event_json("if x < 5").contains("\"event\":\"incomplete\""));
        let ev=rt.repl_event_json("end"); assert!(ev.contains("\"event\":\"value_out\""));
        let er=rt.repl_event_json("q = nope;"); assert!(er.contains("\"event\":\"error\"") && er.contains("MATLAB:UndefinedVariable"));
        let ws=rt.repl_event_json("workspace"); assert!(ws.contains("\"event\":\"workspace\"") && ws.contains("\"name\":\"x\""));
        rt.save_repl_history(&hp).unwrap(); let mut r2=Runtime::new(); r2.load_repl_history(&hp).unwrap(); assert_eq!(r2.repl_history().len(),rt.repl_history().len()); let _=std::fs::remove_file(&hp);
    }
    #[test] fn m4_error_warning_rethrow_early_return() {
        let mut rt=Runtime::new();
        rt.eval_str("flag=0; try; error(7); catch; flag=1; end;").unwrap();
        assert_eq!(rt.get_var("flag").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.last_error().unwrap().identifier,"matlabc:UserError");
        let e=rt.eval_str("try; error(8); catch; rethrow(); end;").unwrap_err(); assert_eq!(e.identifier,"matlabc:UserError");
        rt.eval_str("warning(3); warning(4);").unwrap(); assert_eq!(rt.warnings().len(),2); assert_eq!(rt.warnings()[0],"matlabc:Warning(3)"); rt.clear_warnings(); assert!(rt.warnings().is_empty());
        let mut rt2=Runtime::new(); let e2=rt2.eval_str("rethrow();").unwrap_err(); assert_eq!(e2.identifier,"matlabc:NoError");
        rt.eval_str("function y = er(x)\n y = 1;\n return;\n y = 2;\nend\nz = er(0);").unwrap();
        assert_eq!(rt.get_var("z").unwrap().scalar_value().unwrap(),1.0);
        rt.eval_str("try; error(1); catch err; end;").unwrap();
    }
    #[test] fn string_char_array_transpose_and_slice_range() {
        let mut rt=Runtime::new();
        rt.eval_str("s='abc'; n=length(s); c=s(2); A=[1 2;3 4]; B=A'; b=B(2,1); v=[10 20 30 40]; w=v(2:end); w2=v(2:end-1); q='a''b';").unwrap();
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rt.get_var("s").unwrap().values(),&[97.0,98.0,99.0]);
        assert_eq!(rt.get_var("c").unwrap().scalar_value().unwrap(),98.0);
        assert_eq!(rt.get_var("B").unwrap().values(),&[1.0,2.0,3.0,4.0]);
        assert_eq!(rt.get_var("b").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("w").unwrap().values(),&[20.0,30.0,40.0]);
        assert_eq!(rt.get_var("w2").unwrap().values(),&[20.0,30.0]);
        assert_eq!(rt.get_var("q").unwrap().values(),&[97.0,39.0,98.0]);
    }
    #[test] fn m4_char_error_warning_and_bare_nargin_nargout() {
        let mut rt=Runtime::new();
        rt.eval_str("flag=0; try; error('my:Id','bad thing'); catch; flag=1; end;").unwrap();
        assert_eq!(rt.get_var("flag").unwrap().scalar_value().unwrap(),1.0);
        let le=rt.last_error().unwrap(); assert_eq!(le.identifier,"my:Id"); assert_eq!(le.message,"bad thing");
        let e=rt.eval_str("error('boom');").unwrap_err(); assert_eq!(e.identifier,"matlabc:UserError"); assert_eq!(e.message,"boom");
        rt.eval_str("warning('pkg:warn','careful'); warning(9);").unwrap(); assert_eq!(rt.warnings()[0],"pkg:warn: careful"); assert!(rt.warnings()[1].contains("Warning(9)"));
        rt.eval_str("function y = g(a,b)\n y = nargin * 10 + nargout;\nend\nz = g(1,2);").unwrap(); assert_eq!(rt.get_var("z").unwrap().scalar_value().unwrap(),21.0);
    }
    #[test] fn m4_catch_err_error_object_fields_ok() {
        let mut rt=Runtime::new();
        rt.eval_str("flag=0; try; error('my:Id','bad thing'); catch err; idlen=length(err.identifier); mlen=length(err.message); ln=err.line; cl=err.col; slen=length(err.stack); flag=1; end;").unwrap();
        assert_eq!(rt.get_var("flag").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("idlen").unwrap().scalar_value().unwrap(),5.0);
        assert_eq!(rt.get_var("mlen").unwrap().scalar_value().unwrap(),9.0);
        assert_eq!(rt.get_var("ln").unwrap().scalar_value().unwrap(),1.0);
        assert!(rt.get_var("cl").unwrap().scalar_value().unwrap() > 0.0);
        assert!(rt.get_var("slen").unwrap().scalar_value().unwrap() > 0.0);
        let e=rt.eval_str("try; error(1); catch err; z=err.cause; end;").unwrap_err(); assert_eq!(e.identifier,"matlabc:UnsupportedSyntax");
        let e2=rt.eval_str("try; error(1); end;").unwrap_err(); assert_eq!(e2.identifier,"matlabc:ParseError");
    }
    #[test] fn core_vm_unique_lowering_bytecode_verifier_and_control_flow() {
        let mut rt=Runtime::new();
        let src="A=[1 2;3 4]; B=A*[1;2]; s=0; for i=1:4; if i>2; s=s+i; else; s=s+1; end; end; w=0; j=0; while j<5; j=j+1; if j==2; continue; end; if j==4; break; end; w=w+j; end;";
        let m=rt.compile_core(src,"<eval>").unwrap(); assert_eq!(m.header.magic,"MCBC"); assert!(!m.payload.is_empty()); assert_eq!(m.bytecode_fp.len(),16); assert!(m.ops.iter().any(|o|o.contains("Jump")));
        rt.eval_str(src).unwrap(); let a_s=rt.get_var("s").unwrap().scalar_value().unwrap(); let a_w=rt.get_var("w").unwrap().scalar_value().unwrap(); let a_b=rt.get_var("B").unwrap().values().to_vec();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        assert_eq!(vm.get_var("s").unwrap().scalar_value().unwrap(),a_s); assert_eq!(vm.get_var("w").unwrap().scalar_value().unwrap(),a_w); assert_eq!(vm.get_var("B").unwrap().values(),a_b.as_slice());
        assert_eq!(a_b,&[5.0,11.0]); assert_eq!(a_s,9.0); assert_eq!(a_w,4.0);
        let msrc="a=round(5.5); b=fix(-2.7); c=mod([5,-7],3); d=rem([5,-7],3); e=atan2(0,1); f=hypot(3,4); g=isnan(0/0); h=isinf(1/0); k=sign(-2); l=tan(0); m=sinh(0)+cosh(0)+tanh(0); n=asin(0)+acos(1)+atan(0);";
        let mut astm=Runtime::new(); astm.eval_str(msrc).unwrap();
        let mut cvm=Runtime::new(); cvm.eval_core_vm(msrc).unwrap();
        for nm in ["a","b","e","f","g","h","k","l"] { assert_eq!(astm.get_var(nm).unwrap().scalar_value().unwrap(), cvm.get_var(nm).unwrap().scalar_value().unwrap(), "core vm math parity {}", nm); }
        assert_eq!(astm.get_var("c").unwrap().values(), cvm.get_var("c").unwrap().values());
        assert_eq!(astm.get_var("d").unwrap().values(), cvm.get_var("d").unwrap().values());
        let bad=vec![CoreOp::Jump(999)]; assert_eq!(verify_core_ops(&bad).unwrap_err().identifier,"matlabc:BytecodeInvalid");
        let bad2=vec![CoreOp::Pop]; assert_eq!(verify_core_ops(&bad2).unwrap_err().identifier,"matlabc:BytecodeInvalid");
        let fm=rt.compile_core("function y=f(x); y=x; end","<eval>").unwrap(); assert_eq!(fm.functions.len(),1);
        let fb=rt.dump_core_mcbc("function y=f(x); y=x; end","<eval>").unwrap(); let fl=rt.load_core_mcbc(&fb).unwrap(); assert_eq!(fl.functions.len(),1);
        let bytes=rt.dump_core_mcbc(src,"<eval>").unwrap(); let mm=rt.load_core_mcbc(&bytes).unwrap(); assert_eq!(mm.bytecode_fp,m.bytecode_fp);
        let mut vm2=Runtime::new(); let o2=vm2.run_core_module(&mm).unwrap(); let _=o2; assert_eq!(vm2.get_var("s").unwrap().scalar_value().unwrap(),9.0);
        let bad=String::from_utf8(bytes.clone()).unwrap().replace("Push|","BadOp|"); let e2=rt.load_core_mcbc(bad.as_bytes()).unwrap_err(); assert_eq!(e2.identifier,"matlabc:BytecodeInvalid");
        let bad2=String::from_utf8(bytes.clone()).unwrap().replace("MCBC|1|0.2","MCBC|9|0.2"); let e3=rt.load_core_mcbc(bad2.as_bytes()).unwrap_err(); assert_eq!(e3.identifier,"matlabc:BytecodeVersionMismatch");
    }
    #[test] fn m4_multiframe_error_stack_across_function_calls() {
        let mut rt=Runtime::new();
        rt.eval_str("function y=b(); error('my:E','deep'); y=1; end\nfunction y=a(); b(); y=2; end\ntry; z=a(); catch err; slen=length(err.stack); msg=err.message; end;").unwrap();
        assert!(rt.get_var("slen").unwrap().scalar_value().unwrap() >= 2.0);
        assert_eq!(rt.last_error().unwrap().identifier, "my:E");
        assert!(rt.last_error().unwrap().stack.len() >= 2);
    }
    #[test] fn core_vm_functions_calls_recursion_multi_output() {
        let src="function y=sq(x); y=x*x; end\nfunction [s,p]=sp(a,b); s=a+b; p=a*b; end\nfunction y=fact(n); if n<=1; y=1; else; y=n*fact(n-1); end; end\nfunction y=nn(x); y=nargin*10+nargout; end\nfunction [p,q]=nn2(x,y); p=nargin; q=nargout; end\nq=sq(4); [a,b]=sp(2,3); f=fact(5); v=nn(1); [m,n]=nn2(1,2);";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,exp) in [("q",16.0),("a",5.0),("b",6.0),("f",120.0),("v",11.0),("m",2.0),("n",2.0)] { assert_eq!(ast.get_var(k).unwrap().scalar_value().unwrap(),exp); assert_eq!(vm.get_var(k).unwrap().scalar_value().unwrap(),exp); }
        let bytes=vm.dump_core_mcbc(src,"<eval>").unwrap(); let lm=vm.load_core_mcbc(&bytes).unwrap(); assert_eq!(lm.functions.len(),5);
        let mut vm3=Runtime::new(); vm3.run_core_module(&lm).unwrap(); assert_eq!(vm3.get_var("f").unwrap().scalar_value().unwrap(),120.0); assert_eq!(vm3.get_var("b").unwrap().scalar_value().unwrap(),6.0);
    }
    #[test] fn core_vm_index_end_slice_colon_2d_parity() {
        let src="A=[10 20 30 40]; x=A(2); y=A(end); w=A(2:end-1); B=[1 2 3;4 5 6]; c=B(:,end); r=B(2,:); z=B(2,3); q=A(:); G=[1 2;3 4]; G(2,3)=9; D=[1 2;3 4]/[1 2]; E=[1 2;3 4]/[1 0;0 2]; F=[1 2;3 4]\\[5;11]; M=[1 0;0 1;1 1]\\[1;2;3]; H=abs(hilbert([1 0 -1 0])); Rsh=reshape([1 2 3 4],2,2);";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for k in ["x","y","w","c","r","z","q","G","D","E","F","M","H","Rsh"] { assert_eq!(ast.get_var(k).unwrap().values(),vm.get_var(k).unwrap().values(),"{k}"); }
        assert_eq!(vm.get_var("G").unwrap().values(), &[1.0,3.0,2.0,4.0,0.0,9.0]);
        assert_eq!(vm.get_var("D").unwrap().values(), &[1.0,2.2]);
        assert_eq!(vm.get_var("E").unwrap().values(), &[1.0,3.0,1.0,2.0]);
        assert_eq!(vm.get_var("F").unwrap().values(), &[1.0,2.0]);
        assert_eq!(vm.get_var("M").unwrap().values(), &[1.0,2.0]);
        let hv=vm.get_var("H").unwrap().values().to_vec();
        assert_eq!(hv.len(),4); for v in hv { assert!((v-1.0).abs()<1e-9,"H envelope {v}"); }
        assert_eq!(vm.get_var("Rsh").unwrap().values(), &[1.0,2.0,3.0,4.0]);
        let sl=Runtime::new().eval_core_vm("[1 2;2 4]\\[1;2];").unwrap_err(); assert_eq!(sl.identifier,"matlabc:UnsupportedOperator");
        let sl2=Runtime::new().eval_core_vm("[1 1;2 2;3 3]\\[1;2;3];").unwrap_err(); assert_eq!(sl2.identifier,"matlabc:UnsupportedOperator");
        let su=Runtime::new().eval_core_vm("[1 2 3]\\1;").unwrap_err(); assert_eq!(su.identifier,"matlabc:UnsupportedOperator");
        let sg=Runtime::new().eval_core_vm("[1 2]/[0 0];").unwrap_err(); assert_eq!(sg.identifier,"matlabc:UnsupportedOperator");
    }
    #[test] fn switch_case_in_ast_and_core_vm() {
        let src="function y=grade(s); switch s; case 1; y=90; case 2; y=80; otherwise; y=60; end; end\na=grade(1); b=grade(2); c=grade(7);";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,exp) in [("a",90.0),("b",80.0),("c",60.0)] { assert_eq!(ast.get_var(k).unwrap().scalar_value().unwrap(),exp); assert_eq!(vm.get_var(k).unwrap().scalar_value().unwrap(),exp); }
        let bytes=vm.dump_core_mcbc(src,"<eval>").unwrap(); let lm=vm.load_core_mcbc(&bytes).unwrap();
        let mut vm2=Runtime::new(); vm2.run_core_module(&lm).unwrap(); assert_eq!(vm2.get_var("c").unwrap().scalar_value().unwrap(),60.0);
    }
    #[test] fn one_dim_vector_mul_elementwise_ast_corevm() {
        let src="x=[1 2 3 4]; e=sum(x*x); y=[1 2 3 4]*2;";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,exp) in [("e",30.0)] { assert_eq!(ast.get_var(k).unwrap().scalar_value().unwrap(),exp); assert_eq!(vm.get_var(k).unwrap().scalar_value().unwrap(),exp); }
        assert_eq!(ast.get_var("y").unwrap().values(),&[2.0,4.0,6.0,8.0]);
        assert_eq!(vm.get_var("y").unwrap().values(),&[2.0,4.0,6.0,8.0]);
    }
    #[test] fn cell_literal_minimal_slice_and_errors() {
        let mut rt=Runtime::new();
        rt.eval_str("c={1, 'ab', [1 2;3 4]}; n=length(c); m=numel(c); a=c{1}; s=c{2}; b=c{3};").unwrap();
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rt.get_var("m").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("s").unwrap().values(),&[97.0,98.0]);
        let bv=rt.get_var("b").unwrap().values(); assert_eq!(bv.len(),4); let mut sb=bv.to_vec(); sb.sort_by(|x,y|x.partial_cmp(y).unwrap()); assert_eq!(sb,&[1.0,2.0,3.0,4.0]);
        rt.eval_str("c{end+1}=7; c{6}=8; n2=length(c); v4=c{4}; k=iscell(c); d={1,2,3}; z=[d{:}];").unwrap();
        assert_eq!(rt.get_var("n2").unwrap().scalar_value().unwrap(),6.0);
        assert_eq!(rt.get_var("v4").unwrap().scalar_value().unwrap(),7.0);
        assert_eq!(rt.get_var("k").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("z").unwrap().values(),&[1.0,2.0,3.0]);
        let od=rt.eval_str("disp(c);").unwrap(); assert!(od.output.contains("cell(6)"),"{}",od.output);
        let e4=rt.eval_str("q=d{:};").unwrap_err(); assert_eq!(e4.identifier,"matlabc:UnsupportedSyntax");
        let e=rt.eval_str("x=c{9};").unwrap_err(); assert_eq!(e.identifier,"MATLAB:badsubscript");
        let e2=rt.eval_str("z=c+1;").unwrap_err(); assert_eq!(e2.identifier,"matlabc:UnsupportedSyntax");
        let e3=rt.compile_core("c={1};","<eval>").unwrap_err(); assert_eq!(e3.identifier,"matlabc:UnsupportedSyntax");
    }
    #[test] fn char_dtype_distinct_and_ischar_ast_corevm() {
        let src="s='ab'; n=ischar(s); m=ischar([1 2]); t=ischar('x'); u=ischar(s+1); v=ischar([97 98]);";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,exp) in [("n",1.0),("m",0.0),("t",1.0),("u",0.0),("v",0.0)] { assert_eq!(ast.get_var(k).unwrap().scalar_value().unwrap(),exp); assert_eq!(vm.get_var(k).unwrap().scalar_value().unwrap(),exp); }
        assert_eq!(ast.get_var("s").unwrap().dtype(),DType::Char);
        assert_eq!(vm.get_var("s").unwrap().dtype(),DType::Char);
    }
    #[test] fn string_dtype_and_isstring_ast_corevm() {
        let src="s=\"ab\"; c='ab'; a=isstring(s); b=isstring(c); d=ischar(s); e=ischar(c); n=length(s);";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,exp) in [("a",1.0),("b",0.0),("d",0.0),("e",1.0),("n",2.0)] { assert_eq!(ast.get_var(k).unwrap().scalar_value().unwrap(),exp); assert_eq!(vm.get_var(k).unwrap().scalar_value().unwrap(),exp); }
        assert_eq!(ast.get_var("s").unwrap().dtype(),DType::String);
        assert_eq!(vm.get_var("s").unwrap().dtype(),DType::String);
        let e1=ast.eval_str("z=s+1;").unwrap_err(); assert_eq!(e1.identifier,"matlabc:TypeError");
        let e2=vm.eval_core_vm("z=s+1;").unwrap_err(); assert_eq!(e2.identifier,"matlabc:TypeError");
        assert_eq!(ast.eval_str("disp(s);").unwrap().output,"ab\n");
    }
    #[test] fn string_concat_compare_class_ast_corevm() {
        let src="a=\"ab\"+\"cd\"; e=(a==\"abcd\"); ne=(a~=\"x\"); lt=(\"ab\"<\"b\"); c=class(a); k=class('ab'); d=class(1); l=isstring(a);";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,exp) in [("e",1.0),("ne",1.0),("lt",1.0),("l",1.0)] { assert_eq!(ast.get_var(k).unwrap().scalar_value().unwrap(),exp); assert_eq!(vm.get_var(k).unwrap().scalar_value().unwrap(),exp); }
        for (k,txt) in [("a","abcd"),("c","string"),("k","char"),("d","double")] {
            let want:Vec<f64>=txt.chars().map(|c|c as u32 as f64).collect();
            assert_eq!(ast.get_var(k).unwrap().values(),want.as_slice()); assert_eq!(vm.get_var(k).unwrap().values(),want.as_slice());
        }
        assert_eq!(ast.get_var("a").unwrap().dtype(),DType::String);
        assert_eq!(vm.get_var("a").unwrap().dtype(),DType::String);
        let e1=ast.eval_str("z=\"ab\"+'cd';").unwrap_err(); assert_eq!(e1.identifier,"matlabc:TypeError");
        let e2=vm.eval_core_vm("z=\"ab\"+'cd';").unwrap_err(); assert_eq!(e2.identifier,"matlabc:TypeError");
    }
    #[test] fn string_conversion_strcat_strcmp_logic_ast_corevm() {
        let src="a=char(\"ab\"); b=string('ab'); s=strcat(\"ab\",\"cd\"); c=strcat('a','b'); e1=strcmp(\"ab\",\"ab\"); e2=strcmp(\"ab\",'ab'); e3=strcmp('ab','cd'); r=isrow([1 2]); col=iscolumn([1;2]); r2=isrow([1;2]); col2=iscolumn([1 2]); sc=iscolumn(5); sr=isrow(5); ca=class(char(\"ab\")); cb=class(string('ab'));";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,exp) in [("e1",1.0),("e2",1.0),("e3",0.0),("r",1.0),("col",1.0),("r2",0.0),("col2",0.0),("sc",1.0),("sr",1.0)] { assert_eq!(ast.get_var(k).unwrap().scalar_value().unwrap(),exp); assert_eq!(vm.get_var(k).unwrap().scalar_value().unwrap(),exp); }
        for (k,txt) in [("a","ab"),("s","abcd"),("c","ab"),("ca","char"),("cb","string")] {
            let want:Vec<f64>=txt.chars().map(|c|c as u32 as f64).collect();
            assert_eq!(ast.get_var(k).unwrap().values(),want.as_slice()); assert_eq!(vm.get_var(k).unwrap().values(),want.as_slice());
        }
        assert_eq!(ast.get_var("a").unwrap().dtype(),DType::Char); assert_eq!(vm.get_var("a").unwrap().dtype(),DType::Char);
        assert_eq!(ast.get_var("b").unwrap().dtype(),DType::String); assert_eq!(vm.get_var("b").unwrap().dtype(),DType::String);
        assert_eq!(ast.get_var("s").unwrap().dtype(),DType::String); assert_eq!(vm.get_var("s").unwrap().dtype(),DType::String);
        assert_eq!(ast.get_var("c").unwrap().dtype(),DType::Char); assert_eq!(vm.get_var("c").unwrap().dtype(),DType::Char);
    }
    #[test] fn string_strcmpi_assign_boundary_ast_corevm() {
        let src="s=\"ab\"; s(2)=\"X\"; c1=strcmpi(\"Ab\",\"aB\"); c2=strcmpi(\"Ab\",\"aC\"); t=strcat(\"ab\",'cd'); isc=ischar(t); iss=isstring(t);";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,exp) in [("c1",1.0),("c2",0.0),("isc",0.0),("iss",1.0)] { assert_eq!(ast.get_var(k).unwrap().scalar_value().unwrap(),exp); assert_eq!(vm.get_var(k).unwrap().scalar_value().unwrap(),exp); }
        for (k,txt) in [("s","aX"),("t","abcd")] { let want:Vec<f64>=txt.chars().map(|c|c as u32 as f64).collect(); assert_eq!(ast.get_var(k).unwrap().values(),want.as_slice()); assert_eq!(vm.get_var(k).unwrap().values(),want.as_slice()); assert_eq!(ast.get_var(k).unwrap().dtype(),DType::String); }
        let sv=ast.eval_value("string(['ab';'cd'])").unwrap(); assert!(matches!(sv,Value::StringArray(v) if v.len()==2));
        let e2=vm.eval_core_vm("z=string(['ab';'cd']);").unwrap_err(); assert_eq!(e2.identifier,"matlabc:UnsupportedSyntax");
        let e3=ast.eval_str("s=\"ab\"; s(2)=\"XY\";").unwrap_err(); assert_eq!(e3.identifier,"matlabc:TypeError");
        let e4=vm.eval_core_vm("s=\"ab\"; s(2)=\"XY\";").unwrap_err(); assert_eq!(e4.identifier,"matlabc:TypeError");
    }
    #[test] fn string_methods_and_cell_string_mix_ast_corevm() {
        let src="r=strrep(\"abab\",\"ab\",\"X\"); rc=strrep('a.b','.','-'); f=strfind(\"abcabc\",\"bc\"); t=strtrim(\"  hi  \");";
        let mut ast=Runtime::new(); ast.eval_str(src).unwrap();
        let mut vm=Runtime::new(); vm.eval_core_vm(src).unwrap();
        for (k,txt) in [("r","XX"),("rc","a-b"),("t","hi")] {
            let want:Vec<f64>=txt.chars().map(|c|c as u32 as f64).collect();
            assert_eq!(ast.get_var(k).unwrap().values(),want.as_slice()); assert_eq!(vm.get_var(k).unwrap().values(),want.as_slice());
        }
        assert_eq!(ast.get_var("f").unwrap().values(),&[2.0,5.0]); assert_eq!(vm.get_var("f").unwrap().values(),&[2.0,5.0]);
        assert_eq!(ast.get_var("r").unwrap().dtype(),DType::String); assert_eq!(ast.get_var("rc").unwrap().dtype(),DType::Char);
        assert_eq!(ast.get_var("t").unwrap().dtype(),DType::String);
        let mut rtc=Runtime::new(); rtc.eval_str("c={\"a\",\"b\"}; z=[c{:}]; js=isstring(z);").unwrap();
        assert_eq!(rtc.get_var("js").unwrap().scalar_value().unwrap(),1.0);
        let ztxt:String=rtc.get_var("z").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect();
        assert_eq!(ztxt,"ab"); assert_eq!(rtc.get_var("z").unwrap().dtype(),DType::String);
    }
    #[test] fn string_cell_strsplit_strjoin_ast() {
        let mut rt=Runtime::new();
        rt.eval_str("p=strsplit(\"a,b,c\",\",\"); n=length(p); a=p{1}; q=strjoin(p,\"-\"); cc={\"x\",\"y\"}; j=strjoin(cc,\"+\"); k={'u','v'}; j2=strjoin(k,\"-\"); d=strjoin({\"m\",\"n\"},\"/\"); e=strsplit(\" x  y \"); ne=length(e); ea=e{1};").unwrap();
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),3.0);
        let txt=|name:&str| -> String { rt.get_var(name).unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect() };
        assert_eq!(txt("a"),"a"); assert_eq!(txt("q"),"a-b-c"); assert_eq!(txt("j"),"x+y"); assert_eq!(txt("j2"),"u-v");
        assert_eq!(txt("d"),"m/n"); assert_eq!(rt.get_var("ne").unwrap().scalar_value().unwrap(),2.0); assert_eq!(txt("ea"),"x");
        assert_eq!(rt.get_var("q").unwrap().dtype(),DType::String); assert_eq!(rt.get_var("j").unwrap().dtype(),DType::String);
        assert_eq!(rt.get_var("j2").unwrap().dtype(),DType::Char);
        let e=rt.eval_str("x=strsplit(\"ab\",\"\");").unwrap_err(); assert_eq!(e.identifier,"matlabc:TypeError");
        let e2=rt.eval_str("z=strsplit(\"a,b\",\",\");").unwrap(); assert_eq!(e2.output,""); // assignment supported
        assert_eq!(rt.eval_str("disp(p);").unwrap().output.starts_with("cell(3)"),true);
    }
    #[test] fn value_enum_adapter_minimal() {
        let mut rt=Runtime::new(); rt.eval_str("a=1; b='hi'; c=\"hi\"; d={1,'x'};").unwrap();
        assert!(matches!(rt.get_value("a"),Some(Value::Numeric(_))));
        assert!(matches!(rt.get_value("b"),Some(Value::Char(_))));
        assert!(matches!(rt.get_value("c"),Some(Value::String(_))));
        assert!(matches!(rt.get_value("d"),Some(Value::CellTree(_))));
        assert!(rt.get_value("missing").is_none());
        assert_eq!(rt.get_value("a").unwrap().type_name(),"f64");
        let vb=rt.get_value("b").unwrap(); assert_eq!(vb.type_name(),"char"); assert!(vb.to_mdarray().is_ok());
        let vd=rt.get_value("d").unwrap(); assert_eq!(vd.type_name(),"cell"); match &vd { Value::CellTree(ValueTree::Cell(v))=>assert_eq!(v.len(),2), _=>panic!("celltree expected") } assert!(vd.to_mdarray().is_err());
    }
    #[test] fn eval_value_unified_and_cell_copy() {
        let mut rt=Runtime::new();
        assert!(matches!(rt.eval_value("strjoin({\"a\",\"b\"},\"-\")").unwrap(),Value::String(_)));
        assert!(matches!(rt.eval_value("strsplit(\"a b\")").unwrap(),Value::Cell(v) if v.len()==2));
        assert!(matches!(rt.eval_value("{\"x\",1}").unwrap(),Value::CellTree(ValueTree::Cell(v)) if v.len()==2));
        rt.eval_str("c={\"a\",\"b\"}; d=c; q=strjoin(d,\"-\");").unwrap();
        assert!(matches!(rt.get_value("d"),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==2));
        assert_eq!(rt.get_var("q").unwrap().values(),&[97.0,45.0,98.0]);
        rt.eval_str("x={{\"a\"},2};").unwrap(); assert!(matches!(rt.get_value("x"),Some(Value::CellTree(_))));
        rt.eval_str("x={}; x{1}={\"a\"};").unwrap(); let err=rt.eval_str("x={1}; x(1,2)={9};").unwrap_err(); assert_eq!(err.identifier,"matlabc:UnsupportedSyntax");
    }
    #[test] fn value_eval_cell_builtins_migrated() {
        let mut rt=Runtime::new(); let out=rt.eval_str("e={}; ne=length(e); ke=iscell(e); c={\"a\",\"b\"}; x=c{2}; d=c; disp(d); md=numel(d); kd=iscell(d); kx=iscell(x);").unwrap();
        assert_eq!(rt.get_var("ne").unwrap().scalar_value().unwrap(),0.0); assert_eq!(rt.get_var("ke").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("md").unwrap().scalar_value().unwrap(),2.0); assert_eq!(rt.get_var("kd").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("kx").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("x").unwrap().values(),&[98.0]);
        assert!(out.output.starts_with("cell(2)"));
        assert!(matches!(rt.eval_value("c{2}").unwrap(),Value::String(_)));
        assert!(matches!(rt.eval_value("iscell(c)").unwrap(),Value::Numeric(_)));
        let e=rt.eval_str("c={}; x=c{1};").unwrap_err(); assert_eq!(e.identifier,"MATLAB:badsubscript");
    }
    #[test] fn eval_expr_value_convergence() {
        let mut rt=Runtime::new(); rt.eval_str("c={\"a\",\"b\"}; x=c{2}; n=length(c); d=c;").unwrap();
        assert_eq!(rt.get_var("x").unwrap().values(),&[98.0]); assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),2.0);
        let e=rt.eval_str("c={1}; z=c+1;").unwrap_err(); assert_eq!(e.identifier,"matlabc:UnsupportedSyntax");
        assert!(matches!(rt.eval_value("c{1}").unwrap(),Value::Numeric(_)));
        assert!(matches!(rt.eval_value("disp(c)").unwrap(),Value::Numeric(_)));
        let e2=rt.eval_str("c={1}; w=c; q=w+1;").unwrap_err(); assert_eq!(e2.identifier,"matlabc:UnsupportedSyntax");
    }
    #[test] fn cellstr_char_matrix_and_string_ast() {
        let mut rt=Runtime::new();
        let out=rt.eval_str("c1=cellstr(\"ab\"); n1=length(c1); a1=c1{1}; cm=cellstr(['ab';'cd']); nm=length(cm); am=cm{1}; bm=cm{2}; disp(cm);").unwrap();
        assert_eq!(rt.get_var("n1").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("nm").unwrap().scalar_value().unwrap(),2.0);
        let txt=|n:&str| -> String { rt.get_var(n).unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect() };
        assert_eq!(txt("a1"),"ab"); assert_eq!(txt("am"),"ab"); assert_eq!(txt("bm"),"cd");
        assert_eq!(rt.get_var("a1").unwrap().dtype(),DType::Char);
        assert!(out.output.starts_with("cell(2)"));
        assert_eq!(rt.eval_str("z=cellstr([1 2]);").unwrap_err().identifier,"matlabc:TypeError");
        rt.eval_str("z=cellstr(\"a\"); p=z{1};").unwrap(); assert_eq!(rt.get_var("p").unwrap().values(),&[97.0]);
    }
    #[test] fn value_string_index_adapter() {
        let mut rt=Runtime::new(); rt.eval_str("s=\"abcd\"; c=s(2); ch='abc'; b=ch(3); e=s(end);").unwrap();
        assert_eq!(rt.get_var("c").unwrap().values(),&[98.0]); assert_eq!(rt.get_var("c").unwrap().dtype(),DType::String);
        assert_eq!(rt.get_var("b").unwrap().values(),&[99.0]); assert_eq!(rt.get_var("b").unwrap().dtype(),DType::Char);
        assert!(matches!(rt.eval_value("s(4)").unwrap(),Value::String(_)));
        assert!(matches!(rt.eval_value("s(end)").unwrap(),Value::String(_)));
        let e=rt.eval_str("z=s(9);").unwrap_err(); assert_eq!(e.identifier,"MATLAB:badsubscript");
        let e2=rt.eval_str("z=s(0);").unwrap_err(); assert_eq!(e2.identifier,"MATLAB:badsubscript");
    }
    #[test] fn value_string_range_colon_adapter() {
        let mut rt=Runtime::new(); rt.eval_str("s=\"abcd\"; r=s(2:3); f=s(:); ch='wxyz'; cr=ch(1:3);").unwrap();
        let txt=|n:&str| -> String { rt.get_var(n).unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect() };
        assert_eq!(txt("r"),"bc"); assert_eq!(txt("f"),"abcd"); assert_eq!(txt("cr"),"wxy");
        assert_eq!(rt.get_var("r").unwrap().dtype(),DType::String); assert_eq!(rt.get_var("cr").unwrap().dtype(),DType::Char);
        assert!(matches!(rt.eval_value("s(2:end)").unwrap(),Value::String(_)));
        assert_eq!(rt.eval_str("z=s(1:5);").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("z=ch(4:2);").unwrap_err().identifier,"MATLAB:badsubscript");
    }
    #[test] fn value_string_gather_and_2d_adapter() {
        let mut rt=Runtime::new(); rt.eval_str("s=\"abcd\"; g=s([1 3]); p=s([1 0 1 0]); ch=['ab';'cd']; r=ch(2,:); col=ch(:,2); e=ch(1,2);").unwrap();
        let txt=|n:&str| -> String { rt.get_var(n).unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect() };
        assert_eq!(txt("g"),"ac"); assert_eq!(txt("p"),"ac"); assert_eq!(txt("r"),"cd"); assert_eq!(txt("col"),"bd"); assert_eq!(txt("e"),"b");
        assert_eq!(rt.get_var("g").unwrap().dtype(),DType::String); assert_eq!(rt.get_var("p").unwrap().dtype(),DType::String);
        assert_eq!(rt.get_var("r").unwrap().dtype(),DType::Char); assert_eq!(rt.get_var("e").unwrap().dtype(),DType::Char);
        assert_eq!(rt.eval_str("z=s([1 2 5]);").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("z=ch(3,:);").unwrap_err().identifier,"MATLAB:badsubscript");
    }
    #[test] fn value_method_layer_and_string_array() {
        let mut rt=Runtime::new();
        rt.eval_str("c={1,2}; kc=class(c); s=\"ab\"; ks=class(s); kn=class(1); ch='a'; kch=class(ch); ist=isstring(s); ih=ischar(ch); sc=s+\"cd\"; eq=(sc==\"abcd\"); a=string(['ab';'cd']); n=length(a); ksa=class(a); isa=isstring(a); cs=cellstr(a); m=length(cs); x=cs{1}; y=cs{2};").unwrap();
        let txt=|n:&str| -> String { rt.get_var(n).unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect() };
        assert_eq!(txt("kc"),"cell"); assert_eq!(txt("ks"),"string"); assert_eq!(txt("kn"),"double"); assert_eq!(txt("kch"),"char");
        assert_eq!(rt.get_var("ist").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("ih").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(txt("sc"),"abcd"); assert_eq!(rt.get_var("eq").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),2.0); assert_eq!(txt("ksa"),"string"); assert_eq!(rt.get_var("isa").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("m").unwrap().scalar_value().unwrap(),2.0); assert_eq!(txt("x"),"ab"); assert_eq!(txt("y"),"cd");
        assert!(matches!(rt.get_value("a"),Some(Value::StringArray(v)) if v.len()==2));
        assert_eq!(rt.eval_str("disp(a);").unwrap().output,"ab\ncd\n");
        rt.eval_str("z=a(2);").unwrap(); let ztxt:String=rt.get_var("z").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect(); assert_eq!(ztxt,"cd");
        rt.eval_str("z=a(1:2);").unwrap(); assert_eq!(rt.eval_str("z=a*2;").unwrap_err().identifier,"matlabc:TypeError");
    }
    #[test] fn string_array_row_index_assign_concat() {
        let mut rt=Runtime::new(); rt.eval_str("s=string(['ab';'cd']); a=s(1); s(2)=\"xy\"; b=s(2); c=a+b; n=length(s); ka=isstring(a); ks=isstring(c);").unwrap();
        let txt=|n:&str| -> String { rt.get_var(n).unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect() };
        assert_eq!(txt("a"),"ab"); assert_eq!(txt("b"),"xy"); assert_eq!(txt("c"),"abxy");
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),2.0); assert_eq!(rt.get_var("ka").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("ks").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("a").unwrap().dtype(),DType::String);
        assert_eq!(rt.eval_str("s(3)=\"x\";").unwrap_err().identifier,"MATLAB:badsubscript");
        rt.eval_str("z=s(1:2);").unwrap(); assert_eq!(rt.eval_str("z=s*2;").unwrap_err().identifier,"matlabc:TypeError");
    }
    #[test] fn string_array_range_mask_compare() {
        let mut rt=Runtime::new(); rt.eval_str("s=string(['ab';'cd';'ef']); r=s(2:3); m=s([1 0 1]); e=(s==\"ab\"); ne=(r~=\"cd\"); ra=r(1); rb=r(2); ma=m(1); mb=m(2); nr=length(r); nm=length(m); sj=strjoin(s,\"-\"); sc=s+\"!\"; sc1=sc(1); sc2=sc(2); ee=(s==s); en=(s~=s); zc=s+'x'; z1=zc(1); z2=zc(2); em=s([0 0 0]); sje=strjoin(em,\"-\"); kse=isstring(sje);").unwrap();
        let txt=|n:&str| -> String { rt.get_var(n).unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect() };
        assert_eq!(txt("ra"),"cd"); assert_eq!(txt("rb"),"ef"); assert_eq!(txt("ma"),"ab"); assert_eq!(txt("mb"),"ef");
        assert_eq!(rt.get_var("e").unwrap().values(),&[1.0,0.0,0.0]); assert_eq!(rt.get_var("ne").unwrap().values(),&[0.0,1.0]);
        assert_eq!(rt.get_var("nr").unwrap().scalar_value().unwrap(),2.0); assert_eq!(rt.get_var("nm").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(txt("sj"),"ab-cd-ef"); assert_eq!(txt("sc1"),"ab!"); assert_eq!(txt("sc2"),"cd!");
        assert_eq!(rt.get_var("ee").unwrap().values(),&[1.0,1.0,1.0]); assert_eq!(rt.get_var("en").unwrap().values(),&[0.0,0.0,0.0]);
        assert_eq!(txt("z1"),"abx"); assert_eq!(txt("z2"),"cdx"); assert_eq!(rt.get_var("kse").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.eval_str("a=string(['ab';'cd']); b=string(['ab';'cd';'ef']); q=(a==b);").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("z=s(4:5);").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("z=s*2;").unwrap_err().identifier,"matlabc:TypeError");
    }
    #[test] fn cell_paren_read_slice_mask() {
        let mut rt=Runtime::new(); rt.eval_str("c={1,2,3}; d=c(2:3); k=iscell(d); n=length(d); a=d{1}; b=d{2}; one=c(1); k1=iscell(one); m=c([1 0 1]); km=iscell(m); nm=length(m);").unwrap();
        assert_eq!(rt.get_var("k").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(),2.0); assert_eq!(rt.get_var("b").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rt.get_var("k1").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("km").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("nm").unwrap().scalar_value().unwrap(),2.0);
        assert!(matches!(rt.get_value("one"),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==1));
        assert_eq!(rt.eval_str("z=c(4:5);").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("z=c(1,2);").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    }
    #[test] fn cell_paren_assign_requires_cell_rhs() {
        let mut rt=Runtime::new(); rt.eval_str("c={1,2}; c(1)={9}; a=c{1}; b=c{2}; n=length(c);").unwrap();
        assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(),9.0); assert_eq!(rt.get_var("b").unwrap().scalar_value().unwrap(),2.0); assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.eval_str("c(1)=9;").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("c(1)={7,8};").unwrap_err().identifier,"matlabc:TypeError");
        rt.eval_str("g={1}; g(3)={9}; gv=g{3};").unwrap();
        assert_eq!(rt.get_var("gv").unwrap().scalar_value().unwrap(),9.0);
        assert!(matches!(rt.get_value("g"),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==3));
        rt.eval_str("h={1}; h(4:5)={8,9}; k=h{3}; kk=isempty(k);").unwrap();
        assert_eq!(rt.get_var("kk").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.eval_str("z={1}; z(0)={9};").unwrap_err().identifier,"MATLAB:badsubscript");
    }
    #[test] fn cell_paren_range_colon_assign() {
        let mut rt=Runtime::new(); rt.eval_str("c={1,2,3}; c(2:3)={9,8}; a=c{1}; b=c{2}; d=c{3}; c(:)={7,6,5}; e=c{1}; f=c{3};").unwrap();
        let val=|n:&str| rt.get_var(n).unwrap().scalar_value().unwrap();
        assert_eq!(val("a"),1.0); assert_eq!(val("b"),9.0); assert_eq!(val("d"),8.0); assert_eq!(val("e"),7.0); assert_eq!(val("f"),5.0);
        assert_eq!(rt.eval_str("c(1:2)={1};").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("c(1:2)={1,2,3};").unwrap_err().identifier,"matlabc:TypeError");
        rt.eval_str("c(4:5)={1,2}; g4=c{4}; g5=c{5};").unwrap();
        let val2=|n:&str| rt.get_var(n).unwrap().scalar_value().unwrap();
        assert_eq!(val2("g4"),1.0); assert_eq!(val2("g5"),2.0);
        assert_eq!(rt.eval_str("c(3:2)={1,2};").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("c(:)={1,2};").unwrap_err().identifier,"matlabc:TypeError");
    }
    #[test] fn cell_paren_delete_empty_rhs() {
        let mut rt=Runtime::new(); rt.eval_str("c={1,2,3}; c(2)=[]; a=c{1}; b=c{2}; n=length(c);").unwrap();
        assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("b").unwrap().scalar_value().unwrap(),3.0); assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),2.0);
        rt.eval_str("d={1,2,3,4}; d(2:3)=[]; d1=d{1}; d2=d{2}; dn=length(d);").unwrap();
        assert_eq!(rt.get_var("d1").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("d2").unwrap().scalar_value().unwrap(),4.0); assert_eq!(rt.get_var("dn").unwrap().scalar_value().unwrap(),2.0);
        rt.eval_str("e={1,2}; e(:)=[]; en=length(e);").unwrap(); assert_eq!(rt.get_var("en").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.eval_str("c(5)=[];").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("c(1)=9;").unwrap_err().identifier,"matlabc:TypeError");
    }
    #[test] fn value_tree_stage1_flat_roundtrip() {
        let mut rt=Runtime::new(); rt.eval_str("c={1,\"x\"}; s=string(['ab';'cd']); ch='ab'; q=\"hi\"; n=7;").unwrap();
        for name in ["c","s","ch","q","n"] {
            let v=rt.get_value(name).unwrap(); let t=v.to_tree(); assert!(!t.is_nested(),"{} should be flat",name);
            let back=Value::from_tree(&t).unwrap_or_else(|| panic!("{} flat tree should convert back",name));
            assert_eq!(back.type_name(),v.type_name(),"{} type_name",name);
            match (&v,&back) { (Value::Cell(a),Value::Cell(b))=>assert_eq!(a.len(),b.len()), (Value::CellTree(ValueTree::Cell(a)),Value::CellTree(ValueTree::Cell(b)))=>assert_eq!(a.len(),b.len()), (Value::CellTree(ValueTree::Cell(a)),Value::Cell(b))=>assert_eq!(a.len(),b.len()), (Value::StringArray(a),Value::StringArray(b))=>assert_eq!(a.len(),b.len()), (Value::Numeric(a),Value::Numeric(b))=>assert_eq!(a.values(),b.values()), (Value::Char(a),Value::Char(b))=>assert_eq!(a.values(),b.values()), (Value::String(a),Value::String(b))=>assert_eq!(a.values(),b.values()), _=>panic!("{} kind mismatch",name) }
        }
        let nested=ValueTree::Cell(vec![ValueTree::Numeric(MdArray::scalar(1.0)),ValueTree::Cell(vec![ValueTree::String(MdArray::scalar(2.0))])]);
        assert!(nested.is_nested()); assert_eq!(nested.node_kind(),"cell_tree"); assert!(matches!(Value::from_tree(&nested),Some(Value::CellTree(_))));
        let flat=ValueTree::Cell(vec![ValueTree::Numeric(MdArray::scalar(1.0)),ValueTree::Char(MdArray::scalar(2.0))]);
        assert!(!flat.is_nested()); assert!(matches!(Value::from_tree(&flat),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==2));
        let tree_from_cell=rt.get_value("c").unwrap().to_tree(); match tree_from_cell { ValueTree::Cell(items)=>assert_eq!(items.len(),2), _=>panic!("cell tree") }
    }
    #[test] fn value_tree_nested_literal_stage2() {
        let mut rt=Runtime::new();
        let t=rt.eval_tree("{{1,2},{\"x\"},\"ab\"}").unwrap();
        assert!(t.is_nested()); assert_eq!(t.node_kind(),"cell_tree");
        match &t { ValueTree::Cell(items)=>{ assert_eq!(items.len(),3); assert!(matches!(&items[0],ValueTree::Cell(v) if v.len()==2)); assert!(matches!(&items[1],ValueTree::Cell(v) if v.len()==1)); assert!(matches!(&items[2],ValueTree::String(_))); }, _=>panic!("expected cell tree") }
        assert!(matches!(Value::from_tree(&t),Some(Value::CellTree(_))));
        let flat=rt.eval_tree("{1,'a'}").unwrap(); assert!(!flat.is_nested()); assert!(matches!(Value::from_tree(&flat),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==2));
        let num=rt.eval_tree("1+2").unwrap(); assert_eq!(num.node_kind(),"f64");
    }
    #[test] fn nested_cell_stage3_env_assignment() {
        let mut rt=Runtime::new(); rt.eval_str("c={{1,2},{\"x\"},\"ab\"}; n=length(c); k=iscell(c); cl=class(c); disp(c);").unwrap();
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),3.0); assert_eq!(rt.get_var("k").unwrap().scalar_value().unwrap(),1.0);
        let cl:String=rt.get_var("cl").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect(); assert_eq!(cl,"cell");
        assert!(matches!(rt.get_value("c"),Some(Value::CellTree(ValueTree::Cell(items))) if items.len()==3));
        let dout=rt.eval_str("c={{1}}; disp(c);").unwrap().output; assert!(dout.starts_with("cell(1)\n"));
        rt.eval_str("z=c{1}; kz=iscell(z); nz=length(z); zz=z{1};").unwrap();
        assert_eq!(rt.get_var("kz").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("nz").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("zz").unwrap().scalar_value().unwrap(),1.0);
        rt.eval_str("f={1,2}; fn=length(f);").unwrap(); assert_eq!(rt.get_var("fn").unwrap().scalar_value().unwrap(),2.0);
        rt.eval_str("c(1)={9};").unwrap(); assert_eq!(rt.eval_str("c(1,2)={9};").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    }
    #[test] fn nested_cell_stage3b_index_and_disp() {
        let mut rt=Runtime::new(); rt.eval_str("c={{1,2},{\"x\"},\"ab\"}; a=c{1}; ka=iscell(a); na=length(a); aa=a{1}; b=c{3}; sub=c(2); ks=iscell(sub); ns=length(sub); d=c(2:3); nd=length(d);").unwrap();
        assert_eq!(rt.get_var("ka").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("na").unwrap().scalar_value().unwrap(),2.0); assert_eq!(rt.get_var("aa").unwrap().scalar_value().unwrap(),1.0);
        let b:String=rt.get_var("b").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect(); assert_eq!(b,"ab");
        assert_eq!(rt.get_var("ks").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("ns").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("nd").unwrap().scalar_value().unwrap(),2.0);
        assert!(matches!(rt.get_value("sub"),Some(Value::CellTree(_)))); assert!(matches!(rt.get_value("d"),Some(Value::CellTree(_))));
        let out=rt.eval_str("disp(c);").unwrap().output; assert!(out.starts_with("cell(3)\n")); assert!(out.contains("  cell(2)\n")); assert!(out.contains("  ab\n"));
        assert_eq!(rt.eval_str("z=c(4);").unwrap_err().identifier,"MATLAB:badsubscript");
    }
    #[test] fn nested_cell_stage3c_assignment() {
        let mut rt=Runtime::new(); rt.eval_str("c={{1},2}; c{2}=9; c(1:2)={7,8}; c2=c{2}; c{1}={3}; x=c{1}; kx=iscell(x); nx=length(x); y=x{1}; d={{1},2}; d(2)=[]; nd=length(d);").unwrap();
        let sv=|n:&str| rt.get_var(n).unwrap().scalar_value().unwrap();
        assert_eq!(sv("c2"),8.0); assert_eq!(sv("kx"),1.0); assert_eq!(sv("nx"),1.0); assert_eq!(sv("y"),3.0); assert_eq!(sv("nd"),1.0);
        rt.eval_str("c(3)={9};").unwrap(); assert_eq!(rt.get_var("c").is_some(),false);
        assert_eq!(rt.eval_str("c(0)={9};").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("c(1)=9;").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("c(1,2)={9};").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    }
    #[test] fn stage4_canonical_tree_adapter() {
        let flat=Value::Cell(vec![MdArray::scalar(1.0), MdArray::scalar(2.0)]);
        let canonical=ValueTree::Cell(vec![ValueTree::Numeric(MdArray::scalar(1.0)),ValueTree::Numeric(MdArray::scalar(2.0))]);
        assert_eq!(flat.to_tree().is_nested(),canonical.is_nested());
        match (flat.to_tree(),&canonical) { (ValueTree::Cell(a),ValueTree::Cell(b))=>{ assert_eq!(a.len(),b.len()); assert_eq!(a[0].node_kind(),b[0].node_kind()); }, _=>panic!("canonical cell") }
        let as_tree=Value::CellTree(canonical.clone());
        assert!(matches!(Value::from_tree(&as_tree.to_tree()),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==2));
        assert!(matches!(Value::from_tree(&flat.to_tree()),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==2));
        let nested=ValueTree::Cell(vec![ValueTree::Cell(vec![ValueTree::Numeric(MdArray::scalar(3.0))])]);
        assert!(matches!(Value::from_tree(&nested),Some(Value::CellTree(_))));
    }
    #[test] fn stage4_dual_path_equivalence() {
        let mut rt=Runtime::new(); rt.eval_str("flat={1,2}; c={{1,2}}; nested={{\"x\"},3}; s=string(['ab';'cd']);").unwrap();
        let trees=rt.snapshot_trees();
        assert!(!trees["flat"].is_nested()); assert!(trees["c"].is_nested()); assert!(trees["nested"].is_nested());
        assert!(matches!(Value::from_tree(&trees["flat"]),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==2));
        assert!(matches!(Value::from_tree(&trees["c"]),Some(Value::CellTree(_))));
        assert!(matches!(Value::from_tree(&trees["s"]),Some(Value::StringArray(v)) if v.len()==2));
        let flat_tree=rt.get_value("flat").unwrap().to_tree(); let ct=Value::CellTree(flat_tree.clone());
        assert_eq!(ct.to_tree().is_nested(),flat_tree.is_nested());
    }
    #[test] fn stage4_env_cells_celltree_unified() {
        let mut rt=Runtime::new(); rt.eval_str("c={1,2}; c(3)={9}; s={\"a\",\"b\"}; j=strjoin(s,\"-\"); z=[c{:}];").unwrap();
        assert!(matches!(rt.get_value("c"),Some(Value::CellTree(_)))); assert!(matches!(rt.get_value("s"),Some(Value::CellTree(_))));
        assert_eq!(rt.get_var("j").unwrap().values(),&[97.0,45.0,98.0]);
        assert_eq!(rt.get_var("z").unwrap().values(),&[1.0,2.0,9.0]);
        assert_eq!(rt.eval_str("n=length(c);").unwrap().output,"");
    }
    #[test] fn stage5_cell_literal_celltree() {
        let mut rt=Runtime::new();
        assert!(matches!(rt.eval_value("{\"a\",1}").unwrap(),Value::CellTree(ValueTree::Cell(v)) if v.len()==2));
        assert!(matches!(rt.eval_value("{{1},2}").unwrap(),Value::CellTree(ValueTree::Cell(v)) if v.iter().any(|x|matches!(x,ValueTree::Cell(_)))));
        let j=rt.eval_str("j=strjoin({\"a\",\"b\"},\"-\");").unwrap(); let _=j; assert_eq!(rt.get_var("j").unwrap().values(),&[97.0,45.0,98.0]);
        let flat_tree=ValueTree::Cell(vec![ValueTree::Numeric(MdArray::scalar(1.0)),ValueTree::Numeric(MdArray::scalar(2.0))]);
        assert!(matches!(Value::from_tree(&flat_tree),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==2));
    }
    #[test] fn stage5b_from_tree_always_celltree() {
        let mut rt=Runtime::new();
        let flat=ValueTree::Cell(vec![ValueTree::Numeric(MdArray::scalar(1.0)),ValueTree::Char(MdArray::scalar(97.0))]);
        assert!(matches!(Value::from_tree(&flat),Some(Value::CellTree(ValueTree::Cell(v))) if v.len()==2));
        assert!(matches!(rt.eval_value("{\"a\",1}").unwrap(),Value::CellTree(_)));
        let v=rt.eval_str("c={1,2}; j=strjoin({\"a\",\"b\"},\"-\");").unwrap(); let _=v;
        assert_eq!(rt.get_var("j").unwrap().values(),&[97.0,45.0,98.0]);
        assert!(matches!(rt.get_value("c"),Some(Value::CellTree(_))));
        rt.eval_str("s=string(['ab';'cd']); cs=cellstr(s);").unwrap();
        assert!(matches!(rt.get_value("cs"),Some(Value::CellTree(_))));
    }
    #[test] fn eval_file_script() {
        let mut rt=Runtime::new(); let p=std::env::temp_dir().join("matlabc_runtime_slice_test.m"); std::fs::write(&p,"x = 2; y = x * 3;\ndisp(y);\n").unwrap();
        let o=rt.eval_file(&p).unwrap(); assert_eq!(o.output,"6\n"); let _=std::fs::remove_file(p);
    }
    #[test] fn struct_field_minimal_ast_and_corevm_boundary() {
        let mut rt=Runtime::new();
        rt.eval_str("s.a=1; s.b=2; s.a=3; y=s.a; n=isstruct(s); cls=class(s); e=isstruct(5);").unwrap();
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("e").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("cls").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"struct");
        let o=rt.eval_str("disp(s);").unwrap(); assert!(o.output.contains("a: 3") && o.output.contains("b: 2"),"{}",o.output);
        rt.eval_str("t=s.b;").unwrap(); assert_eq!(rt.get_var("t").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.eval_str("z=s.missing;").unwrap_err().identifier,"MATLAB:nonExistentField");
        assert_eq!(rt.eval_str("x=1; x.a=2;").unwrap_err().identifier,"matlabc:TypeError");
        rt.eval_str("u.n.a=2; u.n.b='xy'; u.c={1,2}; va=u.n.a; vb=u.n.b; sc=u.c; ic=iscell(sc); nc=length(sc); f=isfield(u,'n'); ff=isfield(u,'zz'); fn=fieldnames(s); nf=length(fn); f1=fn{1}; f2=fn{2};").unwrap();
        assert_eq!(rt.get_var("va").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("vb").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"xy");
        assert_eq!(rt.get_var("ic").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("nc").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("f").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("ff").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("nf").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("f1").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"a");
        assert_eq!(rt.get_var("f2").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"b");
        assert_eq!(rt.eval_str("u.z=1; w=u.z.q;").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=1; y=x.a;").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("s.a=1; z=s+1;").unwrap_err().identifier,"matlabc:TypeError");
        let mut vm=Runtime::new();
        let e1=vm.eval_core_vm("s.a=1;").unwrap_err(); assert_eq!(e1.identifier,"matlabc:UnsupportedSyntax"); assert!(e1.message.contains("core vm"));
        let e2=vm.eval_core_vm("x=s.a;").unwrap_err(); assert_eq!(e2.identifier,"matlabc:UnsupportedSyntax"); assert!(e2.message.contains("core vm"));
        let mut rt2=Runtime::new(); rt2.eval_str("s.a=1; c={s};").unwrap();
        let trees=rt2.snapshot_trees();
        match &trees["s"] { ValueTree::Struct(items)=>{ assert_eq!(items[0].0,"a"); assert!(matches!(Value::from_tree(&trees["s"]),Some(Value::Struct(_)))); }, _=>panic!("struct tree expected") }
        assert!(matches!(Value::from_tree(&trees["c"]),Some(Value::CellTree(_))));
        assert_eq!(rt2.eval_str("x=c{1}.a;").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    }
    #[test] fn struct_constructor_and_field_cell_index() {
        let mut rt=Runtime::new();
        rt.eval_str("e=struct(); f=fieldnames(e); ne=length(f); s=struct('a',1,'b','hi'); y=s.a; t=s.b; fn=fieldnames(s); nf=length(fn); s.c={1,2}; x=s.c{2}; nc=length(s.c);").unwrap();
        assert_eq!(rt.get_var("ne").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("t").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"hi");
        assert_eq!(rt.get_var("nf").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("nc").unwrap().scalar_value().unwrap(),2.0);
        let o=rt.eval_str("disp(s);").unwrap(); assert!(o.output.contains("a: 1") && o.output.contains("b: hi"),"{}",o.output);
        assert_eq!(rt.eval_str("bad=struct('a');").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("bad=struct(1,2);").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("arr=struct('a',{1,2});").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        let mut vm=Runtime::new();
        let ce=vm.eval_core_vm("s=struct('a',1);").unwrap_err(); assert_eq!(ce.identifier,"matlabc:UnsupportedSyntax"); assert!(ce.message.contains("core vm"));
    }
    #[test] fn struct_field_index_and_cell_element_assign() {
        let mut rt=Runtime::new();
        rt.eval_str("s.a=[10 20 30]; x=s.a(2); r=s.a(1:2); y2=r(2); s.c={1,2}; s.c{2}=9; v=s.c{2}; s.c{3}=4; n=length(s.c); cp=s.c(1:2); ncp=length(cp);").unwrap();
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(),20.0);
        assert_eq!(rt.get_var("r").unwrap().values(),&[10.0,20.0]);
        assert_eq!(rt.get_var("y2").unwrap().scalar_value().unwrap(),20.0);
        assert_eq!(rt.get_var("v").unwrap().scalar_value().unwrap(),9.0);
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rt.get_var("ncp").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.eval_str("s.a(9);").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("s.c{9};").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("t=struct('a',1); t.a{1}=2;").unwrap_err().identifier,"matlabc:TypeError");
        let mut vm=Runtime::new();
        let ce=vm.eval_core_vm("x=s.a(1);").unwrap_err(); assert_eq!(ce.identifier,"matlabc:UnsupportedSyntax"); assert!(ce.message.contains("core vm"));
        let ce2=vm.eval_core_vm("s.c{1}=2;").unwrap_err(); assert_eq!(ce2.identifier,"matlabc:UnsupportedSyntax"); assert!(ce2.message.contains("core vm"));
    }
    #[test] fn struct_field_index_assign_and_cell_delete_paren() {
        let mut rt=Runtime::new();
        rt.eval_str("s.a=[1 2 3]; s.a(2)=9; s.a(4)=7; w=s.a(2); e=s.a(4); n=length(s.a); s.c={1,2,3}; s.c{2}=[]; n1=length(s.c); v1=s.c{1}; v2=s.c{2}; s.c(1:2)={8,7}; x=s.c{1}; y=s.c{2}; n2=length(s.c); s.c(1)={11}; z=s.c{1}; s.c{1}=[]; n3=length(s.c); vf=s.c{1};").unwrap();
        assert_eq!(rt.get_var("w").unwrap().scalar_value().unwrap(),9.0);
        assert_eq!(rt.get_var("e").unwrap().scalar_value().unwrap(),7.0);
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),4.0);
        assert_eq!(rt.get_var("n1").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("v1").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("v2").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(),8.0);
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(),7.0);
        assert_eq!(rt.get_var("n2").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("z").unwrap().scalar_value().unwrap(),11.0);
        assert_eq!(rt.get_var("n3").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("vf").unwrap().scalar_value().unwrap(),7.0);
        assert_eq!(rt.eval_str("s.c={1,2}; s.c{5}=[];").unwrap_err().identifier,"MATLAB:badsubscript");
        assert_eq!(rt.eval_str("s.c={1}; s.c(1:3)={8,7};").unwrap_err().identifier,"matlabc:TypeError");
        let mut vm=Runtime::new();
        let ce=vm.eval_core_vm("s.a(1)=5;").unwrap_err(); assert_eq!(ce.identifier,"matlabc:UnsupportedSyntax"); assert!(ce.message.contains("core vm"));
        let ce2=vm.eval_core_vm("s.c(1)={9};").unwrap_err(); assert_eq!(ce2.identifier,"matlabc:UnsupportedSyntax"); assert!(ce2.message.contains("core vm"));
    }
    #[test] fn cellfun_minimal_whitelist_uniform_and_errors() {
        let mut rt=Runtime::new();
        rt.eval_str("s=struct(); x=cellfun('length',{1,2,[1 2 3]}); y=cellfun('isempty',{[],1}); z=cellfun('numel',{1,[1 2 3]}); c=cellfun('class',{1,'hi'},'UniformOutput',0); n=length(c); c1=c{1}; c2=c{2}; u=cellfun('length',{1,2},'UniformOutput',0); nu=length(u); u1=u{1}; ss=cellfun('isstruct',{s,1}); ii=cellfun('iscell',{{1},1}); cc=cellfun('ischar',{'a',1});").unwrap();
        assert_eq!(rt.get_var("x").unwrap().values(),&[1.0,1.0,3.0]);
        assert_eq!(rt.get_var("y").unwrap().values(),&[1.0,0.0]);
        assert_eq!(rt.get_var("z").unwrap().values(),&[1.0,3.0]);
        assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("c1").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"double");
        assert_eq!(rt.get_var("c2").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"char");
        assert_eq!(rt.get_var("nu").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("u1").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("ss").unwrap().values(),&[1.0,0.0]);
        assert_eq!(rt.get_var("ii").unwrap().values(),&[1.0,0.0]);
        assert_eq!(rt.get_var("cc").unwrap().values(),&[1.0,0.0]);
        assert_eq!(rt.eval_str("x=cellfun('strjoin',{1,2});").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        assert_eq!(rt.eval_str("x=cellfun(1,{1,2});").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=cellfun('length',5);").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=cellfun('class',{1,2});").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=cellfun('isempty',{1},'ErrorHandler','e');").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        assert_eq!(rt.eval_str("x=cellfun('isempty',{1},'UniformOutput');").unwrap_err().identifier,"matlabc:TypeError");
        let mut vm=Runtime::new();
        let ce=vm.eval_core_vm("x=cellfun('length',{1,2});").unwrap_err(); assert_eq!(ce.identifier,"matlabc:UnsupportedSyntax"); assert!(ce.message.contains("core vm"));
    }
    #[test] fn logical_constants_true_false_ast_and_corevm() {
        let mut rt=Runtime::new();
        rt.eval_str("a=true; b=false; c=true(); d=false(); s=a+b; e=class(a); m=true(2,3); nm=numel(m); mc=class(m); z=cellfun('isempty',{1},'UniformOutput',false); nz=length(z); z1=z{1}; if false; q=1; else; q=2; end;").unwrap();
        assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("b").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("c").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("d").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("s").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("e").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"logical");
        assert_eq!(rt.get_var("nm").unwrap().scalar_value().unwrap(),6.0);
        assert_eq!(rt.get_var("mc").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"logical");
        assert_eq!(rt.get_var("nz").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("z1").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("q").unwrap().scalar_value().unwrap(),2.0);
        let mut vm=Runtime::new();
        vm.eval_core_vm("x=true; y=false(); z=islogical(x); w=islogical(y); l=logical([1 0 2]); il=islogical(l); i5=islogical(5); cls=class(l); mt=true(2,3); mf=false(2,1); nm=numel(mt); nmf=numel(mf); it=islogical(mt); cm=class(mt);").unwrap();
        assert_eq!(vm.get_var("x").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(vm.get_var("y").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(vm.get_var("z").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(vm.get_var("w").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(vm.get_var("il").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(vm.get_var("i5").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(vm.get_var("cls").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"logical");
        assert_eq!(vm.get_var("nm").unwrap().scalar_value().unwrap(),6.0);
        assert_eq!(vm.get_var("nmf").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(vm.get_var("it").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(vm.get_var("cm").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"logical");
        assert_eq!(vm.get_var("mt").unwrap().values(), &[1.0,1.0,1.0,1.0,1.0,1.0]);
        assert_eq!(vm.get_var("mf").unwrap().values(), &[0.0,0.0]);
    }
    #[test] fn cellfun_multi_cell_reductions_and_logical_builtins() {
        let mut rt=Runtime::new();
        rt.eval_str("a=cellfun('sum',{[1 2 3],[4 5]}); b=cellfun('mean',{[2 4],[6]}); c=cellfun('plus',{1,2},{10,20}); d=cellfun('max',{3,8},{7,2}); e=cellfun('min',{3,8},{7,2}); m1=cellfun('max',{[1 5 2],[4]}); m2=cellfun('min',{[1 5 2],[4]}); n=cellfun('sum',{1,2},'UniformOutput',false); nn=length(n); n1=n{1}; l=logical([1 0 2]); il=islogical(l); i5=islogical(5); ilt=islogical(true); cls=class(l);").unwrap();
        assert_eq!(rt.get_var("a").unwrap().values(),&[6.0,9.0]);
        assert_eq!(rt.get_var("b").unwrap().values(),&[3.0,6.0]);
        assert_eq!(rt.get_var("c").unwrap().values(),&[11.0,22.0]);
        assert_eq!(rt.get_var("d").unwrap().values(),&[7.0,8.0]);
        assert_eq!(rt.get_var("e").unwrap().values(),&[3.0,2.0]);
        assert_eq!(rt.get_var("m1").unwrap().values(),&[5.0,4.0]);
        assert_eq!(rt.get_var("m2").unwrap().values(),&[1.0,4.0]);
        assert_eq!(rt.get_var("nn").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("n1").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("l").unwrap().values(),&[1.0,0.0,1.0]);
        assert_eq!(rt.get_var("il").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("i5").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("ilt").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("cls").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"logical");
        assert_eq!(rt.eval_str("x=cellfun('plus',{1,2},{10});").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=cellfun('sum',{1},{2});").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=cellfun('plus',{'a'},{1});").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=cellfun('sum',{'a'});").unwrap_err().identifier,"matlabc:TypeError");
        let mut vm=Runtime::new();
        vm.eval_core_vm("x=islogical(1);").unwrap();
        assert_eq!(vm.get_var("x").unwrap().scalar_value().unwrap(),0.0);
    }
    #[test] fn struct_deep_alias_and_cellfun_edge_cases() {
        let mut rt=Runtime::new();
        rt.eval_str("s.n=struct('b',1); s.n.c={1,2}; s.n.c{2}=9; x=s.n.c{2}; y=s.n.b; t=s; t.n.b=7; t.n.c{1}=8; z=s.n.b; w=t.n.b; q=s.n.c{1}; e=cellfun('length',{}); ne=length(e); m=cellfun('length',{[1 2],[3;4;5]}); sm=cellfun('sum',{[1 2],[3;4;5]}); n=cellfun('length',{{1,2},[1 2 3]});").unwrap();
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(),9.0);
        assert_eq!(rt.get_var("y").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("z").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("w").unwrap().scalar_value().unwrap(),7.0);
        assert_eq!(rt.get_var("q").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("ne").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rt.get_var("m").unwrap().values(),&[2.0,3.0]);
        assert_eq!(rt.get_var("sm").unwrap().values(),&[3.0,12.0]);
        assert_eq!(rt.get_var("n").unwrap().values(),&[2.0,3.0]);
        assert_eq!(rt.eval_str("s=struct('a',1); x=s.n.b;").unwrap_err().identifier,"MATLAB:nonExistentField");
        assert_eq!(rt.eval_str("s.n=1; s.n.x=2;").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("s.n=1; x=s.n.b;").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=cellfun('length',cellfun('length',{1,2}));").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("[a,b]=cellfun('length',{1,2});").unwrap_err().identifier,"MATLAB:TooManyOutputs");
        assert_eq!(rt.eval_str("x=cellfun('plus',{[1 2]},{[3 4]});").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(rt.eval_str("x=cellfun('sum',{1,'a'});").unwrap_err().identifier,"matlabc:TypeError");
        assert!(rt.eval_str("x=cellfun(@length,{1,2});").is_ok());
        assert!(rt.eval_str("x=cellfun(@(v)v+1,{1,2});").is_ok());
        assert!(rt.eval_str("f=@length; x=f(1);").is_ok());
    }
    #[test] fn cellfun_named_handle_user_and_builtin() {
        let mut rt=Runtime::new();
        rt.eval_str("function y = twice(x)\ny = x * 2;\nend\nfunction z = add2(a,b)\nz = a + b;\nend\na=cellfun(@length,{1,2,[1 2 3]}); b=cellfun(@twice,{1,2,3}); c=cellfun(@twice,{1,2},'UniformOutput',false); nc=length(c); c2=c{2}; d=cellfun(@add2,{1,2},{10,20}); e=cellfun(@twice,{1,2},'UniformOutput',true);").unwrap();
        assert_eq!(rt.get_var("a").unwrap().values(),&[1.0,1.0,3.0]);
        assert_eq!(rt.get_var("b").unwrap().values(),&[2.0,4.0,6.0]);
        assert_eq!(rt.get_var("nc").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("c2").unwrap().scalar_value().unwrap(),4.0);
        assert_eq!(rt.get_var("d").unwrap().values(),&[11.0,22.0]);
        assert_eq!(rt.get_var("e").unwrap().values(),&[2.0,4.0]);
        let err=rt.eval_str("function y = boom(x)\nerror('MATLAB:boom','bad');\nend\nz=cellfun(@boom,{1});").unwrap_err();
        assert_eq!(err.identifier,"MATLAB:boom");
        assert!(rt.eval_str("f=@length; x=f(1);").is_ok());
        assert!(rt.eval_str("x=cellfun(@(v) v+1,{1});").is_ok());
        assert_eq!(rt.eval_str("x=cellfun(@nope,{1});").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        assert_eq!(rt.eval_str("s.c={1,2,3}; x=s.c{1:2};").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        assert_eq!(rt.eval_str("s.c={1,2}; s.c{1:2}={8,7};").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        assert_eq!(rt.eval_str("s=struct('a',1); x=s(1);").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        assert_eq!(rt.eval_str("x=cellfun(@twice,{1},{2});").unwrap_err().identifier,"MATLAB:TooManyInputs");
        assert_eq!(rt.eval_str("s=struct('a',1); x=cellfun(@twice,{s});").unwrap_err().identifier,"matlabc:TypeError");
        let mut ra=Runtime::new();
        ra.eval_str("a=cellfun(@(x) x+1,{1,2}); b=cellfun(@(x) x*2,{1,2},'UniformOutput',false); nb=length(b); b2=b{2}; k=3; c=cellfun(@(x) x+k,{1,2}); d=cellfun(@(x,y) x+y,{1,2},{10,20}); e=cellfun(@(x) x*2,{1,2},'UniformOutput',true);").unwrap();
        assert_eq!(ra.get_var("a").unwrap().values(),&[2.0,3.0]);
        assert_eq!(ra.get_var("nb").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(ra.get_var("b2").unwrap().scalar_value().unwrap(),4.0);
        assert_eq!(ra.get_var("c").unwrap().values(),&[4.0,5.0]);
        assert_eq!(ra.get_var("d").unwrap().values(),&[11.0,22.0]);
        assert_eq!(ra.get_var("e").unwrap().values(),&[2.0,4.0]);
        assert!(ra.eval_str("f=@(x) x+1; q=f(2);").is_ok());
        assert_eq!(ra.get_var("q").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(ra.eval_str("x=cellfun(@(x) x+1,{1},{2});").unwrap_err().identifier,"matlabc:TypeError");
        assert_eq!(ra.eval_str("s=struct('a',1); x=cellfun(@(x) x+1,{s});").unwrap_err().identifier,"matlabc:TypeError");
    }
    #[test] fn cellfun_errorhandler_and_multi_cell_handles() {
        let mut rt=Runtime::new();
        rt.eval_str("a=cellfun(@(x) error('MATLAB:x','bad'),{1,2},'ErrorHandler',@(e) 99); b=cellfun(@(x) error('MATLAB:x','bad'),{1},'ErrorHandler',@(e) e.identifier,'UniformOutput',false); nb=length(b); b1=b{1}; c=cellfun(@(x) x*2,{1,2},'ErrorHandler',@(e) 7); d=cellfun(@(x) error('MATLAB:x','bad'),{1,2},'ErrorHandler',@(e,x) x+100); e=cellfun(@(x) error('MATLAB:x','bad'),{1},'ErrorHandler',@(e) length(e.message));").unwrap();
        assert_eq!(rt.get_var("a").unwrap().values(),&[99.0,99.0]);
        assert_eq!(rt.get_var("nb").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("b1").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"MATLAB:x");
        assert_eq!(rt.get_var("c").unwrap().values(),&[2.0,4.0]);
        assert_eq!(rt.get_var("d").unwrap().values(),&[101.0,102.0]);
        assert_eq!(rt.get_var("e").unwrap().scalar_value().unwrap(),3.0);
        rt.eval_str("ba=cellfun('sum',{1,'a'},'ErrorHandler',@(e) 0); bb=cellfun('sum',{1,'a'},'ErrorHandler',@(e,x) 7,'UniformOutput',false); bn=length(bb); b1=bb{1}; b2=bb{2}; bc=cellfun('plus',{1,'a'},{2,3},'ErrorHandler',@(e) -1);").unwrap();
        assert_eq!(rt.get_var("ba").unwrap().values(),&[1.0,0.0]);
        assert_eq!(rt.get_var("bn").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("b1").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("b2").unwrap().scalar_value().unwrap(),7.0);
        assert_eq!(rt.get_var("bc").unwrap().values(),&[3.0,-1.0]);
        assert_eq!(rt.eval_str("x=cellfun(@(x) error('MATLAB:x','bad'),{1},'ErrorHandler',@(e,x,y) 1);").unwrap_err().identifier,"matlabc:TypeError");
        rt.eval_str("function y=h1(e)\ny=length(e.message);\nend\nfunction y=h2(e,x)\ny=x+100;\nend\nz1=cellfun(@(x) error('MATLAB:x','bad'),{1,2},'ErrorHandler',@h1); z2=cellfun(@(x) error('MATLAB:x','bad'),{1,2},'ErrorHandler',@h2);").unwrap();
        assert_eq!(rt.get_var("z1").unwrap().values(),&[3.0,3.0]);
        assert_eq!(rt.get_var("z2").unwrap().values(),&[101.0,102.0]);
        assert_eq!(rt.eval_str("x=cellfun(@(x) error('MATLAB:x','bad'),{1},'ErrorHandler',@missing);").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        assert_eq!(rt.eval_str("x=cellfun('plus',{1},{2},{3});").unwrap_err().identifier,"matlabc:TypeError");
        let mut rs=Runtime::new();
        rs.eval_str("function y=sum3(a,b,c)\ny=a+b+c;\nend\np=cellfun(@sum3,{1,2},{10,20},{100,200}); q=cellfun(@(x,y,z) x+y+z,{1},{2},{3});").unwrap();
        assert_eq!(rs.get_var("p").unwrap().values(),&[111.0,222.0]);
        assert_eq!(rs.get_var("q").unwrap().scalar_value().unwrap(),6.0);
    }
    #[test] fn cellfun_multi_output_user_handles() {
        let mut rt=Runtime::new();
        rt.eval_str("function [a,b]=two(x)\na=x; b=x*2;\nend\nfunction [a,b]=addmul(x,y)\na=x+y; b=x*y;\nend\n[p,q]=cellfun(@two,{1,2}); h=@two; [r,s]=cellfun(h,{3,4}); [t,u]=cellfun(@addmul,{1,2},{10,20});").unwrap();
        assert_eq!(rt.get_var("p").unwrap().values(),&[1.0,2.0]);
        assert_eq!(rt.get_var("q").unwrap().values(),&[2.0,4.0]);
        assert_eq!(rt.get_var("r").unwrap().values(),&[3.0,4.0]);
        assert_eq!(rt.get_var("s").unwrap().values(),&[6.0,8.0]);
        assert_eq!(rt.get_var("t").unwrap().values(),&[11.0,22.0]);
        assert_eq!(rt.get_var("u").unwrap().values(),&[10.0,40.0]);
        assert_eq!(rt.eval_str("[x,y,z]=cellfun(@two,{1,2});").unwrap_err().identifier,"MATLAB:TooManyOutputs");
        assert_eq!(rt.eval_str("[x,y]=cellfun(@length,{1,2});").unwrap_err().identifier,"MATLAB:TooManyOutputs");
        assert_eq!(rt.eval_str("[x,y]=cellfun(@(v) v,{1,2});").unwrap_err().identifier,"MATLAB:TooManyOutputs");
        rt.eval_str("[x,y]=cellfun(@two,{1,2},'UniformOutput',false); nx=length(x); x1=x{1}; x2=x{2}; y1=y{1}; y2=y{2};").unwrap();
        assert_eq!(rt.get_var("nx").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("x1").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("x2").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("y1").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("y2").unwrap().scalar_value().unwrap(),4.0);
        assert_eq!(rt.eval_str("[x,y,z]=cellfun(@two,{1,2},'UniformOutput',false);").unwrap_err().identifier,"MATLAB:TooManyOutputs");
        rt.eval_str("function [a,b]=maybe(x)\nif x < 0; error('MATLAB:neg','neg'); end\na=x; b=x*2;\nend\nfunction [a,b]=h(e,x)\na=x+100; b=x*3;\nend\n[p2,q2]=cellfun(@maybe,{1,-2},'ErrorHandler',@h); [r2,s2]=cellfun(@maybe,{3,-4},'ErrorHandler',@(e,x) {x+100,x*3}); [c2,d2]=cellfun(@maybe,{1,-2},'ErrorHandler',@h,'UniformOutput',false); nc2=length(c2); c21=c2{1}; c22=c2{2}; d22=d2{2};").unwrap();
        assert_eq!(rt.get_var("p2").unwrap().values(),&[1.0,98.0]);
        assert_eq!(rt.get_var("q2").unwrap().values(),&[2.0,-6.0]);
        assert_eq!(rt.get_var("r2").unwrap().values(),&[3.0,96.0]);
        assert_eq!(rt.get_var("s2").unwrap().values(),&[6.0,-12.0]);
        assert_eq!(rt.get_var("nc2").unwrap().scalar_value().unwrap(),2.0);
        assert_eq!(rt.get_var("c21").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rt.get_var("c22").unwrap().scalar_value().unwrap(),98.0);
        assert_eq!(rt.get_var("d22").unwrap().scalar_value().unwrap(),-6.0);
        assert_eq!(rt.eval_str("[x,y]=cellfun(@maybe,{-1},'ErrorHandler',@(e,x) x);").unwrap_err().identifier,"MATLAB:TooManyOutputs");
        assert_eq!(rt.eval_str("[x,y]=cellfun(@maybe,{1},'ErrorHandler',@missing);").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
        assert_eq!(rt.eval_str("[x,y]=cellfun(@two,{1},{2});").unwrap_err().identifier,"MATLAB:TooManyInputs");
    }
    #[test] fn handle_variables_and_brace_cslist() {
        let mut rt=Runtime::new();
        rt.eval_str("function y = twice(x)\ny = x * 2;\nend\nf=@twice; g=@(x) x+1; k=5; h=@(x) x+k; a=cellfun(f,{1,2}); b=cellfun(g,{1,2}); c=cellfun(h,{1,2}); d=f(3); e=g(4); k=99; cc=cellfun(h,{1,2}); g2=f; d2=g2(4); an=@(x) x+2; x=an(5);").unwrap();
        assert_eq!(rt.get_var("a").unwrap().values(),&[2.0,4.0]);
        assert_eq!(rt.get_var("b").unwrap().values(),&[2.0,3.0]);
        assert_eq!(rt.get_var("c").unwrap().values(),&[6.0,7.0]);
        assert_eq!(rt.get_var("d").unwrap().scalar_value().unwrap(),6.0);
        assert_eq!(rt.get_var("e").unwrap().scalar_value().unwrap(),5.0);
        assert_eq!(rt.get_var("cc").unwrap().values(),&[6.0,7.0]);
        assert_eq!(rt.get_var("d2").unwrap().scalar_value().unwrap(),8.0);
        assert_eq!(rt.get_var("x").unwrap().scalar_value().unwrap(),7.0);
        let mut rs=Runtime::new();
        rs.eval_str("s.c={10,20,30}; [a,b]=s.c{1:2}; c={7,8}; [u,v]=c{1:2}; n=length(s.c);").unwrap();
        assert_eq!(rs.get_var("a").unwrap().scalar_value().unwrap(),10.0);
        assert_eq!(rs.get_var("b").unwrap().scalar_value().unwrap(),20.0);
        assert_eq!(rs.get_var("u").unwrap().scalar_value().unwrap(),7.0);
        assert_eq!(rs.get_var("v").unwrap().scalar_value().unwrap(),8.0);
        assert_eq!(rs.get_var("n").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rs.eval_str("[a,b]=s.c{1:3};").unwrap_err().identifier,"MATLAB:TooManyOutputs");
        assert_eq!(rs.eval_str("[a,b,c]=s.c{1:2};").unwrap_err().identifier,"MATLAB:TooManyOutputs");
        let mut rh=Runtime::new();
        rh.eval_str("hf=@length; hc=@class; hp=@plus; hm=@max; hn=@numel; hs=@isempty; ht=@isstring; hl=@islogical; hsu=@sum; bc=hf([1 2 3]); cc=hc(1); pc=hp(2,3); mc=hm(4,9); nc=hn([1 2;3 4]); sc=hs([]); stc=ht(1); lc=hl(true); suc=hsu([1 2 3]);").unwrap();
        assert_eq!(rh.get_var("bc").unwrap().scalar_value().unwrap(),3.0);
        assert_eq!(rh.get_var("cc").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(),"double");
        assert_eq!(rh.get_var("pc").unwrap().scalar_value().unwrap(),5.0);
        assert_eq!(rh.get_var("mc").unwrap().scalar_value().unwrap(),9.0);
        assert_eq!(rh.get_var("nc").unwrap().scalar_value().unwrap(),4.0);
        assert_eq!(rh.get_var("sc").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rh.get_var("stc").unwrap().scalar_value().unwrap(),0.0);
        assert_eq!(rh.get_var("lc").unwrap().scalar_value().unwrap(),1.0);
        assert_eq!(rh.get_var("suc").unwrap().scalar_value().unwrap(),6.0);
        assert_eq!(rh.eval_str("f=@strjoin; x=f('ab',',');").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    }
}

//! matlabc-rt v0.1 MVP — Rust runtime contract: column-major MdArray + 1-based indexing/end,
//! broadcasting, Result<MatlabError>, COW (Arc::make_mut), explicit dtype metadata.
use std::sync::Arc;

/// Runtime-level policy (strict by default; release may relax explicitly, never silently).
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct RuntimePolicy {
    pub strict: bool,
    pub trace: bool,
    pub dtype_promote: bool,
}
impl Default for RuntimePolicy {
    fn default() -> Self { RuntimePolicy { strict: true, trace: false, dtype_promote: true } }
}
impl RuntimePolicy {
    pub fn strict() -> Self { Self::default() }
    pub fn index_checked(&self) -> bool { self.strict }
    pub fn trace_enabled(&self) -> bool { self.trace }
}
pub fn runtime_version() -> &'static str { "matlabc-rt 0.1.0" }

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum MatlabError {
    ShapeMismatch(String),
    IndexOutOfBounds(String),
    Undefined(String),
    TypeError(String),
    Unsupported(String),
    Infra(String),
}
impl std::fmt::Display for MatlabError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "{:?}", self)
    }
}
impl std::error::Error for MatlabError {}
pub type MResult<T> = Result<T, MatlabError>;
fn shape_err(msg: impl Into<String>) -> MatlabError { MatlabError::ShapeMismatch(msg.into()) }
fn oob(msg: impl Into<String>) -> MatlabError { MatlabError::IndexOutOfBounds(msg.into()) }

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum DType { F64, F32, I64, I32, U32, Bool, Char, String }
impl DType {
    pub fn name(self) -> &'static str {
        match self { DType::F64 => "f64", DType::F32 => "f32", DType::I64 => "i64", DType::I32 => "i32", DType::U32 => "u32", DType::Bool => "bool", DType::Char => "char", DType::String => "string" }
    }
    fn rank(self) -> u8 { match self { DType::Char | DType::String => 0, DType::Bool => 0, DType::U32 => 1, DType::I32 => 2, DType::I64 => 3, DType::F32 => 4, DType::F64 => 5 } }
    pub fn promote(a: DType, b: DType) -> DType { if a.rank() >= b.rank() { a } else { b } }
    fn cast(self, x: f64) -> f64 {
        match self {
            DType::F64 => x, DType::F32 => (x as f32) as f64,
            DType::I64 => x.trunc(), DType::I32 => (x.trunc() as i32) as f64,
            DType::U32 => (x.trunc().max(0.0) as u32) as f64,
            DType::Bool => if x != 0.0 { 1.0 } else { 0.0 },
            DType::Char | DType::String => x,
        }
    }
}

#[derive(Debug, Clone)]
pub struct MdArray {
    dtype: DType,
    shape: Vec<usize>,
    strides: Vec<usize>,
    data: Arc<Vec<f64>>,
}
fn strides_of(shape: &[usize]) -> Vec<usize> {
    let mut s = Vec::with_capacity(shape.len());
    let mut acc = 1usize;
    for &d in shape { s.push(acc); acc = acc.saturating_mul(d); }
    s
}
fn numel_of(shape: &[usize]) -> usize { shape.iter().product::<usize>() }
fn bshape(a: &[usize], b: &[usize]) -> Option<Vec<usize>> {
    let n = a.len().max(b.len());
    let mut out = vec![1usize; n];
    for i in 0..n {
        let da = if i + a.len() >= n { a[i + a.len() - n] } else { 1 };
        let db = if i + b.len() >= n { b[i + b.len() - n] } else { 1 };
        if da != db && da != 1 && db != 1 { return None; }
        out[i] = da.max(db);
    }
    Some(out)
}
fn bcast_off(arr: &MdArray, out_shape: &[usize], coords: &[usize]) -> usize {
    let nd = out_shape.len();
    let start = nd - arr.shape.len();
    let mut off = 0usize;
    for i in 0..arr.shape.len() {
        let c = if arr.shape[i] == 1 { 0 } else { coords[start + i] };
        off += c * arr.strides[i];
    }
    off
}

impl MdArray {
    pub fn from_vec_dtype(dtype: DType, shape: &[usize], data: Vec<f64>) -> MResult<Self> {
        let sh = if shape.is_empty() { vec![1usize] } else { shape.to_vec() };
        if numel_of(&sh) != data.len() {
            return Err(shape_err(format!("shape {:?} needs {} elems, got {}", sh, numel_of(&sh), data.len())));
        }
        Ok(MdArray { dtype, shape: sh.clone(), strides: strides_of(&sh), data: Arc::new(data) })
    }
    pub fn from_vec(shape: &[usize], data: Vec<f64>) -> MResult<Self> { Self::from_vec_dtype(DType::F64, shape, data) }
    pub fn scalar(v: f64) -> Self { MdArray { dtype: DType::F64, shape: vec![1], strides: vec![1], data: Arc::new(vec![v]) } }
    pub fn scalar_dtype(dtype: DType, v: f64) -> Self { MdArray { dtype, shape: vec![1], strides: vec![1], data: Arc::new(vec![dtype.cast(v)]) } }
    pub fn zeros(shape: &[usize]) -> Self { Self::from_vec(shape, vec![0.0; numel_of(shape)]).unwrap() }
    pub fn ones(shape: &[usize]) -> Self { Self::from_vec(shape, vec![1.0; numel_of(shape)]).unwrap() }
    pub fn filled(shape: &[usize], v: f64) -> Self { Self::from_vec(shape, vec![v; numel_of(shape)]).unwrap() }
    pub fn dtype(&self) -> DType { self.dtype }
    pub fn shape(&self) -> &[usize] { &self.shape }
    pub fn strides(&self) -> &[usize] { &self.strides }
    pub fn numel(&self) -> usize { self.data.len() }
    pub fn values(&self) -> &[f64] { &self.data }
    pub fn is_empty(&self) -> bool { self.data.is_empty() }
    pub fn assert_shape(&self, shape: &[usize]) -> MResult<()> {
        if self.shape == shape { Ok(()) } else { Err(shape_err(format!("expected shape {:?}, got {:?}", shape, self.shape))) }
    }
    pub fn scalar_value(&self) -> MResult<f64> {
        if self.data.len() == 1 { Ok(self.data[0]) } else { Err(shape_err(format!("expected scalar, got {:?}", self.shape))) }
    }
    fn coords(shape: &[usize], mut k: usize) -> Vec<usize> {
        let mut c = vec![0usize; shape.len()];
        for i in 0..shape.len() { c[i] = if shape[i] == 0 { 0 } else { k % shape[i] }; k /= shape[i].max(1); }
        c
    }
    fn bmap<F: Fn(f64, f64) -> f64>(&self, other: &MdArray, out_dtype: DType, f: F) -> MResult<MdArray> {
        let sh = bshape(&self.shape, &other.shape).ok_or_else(|| shape_err(format!("non-broadcastable shapes {:?} and {:?}", self.shape, other.shape)))?;
        let n = numel_of(&sh);
        let mut data = Vec::with_capacity(n);
        for k in 0..n {
            let c = Self::coords(&sh, k);
            let va = self.data[bcast_off(self, &sh, &c)];
            let vb = other.data[bcast_off(other, &sh, &c)];
            data.push(out_dtype.cast(f(va, vb)));
        }
        Self::from_vec_dtype(out_dtype, &sh, data)
    }
    fn uop<F: Fn(f64) -> f64>(&self, f: F) -> MResult<MdArray> {
        let data = self.data.iter().map(|&x| self.dtype.cast(f(x))).collect();
        Self::from_vec_dtype(self.dtype, &self.shape, data)
    }
    pub fn add(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::promote(self.dtype, o.dtype), |a, b| a + b) }
    pub fn sub(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::promote(self.dtype, o.dtype), |a, b| a - b) }
    pub fn mul(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::promote(self.dtype, o.dtype), |a, b| a * b) }
    pub fn div(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::promote(self.dtype, o.dtype), |a, b| a / b) }
    pub fn pow(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::promote(self.dtype, o.dtype), |a, b| a.powf(b)) }
    pub fn gt(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::Bool, |a, b| if a > b { 1.0 } else { 0.0 }) }
    pub fn ge(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::Bool, |a, b| if a >= b { 1.0 } else { 0.0 }) }
    pub fn lt(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::Bool, |a, b| if a < b { 1.0 } else { 0.0 }) }
    pub fn le(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::Bool, |a, b| if a <= b { 1.0 } else { 0.0 }) }
    pub fn eq(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::Bool, |a, b| if a == b { 1.0 } else { 0.0 }) }
    pub fn ne(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::Bool, |a, b| if a != b { 1.0 } else { 0.0 }) }
    pub fn and(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::Bool, |a, b| if a != 0.0 && b != 0.0 { 1.0 } else { 0.0 }) }
    pub fn or(&self, o: &MdArray) -> MResult<MdArray> { self.bmap(o, DType::Bool, |a, b| if a != 0.0 || b != 0.0 { 1.0 } else { 0.0 }) }
    pub fn abs(&self) -> MResult<MdArray> { self.uop(f64::abs) }
    pub fn sqrt(&self) -> MResult<MdArray> { self.uop(f64::sqrt) }
    pub fn exp(&self) -> MResult<MdArray> { self.uop(f64::exp) }
    pub fn log(&self) -> MResult<MdArray> { self.uop(f64::ln) }
    pub fn sin(&self) -> MResult<MdArray> { self.uop(f64::sin) }
    pub fn cos(&self) -> MResult<MdArray> { self.uop(f64::cos) }
    pub fn floor(&self) -> MResult<MdArray> { self.uop(f64::floor) }
    pub fn ceil(&self) -> MResult<MdArray> { self.uop(f64::ceil) }
    pub fn round(&self) -> MResult<MdArray> { self.uop(f64::round) }
    pub fn neg(&self) -> MResult<MdArray> { self.uop(|x| -x) }
    pub fn cast(&self, dt: DType) -> MdArray {
        MdArray { dtype: dt, shape: self.shape.clone(), strides: self.strides.clone(), data: Arc::new(self.data.iter().map(|&x| dt.cast(x)).collect()) }
    }
    fn reduce_cols(&self, init: Option<f64>, f: fn(f64, f64) -> f64, mean: bool) -> MdArray {
        let dt = self.dtype;
        if self.shape.len() == 1 || self.shape[0] == 1 {
            let n = self.data.len();
            if n == 0 { return Self::from_vec_dtype(dt, &[1], vec![init.unwrap_or(0.0)]).unwrap(); }
            let mut acc = init.unwrap_or(self.data[0]);
            let start = if init.is_some() { 0 } else { 1 };
            for &x in &self.data[start..] { acc = f(acc, x); }
            if mean { acc /= n as f64; }
            return Self::from_vec_dtype(dt, &[1], vec![acc]).unwrap();
        }
        let rows = self.shape[0]; let cols = self.shape[1];
        let mut out = Vec::with_capacity(cols);
        for c in 0..cols {
            let mut acc = init.unwrap_or(self.data[c * rows]);
            let start = if init.is_some() { 0 } else { 1 };
            for r in start..rows { acc = f(acc, self.data[c * rows + r]); }
            if mean { acc /= rows as f64; }
            out.push(acc);
        }
        Self::from_vec_dtype(dt, &[1, cols], out).unwrap()
    }
    pub fn sum_auto(&self) -> MdArray { self.reduce_cols(Some(0.0), |a, b| a + b, false) }
    pub fn mean_auto(&self) -> MdArray { self.reduce_cols(Some(0.0), |a, b| a + b, true) }
    pub fn max_auto(&self) -> MdArray { self.reduce_cols(None, f64::max, false) }
    pub fn min_auto(&self) -> MdArray { self.reduce_cols(None, f64::min, false) }
    pub fn sum_dim2(&self) -> MResult<MdArray> {
        if self.shape.len() == 1 { return Ok(self.sum_auto()); }
        let rows = self.shape[0]; let cols = self.shape[1];
        if rows == 1 { return Ok(self.sum_auto()); }
        let mut out = Vec::with_capacity(rows);
        for r in 0..rows { let mut s = 0.0; for c in 0..cols { s += self.data[c * rows + r]; } out.push(s); }
        Self::from_vec_dtype(self.dtype, &[rows, 1], out)
    }
    pub fn any_all(&self) -> MdArray { Self::scalar_dtype(DType::Bool, if self.data.iter().any(|&x| x != 0.0) { 1.0 } else { 0.0 }) }
    pub fn all_all(&self) -> MdArray { Self::scalar_dtype(DType::Bool, if self.data.iter().all(|&x| x != 0.0) { 1.0 } else { 0.0 }) }
    pub fn is_empty_scalar(&self) -> MdArray { Self::scalar_dtype(DType::Bool, if self.data.is_empty() { 1.0 } else { 0.0 }) }
    pub fn is_vector_scalar(&self) -> MdArray {
        let ok = self.shape.len() == 1 || self.shape.iter().filter(|&&d| d > 1).count() <= 1;
        Self::scalar_dtype(DType::Bool, if ok { 1.0 } else { 0.0 })
    }
    pub fn numel_scalar(&self) -> MdArray { Self::scalar(self.numel() as f64) }
    pub fn length_scalar(&self) -> MdArray { Self::scalar(*self.shape.iter().max().unwrap_or(&0) as f64) }
    pub fn size_dim(&self, dim: usize) -> MResult<MdArray> {
        if dim == 0 { return Err(MatlabError::TypeError("size dim is 1-based".into())); }
        let v = if self.shape.len() == 1 {
            if dim == 1 { 1 } else if dim == 2 { self.shape[0] } else { 1 }
        } else { *self.shape.get(dim - 1).unwrap_or(&1) };
        Ok(Self::scalar(v as f64))
    }
    pub fn size_all(&self) -> MdArray {
        let mut s = self.shape.clone();
        if s.len() == 1 { s = vec![1, s[0]]; }
        Self::from_vec(&[s.len()], s.iter().map(|&x| x as f64).collect()).unwrap()
    }
    pub fn get1(&self, idx: &[usize]) -> MResult<MdArray> {
        if idx.len() != self.shape.len() { return Err(MatlabError::TypeError(format!("index rank {} != shape rank {}", idx.len(), self.shape.len()))); }
        let mut off = 0usize;
        for i in 0..idx.len() {
            if idx[i] == 0 || idx[i] > self.shape[i] { return Err(oob(format!("index {:?} out of bounds {:?}", idx, self.shape))); }
            off += (idx[i] - 1) * self.strides[i];
        }
        Ok(Self::scalar_dtype(self.dtype, self.data[off]))
    }
    pub fn get_linear1(&self, k: usize) -> MResult<MdArray> {
        if k == 0 || k > self.numel() { return Err(oob(format!("linear index {} out of 1..={}", k, self.numel()))); }
        Ok(Self::scalar_dtype(self.dtype, self.data[k - 1]))
    }
    pub fn get_linear_i64(&self, k: i64) -> MResult<MdArray> {
        if k < 1 { return Err(oob(format!("linear index {} < 1", k))); }
        self.get_linear1(k as usize)
    }
    pub fn set_linear1(&mut self, k: usize, v: f64) -> MResult<()> {
        if k == 0 || k > self.numel() { return Err(oob(format!("linear index {} out of 1..={}", k, self.numel()))); }
        Arc::make_mut(&mut self.data)[k - 1] = self.dtype.cast(v);
        Ok(())
    }
    pub fn slice_linear(&self, start1: usize, end1: usize) -> MResult<MdArray> {
        if start1 == 0 || end1 == 0 || start1 > end1 || end1 > self.numel() {
            return Err(oob(format!("slice {}:{} out of 1..={}", start1, end1, self.numel())));
        }
        let data = self.data[start1 - 1..end1].to_vec();
        Self::from_vec_dtype(self.dtype, &[data.len()], data)
    }
    pub fn flatten(&self) -> MdArray {
        MdArray { dtype: self.dtype, shape: vec![self.numel()], strides: vec![1], data: Arc::clone(&self.data) }
    }
    pub fn transpose(&self) -> MResult<MdArray> {
        if self.shape.len() == 1 {
            return Self::from_vec_dtype(self.dtype, &[1, self.shape[0]], self.data.as_ref().clone());
        }
        if self.shape.len() != 2 { return Err(MatlabError::Unsupported("transpose >2-D".into())); }
        let (r, c) = (self.shape[0], self.shape[1]);
        let mut out = vec![0.0; self.numel()];
        for cc in 0..c { for rr in 0..r { out[rr * c + cc] = self.data[cc * r + rr]; } }
        Self::from_vec_dtype(self.dtype, &[c, r], out)
    }
    pub fn hcat(&self, o: &MdArray) -> MResult<MdArray> {
        let dt = DType::promote(self.dtype, o.dtype);
        if self.shape.len() == 1 && o.shape.len() == 1 {
            let mut d = self.data.as_ref().clone(); d.extend(o.data.iter().cloned());
            return Self::from_vec_dtype(dt, &[d.len()], d);
        }
        let (sr, sc) = if self.shape.len() == 2 { (self.shape[0], self.shape[1]) } else { return Err(shape_err("hcat needs 2-D")); };
        let (orr, oc) = if o.shape.len() == 2 { (o.shape[0], o.shape[1]) } else { return Err(shape_err("hcat needs 2-D")); };
        if sr != orr { return Err(shape_err(format!("hcat rows {} != {}", sr, orr))); }
        let mut d = self.data.as_ref().clone(); d.extend(o.data.iter().cloned());
        Self::from_vec_dtype(dt, &[sr, sc + oc], d)
    }
    pub fn vcat(&self, o: &MdArray) -> MResult<MdArray> {
        let dt = DType::promote(self.dtype, o.dtype);
        if self.shape.len() == 1 && o.shape.len() == 1 {
            if self.shape[0] != o.shape[0] { return Err(shape_err("vcat length differs")); }
            let n = self.shape[0]; let mut d = Vec::with_capacity(2 * n);
            for i in 0..n { d.push(self.data[i]); d.push(o.data[i]); }
            return Self::from_vec_dtype(dt, &[2, n], d);
        }
        if self.shape.len() == 1 && o.shape.len() == 2 {
            let c = self.shape[0]; if c != o.shape[1] { return Err(shape_err(format!("vcat shape mismatch {:?} {:?}", self.shape, o.shape))); }
            let r2 = o.shape[0]; let mut d = Vec::with_capacity((1 + r2) * c);
            for cc in 0..c { d.push(self.data[cc]); d.extend_from_slice(&o.data[cc * r2..(cc + 1) * r2]); }
            return Self::from_vec_dtype(dt, &[1 + r2, c], d);
        }
        if self.shape.len() == 2 && o.shape.len() == 1 {
            let (r1, c) = (self.shape[0], self.shape[1]); if c != o.shape[0] { return Err(shape_err(format!("vcat shape mismatch {:?} {:?}", self.shape, o.shape))); }
            let mut d = Vec::with_capacity((r1 + 1) * c);
            for cc in 0..c { d.extend_from_slice(&self.data[cc * r1..(cc + 1) * r1]); d.push(o.data[cc]); }
            return Self::from_vec_dtype(dt, &[r1 + 1, c], d);
        }
        if self.shape.len() != 2 || o.shape.len() != 2 || self.shape[1] != o.shape[1] {
            return Err(shape_err(format!("vcat shape mismatch {:?} {:?}", self.shape, o.shape)));
        }
        let (r1, c) = (self.shape[0], self.shape[1]); let r2 = o.shape[0];
        let mut d = Vec::with_capacity((r1 + r2) * c);
        for cc in 0..c { d.extend_from_slice(&self.data[cc * r1..(cc + 1) * r1]); d.extend_from_slice(&o.data[cc * r2..(cc + 1) * r2]); }
        Self::from_vec_dtype(dt, &[r1 + r2, c], d)
    }
    pub fn matmul(&self, o: &MdArray) -> MResult<MdArray> {
        if self.shape.len() != 2 || o.shape.len() != 2 { return Err(shape_err("matmul needs 2-D")); }
        let (r, k) = (self.shape[0], self.shape[1]); let (k2, c) = (o.shape[0], o.shape[1]);
        if k != k2 { return Err(shape_err(format!("matmul inner {} != {}", k, k2))); }
        let mut out = vec![0.0; r * c];
        for cc in 0..c { for rr in 0..r { let mut s = 0.0; for p in 0..k { s += self.data[p * r + rr] * o.data[cc * k + p]; } out[cc * r + rr] = s; } }
        Self::from_vec_dtype(DType::promote(self.dtype, o.dtype), &[r, c], out)
    }
    pub fn diff(&self) -> MResult<MdArray> {
        if self.numel() < 2 { return Self::from_vec_dtype(self.dtype, &[0], vec![]); }
        if self.shape.len() == 1 {
            let n = self.shape[0]; let mut d = Vec::with_capacity(n - 1);
            for i in 0..n - 1 { d.push(self.data[i + 1] - self.data[i]); }
            return Self::from_vec_dtype(self.dtype, &[n - 1], d);
        }
        let (r, c) = (self.shape[0], self.shape[1]);
        if r > 1 {
            let mut d = Vec::with_capacity((r - 1) * c);
            for cc in 0..c { for rr in 0..r - 1 { d.push(self.data[cc * r + rr + 1] - self.data[cc * r + rr]); } }
            Self::from_vec_dtype(self.dtype, &[r - 1, c], d)
        } else {
            let mut d = Vec::with_capacity(c - 1);
            for cc in 0..c - 1 { d.push(self.data[cc + 1] - self.data[cc]); }
            Self::from_vec_dtype(self.dtype, &[1, c - 1], d)
        }
    }
    pub fn range(lo: f64, hi: f64) -> MResult<MdArray> {
        if lo.fract() != 0.0 || hi.fract() != 0.0 { return Err(MatlabError::TypeError("range endpoints must be integer literals in MVP".into())); }
        if hi < lo { return Ok(MdArray::from_vec(&[0], vec![])?); }
        let n = (hi - lo + 1.0) as usize; let d: Vec<f64> = (0..n).map(|i| lo + i as f64).collect();
        Self::from_vec(&[n], d)
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    fn v(x: &[f64]) -> MdArray { MdArray::from_vec(&[x.len()], x.to_vec()).unwrap() }
    fn m(r: usize, c: usize, d: &[f64]) -> MdArray { MdArray::from_vec(&[r, c], d.to_vec()).unwrap() }
    #[test] fn col_major_index_1based_end() {
        let a = m(2, 3, &[1.0, 2.0, 3.0, 4.0, 5.0, 6.0]);
        assert_eq!(a.get1(&[1, 1]).unwrap().scalar_value().unwrap(), 1.0);
        assert_eq!(a.get1(&[2, 3]).unwrap().scalar_value().unwrap(), 6.0);
        assert_eq!(a.get_linear1(3).unwrap().scalar_value().unwrap(), 3.0);
        assert_eq!(a.slice_linear(5, 6).unwrap().values(), &[5.0, 6.0]);
        assert!(a.get1(&[3, 1]).is_err());
    }
    #[test] fn oob_is_error_not_ub() {
        let a = v(&[1.0, 2.0]); assert!(matches!(a.get_linear1(3), Err(MatlabError::IndexOutOfBounds(_))));
        assert!(matches!(a.slice_linear(0, 1), Err(MatlabError::IndexOutOfBounds(_))));
        assert!(matches!(a.get_linear_i64(-1), Err(MatlabError::IndexOutOfBounds(_))));
    }
    #[test] fn broadcast_scalar_and_shape_error() {
        let a = m(2, 3, &[1., 2., 3., 4., 5., 6.]);
        let b = a.add(&MdArray::scalar(10.0)).unwrap();
        assert_eq!(b.shape(), &[2, 3]); assert_eq!(b.values(), &[11., 12., 13., 14., 15., 16.]);
        assert!(matches!(MdArray::scalar(1.0).add(&v(&[1., 2., 3.])).unwrap().shape(), &[3]));
    }
    #[test] fn nonbroadcast_rejected() {
        let a = v(&[1., 2., 3.]); let b = v(&[1., 2.]);
        assert!(matches!(a.add(&b), Err(MatlabError::ShapeMismatch(_))));
    }
    #[test] fn nan_inf_negative_zero_semantics() {
        let a = v(&[f64::NAN, f64::INFINITY, -0.0]);
        let eq = a.eq(&a).unwrap(); assert_eq!(eq.values()[0], 0.0); assert_eq!(eq.values()[1], 1.0);
        assert!(a.div(&MdArray::scalar(0.0)).unwrap().values()[0].is_nan());
        assert!(a.values()[2].is_sign_negative() || a.values()[2] == 0.0);
    }
    #[test] fn cow_alias_isolation() {
        let a = m(2, 2, &[1., 2., 3., 4.]); let alias = a.clone(); let mut b = a.clone();
        b.set_linear1(1, 9.0).unwrap();
        assert_eq!(b.values(), &[9., 2., 3., 4.]); assert_eq!(alias.values(), &[1., 2., 3., 4.]); assert_eq!(a.values(), &[1., 2., 3., 4.]);
    }
    #[test] fn dtype_promote_f32_f64_i64() {
        let f32a = MdArray::scalar_dtype(DType::F32, 1.5); let f64a = MdArray::scalar(2.25);
        let r = f32a.add(&f64a).unwrap(); assert_eq!(r.dtype(), DType::F64); assert_eq!(r.scalar_value().unwrap(), 3.75);
        let i = MdArray::scalar_dtype(DType::I64, 7.0).add(&MdArray::scalar(0.5)).unwrap();
        assert_eq!(i.dtype(), DType::F64); assert_eq!(i.scalar_value().unwrap(), 7.5);
        let j = MdArray::scalar(2.9).cast(DType::I64); assert_eq!(j.scalar_value().unwrap(), 2.0);
        assert_eq!(MdArray::scalar_dtype(DType::F32, 0.1).dtype(), DType::F32);
    }
    #[test] fn vcat_mixes_row_vector_and_matrix() {
        let r1=MdArray::from_vec(&[2],vec![97.0,98.0]).unwrap(); let r2=MdArray::from_vec(&[2],vec![99.0,100.0]).unwrap(); let r3=MdArray::from_vec(&[2],vec![101.0,102.0]).unwrap();
        let two=r1.vcat(&r2).unwrap(); assert_eq!(two.shape(),&[2,2]); assert_eq!(two.values(),&[97.0,99.0,98.0,100.0]);
        let three=two.vcat(&r3).unwrap(); assert_eq!(three.shape(),&[3,2]); assert_eq!(three.values(),&[97.0,99.0,101.0,98.0,100.0,102.0]);
        let wide=MdArray::from_vec(&[2,3],vec![0.0;6]).unwrap(); let rev=r1.vcat(&wide).unwrap_err(); assert!(matches!(rev, MatlabError::ShapeMismatch(_)));
    }
    #[test] fn transpose_flatten_hcat_vcat() {
        let a = m(2, 3, &[1., 2., 3., 4., 5., 6.]);
        assert_eq!(a.flatten().values(), &[1., 2., 3., 4., 5., 6.]);
        let t = a.transpose().unwrap(); assert_eq!(t.shape(), &[3, 2]); assert_eq!(t.values(), &[1., 3., 5., 2., 4., 6.]);
        let h = m(1, 2, &[1., 2.]).hcat(&m(1, 3, &[3., 4., 5.])).unwrap();
        assert_eq!(h.shape(), &[1, 5]); assert_eq!(h.values(), &[1., 2., 3., 4., 5.]);
        let c = m(1, 2, &[1., 2.]).vcat(&m(1, 2, &[3., 4.])).unwrap();
        assert_eq!(c.shape(), &[2, 2]); assert_eq!(c.values(), &[1., 3., 2., 4.]);
    }
    #[test] fn matmul_and_diff() {
        let a = m(2, 3, &[1., 2., 3., 4., 5., 6.]); let b = m(3, 2, &[1., 2., 3., 4., 5., 6.]);
        let p = a.matmul(&b).unwrap(); assert_eq!(p.shape(), &[2, 2]); assert_eq!(p.values(), &[22., 28., 49., 64.]);
        assert!(matches!(a.matmul(&a), Err(MatlabError::ShapeMismatch(_))));
        assert_eq!(v(&[1., 4., 9., 16.]).diff().unwrap().values(), &[3., 5., 7.]);
        assert_eq!(MdArray::scalar(5.0).diff().unwrap().numel(), 0);
    }
    #[test] fn reductions_size() {
        let a = m(2, 3, &[1., 2., 3., 4., 5., 6.]);
        assert_eq!(a.sum_auto().shape(), &[1, 3]); assert_eq!(a.sum_auto().values(), &[3., 7., 11.]);
        assert_eq!(a.sum_dim2().unwrap().shape(), &[2, 1]); assert_eq!(a.sum_dim2().unwrap().values(), &[9., 12.]);
        assert_eq!(a.size_dim(1).unwrap().scalar_value().unwrap(), 2.0);
        assert_eq!(a.size_dim(2).unwrap().scalar_value().unwrap(), 3.0);
        assert_eq!(a.size_all().values(), &[2., 3.]);
        assert_eq!(v(&[1., 2., 3.]).sum_auto().values(), &[6.0]);
        assert_eq!(a.any_all().values(), &[1.0]); assert_eq!(a.is_vector_scalar().values(), &[0.0]);
    }
    #[test] fn field_and_logic_ops() {
        let a = m(2, 2, &[0., 1., 2., 0.]); let b = m(2, 2, &[1., 0., 3., 0.]);
        assert_eq!(a.and(&b).unwrap().values(), &[0., 0., 1., 0.]);
        assert_eq!(a.or(&b).unwrap().values(), &[1., 1., 1., 0.]);
        assert_eq!(a.gt(&b).unwrap().values(), &[0., 1., 0., 0.]);
        assert_eq!(MdArray::scalar(2.0).pow(&MdArray::scalar(10.0)).unwrap().scalar_value().unwrap(), 1024.0);
    }
    #[test] fn empty_arrays_and_range() {
        let e = MdArray::from_vec(&[0], vec![]).unwrap(); assert!(e.is_empty_scalar().values()[0] == 1.0); assert_eq!(e.numel(), 0);
        assert_eq!(MdArray::range(1.0, 4.0).unwrap().values(), &[1., 2., 3., 4.]);
        assert!(MdArray::range(1.5, 4.0).is_err());
    }
    #[test] fn runtime_policy_strict_default_and_version() {
        let p = RuntimePolicy::default();
        assert!(p.strict && p.index_checked() && !p.trace_enabled() && p.dtype_promote);
        assert_eq!(runtime_version(), "matlabc-rt 0.1.0");
    }
    #[test] fn shape_assert_reports_mismatch() {
        let a = v(&[1., 2., 3.]); assert!(a.assert_shape(&[3]).is_ok());
        assert!(matches!(a.assert_shape(&[2, 2]), Err(MatlabError::ShapeMismatch(_))));
    }
}

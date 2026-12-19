// generated from MIR; corpus_fp=8a1289387318441d; source=flit_scale
use matlabc_rt::{MdArray, MResult};

pub fn flit_scale(a: MdArray) -> MResult<MdArray> {
    a.assert_shape(&[3])?;
    let mut y = MdArray::scalar(0.0);
    let mut b = MdArray::scalar(0.02);
    y = a.mul(&b)?;
    y.assert_shape(&[3])?;
    Ok(y)
}

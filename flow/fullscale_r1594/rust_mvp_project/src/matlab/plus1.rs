// generated from MIR; corpus_fp=8a1289387318441d; source=plus1
use matlabc_rt::{MdArray, MResult};

pub fn plus1(x: MdArray) -> MResult<MdArray> {
    x.assert_shape(&[3])?;
    let mut y = MdArray::scalar(0.0);
    let mut a = x.abs()?;
    let mut m2c_k1 = MdArray::scalar(1.0);
    y = a.add(&m2c_k1)?;
    y.assert_shape(&[3])?;
    Ok(y)
}

// generated from MIR; corpus_fp=8a1289387318441d; source=rootabs
use matlabc_rt::{MdArray, MResult};

pub fn rootabs(x: MdArray) -> MResult<MdArray> {
    x.assert_shape(&[3])?;
    let mut y = MdArray::scalar(0.0);
    y = x.sqrt()?;
    y.assert_shape(&[3])?;
    Ok(y)
}

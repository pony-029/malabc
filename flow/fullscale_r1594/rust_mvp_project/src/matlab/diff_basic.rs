// generated from MIR; corpus_fp=8a1289387318441d; source=diff_basic
use matlabc_rt::{MdArray, MResult};

pub fn diff_basic(x: MdArray) -> MResult<MdArray> {
    x.assert_shape(&[4])?;
    let mut y = MdArray::scalar(0.0);
    y = x.diff()?;
    y.assert_shape(&[3])?;
    Ok(y)
}

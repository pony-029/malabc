// generated from MIR; corpus_fp=8a1289387318441d; source=flatit
use matlabc_rt::{MdArray, MResult};

pub fn flatit(A: MdArray) -> MResult<MdArray> {
    A.assert_shape(&[2, 2])?;
    let mut y = MdArray::scalar(0.0);
    y = A.flatten();
    y.assert_shape(&[4])?;
    Ok(y)
}

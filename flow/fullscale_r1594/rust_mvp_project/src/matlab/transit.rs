// generated from MIR; corpus_fp=8a1289387318441d; source=transit
use matlabc_rt::{MdArray, MResult};

pub fn transit(A: MdArray) -> MResult<MdArray> {
    A.assert_shape(&[2, 3])?;
    let mut y = MdArray::scalar(0.0);
    y = A.transpose()?;
    y.assert_shape(&[3, 2])?;
    Ok(y)
}

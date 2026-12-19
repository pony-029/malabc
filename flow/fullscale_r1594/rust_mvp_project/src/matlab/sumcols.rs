// generated from MIR; corpus_fp=8a1289387318441d; source=sumcols
use matlabc_rt::{MdArray, MResult};

pub fn sumcols(A: MdArray) -> MResult<MdArray> {
    A.assert_shape(&[2, 3])?;
    let mut y = MdArray::scalar(0.0);
    y = A.sum_auto();
    y.assert_shape(&[1, 3])?;
    Ok(y)
}

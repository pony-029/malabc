// generated from MIR; corpus_fp=8a1289387318441d; source=sum_by_row
use matlabc_rt::{MdArray, MResult};

pub fn sum_by_row(A: MdArray) -> MResult<MdArray> {
    A.assert_shape(&[2, 3])?;
    let mut y = MdArray::scalar(0.0);
    y = A.sum_dim2()?;
    y.assert_shape(&[2, 1])?;
    Ok(y)
}

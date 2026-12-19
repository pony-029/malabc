// generated from MIR; corpus_fp=8a1289387318441d; source=copyarr
use matlabc_rt::{MdArray, MResult};

pub fn copyarr(A: MdArray) -> MResult<MdArray> {
    A.assert_shape(&[3])?;
    let mut y = MdArray::scalar(0.0);
    y = A.clone();
    y.assert_shape(&[3])?;
    Ok(y)
}

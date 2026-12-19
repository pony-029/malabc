// generated from MIR; corpus_fp=8a1289387318441d; source=emptychk
use matlabc_rt::{MdArray, MResult};

pub fn emptychk(x: MdArray) -> MResult<MdArray> {
    x.assert_shape(&[3])?;
    let mut y = MdArray::scalar(0.0);
    let mut A = MdArray::filled(&[0], 0.0);
    let mut __c1 = A.is_empty_scalar();
    if __c1.scalar_value()? != 0.0 {
        y = MdArray::scalar(1.0);
    } else {
        y = MdArray::scalar(0.0);
    }
    y.assert_shape(&[1])?;
    Ok(y)
}

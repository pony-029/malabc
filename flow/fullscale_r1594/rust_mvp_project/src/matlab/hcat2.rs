// generated from MIR; corpus_fp=8a1289387318441d; source=hcat2
use matlabc_rt::{MdArray, MResult};

pub fn hcat2(a: MdArray, b: MdArray) -> MResult<MdArray> {
    a.assert_shape(&[2, 2])?;
    b.assert_shape(&[2, 3])?;
    let mut y = MdArray::scalar(0.0);
    y = a.hcat(&b)?;
    y.assert_shape(&[2, 5])?;
    Ok(y)
}

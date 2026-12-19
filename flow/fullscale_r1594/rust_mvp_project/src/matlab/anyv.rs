// generated from MIR; corpus_fp=8a1289387318441d; source=anyv
use matlabc_rt::{MdArray, MResult};

pub fn anyv(x: MdArray) -> MResult<MdArray> {
    x.assert_shape(&[4])?;
    let mut y = MdArray::scalar(0.0);
    y = x.any_all();
    y.assert_shape(&[1])?;
    Ok(y)
}

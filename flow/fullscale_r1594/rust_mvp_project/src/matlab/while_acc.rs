// generated from MIR; corpus_fp=8a1289387318441d; source=while_acc
use matlabc_rt::{MdArray, MResult};

pub fn while_acc(x: MdArray) -> MResult<MdArray> {
    x.assert_shape(&[4])?;
    let mut y = MdArray::scalar(0.0);
    y = MdArray::scalar(0.0);
    let mut i: i64 = 0;
    i = 1;
    while i <= 4 {
        let mut __h1 = x.get_linear_i64(i)?;
        y = y.add(&__h1)?;
        i = i + 1;
    }
    y.assert_shape(&[1])?;
    Ok(y)
}

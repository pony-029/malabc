// generated from MIR; corpus_fp=8a1289387318441d; source=pred_vector
use matlabc_rt::{MdArray, MResult};

pub fn pred_vector(a: MdArray) -> MResult<MdArray> {
    a.assert_shape(&[3])?;
    let mut y = MdArray::scalar(0.0);
    let mut m2c_p1 = a.size_dim(1 as usize)?;
    let mut m2c_p2 = a.size_dim(2 as usize)?;
    let mut m2c_k3 = MdArray::scalar(1.0);
    let mut m2c_q4 = m2c_p1.eq(&m2c_k3)?;
    let mut m2c_q5 = m2c_p2.eq(&m2c_k3)?;
    y = m2c_q4.or(&m2c_q5)?;
    y.assert_shape(&[1])?;
    Ok(y)
}

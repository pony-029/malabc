use matlabc_rt::{MdArray, MResult};

fn main() -> MResult<()> {
    { let out = matlabc_generated::matlab::plus1::plus1(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?; println!("plus1: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::sumcols::sumcols(MdArray::from_vec(&[2, 3], vec![1.0, 4.0, 2.0, 5.0, 3.0, 6.0])?)?; println!("sumcols: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::transit::transit(MdArray::from_vec(&[2, 3], vec![1.0, 4.0, 2.0, 5.0, 3.0, 6.0])?)?; println!("transit: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::sum_by_row::sum_by_row(MdArray::from_vec(&[2, 3], vec![1.0, 4.0, 2.0, 5.0, 3.0, 6.0])?)?; println!("sum_by_row: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::emptychk::emptychk(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?; println!("emptychk: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::copyarr::copyarr(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?; println!("copyarr: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::hcat2::hcat2(MdArray::from_vec(&[2, 2], vec![1.0, 3.0, 2.0, 4.0])?, MdArray::from_vec(&[2, 3], vec![1.0, 4.0, 2.0, 5.0, 3.0, 6.0])?)?; println!("hcat2: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::flit_scale::flit_scale(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?; println!("flit_scale: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::diff_basic::diff_basic(MdArray::from_vec(&[4], vec![1.0, 2.0, 3.0, 4.0])?)?; println!("diff_basic: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::rootabs::rootabs(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?; println!("rootabs: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::anyv::anyv(MdArray::from_vec(&[4], vec![1.0, 2.0, 3.0, 4.0])?)?; println!("anyv: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::for_acc::for_acc(MdArray::from_vec(&[4], vec![1.0, 2.0, 3.0, 4.0])?)?; println!("for_acc: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::while_acc::while_acc(MdArray::from_vec(&[4], vec![1.0, 2.0, 3.0, 4.0])?)?; println!("while_acc: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::pred_vector::pred_vector(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?; println!("pred_vector: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    { let out = matlabc_generated::matlab::flatit::flatit(MdArray::from_vec(&[2, 2], vec![1.0, 3.0, 2.0, 4.0])?)?; println!("flatit: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }
    Ok(())
}

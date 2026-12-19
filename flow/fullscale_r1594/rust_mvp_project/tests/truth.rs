use matlabc_rt::{MdArray, MResult};

#[test]
fn truth_plus1() -> MResult<()> {
    let out = matlabc_generated::matlab::plus1::plus1(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?;
    let exp: Vec<f64> = vec![2.0, 3.0, 4.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_sumcols() -> MResult<()> {
    let out = matlabc_generated::matlab::sumcols::sumcols(MdArray::from_vec(&[2, 3], vec![1.0, 4.0, 2.0, 5.0, 3.0, 6.0])?)?;
    let exp: Vec<f64> = vec![5.0, 7.0, 9.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_transit() -> MResult<()> {
    let out = matlabc_generated::matlab::transit::transit(MdArray::from_vec(&[2, 3], vec![1.0, 4.0, 2.0, 5.0, 3.0, 6.0])?)?;
    let exp: Vec<f64> = vec![1.0, 2.0, 3.0, 4.0, 5.0, 6.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_sum_by_row() -> MResult<()> {
    let out = matlabc_generated::matlab::sum_by_row::sum_by_row(MdArray::from_vec(&[2, 3], vec![1.0, 4.0, 2.0, 5.0, 3.0, 6.0])?)?;
    let exp: Vec<f64> = vec![6.0, 15.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_emptychk() -> MResult<()> {
    let out = matlabc_generated::matlab::emptychk::emptychk(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?;
    let exp: Vec<f64> = vec![1.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_copyarr() -> MResult<()> {
    let out = matlabc_generated::matlab::copyarr::copyarr(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?;
    let exp: Vec<f64> = vec![1.0, 2.0, 3.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_hcat2() -> MResult<()> {
    let out = matlabc_generated::matlab::hcat2::hcat2(MdArray::from_vec(&[2, 2], vec![1.0, 3.0, 2.0, 4.0])?, MdArray::from_vec(&[2, 3], vec![1.0, 4.0, 2.0, 5.0, 3.0, 6.0])?)?;
    let exp: Vec<f64> = vec![1.0, 3.0, 2.0, 4.0, 1.0, 4.0, 2.0, 5.0, 3.0, 6.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_flit_scale() -> MResult<()> {
    let out = matlabc_generated::matlab::flit_scale::flit_scale(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?;
    let exp: Vec<f64> = vec![0.02, 0.04, 0.06];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_diff_basic() -> MResult<()> {
    let out = matlabc_generated::matlab::diff_basic::diff_basic(MdArray::from_vec(&[4], vec![1.0, 2.0, 3.0, 4.0])?)?;
    let exp: Vec<f64> = vec![1.0, 1.0, 1.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_rootabs() -> MResult<()> {
    let out = matlabc_generated::matlab::rootabs::rootabs(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?;
    let exp: Vec<f64> = vec![1.0, 1.4142135623730951, 1.7320508075688772];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_anyv() -> MResult<()> {
    let out = matlabc_generated::matlab::anyv::anyv(MdArray::from_vec(&[4], vec![1.0, 2.0, 3.0, 4.0])?)?;
    let exp: Vec<f64> = vec![1.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_for_acc() -> MResult<()> {
    let out = matlabc_generated::matlab::for_acc::for_acc(MdArray::from_vec(&[4], vec![1.0, 2.0, 3.0, 4.0])?)?;
    let exp: Vec<f64> = vec![10.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_while_acc() -> MResult<()> {
    let out = matlabc_generated::matlab::while_acc::while_acc(MdArray::from_vec(&[4], vec![1.0, 2.0, 3.0, 4.0])?)?;
    let exp: Vec<f64> = vec![10.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_pred_vector() -> MResult<()> {
    let out = matlabc_generated::matlab::pred_vector::pred_vector(MdArray::from_vec(&[3], vec![1.0, 2.0, 3.0])?)?;
    let exp: Vec<f64> = vec![1.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

#[test]
fn truth_flatit() -> MResult<()> {
    let out = matlabc_generated::matlab::flatit::flatit(MdArray::from_vec(&[2, 2], vec![1.0, 3.0, 2.0, 4.0])?)?;
    let exp: Vec<f64> = vec![1.0, 3.0, 2.0, 4.0];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=8a1289387318441d len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=8a1289387318441d idx {}: {} != {}", i, a, b);
    }
    Ok(())
}

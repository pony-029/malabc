// generated from workspace contract; do not edit
#![allow(dead_code)]
pub const PILOT_SUM_BY_ROW_ITCM_BUDGET_BYTES: usize = 0;
pub const PILOT_SUM_BY_ROW_DTCM_BUDGET_BYTES: usize = 256;
pub const PILOT_SUM_BY_ROW_DDR_BUDGET_BYTES: usize = 0;
pub const PILOT_SUM_BY_ROW_STACK_LIMIT_BYTES: usize = 2048;
pub const PILOT_SUM_BY_ROW_STACK_PEAK_BYTES: usize = 1024;
pub const PILOT_SUM_BY_ROW_HEAP_BYTES: usize = 0;
const _: () = assert!(PILOT_SUM_BY_ROW_STACK_PEAK_BYTES <= PILOT_SUM_BY_ROW_STACK_LIMIT_BYTES);
const _: () = assert!(PILOT_SUM_BY_ROW_HEAP_BYTES == 0);

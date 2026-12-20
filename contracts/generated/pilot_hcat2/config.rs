// generated from workspace contract; do not edit
#![allow(dead_code)]
pub const PILOT_HCAT2_TCM_BUDGET_BYTES: usize = 512;
pub const PILOT_HCAT2_DDR_BUDGET_BYTES: usize = 0;
pub const PILOT_HCAT2_STACK_LIMIT_BYTES: usize = 1024;
pub const PILOT_HCAT2_STACK_PEAK_BYTES: usize = 512;
pub const PILOT_HCAT2_HEAP_BYTES: usize = 0;
const _: () = assert!(PILOT_HCAT2_STACK_PEAK_BYTES <= PILOT_HCAT2_STACK_LIMIT_BYTES);
const _: () = assert!(PILOT_HCAT2_HEAP_BYTES == 0);

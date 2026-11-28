/* demo —— 由 m2c 生成，勿手改 */
#include "demo.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：moving_avg */
/* @m2c source_sha256:06bd03ff56fef8ae48bffdba9f2495f16ead3fb1bf83f1f9c716c9dbc8f75f3a */
/* @m2c arg-shape x 6 */
/* @m2c ret-shape y 6 */
mlc_status m2c_moving_avg(mlc_array x, int64_t w, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){6}) != MLC_OK) { return MLC_ERR; }
    mlc_array n = {0};
    if (mlc_array_init(&n, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array lo = {0};
    if (mlc_array_init(&lo, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __t1 = {0};
    if (mlc_array_init(&__t1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array s = {0};
    if (mlc_array_init(&s, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:12 */
    ((double *)lo.data)[0] = 1;
    /* @m2c src:14 */
    ((double *)s.data)[0] = 0;
    mlc_array k = {0};
    /* @m2c src:7 */
    st = mlc_op_length(&x, &n);
    if (st != MLC_OK) { return st; }
    /* @m2c src:8 */
    st = mlc_op_copy(&x, y);
    if (st != MLC_OK) { return st; }
    /* @m2c src:9 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)n.data)[0]); ++i) {
        /* @m2c src:10 */
        mlc_array __s0_10;
        if (mlc_array_init(&__s0_10, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
        ((double *)__s0_10.data)[0] = (double)i;
        mlc_array __s1_10;
        if (mlc_array_init(&__s1_10, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
        ((double *)__s1_10.data)[0] = (double)w;
        st = mlc_op_sub(&__s0_10, &__s1_10, &lo);
        if (st != MLC_OK) { return st; }
        /* @m2c src:11 */
        if (((const double *)lo.data)[0] < 1) {
        }
        /* @m2c src:15 */
        st = mlc_op_copy(&lo, &k);
        if (st != MLC_OK) { return st; }
        /* @m2c src:16 */
        /* TODO(while): 条件只支持标量与整数/标量比较 */
        return MLC_UNIMPLEMENTED;
    }
}


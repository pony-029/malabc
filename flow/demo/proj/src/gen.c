/* demo —— 由 m2c 生成，勿手改 */
#include "demo.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：moving_avg */
/* @m2c hotspot: true, heat_score: 39, kind: while_nest, hot_threshold: 30 */
/* @m2c source_sha256:06bd03ff56fef8ae48bffdba9f2495f16ead3fb1bf83f1f9c716c9dbc8f75f3a */
/* @m2c arg-shape x 6 */
/* @m2c ret-shape y 6 */
__attribute__((hot)) mlc_status m2c_moving_avg(mlc_array x, int64_t w, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){6}) != MLC_OK) { return MLC_ERR; }
    mlc_array n = {0};
    if (mlc_array_init(&n, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array lo = {0};
    if (mlc_array_init(&lo, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array k = {0};
    if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __t1 = {0};
    if (mlc_array_init(&__t1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array s = {0};
    if (mlc_array_init(&s, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e4 = {0};
    if (mlc_array_init(&__e4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e3 = {0};
    if (mlc_array_init(&__e3, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __v2 = {0};
    if (mlc_array_init(&__v2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 1;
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
            /* @m2c src:12 */
            ((double *)lo.data)[0] = 1;
        }
        /* @m2c src:14 */
        ((double *)s.data)[0] = 0;
        /* @m2c src:15 */
        st = mlc_op_copy(&lo, &k);
        if (st != MLC_OK) { return st; }
        /* @m2c src:16 */
        {
            int64_t __m2c_iter = 0;
            while (((const double *)k.data)[0] <= i) {
                if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
                /* @m2c src:17 */
                st = mlc_op_index(&x, (int64_t)((const double *)k.data)[0], &__t1);
                if (st != MLC_OK) { return st; }
                /* @m2c src:17 */
                st = mlc_op_add(&s, &__t1, &s);
                if (st != MLC_OK) { return st; }
                /* @m2c src:18 */
                ((double *)k.data)[0] = (int64_t)((double *)k.data)[0] + 1;
            }
        }
        /* @m2c src:20 */
        mlc_array __s0_20;
        if (mlc_array_init(&__s0_20, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
        ((double *)__s0_20.data)[0] = (double)i;
        st = mlc_op_sub(&__s0_20, &lo, &__e4);
        if (st != MLC_OK) { return st; }
        st = mlc_op_add(&__e4, &m2c_k5, &__e3);
        if (st != MLC_OK) { return st; }
        st = mlc_op_div(&s, &__e3, &__v2);
        if (st != MLC_OK) { return st; }
        st = mlc_op_setidx(y, &__v2, i);
        if (st != MLC_OK) { return st; }
    }
    mlc_array_free(&n);
    mlc_array_free(&lo);
    mlc_array_free(&k);
    mlc_array_free(&__t1);
    mlc_array_free(&s);
    mlc_array_free(&__e4);
    mlc_array_free(&__e3);
    mlc_array_free(&__v2);
    mlc_array_free(&m2c_k5);
    return st;
}


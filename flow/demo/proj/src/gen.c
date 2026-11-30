/* demo —— 由 m2c 生成，勿手改 */
#include "demo.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：relu */
/* @m2c hotspot: true, heat_score: 20, kind: for, hot_threshold: 30 */
/* @m2c source_sha256:5a8865a7229581bae7aab9dfe029320d97680448c9be4ce01a097dae5476b100 */
/* @m2c arg-shape x 6 */
/* @m2c ret-shape y 6 */
mlc_status m2c_relu(mlc_array x, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){6}) != MLC_OK) { return MLC_ERR; }
    mlc_array __t1 = {0};
    if (mlc_array_init(&__t1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:9 */
    mlc_array m2c_k2;
    if (mlc_array_init(&m2c_k2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k2.data)[0] = 0;
    /* @m2c src:6 */
    st = mlc_op_copy(&x, y);
    if (st != MLC_OK) { return st; }
    /* @m2c src:7 */
    for (int64_t i = 1; i <= 6; ++i) {
        /* @m2c src:8 */
        st = mlc_op_index(&x, i, &__t1);
        if (st != MLC_OK) { return st; }
        if (((const double *)__t1.data)[0] < 0) {
            st = mlc_op_setidx(y, &m2c_k2, i);
            if (st != MLC_OK) { return st; }
        }
    }
    mlc_array_free(&__t1);
    mlc_array_free(&m2c_k2);
    return st;
}


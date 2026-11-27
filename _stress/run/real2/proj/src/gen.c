/* real2 —— 由 m2c 生成，勿手改 */
#include "real2.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：while_acc */
/* @m2c source_sha256:7ee6f6e023390824d5f6c019e32e31778e8bf105fd3b159e05cc8e245afadbb2 */
/* @m2c arg-shape x 4 */
/* @m2c ret-shape y 1 */
mlc_status m2c_while_acc(mlc_array x, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1 = {0};
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    ((double *)y->data)[0] = 0;
    int64_t i = 0;
    /* @m2c src:6 */
    i = 1;
    /* @m2c src:7 */
    {
        int64_t __m2c_iter = 0;
        while (i <= 4) {
            if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
            /* @m2c src:8 */
            st = mlc_op_index(&x, i, &__h1);
            if (st != MLC_OK) { return st; }
            /* @m2c src:8 */
            st = mlc_op_add(y, &__h1, y);
            if (st != MLC_OK) { return st; }
            /* @m2c src:9 */
            i = i + 1;
        }
    }
    mlc_array_free(&__h1);
    return st;
}


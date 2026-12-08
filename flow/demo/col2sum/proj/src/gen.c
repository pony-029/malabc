/* demo —— 由 m2c 生成，勿手改 */
#include "demo.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：col2sum */
/* @m2c hotspot: true, heat_score: 3, kind: flat, hot_threshold: 30 */
/* @m2c source_sha256:b7cf4bef575f643212281a5cb05c1e9492cadd89841e2ee3bbdd02c8cc13ff6e */
/* @m2c arg-shape A 3,2 */
/* @m2c ret-shape y 1 */
mlc_status m2c_col2sum(mlc_array A, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __f1 = {0};
    if (mlc_array_init(&__f1, MLC_F64, 1, (int64_t[]){6}) != MLC_OK) { return MLC_ERR; }
    mlc_array __c2 = {0};
    if (mlc_array_init(&__c2, MLC_F64, 1, (int64_t[]){3}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_flatten(&A, &__f1);
    if (st != MLC_OK) { return st; }
    st = mlc_op_slice(&__f1, 4, 6, &__c2);
    if (st != MLC_OK) { return st; }
    st = mlc_op_sum(&__c2, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__f1);
    mlc_array_free(&__c2);
    return st;
}


/* b00008 —— 由 m2c 生成，勿手改 */
#include "b00008.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3302 */
/* @m2c source_sha256:712a934e74daa0c20b960b0f212c43eb911e5addc5401961092430ba5e9c89cb */
mlc_status m2c_f3302(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    int64_t i = 0;
    /* @m2c src:3 */
    i = 1;
    /* @m2c src:4 */
    {
        int64_t __m2c_iter = 0;
        while (i <= ((const double *)k.data)[0]) {
            if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
            /* @m2c src:5 */
            mlc_array __s1_5;
            if (mlc_array_init(&__s1_5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
            ((double *)__s1_5.data)[0] = (double)i;
            st = mlc_op_add(y, &__s1_5, y);
            if (st != MLC_OK) { return st; }
            /* @m2c src:6 */
            i = i + 1;
        }
    }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3303 */
/* @m2c source_sha256:adb95ad5f069e46d73fa1ad8341caddf306e5d7f584ae4f53dff40ba6c983af0 */
mlc_status m2c_f3303(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3304 */
/* @m2c source_sha256:fce0691c5e6b152a57d0c47efe81773b77a41bf53b0de30f40088d1abba7f912 */
mlc_status m2c_f3304(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3305 */
/* @m2c source_sha256:5eb73fa02c238742704ab8664c5ca40bb558d572ca38b46f38c70eef391507f8 */
mlc_status m2c_f3305(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3306 */
/* @m2c source_sha256:cf9daa72c261f5a0454e0e055535ae47cdd65a23ad7648e072019d599250303c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3306(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3307 */
/* @m2c source_sha256:2c9eb2e082436d223259e17b74715a41701e108b110327cc478f04a16b15427b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3307(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3308 */
/* @m2c source_sha256:a125d02c1f6e2ecc892b44496df61453f4503e8ad4f0c269363320f816c3031d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3308(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3309 */
/* @m2c source_sha256:fbc6edf9a6e043946a42c1738efd3ad7f6c05a2e85d87ab9cc2b55a0aa4c9221 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3309(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3310 */
/* @m2c source_sha256:03140bcb7d61e6bf0dec6927d485ca06e5258f5fd84c2958c42c718d9e3781bf */
mlc_status m2c_f3310(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3311 */
/* @m2c source_sha256:20772994397b517ee23daafe1ce4df8a3b09ac82282c2410c70506038a521c36 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3311(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3312 */
/* @m2c source_sha256:4384811e2994c9f8eca9861d0a427d7646da705832b192e7834b3b919778a975 */
mlc_status m2c_f3312(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1;
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)__h1.data)[0] = 1;
    /* @m2c src:2 */
    st = mlc_op_range(&__h1, &k, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3313 */
/* @m2c source_sha256:215776d126b215a292fb458ba5d26256c706fd5d4e0131d5da94de25db064591 */
mlc_status m2c_f3313(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3314 */
/* @m2c source_sha256:f12d67f3e884200b317f6d507a947f8b8ef8cd6e799ebbaa444c1c4456e841aa */
mlc_status m2c_f3314(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3315 */
/* @m2c source_sha256:ec889aca9351b1634eae4165cf9cb6b4d8cf7a1e9982f690d1eab9fe50ad2615 */
mlc_status m2c_f3315(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3316 */
/* @m2c source_sha256:5a94cd2f2a05d3e4be596ea0538a6d7bc6c8f1cd128340c6770a32d3ab5731a8 */
mlc_status m2c_f3316(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3317 */
/* @m2c source_sha256:a5e8ffde19cad5e9dd7a20cc2416c48054a980a0b138fc3da03158f4de7fec5c */
mlc_status m2c_f3317(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3318 */
/* @m2c source_sha256:c7459745936af10d8c830dd74a7decccb7e8cfb6d2d9697ce9e8427604fc44b5 */
mlc_status m2c_f3318(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3319 */
/* @m2c source_sha256:3a0289e04b9ef8fc73f0eca540997681afbb3c7f35f6f4757a1e63d7175e4d84 */
mlc_status m2c_f3319(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3320 */
/* @m2c source_sha256:6df32c94368539b685203045f052e97bf0793feb51a0ffda09ba914993b99d9e */
mlc_status m2c_f3320(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3321 */
/* @m2c source_sha256:e0a6d4d8f2112fe3445256e0069911eeee93eb97f1b4f28a1ca260627dec1001 */
mlc_status m2c_f3321(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3322 */
/* @m2c source_sha256:0399822021638323d264895e5750baf6bfd0edf41a5602a1698ec3e8d2aa7ae8 */
mlc_status m2c_f3322(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3323 */
/* @m2c source_sha256:2a86607bb386aaec23571209042677f1ba5cde29bacd017f396325fecc449ab7 */
mlc_status m2c_f3323(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3324 */
/* @m2c source_sha256:c7fc123462554bfaad54929d0ca529383bf03ae099d3e4cec8821c1d3121eead */
mlc_status m2c_f3324(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3325 */
/* @m2c source_sha256:b383770a6d1a13e474616dda215baa6b8104171b523a7d061562da33fbb19e63 */
mlc_status m2c_f3325(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    mlc_array A;
    if (mlc_array_init(&A, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&A); ++i) { ((double *)A.data)[i] = 0; }
    /* @m2c src:3 */
    mlc_array B;
    if (mlc_array_init(&B, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&B); ++i) { ((double *)B.data)[i] = 0; }
    /* @m2c src:4 */
    st = mlc_op_mul(&A, &B, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&A);
    mlc_array_free(&B);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3328 */
/* @m2c source_sha256:2387f12ce4319730d75a97cec25a6d13eddf79c1b99a0ca51ec5caae21fe7f53 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3328(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3329 */
/* @m2c source_sha256:abd45034309bb07d504ddd22f5f8722c56bcb1a41e51fd8ac638aefefcbb4091 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3329(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e1 = {0};
    if (mlc_array_init(&__e1, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e3 = {0};
    if (mlc_array_init(&__e3, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k2;
    if (mlc_array_init(&m2c_k2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k2.data)[0] = 3;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 3;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 4;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k2, &__e1);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_mul(&__e1, &m2c_k4, &__e3);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_sub(&__e3, &m2c_k5, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__e1);
    mlc_array_free(&__e3);
    mlc_array_free(&m2c_k2);
    mlc_array_free(&m2c_k4);
    mlc_array_free(&m2c_k5);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3330 */
/* @m2c source_sha256:ca25eb0ac102206f411024348db94be2e2cc1062439932408f70e9788853095b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3330(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3331 */
/* @m2c source_sha256:76d960fe5501e8156fb2318e3966589ba621c37589b078dd19d60449562620e4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3331(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 7;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3332 */
/* @m2c source_sha256:52fc277b3e9a524568ed4fac2ce1e473895444cc562fa0808dcfecda3eecbb8a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3332(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3333 */
/* @m2c source_sha256:35c463b5b8182e87d3e2fa69f912e0edf69728952fc03c36f79297c52cf62230 */
mlc_status m2c_f3333(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3334 */
/* @m2c source_sha256:f7bf717427e8e6be043ab5566a355bb900926dee0c64845ce1f0bf346a315a61 */
mlc_status m2c_f3334(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3335 */
/* @m2c source_sha256:c25f19ff301f0940d08c45161fe926f5151bda19d8aedd26b1a9b5a38bb0ff25 */
mlc_status m2c_f3335(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3336 */
/* @m2c source_sha256:9d675ba077d0ece003a1256a8f2cf6925e59f9a7f7658dc84c584ef5c3ab5212 */
mlc_status m2c_f3336(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3337 */
/* @m2c source_sha256:b79b21c70671f51fd296c2b3c142b62be643219499a7ee18db2742b19fdbe0b7 */
mlc_status m2c_f3337(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3338 */
/* @m2c source_sha256:d6eae255dac109dcb8be94f5d4865f0f833313c66b3050ce8d50681d01515656 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3338(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3339 */
/* @m2c source_sha256:1f0ecf417dc4c399b7ad3281766658df453e452b3cabf89cdba7259a4d8fd21f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3339(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3340 */
/* @m2c source_sha256:bf141fc033873df2c94e0713ecb5d5ac563ccb4829ba4b4fbf10b201077a8dd0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3340(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3341 */
/* @m2c source_sha256:aeae253ea90bdee875287485638a3c3b5e3a6b64905491678d7f207a968bb244 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3341(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3342 */
/* @m2c source_sha256:046f72f16006ef0b5e73b19df23c5532919a0fddb635b53f81c92bfd6f9271ba */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3342(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3343 */
/* @m2c source_sha256:b8e671b12c44f063fe4aecfff4c64c4d50a72d4dd62d8e9f07afe7832792bad7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3343(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3344 */
/* @m2c source_sha256:69b26c62196f2b601fd7be8d8e3223034bc63f656f6231c247e3e2cec26d86ee */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3344(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3345 */
/* @m2c source_sha256:a8f387adb43a5cbd4e90545dc1d93c9d398728dd6ea80d21647d4cdc696d6acd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3345(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3346 */
/* @m2c source_sha256:bd0b59dabbd8ea4b74b4674c445a50f1a036c9142f5a8515683eed12f9a0848e */
mlc_status m2c_f3346(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3347 */
/* @m2c source_sha256:dca39826e90a04e7f21f93e9604cd17a91a66cd1b787ef16de75a884403dbe8f */
mlc_status m2c_f3347(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3348 */
/* @m2c source_sha256:bc6be115b65eefcc353f5244cf506231ed3ad1cbe1cefbc65d4e8ff342d3f08a */
mlc_status m2c_f3348(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3349 */
/* @m2c source_sha256:c6534021facb6b4f791a62a388523b0c9b5cb9e7be52f33c879ec0a40281cd78 */
mlc_status m2c_f3349(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3350 */
/* @m2c source_sha256:dcb38a0c295080cce2add494c3a1420886cae997a973aba1d8ca84020944fd8f */
mlc_status m2c_f3350(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3351 */
/* @m2c source_sha256:3c7e0bb3c216850783e1cc90fc882559cafe427c3fa847e2a2afc6b7fa64a3fa */
mlc_status m2c_f3351(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3352 */
/* @m2c source_sha256:30d6d91c5dd7c670c32e1979a85874aaa4320cd75cd40df201629ff1fc1a3d43 */
mlc_status m2c_f3352(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3353 */
/* @m2c source_sha256:3435116df8905d2be0b83d72592a104f63b91c54849a22e3dc9cab727ef07640 */
mlc_status m2c_f3353(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3354 */
/* @m2c source_sha256:0dcc85d69566d93f24bea523d5b7b65d57f075e89d2ff210af3dbf0f0cd7ad88 */
mlc_status m2c_f3354(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3355 */
/* @m2c source_sha256:008a2ad0d01fde016da2bd592b391c8ac15ef10c465a46188159e4c579e0e8f1 */
mlc_status m2c_f3355(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3356 */
/* @m2c source_sha256:0eda3d3ffb83859611f264cc1638e97fb5f9a7dbf68a04291f89af893d6f1553 */
mlc_status m2c_f3356(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3357 */
/* @m2c source_sha256:f690fa2d38c74f7e8525f0e1c68c1b98706e21e752cc5acaf90fc8149c9cb342 */
mlc_status m2c_f3357(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3358 */
/* @m2c source_sha256:2f3354d1582eca21460063f24e1c9ba47f0b35ee02e69127e8eeaef6a1ceffdc */
mlc_status m2c_f3358(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3359 */
/* @m2c source_sha256:02f08bef8b9497064bc023abe38c0a0172cd3758afc10691f49208284fd4c5c9 */
mlc_status m2c_f3359(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3360 */
/* @m2c source_sha256:c02bffaac581f31a03c9f47b0183826b69be911b2550300d7cee784691b200fa */
mlc_status m2c_f3360(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3361 */
/* @m2c source_sha256:a449fbc6db8b798832da8b48663fcb02a32e71ea305bdc09e3fb3998f80f300e */
mlc_status m2c_f3361(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3362 */
/* @m2c source_sha256:30f948334b61cfddcc47396ccc01514deb98f6b02dcf1c16acb7d99483e8d372 */
mlc_status m2c_f3362(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3363 */
/* @m2c source_sha256:93fad859ed937632809280e49b209a0bdcded97bc34686b33905cc8f41c47290 */
mlc_status m2c_f3363(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3364 */
/* @m2c source_sha256:5a4e70ca46b3b4d20857f79de3474281aa2bcd4b349fb193c16ae4ce03fd8c96 */
mlc_status m2c_f3364(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1 = {0};
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__h1);
        if (st != MLC_OK) { return st; }
        /* @m2c src:4 */
        st = mlc_op_add(y, &__h1, y);
        if (st != MLC_OK) { return st; }
    }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3365 */
/* @m2c source_sha256:c446208cf11a549cbe3a1e3200e799d942542adb19e2ec526ee1a3bdcc394c5f */
mlc_status m2c_f3365(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    mlc_array __t2 = {0};
    if (mlc_array_init(&__t2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __s3 = {0};
    if (mlc_array_init(&__s3, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__t2);
        if (st != MLC_OK) { return st; }
        if (((const double *)__t2.data)[0] > 0) {
            /* @m2c src:5 */
            st = mlc_op_index(&x, i, &__s3);
            if (st != MLC_OK) { return st; }
            st = mlc_op_setidx(y, &__s3, i);
            if (st != MLC_OK) { return st; }
        } else {
            /* @m2c src:7 */
            /* TODO(arg): -x(i) 不在作用域内（参数/返回值/已映射输出里都没有）*/
            return MLC_UNIMPLEMENTED;
        }
    }
    mlc_array_free(&__t2);
    mlc_array_free(&__s3);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3366 */
/* @m2c source_sha256:84227c18079a9adbcd88ff0db389a3ab75531410edcde714a7f0edc60435e346 */
mlc_status m2c_f3366(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    int64_t i = 0;
    /* @m2c src:3 */
    i = 1;
    /* @m2c src:4 */
    {
        int64_t __m2c_iter = 0;
        while (i <= ((const double *)k.data)[0]) {
            if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
            /* @m2c src:5 */
            mlc_array __s1_5;
            if (mlc_array_init(&__s1_5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
            ((double *)__s1_5.data)[0] = (double)i;
            st = mlc_op_add(y, &__s1_5, y);
            if (st != MLC_OK) { return st; }
            /* @m2c src:6 */
            i = i + 1;
        }
    }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3367 */
/* @m2c source_sha256:b32915f0d04fe55e6858223bdfac5b4c24e4636db0ca33a86ab2ae53f704d383 */
mlc_status m2c_f3367(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3368 */
/* @m2c source_sha256:2905789fdb7afd6dfab18f284396a278bfd667921e1175c9917facf493619707 */
mlc_status m2c_f3368(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3369 */
/* @m2c source_sha256:7f73c8fc991279634e66257573a451546409453a1aa4ad5587d85fa7c6e4b49c */
mlc_status m2c_f3369(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3370 */
/* @m2c source_sha256:fbc3e1bda292107ae2d7bbd9fafdbdc6c6e4124e924183a1359a4e5b46615482 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3370(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3371 */
/* @m2c source_sha256:e5b44c949850cfba99f89f85021e610c0e5779ed672f5296b576b0c3dceaef8d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3371(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3372 */
/* @m2c source_sha256:31904afffa0eff1596db1b7060824ebb73e93b58916e512f6278d03757ae2fc3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3372(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3373 */
/* @m2c source_sha256:d521b195bd84582f8f6dde7705a7fb7d8d0314b6b46d0890140f0d8657763a49 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3373(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3374 */
/* @m2c source_sha256:7f67f2cded602e57186940e3222288d30ea915e2798c2bc0c4d20eca585b1f31 */
mlc_status m2c_f3374(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3375 */
/* @m2c source_sha256:33604244bf7b3ec93337dab768523b78e09ca93082dc8a331107533eb5ddc516 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3375(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3376 */
/* @m2c source_sha256:6f9938bfbb4b1eaef306b5d5549f648318fb3aa263e6649005ee0a9d5e509cc3 */
mlc_status m2c_f3376(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1;
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)__h1.data)[0] = 1;
    /* @m2c src:2 */
    st = mlc_op_range(&__h1, &k, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3377 */
/* @m2c source_sha256:cf667870fb480efa1be52b33c244594690b8e62289413c126fcf346c7fed3f40 */
mlc_status m2c_f3377(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3378 */
/* @m2c source_sha256:092f826f1b3e4fe2990aa37b1be4ce573a66f3adbcfa8b1ad832a4c7d54058e9 */
mlc_status m2c_f3378(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3379 */
/* @m2c source_sha256:809de06ef4138ab075bff34af737ebe92561d018f5d7a52863176163146ec046 */
mlc_status m2c_f3379(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3380 */
/* @m2c source_sha256:f5a70301359cac6d47df070ed4f9bdd1aac4d658fc9836da68935678cb886f1a */
mlc_status m2c_f3380(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3381 */
/* @m2c source_sha256:35fc67c714c00bf305a387b38a4848002f086957b13bf18a81590cda6631ed53 */
mlc_status m2c_f3381(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3382 */
/* @m2c source_sha256:7ff047bc7d7093dc72897a5dc1fa739ed4ed234ac72413d1af8bc625ac0b5256 */
mlc_status m2c_f3382(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3383 */
/* @m2c source_sha256:aa38ad7a669d3f902825d9d3106f531a00fc5d0d84efa9930962443164fe5460 */
mlc_status m2c_f3383(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3384 */
/* @m2c source_sha256:82e1e2eecc8f34e0107d191567b6befdceeee3f9a686a8a326cc78fc857f938f */
mlc_status m2c_f3384(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3385 */
/* @m2c source_sha256:6f8281d72f9a6be55afa19c98b73369ccaa754d47fac5c602bd2ad7f612174c6 */
mlc_status m2c_f3385(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3386 */
/* @m2c source_sha256:330f1b0fecbd1d7ae17bedc4c8c76d8d5d2f30e21185e03d362e084ee287cf16 */
mlc_status m2c_f3386(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3387 */
/* @m2c source_sha256:c1e9a668b579e8ce8d44743d019c5882239d9ff9028f24a0736877b8b85b67ba */
mlc_status m2c_f3387(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3388 */
/* @m2c source_sha256:6a75ac317ef6eba2d2a6682a0e1b688c725026b18da5171d277a77826bbd5d06 */
mlc_status m2c_f3388(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3389 */
/* @m2c source_sha256:b3301d98e03cf65bc598ea326a3e5c6f4d31664d31ef0eaed40808af40b13525 */
mlc_status m2c_f3389(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    mlc_array A;
    if (mlc_array_init(&A, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&A); ++i) { ((double *)A.data)[i] = 0; }
    /* @m2c src:3 */
    mlc_array B;
    if (mlc_array_init(&B, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&B); ++i) { ((double *)B.data)[i] = 0; }
    /* @m2c src:4 */
    st = mlc_op_mul(&A, &B, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&A);
    mlc_array_free(&B);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3392 */
/* @m2c source_sha256:b76c515aae210fdb6843f502293cf3bf6281ef21b4a9d996cf02c81af7f6f548 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3392(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 1;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3393 */
/* @m2c source_sha256:ccc5a07fe2de9ed8b30dccd72e05e4304851f0b37a6c6ac190ff12b50d7a3193 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3393(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e1 = {0};
    if (mlc_array_init(&__e1, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e3 = {0};
    if (mlc_array_init(&__e3, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k2;
    if (mlc_array_init(&m2c_k2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k2.data)[0] = 6;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 5;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k2, &__e1);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_mul(&__e1, &m2c_k4, &__e3);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_sub(&__e3, &m2c_k5, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__e1);
    mlc_array_free(&__e3);
    mlc_array_free(&m2c_k2);
    mlc_array_free(&m2c_k4);
    mlc_array_free(&m2c_k5);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3394 */
/* @m2c source_sha256:07213d8f02a0dbc47f9a9ec4c8a4a4695611e436911c45ce0751c4dfb1d8ca49 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3394(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3395 */
/* @m2c source_sha256:c89c813aa34f0d1bef598ab8d179a7668c7f03b99b4dc4c036045fdd278dc58b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3395(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 1;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3396 */
/* @m2c source_sha256:9be5eabbdb2564fc55ebc9f8b03c4c857d71b9fadbb82046de5bd2a1a70e6474 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3396(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3397 */
/* @m2c source_sha256:cb4f445e098184cc5f4864cf8f47e478cbe09695e7965ae77d0c0b79efd3e7c3 */
mlc_status m2c_f3397(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3398 */
/* @m2c source_sha256:a440230280332efdc963be0c362471a4242b8c5c7846b90861448d40999b599b */
mlc_status m2c_f3398(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3399 */
/* @m2c source_sha256:3d704432beaff928a9ce575bd9b82ac75b4623cbf39855d932a31d6156c7e83a */
mlc_status m2c_f3399(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3400 */
/* @m2c source_sha256:3e42116c824b689f5e69ad62707384a2ecb15db308340508f54b3dc8fffeef17 */
mlc_status m2c_f3400(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3401 */
/* @m2c source_sha256:960863bbfa0fb0423746309af8d2e5db64fe9213d9ceeee6b1c3f55043c5a180 */
mlc_status m2c_f3401(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3402 */
/* @m2c source_sha256:301768c3cf4520b75cd21de57b05845e059bb26fa98cf2b6469d7323eb02c857 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3402(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3403 */
/* @m2c source_sha256:27f710df62b0f85736987865fea7a8d9b520b5140cea7b569008f9dd0814e40f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3403(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3404 */
/* @m2c source_sha256:e3b8971e3e6636368a06c0c07e627c881865b54d5d24cc8a44c89ead89f9eda6 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3404(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3405 */
/* @m2c source_sha256:35831045a27acea9756883fe472504979aab74b6b8eb4970c0f9695d7611e17f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3405(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3406 */
/* @m2c source_sha256:417f2b351155a7ab0774d7375793420a63c6c05583e66a37c1d32bc06c6352ba */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3406(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3407 */
/* @m2c source_sha256:bb15b95b379418d65ec938c83c6342be5a20284424653b6a98a9cbbe41f44024 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3407(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3408 */
/* @m2c source_sha256:976d76e756e2b7d047be57179e11dd72d12efc21ec3f3573b163e77359cf5888 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3408(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3409 */
/* @m2c source_sha256:9533247738804afe8f80dbccfc3bcac643569dd67d63e11f1c3d05b3fa5961c0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3409(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3410 */
/* @m2c source_sha256:710a1f230f21658fea903c0f2f299e048e6c9405f7f128818be760824ca76a7d */
mlc_status m2c_f3410(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3411 */
/* @m2c source_sha256:8cac1170e6bcdb9f2a6d980da7143e0d7a78626897e7bed6d102aeb9787dc715 */
mlc_status m2c_f3411(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3412 */
/* @m2c source_sha256:abeb51d718751c41f76b4848c78403215e44eaf3a2285c93f122855cdbdda64e */
mlc_status m2c_f3412(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3413 */
/* @m2c source_sha256:51d98e1819841d185810647a20806de87270c93d6f2275ba0775cfda1843e4d7 */
mlc_status m2c_f3413(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3414 */
/* @m2c source_sha256:e88178b24bf4b13d77801b54df7d87edac50195874df2f2dc997d6153cb24090 */
mlc_status m2c_f3414(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3415 */
/* @m2c source_sha256:3dab4f0881e88fadc69672f27a8987830b89264c5ce9d33b220e009edf7515fc */
mlc_status m2c_f3415(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3416 */
/* @m2c source_sha256:110f00a00cb4c53f5418a7b2fadac6742820b95b3204c952bb647af7059000b9 */
mlc_status m2c_f3416(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3417 */
/* @m2c source_sha256:f858850ca179cd2f5e1deecf83b25bcf31b80e3bc247fa98dbd07929904997af */
mlc_status m2c_f3417(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3418 */
/* @m2c source_sha256:9cf5dbcca61466b9a10881324f7a3c99ef89b2fdac602b696631024a947c2e7f */
mlc_status m2c_f3418(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3419 */
/* @m2c source_sha256:be8ec9421db00538a7dcfb00bbb2c17013b439c6db763e06a92ac6d54bbf21e8 */
mlc_status m2c_f3419(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3420 */
/* @m2c source_sha256:452de4b8d1bcbbe44ba9abd78007016362aefca13697176f8939792f5cf836d5 */
mlc_status m2c_f3420(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3421 */
/* @m2c source_sha256:4b52a5084cd8f2966153b9f802350259f6403ffca3ed15b55aafd1db653aba46 */
mlc_status m2c_f3421(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3422 */
/* @m2c source_sha256:702a6ba5ea08dfa872c28929c086b3a5082605f6bc8389e0bb4756a4eb6c0dd9 */
mlc_status m2c_f3422(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3423 */
/* @m2c source_sha256:5ad77ace5cbde3989fef96f228407c4690578f7f079a663daea1763b2c2616ba */
mlc_status m2c_f3423(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3424 */
/* @m2c source_sha256:fb478b70cf178accfff396e472527dde424a17f8dd5f05d171b15c52dd2c314e */
mlc_status m2c_f3424(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3425 */
/* @m2c source_sha256:f24690a2e80ccc1b151254fa4fb8a009c381b68e24f342c98e34f13356f963cf */
mlc_status m2c_f3425(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3426 */
/* @m2c source_sha256:0efa196ac079e4402c0c2ac27bfae08119040931019d67671eed65e71ef64bf2 */
mlc_status m2c_f3426(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3427 */
/* @m2c source_sha256:8cc42e0eda699d4078fd2c29bd819d75d7fb646bd85b0cb27b97d21f8bb151b2 */
mlc_status m2c_f3427(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3428 */
/* @m2c source_sha256:107ee700d56d23d232ef63f55c0598295389aea1d023733b6658fe20bdd28d9b */
mlc_status m2c_f3428(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1 = {0};
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__h1);
        if (st != MLC_OK) { return st; }
        /* @m2c src:4 */
        st = mlc_op_add(y, &__h1, y);
        if (st != MLC_OK) { return st; }
    }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3429 */
/* @m2c source_sha256:bb4c5626c106811ce4ae9ef8949ada28f4c26ea8284de4a3620c27ddb316f9e3 */
mlc_status m2c_f3429(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    mlc_array __t2 = {0};
    if (mlc_array_init(&__t2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __s3 = {0};
    if (mlc_array_init(&__s3, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__t2);
        if (st != MLC_OK) { return st; }
        if (((const double *)__t2.data)[0] > 0) {
            /* @m2c src:5 */
            st = mlc_op_index(&x, i, &__s3);
            if (st != MLC_OK) { return st; }
            st = mlc_op_setidx(y, &__s3, i);
            if (st != MLC_OK) { return st; }
        } else {
            /* @m2c src:7 */
            /* TODO(arg): -x(i) 不在作用域内（参数/返回值/已映射输出里都没有）*/
            return MLC_UNIMPLEMENTED;
        }
    }
    mlc_array_free(&__t2);
    mlc_array_free(&__s3);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3430 */
/* @m2c source_sha256:ecb745d394c6f9a6974e5fac08b0eedbd6f41aa71edda5e028606de5d64dba2a */
mlc_status m2c_f3430(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    int64_t i = 0;
    /* @m2c src:3 */
    i = 1;
    /* @m2c src:4 */
    {
        int64_t __m2c_iter = 0;
        while (i <= ((const double *)k.data)[0]) {
            if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
            /* @m2c src:5 */
            mlc_array __s1_5;
            if (mlc_array_init(&__s1_5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
            ((double *)__s1_5.data)[0] = (double)i;
            st = mlc_op_add(y, &__s1_5, y);
            if (st != MLC_OK) { return st; }
            /* @m2c src:6 */
            i = i + 1;
        }
    }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3431 */
/* @m2c source_sha256:0c39b9a672eb30add46f49ef47850025b3a3e2917fcb887db4920009e8b58e20 */
mlc_status m2c_f3431(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3432 */
/* @m2c source_sha256:ed951c923d181159d9b24768941cf37d648f907767ae5214dcb50130cebbbfd7 */
mlc_status m2c_f3432(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3433 */
/* @m2c source_sha256:0d9b2494450d5cb1e19c29c16b194708911cc17c64e33bbf792e91d5f2800a71 */
mlc_status m2c_f3433(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3434 */
/* @m2c source_sha256:1dc87035fd5d7ad4a1a509eb4d70595f6cbf2ae56f5915543c6c8e54cb117d47 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3434(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3435 */
/* @m2c source_sha256:3b491ffa049f976acce2437359f20991f78eb36ba413093892bc983b8448d406 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3435(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3436 */
/* @m2c source_sha256:639be6f8789eae5e33e67348ca86149980fa1eb321dfcb7d8e2655e3a8fd2066 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3436(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3437 */
/* @m2c source_sha256:4a1148c578411c3e8a1c44d30d30baa5c56e23c4461f84ebd2c33b10deeb4e99 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3437(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3438 */
/* @m2c source_sha256:b32ed77f1b4614f8ba44b5f1f458ac2b1ca4b86af21a63b671c70401517357fb */
mlc_status m2c_f3438(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3439 */
/* @m2c source_sha256:2a1483d5b977629a14ad86aefe1731d6d26f3f90c09144db5e9ff09303348c08 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3439(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3440 */
/* @m2c source_sha256:78b91fd17b375de915780fbe588736da18bd32e112ba96d2c2cf27feb650a1c1 */
mlc_status m2c_f3440(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1;
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)__h1.data)[0] = 1;
    /* @m2c src:2 */
    st = mlc_op_range(&__h1, &k, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3441 */
/* @m2c source_sha256:9862d17ae3d8a53f1e5951dcfd24cf35fb59716e3c7fd01a3107ddc821f8370b */
mlc_status m2c_f3441(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3442 */
/* @m2c source_sha256:2295df4ee07aea6616b12efdc4cf271a21773d0cddcadebb72ae09801fc6a45d */
mlc_status m2c_f3442(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3443 */
/* @m2c source_sha256:8077a9cf24e3251161d6316c056f96c76ce5e5b0716f5e5aae4eb715abf751e8 */
mlc_status m2c_f3443(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3444 */
/* @m2c source_sha256:cb21ca3ce20bf8ca1e0dda711dfdec0d6fa6c5a23e76812ae37ca5177da57258 */
mlc_status m2c_f3444(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3445 */
/* @m2c source_sha256:06175b3bf8ce673f197412c5c2fd0ffa940d7a18eefbea0e24fa2d57aa6fb088 */
mlc_status m2c_f3445(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3446 */
/* @m2c source_sha256:295048c7562694dfa2ee0e3638dc5eeff6aa1539adb1062bf6cb2914c4e352ca */
mlc_status m2c_f3446(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3447 */
/* @m2c source_sha256:cbd5fc498db2bc748ce879e3b67f4665b9b011fb88fd5ae4dffa8c8adf27d058 */
mlc_status m2c_f3447(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3448 */
/* @m2c source_sha256:b52650549cbb4d7ffd9d1bca1fcb986e1a17c0590e701193d4ef047a843ec0fb */
mlc_status m2c_f3448(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3449 */
/* @m2c source_sha256:c1ecdf000a66792e3f7b5946107ca483104edf2056c346c372ce39e500a7298e */
mlc_status m2c_f3449(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3450 */
/* @m2c source_sha256:354bf1fadf9b6c564883d1764e55f81383d9359db2eefac8c56fb23d76c47a30 */
mlc_status m2c_f3450(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3451 */
/* @m2c source_sha256:8a03abc9df261c1687b869dacc97079975e357c52435132d5eeef8830220b932 */
mlc_status m2c_f3451(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3452 */
/* @m2c source_sha256:269b29f601d6efce8dc79e7ce01d71b5b6d5ca811d4a39698c618d92f682c68d */
mlc_status m2c_f3452(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3453 */
/* @m2c source_sha256:b4d2a6702147832f176718d7dfe9e0ed24a8a20fcb316e408a965a4fe6235de0 */
mlc_status m2c_f3453(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    mlc_array A;
    if (mlc_array_init(&A, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&A); ++i) { ((double *)A.data)[i] = 0; }
    /* @m2c src:3 */
    mlc_array B;
    if (mlc_array_init(&B, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&B); ++i) { ((double *)B.data)[i] = 0; }
    /* @m2c src:4 */
    st = mlc_op_mul(&A, &B, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&A);
    mlc_array_free(&B);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3456 */
/* @m2c source_sha256:6bdb74ff6ce3dd4dab135a41f95d2f6a379385c8eb23ba8d978a11ef5e3fd0b5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3456(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 7;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3457 */
/* @m2c source_sha256:6c2e22257c1036dc0ae329e99cee12c8b768614d7233ab577b2d5f3c114018c9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3457(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e1 = {0};
    if (mlc_array_init(&__e1, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e3 = {0};
    if (mlc_array_init(&__e3, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k2;
    if (mlc_array_init(&m2c_k2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k2.data)[0] = 9;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 3;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 9;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k2, &__e1);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_mul(&__e1, &m2c_k4, &__e3);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_sub(&__e3, &m2c_k5, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__e1);
    mlc_array_free(&__e3);
    mlc_array_free(&m2c_k2);
    mlc_array_free(&m2c_k4);
    mlc_array_free(&m2c_k5);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3458 */
/* @m2c source_sha256:5c018a5c5b15289f4517ec7b781d1139a4778cb65e13bc5e23b659936a9e9ec9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3458(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 0;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3459 */
/* @m2c source_sha256:83f2d10af76a298c2111de643d11bca26f23a7cf585e577e08eb2b88635427af */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3459(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 7;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3460 */
/* @m2c source_sha256:717cdd3a0ce4055cf71b5fe516a2d5167654f4ed9f2a3fa725c706b597b3922b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3460(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3461 */
/* @m2c source_sha256:d232cef97fc2f1afeceffbe07c8147daf239ca3876b29a3720a48aa7b21d88f9 */
mlc_status m2c_f3461(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3462 */
/* @m2c source_sha256:5cff7a7fd6f3f01a344ccd9fb6bfd239e384c447fb90e8e768c59d3f657fe7ae */
mlc_status m2c_f3462(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3463 */
/* @m2c source_sha256:dd996249733db188399a8cc1d2d482666b509fb85d49631a10d81888871c34c6 */
mlc_status m2c_f3463(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3464 */
/* @m2c source_sha256:2dd4cffc9cea931d57f88294a96ef293b80a40e2cf13211dd8c3838219660b27 */
mlc_status m2c_f3464(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3465 */
/* @m2c source_sha256:ede53f588ff68754053aed2f9bbe917274e4ce7deeee0e0722ba9d8ef111b127 */
mlc_status m2c_f3465(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3466 */
/* @m2c source_sha256:892a52f6ec3680b36b98d9b9f2eaecbc1a275ef49c9bbdba6c638bc3f34ac0f9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3466(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3467 */
/* @m2c source_sha256:b4e97bf4d7cb346d61fa30f3abe1bf3fa777880071035a605076c55c731fe081 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3467(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3468 */
/* @m2c source_sha256:2020a3fa8ec3c3facd972b11288d4323ff5f4555753632649164a46a0c396a27 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3468(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3469 */
/* @m2c source_sha256:45e88d374530a7b1ce021389bbe6ac11ee4ce76110b3a2416d2cafe5ce26a729 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3469(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3470 */
/* @m2c source_sha256:f2734a3a37f82c1afb2841e295eef32235422f2afeb90d2592411c96f1c27578 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3470(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3471 */
/* @m2c source_sha256:c65eb28f3c259081074c61c2dc97bf5bdae29a42312744f2a9d76ae86e0d654a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3471(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3472 */
/* @m2c source_sha256:73f6d6456f789335f300e59a1b17dd151b094be4d3e04847e5415e99e07489d0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3472(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3473 */
/* @m2c source_sha256:0b0340a460d95b30689061c726b423c4c783a04bd59cc16919895ef19c5119d1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3473(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3474 */
/* @m2c source_sha256:9e93f0e71ded12b7d05b516feda7ec86109398ba831bf7429c42e49c18e75508 */
mlc_status m2c_f3474(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3475 */
/* @m2c source_sha256:143f50169d885deeca0758899d0972e9a4eda687d274ef5c0a2ce8c977de6d95 */
mlc_status m2c_f3475(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3476 */
/* @m2c source_sha256:3ff30875c7842379c29dc1c2ee5a84e15836863ae6a91ba40a61830f42bc8ae2 */
mlc_status m2c_f3476(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3477 */
/* @m2c source_sha256:2f5effd003a9bd3b2db63278cb983423b183f6e4a154eb8d9c0df6a4f488b1fe */
mlc_status m2c_f3477(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3478 */
/* @m2c source_sha256:b67cb68c4cf4554255a88efdc39227bccc12f61efe5d458dcb9779198807e724 */
mlc_status m2c_f3478(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3479 */
/* @m2c source_sha256:313db46afac8b00918d511af8267646adcdb8654a3dd064c2025132b8f1de5d4 */
mlc_status m2c_f3479(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3480 */
/* @m2c source_sha256:235ed8141b200894bfeff1d19a5f092bcbfa88d975f31915caa46be0d0c701dc */
mlc_status m2c_f3480(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3481 */
/* @m2c source_sha256:91cab6ee5d383404d6d5025913d70bfd183320926a68a3e22c72ac87fda75a78 */
mlc_status m2c_f3481(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3482 */
/* @m2c source_sha256:1fdc8fcfc21148cb95c7acf9c6c74e7d1262badc4c9ca9e4f705e2a0019bb54f */
mlc_status m2c_f3482(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3483 */
/* @m2c source_sha256:adb897ce1d5dafc81bcc8c0b7e1d0ec62b787f269a3a443a555c2e04382a0876 */
mlc_status m2c_f3483(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3484 */
/* @m2c source_sha256:d86e2026148e540ba889ea4257c0783f8ca3b95568aef7ccb778aea83a56733f */
mlc_status m2c_f3484(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3485 */
/* @m2c source_sha256:d7c2f402d00a24df3f029ba302d3deccf1b7de12f0f7ddc703be684d061ecdfd */
mlc_status m2c_f3485(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3486 */
/* @m2c source_sha256:77a6307b211e3ec5ccc6e465bb6a117eea6999a0ee791c29dc0e30ca3c9c7ed6 */
mlc_status m2c_f3486(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3487 */
/* @m2c source_sha256:93de63718f77258ee89adb0d5c7998040c3fca77731d95138e7810dbff8308aa */
mlc_status m2c_f3487(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3488 */
/* @m2c source_sha256:f3434119cf70e325e865a31947cf4687c07e4dff79b6ebaa8f4e90f84acae278 */
mlc_status m2c_f3488(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3489 */
/* @m2c source_sha256:70275699273d6d482ab252ddea1ee15b0c5cad08a034e3a5fba89d594613a42b */
mlc_status m2c_f3489(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3490 */
/* @m2c source_sha256:42a884ecc1520fae16bb69edc69b00575ea7a02cdf931d60f2985ea572db1b84 */
mlc_status m2c_f3490(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3491 */
/* @m2c source_sha256:c597fca859211baa03eb01c61be78f7cdd79669359fd14c3f24139f829c01297 */
mlc_status m2c_f3491(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3492 */
/* @m2c source_sha256:2773ec12cf8d0e92fb04c9cfeacf188041ee7f2dea94f9aef4776eab08a37423 */
mlc_status m2c_f3492(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1 = {0};
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__h1);
        if (st != MLC_OK) { return st; }
        /* @m2c src:4 */
        st = mlc_op_add(y, &__h1, y);
        if (st != MLC_OK) { return st; }
    }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3493 */
/* @m2c source_sha256:b6112282c6d77a60a352def28496c6d1eaf9e674fb8ef21c0077dbade37e9f9b */
mlc_status m2c_f3493(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    mlc_array __t2 = {0};
    if (mlc_array_init(&__t2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __s3 = {0};
    if (mlc_array_init(&__s3, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__t2);
        if (st != MLC_OK) { return st; }
        if (((const double *)__t2.data)[0] > 0) {
            /* @m2c src:5 */
            st = mlc_op_index(&x, i, &__s3);
            if (st != MLC_OK) { return st; }
            st = mlc_op_setidx(y, &__s3, i);
            if (st != MLC_OK) { return st; }
        } else {
            /* @m2c src:7 */
            /* TODO(arg): -x(i) 不在作用域内（参数/返回值/已映射输出里都没有）*/
            return MLC_UNIMPLEMENTED;
        }
    }
    mlc_array_free(&__t2);
    mlc_array_free(&__s3);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3494 */
/* @m2c source_sha256:6af2022d38d413e5a93ff266b84b5a31af482e5d0269a738a88e666f8b6c18a1 */
mlc_status m2c_f3494(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    int64_t i = 0;
    /* @m2c src:3 */
    i = 1;
    /* @m2c src:4 */
    {
        int64_t __m2c_iter = 0;
        while (i <= ((const double *)k.data)[0]) {
            if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
            /* @m2c src:5 */
            mlc_array __s1_5;
            if (mlc_array_init(&__s1_5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
            ((double *)__s1_5.data)[0] = (double)i;
            st = mlc_op_add(y, &__s1_5, y);
            if (st != MLC_OK) { return st; }
            /* @m2c src:6 */
            i = i + 1;
        }
    }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3495 */
/* @m2c source_sha256:56d4985145a9ca61580359fafa09e2fca3bece2e43a58b0f2a34f228bc503013 */
mlc_status m2c_f3495(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3496 */
/* @m2c source_sha256:09336ba66b9991f8e719fe1ec94a47726c52a1d6eaa77b87406669da2eab688c */
mlc_status m2c_f3496(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3497 */
/* @m2c source_sha256:89eaf08905f2fddd468967d0fc345858eba65e756d17777b4b80abb3d839ae64 */
mlc_status m2c_f3497(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3498 */
/* @m2c source_sha256:6f379994cc4b806e736db03fa95d56ac78097b54ee027d20b6c2ceb025056515 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3498(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3499 */
/* @m2c source_sha256:22ef1b26685a83ba86c2f0c0f649966590f3eb0d541d28208ca18f92fffafb1c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3499(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3500 */
/* @m2c source_sha256:766262894b50a43d1cad81eddd514819254b80f374072a4d4a75e2045c1c16eb */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3500(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3501 */
/* @m2c source_sha256:4a62a7ed4fc191d92a202ae8003c2ad4570d6c04283ce990cdab14cdb3ae60a2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3501(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3502 */
/* @m2c source_sha256:fb61abad9c910e03821ac183c98475350f4a56c3a0b2f1034afd0f30b0708b34 */
mlc_status m2c_f3502(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3503 */
/* @m2c source_sha256:cc83b07098c29dfd41d3d434f65b1cc2d39b7e5f567caf35e1d6d26bf4acc389 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3503(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3504 */
/* @m2c source_sha256:b1f67d19f010b3ddb39626e8de0fa27c159bd465f7ffd58f731262c8d0fe0cb8 */
mlc_status m2c_f3504(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1;
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)__h1.data)[0] = 1;
    /* @m2c src:2 */
    st = mlc_op_range(&__h1, &k, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3505 */
/* @m2c source_sha256:e09e251225ebfe6954e64721f9e6fae091c252963cad33ce341e16e77bd502ad */
mlc_status m2c_f3505(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3506 */
/* @m2c source_sha256:5892125285bb2cfc7feafd80021ed50b57b64b28c206be26c34c34d8ee63bfb0 */
mlc_status m2c_f3506(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3507 */
/* @m2c source_sha256:c33b6648e2c9b32c72d4642c41ba6b352c217ef830736721e923e7dfab21d0cd */
mlc_status m2c_f3507(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3508 */
/* @m2c source_sha256:b7628871d2ff3f0318dd0fdc7b707c31b20fb59b6c9eaae38509bbb1867de6b0 */
mlc_status m2c_f3508(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3509 */
/* @m2c source_sha256:f78054db1384282bff431c5bc86c8f1780732b3d2ba73e72a78121d90067e4b8 */
mlc_status m2c_f3509(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3510 */
/* @m2c source_sha256:ca3f634b4b12e93726b4b8f07d6b1e3e7e10b3b86742ef0ca8da7f291a30ad8a */
mlc_status m2c_f3510(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3511 */
/* @m2c source_sha256:3d1f1a292dc7ae07ce2c4dbffa435fb00ab032cd18ca9176d3d4a4df7ee966f5 */
mlc_status m2c_f3511(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3512 */
/* @m2c source_sha256:8a486bf1f12f09fad9fbc521a312a6b4903ae83c1385edc8e268715efc5d5510 */
mlc_status m2c_f3512(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3513 */
/* @m2c source_sha256:d90d3753c0b9325622f0ede6b02525d4645c6f71ea37672c41e46f4d40251e9a */
mlc_status m2c_f3513(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3514 */
/* @m2c source_sha256:030b56f45460e50bc93111c45d2f3758d54ad59e149a8d594ffcc13e0b30e69f */
mlc_status m2c_f3514(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3515 */
/* @m2c source_sha256:325596a626080d48b115f82b1e1a63e74257533c87ccbf240e158a4ffc6319db */
mlc_status m2c_f3515(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3516 */
/* @m2c source_sha256:faa230b050400283be5e452f1434acb1dffeba1a90c29c12bf2549a1ec1ed24f */
mlc_status m2c_f3516(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3517 */
/* @m2c source_sha256:77a4786777b0f0bae1f8b6babae0ee9c7e54b7483c8de3344edcfb3a7324b955 */
mlc_status m2c_f3517(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    mlc_array A;
    if (mlc_array_init(&A, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&A); ++i) { ((double *)A.data)[i] = 0; }
    /* @m2c src:3 */
    mlc_array B;
    if (mlc_array_init(&B, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&B); ++i) { ((double *)B.data)[i] = 0; }
    /* @m2c src:4 */
    st = mlc_op_mul(&A, &B, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&A);
    mlc_array_free(&B);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3520 */
/* @m2c source_sha256:3b02dd18a1660d0ceadbca6be42c6f479bfb3f057afa272e1b3895cb16dcaeb3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3520(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3521 */
/* @m2c source_sha256:db6a0cff468a8da7c425ae3d4ed7526bbfe100360b7652b7e473b8366289488e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3521(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e1 = {0};
    if (mlc_array_init(&__e1, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e3 = {0};
    if (mlc_array_init(&__e3, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k2;
    if (mlc_array_init(&m2c_k2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k2.data)[0] = 9;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 5;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 3;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k2, &__e1);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_mul(&__e1, &m2c_k4, &__e3);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_sub(&__e3, &m2c_k5, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__e1);
    mlc_array_free(&__e3);
    mlc_array_free(&m2c_k2);
    mlc_array_free(&m2c_k4);
    mlc_array_free(&m2c_k5);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3522 */
/* @m2c source_sha256:ea09edf219ebe281662463f51720b0f34d0eac7f6c66dc8bfaef5c21a188cd15 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3522(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3523 */
/* @m2c source_sha256:52d03f7200b81a31dba04bb05e23ab39e4934aab836db9d4d30fca305797e01d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3523(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3524 */
/* @m2c source_sha256:dc447752dea8083fd730917a7ee7a49f5dbc75029cb2057d5b1ddb4c239d6d1b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3524(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3525 */
/* @m2c source_sha256:d99cbd49bd8ccd1ef741c9dd48fccd9e28705e179587dbb68098b411cf309200 */
mlc_status m2c_f3525(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3526 */
/* @m2c source_sha256:53742845f78b30f05d7f57ca91600b6a525400297933701c319c742ea5baa546 */
mlc_status m2c_f3526(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3527 */
/* @m2c source_sha256:7f595019ac7f75f4ee275c3fb721222e0000b5202f799a1d63c5dc97540bc876 */
mlc_status m2c_f3527(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3528 */
/* @m2c source_sha256:180292f348e4b4ad6a2ba8e49c879d63c735b054ef08ace9fd026775674acbbb */
mlc_status m2c_f3528(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3529 */
/* @m2c source_sha256:c1d1b94022d3649e8a39ef34951bfd2f0d49a84c8a3440e02d3611cc5e6e2be8 */
mlc_status m2c_f3529(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3530 */
/* @m2c source_sha256:6856c83978eb593e1dae710c7c1c14130e120393d327c9083a530c9af831e664 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3530(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3531 */
/* @m2c source_sha256:077a69fc02d27f71035ac7b843bdea3b743ba16764022b039d5e3877a21c51d8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3531(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3532 */
/* @m2c source_sha256:eb33b5114095777653428fe24ce9fa878279925b8ad90455586309d3627ec6c8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3532(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3533 */
/* @m2c source_sha256:1a452f5df7fe6abc18eb74a364bfa9052320fd5895c5f639d3e8ef4b9155c674 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3533(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3534 */
/* @m2c source_sha256:d04c281f765501c6a89c5555e99a37afa74cad318b92d322b2c431caaa83032f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3534(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3535 */
/* @m2c source_sha256:a11e92c600775a17bde0c568bf1c90a7b946bf923862d16e832dea56d7f275bf */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3535(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3536 */
/* @m2c source_sha256:6fb25925becfa69f7b5c8b14a1b37d24c1c9c7a53ed2b2919f7fe9cc4cfdaf59 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3536(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3537 */
/* @m2c source_sha256:5bb96e992dcb3c0aa846fa644cd82955cd9a365f28a4e6e30701eec3ca215376 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3537(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3538 */
/* @m2c source_sha256:b41c986a8c6cb993c4eba56cd81b64fc90770da30c3b2127b75083b55c1b5cac */
mlc_status m2c_f3538(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3539 */
/* @m2c source_sha256:b1c7388ca0603b36a0e4cfe50bfb4e56ec62c5f406057b56ccac532578d7ae16 */
mlc_status m2c_f3539(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3540 */
/* @m2c source_sha256:3900383025e3a24e162bcb41685eb5868209f5b38a231914b0ae5b5dd17f7ff3 */
mlc_status m2c_f3540(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3541 */
/* @m2c source_sha256:2dd091c4d5ab7bcebb53982eddb108d7bba7ada6c86438056ded99dfd02ca4c3 */
mlc_status m2c_f3541(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3542 */
/* @m2c source_sha256:9009e402fac6f759b03099bcb193ee290c80c1dc3f9f281f01895ba3d7766c73 */
mlc_status m2c_f3542(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3543 */
/* @m2c source_sha256:474f7697082ab5b51ff9c426002e85e02b0fffe44cb5f57041a3b18a24caa74e */
mlc_status m2c_f3543(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3544 */
/* @m2c source_sha256:44fb7a2d3534974b98a1a3d7fa21b50e77e10668dc25e49dfdc343f1ddc04fc6 */
mlc_status m2c_f3544(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3545 */
/* @m2c source_sha256:02e1472ccadc990f0a37b07158eacdeb732fd8bbc1be8eb0ed34983e0503cf56 */
mlc_status m2c_f3545(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3546 */
/* @m2c source_sha256:988f43c0bf071fec4f1aaa896039fc996d7b56bd9eb7e0138ab6ab164dce6fc4 */
mlc_status m2c_f3546(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3547 */
/* @m2c source_sha256:a186e3b7c4b79d6dd8f0a3b917668a7e92130582be32b68fb332991ca6a58953 */
mlc_status m2c_f3547(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3548 */
/* @m2c source_sha256:589305a63b7e3f0e534d0b3fdc80735d735358edabe9a9ec4166406e77bf8177 */
mlc_status m2c_f3548(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3549 */
/* @m2c source_sha256:e3ac4290c793cb2b742138924ba0e1aee9a435f200232f260e65add67d16b8a4 */
mlc_status m2c_f3549(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3550 */
/* @m2c source_sha256:ee1f79e0450ff5a3285b915bde93a3690ff5a01930f88de4f592e648db127478 */
mlc_status m2c_f3550(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3551 */
/* @m2c source_sha256:1570a0d676c4a57b22f052e539dc3f8775bd34f1e7644f354b6d81c4d4de5b2d */
mlc_status m2c_f3551(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3552 */
/* @m2c source_sha256:d103edb601e66482e6b3351d8a0fa3e354dfe1cc9737f944b0bee58bee4d3a15 */
mlc_status m2c_f3552(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3553 */
/* @m2c source_sha256:56599b997a3ea11cd28324ab0904cfdf7293b7d695e24cde1952367a8d72e91c */
mlc_status m2c_f3553(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3554 */
/* @m2c source_sha256:b006b6faa9f0e7a41db3b58871e2b04ad0fed3ced09f7ae9f631f2bc7bb5f773 */
mlc_status m2c_f3554(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3555 */
/* @m2c source_sha256:de32fcc9d4ddf0a9013fa1ccb2b968fabd8ab104715480a4b06bdf079eb17c15 */
mlc_status m2c_f3555(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3556 */
/* @m2c source_sha256:6f8093cb136e8f0fdca455ae8a9577fedd894d20f7312ac345b36c2eb7fabd3c */
mlc_status m2c_f3556(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1 = {0};
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__h1);
        if (st != MLC_OK) { return st; }
        /* @m2c src:4 */
        st = mlc_op_add(y, &__h1, y);
        if (st != MLC_OK) { return st; }
    }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3557 */
/* @m2c source_sha256:cb5d5ec868aee3580ee75fad5a6d8c3bb6211471596fd19c77d0871fd57bc43c */
mlc_status m2c_f3557(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    mlc_array __t2 = {0};
    if (mlc_array_init(&__t2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __s3 = {0};
    if (mlc_array_init(&__s3, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__t2);
        if (st != MLC_OK) { return st; }
        if (((const double *)__t2.data)[0] > 0) {
            /* @m2c src:5 */
            st = mlc_op_index(&x, i, &__s3);
            if (st != MLC_OK) { return st; }
            st = mlc_op_setidx(y, &__s3, i);
            if (st != MLC_OK) { return st; }
        } else {
            /* @m2c src:7 */
            /* TODO(arg): -x(i) 不在作用域内（参数/返回值/已映射输出里都没有）*/
            return MLC_UNIMPLEMENTED;
        }
    }
    mlc_array_free(&__t2);
    mlc_array_free(&__s3);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3558 */
/* @m2c source_sha256:9e7a174c48cae4538f2c3698238888a59ef895897f56eeab58107d58065688a2 */
mlc_status m2c_f3558(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    int64_t i = 0;
    /* @m2c src:3 */
    i = 1;
    /* @m2c src:4 */
    {
        int64_t __m2c_iter = 0;
        while (i <= ((const double *)k.data)[0]) {
            if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
            /* @m2c src:5 */
            mlc_array __s1_5;
            if (mlc_array_init(&__s1_5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
            ((double *)__s1_5.data)[0] = (double)i;
            st = mlc_op_add(y, &__s1_5, y);
            if (st != MLC_OK) { return st; }
            /* @m2c src:6 */
            i = i + 1;
        }
    }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3559 */
/* @m2c source_sha256:6c8439ce18bd87cd938cc49308aa2241de58e76440b1414bee72bebd2dac1403 */
mlc_status m2c_f3559(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3560 */
/* @m2c source_sha256:fdcfc80b8bb8db255e077e293a07f38498e27271a6107f1685fb5820ebfe879c */
mlc_status m2c_f3560(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3561 */
/* @m2c source_sha256:b443a7ec36faedbcf9e51e1be805780c2ea65ae442ab78f79eae3180e6b68ed1 */
mlc_status m2c_f3561(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3562 */
/* @m2c source_sha256:ec8d1ead2844feedcc5922db209f58f60c86f0165936f29f3284bfb88c657174 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3562(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3563 */
/* @m2c source_sha256:e076b7b07fac4c3e77a52e8a5b17444e97e7859b8a47ff93ef1eeeab80f09f60 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3563(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3564 */
/* @m2c source_sha256:0ea135ee99e8d97db38f32c26473f92a637259f8e5f8f29277770680fceebabe */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3564(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3565 */
/* @m2c source_sha256:0a2b98e6121099f740921b127011a0dabaf7dd451eb0af5bfd839ee47842abf6 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3565(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3566 */
/* @m2c source_sha256:cd148d2e09aa5e2c6fdb345a9b578c5af5b70ac078cbb280238a47857ff9e78a */
mlc_status m2c_f3566(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3567 */
/* @m2c source_sha256:5eb577a79aa798e8685cb732ec00c0f424e12d3c6e86738be1254f58a23e83cb */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3567(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3568 */
/* @m2c source_sha256:24e04981bdf323c8b4971171ef4e0fe386d340b2e4c305468ddf491680b26c45 */
mlc_status m2c_f3568(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1;
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)__h1.data)[0] = 1;
    /* @m2c src:2 */
    st = mlc_op_range(&__h1, &k, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3569 */
/* @m2c source_sha256:4148ad939c3f6a75c65d5b1f9c56a84d8daf0f4f40b28c30e554a0c53c481a08 */
mlc_status m2c_f3569(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3570 */
/* @m2c source_sha256:f314f744f8e156ab5e30b51288f188ffb07ec9a3c104abcbef55b7698067e5ce */
mlc_status m2c_f3570(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3571 */
/* @m2c source_sha256:3bcb663740aa640368af80cca801d687dffb821ca4643c74ece92bb9cfe2dea7 */
mlc_status m2c_f3571(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3572 */
/* @m2c source_sha256:68c144ab4a3925903f2cb3b2b191af188ac5b67dacaea2c3446dd1fb006089de */
mlc_status m2c_f3572(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3573 */
/* @m2c source_sha256:aee9852a1331354c019f8fca5cd4e773a8d4ed8f119d4b39ff2403956cc9f6c4 */
mlc_status m2c_f3573(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3574 */
/* @m2c source_sha256:45c32634663df024bb9da52b8b231697bfa892a28d453b483ecd0fa8bade9a65 */
mlc_status m2c_f3574(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3575 */
/* @m2c source_sha256:62905f4f1a72f9a70603176c8fdd006d1fb09ee2982c1f96b30f53c46b447ad3 */
mlc_status m2c_f3575(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3576 */
/* @m2c source_sha256:a10b8a47a8e87d7b7229103f25474fb67497fa66c99284145f023d01e4a05c81 */
mlc_status m2c_f3576(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3577 */
/* @m2c source_sha256:180c93612fbaf4c40f297509bccfd408ca71b95844c2559c845afbc6f5a82ef1 */
mlc_status m2c_f3577(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3578 */
/* @m2c source_sha256:662717b29ba6d6a9586aeb30b412e35d2b765d06f846f824663c1327fa06375e */
mlc_status m2c_f3578(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3579 */
/* @m2c source_sha256:141946a7e7ac1f5a9a86aa1258ed0aa6d5a8756088e61d83aa4c37ed523861bb */
mlc_status m2c_f3579(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3580 */
/* @m2c source_sha256:f22797545ecb2ee93b1eedf7e50c2d5d8408351ac157dda0866e50e4c8118387 */
mlc_status m2c_f3580(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3581 */
/* @m2c source_sha256:1fd3360be3be095a11ac63998267742c5f40a20eca4c38851acd6c8b52d90ac6 */
mlc_status m2c_f3581(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    mlc_array A;
    if (mlc_array_init(&A, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&A); ++i) { ((double *)A.data)[i] = 0; }
    /* @m2c src:3 */
    mlc_array B;
    if (mlc_array_init(&B, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&B); ++i) { ((double *)B.data)[i] = 0; }
    /* @m2c src:4 */
    st = mlc_op_mul(&A, &B, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&A);
    mlc_array_free(&B);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3584 */
/* @m2c source_sha256:ab0d538529cc1df07b062b7910a8026bc73c83b13aa4e81d09d41cd8886bfc29 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3584(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3585 */
/* @m2c source_sha256:2aea0eb24aa74816ccc2d6b3472d5f9837b8d7508f414858c4e694dadd60fef8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3585(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e1 = {0};
    if (mlc_array_init(&__e1, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e3 = {0};
    if (mlc_array_init(&__e3, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k2;
    if (mlc_array_init(&m2c_k2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k2.data)[0] = 2;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 2;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 4;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k2, &__e1);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_mul(&__e1, &m2c_k4, &__e3);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_sub(&__e3, &m2c_k5, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__e1);
    mlc_array_free(&__e3);
    mlc_array_free(&m2c_k2);
    mlc_array_free(&m2c_k4);
    mlc_array_free(&m2c_k5);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3586 */
/* @m2c source_sha256:d1fa78224c760df6151198abc128328bf850ccdcba4a5412c9f638a5a1003eab */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3586(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 1;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3587 */
/* @m2c source_sha256:c226207d68e80aaa8ce11af18940adc5edf7025276144f9fda2067e7d9aedcee */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3587(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 7;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3588 */
/* @m2c source_sha256:92613c49cbf964b701112b22ba4c81d86f11e3b8c30c5e1ef21b4c618278dfeb */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3588(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3589 */
/* @m2c source_sha256:258e7093df6a4e5b06dd3a069bc810bf0d31f711bfca70d7f1958cdefde830f9 */
mlc_status m2c_f3589(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3590 */
/* @m2c source_sha256:5aa165aafc25c507a2ac0821c963f17926ef7c0c9be6fcf91b6b0ae3026928bf */
mlc_status m2c_f3590(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3591 */
/* @m2c source_sha256:cdb0dfafd6cf57dc94835a2861bf08486c45cb9cc7c67923258abe4e6860b1b3 */
mlc_status m2c_f3591(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3592 */
/* @m2c source_sha256:a314eacb4607a2084d7b1f9e19510074761ed41dc269fc203b2ec666c3941de4 */
mlc_status m2c_f3592(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3593 */
/* @m2c source_sha256:d2fa3bac00a06d5b622b90e56e9ed7891d36d22debfd0d13a06477dd28650072 */
mlc_status m2c_f3593(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3594 */
/* @m2c source_sha256:36460fce789e4f2c4c7b2abd64dd1de6c03e9f999f10454e0fce0be9d612cc48 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3594(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3595 */
/* @m2c source_sha256:4c56a415336e1b07e363fd0a1a7c25b5af4af6d164a3a3f3c9bec0f43a0ce94c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3595(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3596 */
/* @m2c source_sha256:0b3810fe84354e788c27d88d07178877c253fd90f55e3e72ac4ec88b29327691 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3596(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3597 */
/* @m2c source_sha256:8d62f6eaa61c7ad03453e5fce59adc6d3626000469103a182928c0b4896a82c0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3597(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3598 */
/* @m2c source_sha256:b2c75b2b4b72fa505131a514beb96efd6ee23f8743429fcf4c9a8ac433669586 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3598(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3599 */
/* @m2c source_sha256:091aa871f1b52d4274994b97f14176fd9bb22a7c9b333c3009cb64978cdffd43 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3599(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3600 */
/* @m2c source_sha256:01880dc305f7b09fa0ce879d75f2cd69aa2a612b9df7cc52d5b52d3e731696f9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3600(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3601 */
/* @m2c source_sha256:51aa7b2a8a016a3f34b88a7ce65cf21138793551ecd3f5180121859df06d8e75 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3601(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3602 */
/* @m2c source_sha256:998e95b24d071dc6bb3b13bbd44369a000d272e7b15fdb5aaee5eee9b789f2d1 */
mlc_status m2c_f3602(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3603 */
/* @m2c source_sha256:585750565d5e84d8160ac6d0bad606d183241c9786fdb7974623516bee9cdbef */
mlc_status m2c_f3603(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3604 */
/* @m2c source_sha256:c46069cf1ff8ac2be98992c8de905b7f400de80b46278acaa7fe4d63d40a20b7 */
mlc_status m2c_f3604(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3605 */
/* @m2c source_sha256:b2f6fa85b30d4eb1b593032dccb871e9da2cdc20c9e427fa0b12d8e252488e64 */
mlc_status m2c_f3605(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3606 */
/* @m2c source_sha256:845ec1fee74fe115ea2bfd497eec170b8899e9050fed791c673274aa41300d52 */
mlc_status m2c_f3606(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3607 */
/* @m2c source_sha256:cc3272d70b682af8616f1bd6fc8afb1cdbdecf748b40b193dd76ca146ad828b5 */
mlc_status m2c_f3607(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3608 */
/* @m2c source_sha256:d93d87a4b58b0d56ee929021b872b338c708c88d8cdc23118a29980e8cf7cdc3 */
mlc_status m2c_f3608(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3609 */
/* @m2c source_sha256:31670418a917444816b9da72c921440333a407648d20816d9d830c3972d31c36 */
mlc_status m2c_f3609(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3610 */
/* @m2c source_sha256:80f3e401937b1be2ddb0bd15bfb201ebcca54447b2c92cf1ba78c84e90003ead */
mlc_status m2c_f3610(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3611 */
/* @m2c source_sha256:d2973c7dd44cbf459f135f5cefe6016a315ff228e9003ce0704967e0f780bfba */
mlc_status m2c_f3611(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3612 */
/* @m2c source_sha256:3714dfbc0b2595ac66f2d37bfc7f8f4dca2a4d6cbeb7d6622c0e1ce17b87f476 */
mlc_status m2c_f3612(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3613 */
/* @m2c source_sha256:e1519c1a149a62fa42eaeaa44c81813294590c0b0f679ad10c70884f5181e277 */
mlc_status m2c_f3613(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3614 */
/* @m2c source_sha256:e33623e6d9a448d8e961afff64cb18ce677e88349847b7eef99dfb4b53bdaded */
mlc_status m2c_f3614(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3615 */
/* @m2c source_sha256:c0c6f611f251a27d7faecba765d6d08ea8da3e18c3bc39c468d94ec36b65f376 */
mlc_status m2c_f3615(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3616 */
/* @m2c source_sha256:b8e051939d56d01deac9bafb8fb068d34975b7194fbeeeab4cd1c3c32d7f10e1 */
mlc_status m2c_f3616(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3617 */
/* @m2c source_sha256:94d557e60126e14b46969dd25b6368e2a0a37b8ac0d506b7676ed23eea225bce */
mlc_status m2c_f3617(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3618 */
/* @m2c source_sha256:e1a14b6a20a6b361e273abc3d4f8743ec22f5653fb430ac3ecb3f579ad211342 */
mlc_status m2c_f3618(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3619 */
/* @m2c source_sha256:8228e1904acb672044e42542c853718360668e649fc77fab7617527fe30e372a */
mlc_status m2c_f3619(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3620 */
/* @m2c source_sha256:cf363394ad027394c6b75481bf5fe8b49240196c3d2398b78eb2fdfaa31322a7 */
mlc_status m2c_f3620(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1 = {0};
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__h1);
        if (st != MLC_OK) { return st; }
        /* @m2c src:4 */
        st = mlc_op_add(y, &__h1, y);
        if (st != MLC_OK) { return st; }
    }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3621 */
/* @m2c source_sha256:764e4aa0bd9844ee119fe8cf6e1a4c52e02aac49c13f3eae90b8099d000c1f77 */
mlc_status m2c_f3621(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    mlc_array __t2 = {0};
    if (mlc_array_init(&__t2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __s3 = {0};
    if (mlc_array_init(&__s3, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__t2);
        if (st != MLC_OK) { return st; }
        if (((const double *)__t2.data)[0] > 0) {
            /* @m2c src:5 */
            st = mlc_op_index(&x, i, &__s3);
            if (st != MLC_OK) { return st; }
            st = mlc_op_setidx(y, &__s3, i);
            if (st != MLC_OK) { return st; }
        } else {
            /* @m2c src:7 */
            /* TODO(arg): -x(i) 不在作用域内（参数/返回值/已映射输出里都没有）*/
            return MLC_UNIMPLEMENTED;
        }
    }
    mlc_array_free(&__t2);
    mlc_array_free(&__s3);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3622 */
/* @m2c source_sha256:e66348c060d4456f4e147f18e50f056afe4824dbf1adb4a7827fe034f4a21d28 */
mlc_status m2c_f3622(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    int64_t i = 0;
    /* @m2c src:3 */
    i = 1;
    /* @m2c src:4 */
    {
        int64_t __m2c_iter = 0;
        while (i <= ((const double *)k.data)[0]) {
            if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
            /* @m2c src:5 */
            mlc_array __s1_5;
            if (mlc_array_init(&__s1_5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
            ((double *)__s1_5.data)[0] = (double)i;
            st = mlc_op_add(y, &__s1_5, y);
            if (st != MLC_OK) { return st; }
            /* @m2c src:6 */
            i = i + 1;
        }
    }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3623 */
/* @m2c source_sha256:8069a42bbf3684bcd4b0cb386ec9b0d9c4b30487c618d899daf0155afe502435 */
mlc_status m2c_f3623(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3624 */
/* @m2c source_sha256:77cbf93a6774a4803d0110a41db2e1ea95e7920ae957fcdc9a692d46ca6853c4 */
mlc_status m2c_f3624(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3625 */
/* @m2c source_sha256:9de028e20da31399b4d396b25e91300b04d78023c8472973244dbd34bf0a5b6c */
mlc_status m2c_f3625(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3626 */
/* @m2c source_sha256:24b9fbe77fb0271f25aaf7da8a35df0d0192b0820b2b4fc1cae4ef833f3de2ea */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3626(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3627 */
/* @m2c source_sha256:be08dc8d85b5e67b79326aa29aef83ee556941e0d125bc59618230b70cebd212 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3627(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3628 */
/* @m2c source_sha256:1b4c7c485775799db93b44c717531e60c475ba9f00ac06b6ebf62872b4427c40 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3628(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3629 */
/* @m2c source_sha256:b428d2ab96e279ff1a202f246b376bf347555535a0f373aab63603c3d11fd3bc */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3629(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3630 */
/* @m2c source_sha256:11ef9148175b524c4585177634611e2115092d3fcbebf2da37ab48e85846127a */
mlc_status m2c_f3630(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3631 */
/* @m2c source_sha256:9d3ea14ddcd8881dbc0273481aa1f8181e3eb1c4c6af47e19926d853d6a2c09b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3631(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3632 */
/* @m2c source_sha256:3a331ed2756a6d0157f9ffdf209e2dcaa200e9f4879d654508debde397b1ad69 */
mlc_status m2c_f3632(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1;
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)__h1.data)[0] = 1;
    /* @m2c src:2 */
    st = mlc_op_range(&__h1, &k, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3633 */
/* @m2c source_sha256:ecb1bed2ee2c60876b59a59f942e7777c731a6a0bff51ebd7e8368c5246d7bba */
mlc_status m2c_f3633(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3634 */
/* @m2c source_sha256:7df7a4fa7973b7765a735b541b0dff6e0aa07d0f5b49391fe11ce3ccd13bb85e */
mlc_status m2c_f3634(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3635 */
/* @m2c source_sha256:b10cdbc9a0c4e5e6929f48a2ddfd96c48f2ec7200fb43d0da03849643c96a461 */
mlc_status m2c_f3635(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3636 */
/* @m2c source_sha256:4170f7766fb2c215a173487d5eb4163e40b52d1df4864b68ddb5952f1dbeda71 */
mlc_status m2c_f3636(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3637 */
/* @m2c source_sha256:a59aed5a418646b98c579d8e0878bfa590206aa9edc830e9d5307da187fe97bc */
mlc_status m2c_f3637(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3638 */
/* @m2c source_sha256:8a6e672229c574a5565632cfbd8781e107f22a0584eadd350195de77fc748c6c */
mlc_status m2c_f3638(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3639 */
/* @m2c source_sha256:042d712eafd17a3c01fdb54aa588bec2b4c23b888a4cf990a70debb09765b268 */
mlc_status m2c_f3639(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3640 */
/* @m2c source_sha256:45bfbe21ef67fe1f732062ca6f985771fbda317e9eb0a72425c38b0bed379da4 */
mlc_status m2c_f3640(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3641 */
/* @m2c source_sha256:94fc839f33511f1558d7bf1524003b97143c3159a71cc8aaaec56fbc97dcf3a9 */
mlc_status m2c_f3641(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3642 */
/* @m2c source_sha256:9e6fcda1a2237984c2bcd459bd20d628a73b0eb2de93a6b9015767ac9303e5aa */
mlc_status m2c_f3642(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3643 */
/* @m2c source_sha256:371507d8255c90022757b8f4ab81412f63df2344506b577670ebfb22358afda8 */
mlc_status m2c_f3643(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3644 */
/* @m2c source_sha256:8ac168354a256875165d3da0f087cbd701eefa4eb4f832e9f146af8613fa81d4 */
mlc_status m2c_f3644(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3645 */
/* @m2c source_sha256:21a587ecee54624ec12b994d8a83c437d1d3bc2e7a1ae4ddb504e56c5aac51ae */
mlc_status m2c_f3645(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    mlc_array A;
    if (mlc_array_init(&A, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&A); ++i) { ((double *)A.data)[i] = 0; }
    /* @m2c src:3 */
    mlc_array B;
    if (mlc_array_init(&B, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&B); ++i) { ((double *)B.data)[i] = 0; }
    /* @m2c src:4 */
    st = mlc_op_mul(&A, &B, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&A);
    mlc_array_free(&B);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3648 */
/* @m2c source_sha256:003f6378f32026b4ca5f0e95ffa8af24b067b13c6cf0452518a9ca9eb7481192 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3648(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 1;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3649 */
/* @m2c source_sha256:db5e49da8fbb6c9c052ec4ce715591a6ba6efe6530ea25a1e583b2a167845399 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3649(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e1 = {0};
    if (mlc_array_init(&__e1, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e3 = {0};
    if (mlc_array_init(&__e3, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k2;
    if (mlc_array_init(&m2c_k2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k2.data)[0] = 7;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 4;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 8;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k2, &__e1);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_mul(&__e1, &m2c_k4, &__e3);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_sub(&__e3, &m2c_k5, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__e1);
    mlc_array_free(&__e3);
    mlc_array_free(&m2c_k2);
    mlc_array_free(&m2c_k4);
    mlc_array_free(&m2c_k5);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3650 */
/* @m2c source_sha256:39c48252b46b5aa8b3bfd5404bb1fa4f505717f68fcc085f07890d1bf458a516 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3650(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 1;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3651 */
/* @m2c source_sha256:6b60282e6b9a840b66b184366dd83f148a896022595d435522b9325dea57d521 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3651(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 6;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3652 */
/* @m2c source_sha256:555935b91ffcdbbfb9b334fc553869827acfff852ece5500bac0b2096e117fb3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3652(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3653 */
/* @m2c source_sha256:2f3a7b1878049992510604892c735a49f6bea1173b0b9f50827ca2ed75416ec9 */
mlc_status m2c_f3653(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3654 */
/* @m2c source_sha256:5f385d0014e8e65ea931bcb6b5fc0ab255e7a23420062d3b7f6603ec5f7966af */
mlc_status m2c_f3654(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3655 */
/* @m2c source_sha256:681d869115c409ad37e267e95ce53feabc618acb3c6756ba83831beca3be9154 */
mlc_status m2c_f3655(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3656 */
/* @m2c source_sha256:082764c27448b6ba2159059d02db03d239b98c9088ef366cdf4530b6261a7dd6 */
mlc_status m2c_f3656(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3657 */
/* @m2c source_sha256:f8e8569d214d8908108b78527c5d21b1d51471e918191475167a4a20bfdaa806 */
mlc_status m2c_f3657(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3658 */
/* @m2c source_sha256:afb488ca0979666f539a9efe3dc0cc0c5ba2ea9bc18b8095dcad4513babb9b5c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3658(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3659 */
/* @m2c source_sha256:cb5be17497c4000393e4cfebbb904edc7b8db478ce8759ac77a407a9aaf0aeec */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3659(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3660 */
/* @m2c source_sha256:bd679c070d1d98adf9225d028ead9d807a292504aa8edf5e292955aafe6ecf1b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3660(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3661 */
/* @m2c source_sha256:1c10ab795f6677d9fd54c9984d9ab6713804ec7deea9cbb5a2771405002c16a0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3661(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3662 */
/* @m2c source_sha256:dfcd3f8963a5ea50ea4d48aa6a12e29c3dfce2b0508dfbd44eb9a58f6c4e7e41 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3662(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3663 */
/* @m2c source_sha256:1a18b0077452e03907cc58b82dd488d0d993fcd3a3048c99e573c3f4281c266d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3663(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3664 */
/* @m2c source_sha256:5f8ba162827f140db2cbebdd2527b508c05df510b3f0cf215e399f6c672bc836 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3664(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3665 */
/* @m2c source_sha256:2e76f8d739421ef52d2e06a1d1ee9d2a805a3316c03196cf6ea69e04eefbb0e2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3665(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3666 */
/* @m2c source_sha256:bb5e0c69bd39377f6cc59e3e6d9115a0fdc003037358ebd1de03c67b3d104b73 */
mlc_status m2c_f3666(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3667 */
/* @m2c source_sha256:6f3dbec2a0c012bcc39bcce39de74902b1623181ca091708fcc879cd1d013185 */
mlc_status m2c_f3667(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3668 */
/* @m2c source_sha256:da4e7b01ead98a36995227d3b837bc0482d5ec8f23c1dae9d21fc9dc725c63a6 */
mlc_status m2c_f3668(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3669 */
/* @m2c source_sha256:660bc5a90b3b3941d86fbe27f4ab620155e4e840e6b5538b0b8b2908d423af4e */
mlc_status m2c_f3669(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3670 */
/* @m2c source_sha256:b6671f89c737f8d768aa1ee193c8f3d1315df8b8ee31ed3d1ac2b30c185019f3 */
mlc_status m2c_f3670(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3671 */
/* @m2c source_sha256:c898abd6e56a39d18e9dda9c6c6b8597241640064611a937164c8192b28309c0 */
mlc_status m2c_f3671(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3672 */
/* @m2c source_sha256:f5b84ca887a97bb1cd98e93fba763954bb19d6bc2e64855b038096a1ecf62284 */
mlc_status m2c_f3672(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3673 */
/* @m2c source_sha256:b46845e04ac7d1ac1e8196215e051c9642cfe39b25806d17fdb33518823c1ce7 */
mlc_status m2c_f3673(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3674 */
/* @m2c source_sha256:630d914bef325722c54c8dd280417ff0d028801a1697bae662d6feaae26d0871 */
mlc_status m2c_f3674(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3675 */
/* @m2c source_sha256:1940e34581e546eb8b0edf20e9e4a4c7df7e3eaf8f281dcb2dd8ba4ec48836e5 */
mlc_status m2c_f3675(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3676 */
/* @m2c source_sha256:e5974fe217d2f5cee7b1d334ea298c28bf4bd4872b8de6fa6e614845daffb953 */
mlc_status m2c_f3676(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3677 */
/* @m2c source_sha256:430e8fcc81c4628876824f12e23599aec0ab68a67ae129f7cbbe35ec6c79b56d */
mlc_status m2c_f3677(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3678 */
/* @m2c source_sha256:167408682f11d336c4ffc0de7e6aab12ae39292fa8206fb88ce627702b72e2f9 */
mlc_status m2c_f3678(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3679 */
/* @m2c source_sha256:33048259cd50253847ee2b925c834dc891b8691d987b79f26d74330945555c2c */
mlc_status m2c_f3679(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3680 */
/* @m2c source_sha256:a957843fbf2d5920cf49ae48957b4c2140a90afd78c83d67df0f6a27550cc9cd */
mlc_status m2c_f3680(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3681 */
/* @m2c source_sha256:5c75ea14e49f271bc0f56bd3735c10fb1399dd94838838bfeeff974d88d3526f */
mlc_status m2c_f3681(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3682 */
/* @m2c source_sha256:5c301f5cffda1e9d53655882390c6c141bcfc8b60a72cf8391fb682f809d86a0 */
mlc_status m2c_f3682(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3683 */
/* @m2c source_sha256:39f9810c3de82524a37a9364e44f8c2d042d067e63f8dda9b8b287bc6b414bf8 */
mlc_status m2c_f3683(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3684 */
/* @m2c source_sha256:8f0a577ab228af10de680d58f08806c280795444e4794d388c872e36dbfc9eed */
mlc_status m2c_f3684(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1 = {0};
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__h1);
        if (st != MLC_OK) { return st; }
        /* @m2c src:4 */
        st = mlc_op_add(y, &__h1, y);
        if (st != MLC_OK) { return st; }
    }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3685 */
/* @m2c source_sha256:31f66af9bf869e2fe9e78fe543345d3dc6201ca1b03198241cad97d088cf3672 */
mlc_status m2c_f3685(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    mlc_array __t2 = {0};
    if (mlc_array_init(&__t2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __s3 = {0};
    if (mlc_array_init(&__s3, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    /* @m2c src:3 */
    for (int64_t i = 1; i <= (int64_t)(((const double *)k.data)[0]); ++i) {
        /* @m2c src:4 */
        st = mlc_op_index(&x, i, &__t2);
        if (st != MLC_OK) { return st; }
        if (((const double *)__t2.data)[0] > 0) {
            /* @m2c src:5 */
            st = mlc_op_index(&x, i, &__s3);
            if (st != MLC_OK) { return st; }
            st = mlc_op_setidx(y, &__s3, i);
            if (st != MLC_OK) { return st; }
        } else {
            /* @m2c src:7 */
            /* TODO(arg): -x(i) 不在作用域内（参数/返回值/已映射输出里都没有）*/
            return MLC_UNIMPLEMENTED;
        }
    }
    mlc_array_free(&__t2);
    mlc_array_free(&__s3);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3686 */
/* @m2c source_sha256:dd3399f50aab0a122a6ce93a7d405908bb345d43a7427bbad20917f4e3ed6aa4 */
mlc_status m2c_f3686(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)y->data)[0] = 0;
    int64_t i = 0;
    /* @m2c src:3 */
    i = 1;
    /* @m2c src:4 */
    {
        int64_t __m2c_iter = 0;
        while (i <= ((const double *)k.data)[0]) {
            if (++__m2c_iter > 1000000LL) { return MLC_ERR; }
            /* @m2c src:5 */
            mlc_array __s1_5;
            if (mlc_array_init(&__s1_5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
            ((double *)__s1_5.data)[0] = (double)i;
            st = mlc_op_add(y, &__s1_5, y);
            if (st != MLC_OK) { return st; }
            /* @m2c src:6 */
            i = i + 1;
        }
    }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3687 */
/* @m2c source_sha256:0db87d928bbf63e33f8f30d415320135bc92a3ef8b78c1db1019ca72dfc1f4bc */
mlc_status m2c_f3687(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3688 */
/* @m2c source_sha256:d240031686d250ff9c3514dbe60064c95dde37573e0109f506923ae923a8284c */
mlc_status m2c_f3688(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3689 */
/* @m2c source_sha256:96c0bb5ce86bb1a117dc2a76e6a8295f6871e6f1c3266b63b7f1ee55109e7ce2 */
mlc_status m2c_f3689(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3690 */
/* @m2c source_sha256:b2e088d3d96506c19a6f365a5e1922bad34c387db3ba84826c408df49aa1a544 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3690(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3691 */
/* @m2c source_sha256:b31b728b6361d9e2e66e010acf6d28d630520f8a13f98a37e010ed9a1764d42c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3691(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3692 */
/* @m2c source_sha256:db3ca0add29f704df741706ce5e945afe80eb2902a58a22543325e2cc7c5f5c5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3692(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3693 */
/* @m2c source_sha256:942f1fd5e4b361159689b42a38bb204dcd1b7431742d4d5b1adb8a16396439b9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3693(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3694 */
/* @m2c source_sha256:225e3995ebf1f3db4169efcab394c75590c6a57803b9caf0dec02977288aeb9b */
mlc_status m2c_f3694(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3695 */
/* @m2c source_sha256:a94943f67545c9835c117e52262616b5741d49f74b2947db56f108ca7fa4fe8d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3695(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3696 */
/* @m2c source_sha256:e514f8605ee8693226a795549a71b9e135a73b36839c5ad60fad861ad8583770 */
mlc_status m2c_f3696(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    mlc_array __h1;
    if (mlc_array_init(&__h1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)__h1.data)[0] = 1;
    /* @m2c src:2 */
    st = mlc_op_range(&__h1, &k, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__h1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3697 */
/* @m2c source_sha256:eebe69c1884ef8848b00e433497e57401fd95ad032604f7aba1447aa5b452044 */
mlc_status m2c_f3697(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3698 */
/* @m2c source_sha256:07b42a42a888a9e76ada3358aa74f72027e5659662d001b36d5a936c12d266fd */
mlc_status m2c_f3698(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3699 */
/* @m2c source_sha256:c109955d9ced156a42f5f9d4ce41e88344f03b1573c2c7ab014333fc3bbabccf */
mlc_status m2c_f3699(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3700 */
/* @m2c source_sha256:3ea5e7533cdeb4513aacd7d8257d3f5221c877e2ce102961d3c0309dddfd5a9e */
mlc_status m2c_f3700(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3701 */
/* @m2c source_sha256:482ebd50cd0fb906ffc85d14baac934d9c9f0777831fbf228549f250fbaf991c */
mlc_status m2c_f3701(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3702 */
/* @m2c source_sha256:212561b962464f9cf61f2ed95f67b05415abe34510c23c1d58a62964b72a4097 */
mlc_status m2c_f3702(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3703 */
/* @m2c source_sha256:1469863ccc23502aa77cdafb0cd9494b73cdbb0ecfaa4f88da88596835b69be0 */
mlc_status m2c_f3703(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3704 */
/* @m2c source_sha256:284e1f3bf15d4106bdb62c808bb742f669983a13f80611c3565974361f434ab6 */
mlc_status m2c_f3704(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3705 */
/* @m2c source_sha256:6da4fbff920a52266210fdc2e33452a1ee87285ab24296f5c17421cc606807e7 */
mlc_status m2c_f3705(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3706 */
/* @m2c source_sha256:8e6177b94bdb3303517e3f2aa116d95920cc9b47e9960337bba929c2e1e17267 */
mlc_status m2c_f3706(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3707 */
/* @m2c source_sha256:af08148ec5cd9e960b93e0242e80b5ba47f078c766bc80fad2c0d41117dca90a */
mlc_status m2c_f3707(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3708 */
/* @m2c source_sha256:7af701a1bde32187e0bbc6d96b11a55da8128aa3e2fd510e12ade78f7dee08d7 */
mlc_status m2c_f3708(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3709 */
/* @m2c source_sha256:e1d4d87f7d5eacf11c1e4cca8e881f3ad8d7303fa3d515a5146ca190c71cfbbf */
mlc_status m2c_f3709(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    mlc_array A;
    if (mlc_array_init(&A, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&A); ++i) { ((double *)A.data)[i] = 0; }
    /* @m2c src:3 */
    mlc_array B;
    if (mlc_array_init(&B, MLC_F64, 2, (int64_t[]){2, 2}) != MLC_OK) { return MLC_ERR; }
    for (int64_t i = 0; i < mlc_array_numel(&B); ++i) { ((double *)B.data)[i] = 0; }
    /* @m2c src:4 */
    st = mlc_op_mul(&A, &B, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&A);
    mlc_array_free(&B);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3712 */
/* @m2c source_sha256:7ec0a05fcc0dd679ea4c003e55e8900ffe9cf869fb55f30d3bae48052b0aaf2c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3712(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 0;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3713 */
/* @m2c source_sha256:17e1428355445adb9fb428fc97d3446d164d1ce2e6f71c5c468914485fa2ada4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3713(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e1 = {0};
    if (mlc_array_init(&__e1, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    mlc_array __e3 = {0};
    if (mlc_array_init(&__e3, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k2;
    if (mlc_array_init(&m2c_k2, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k2.data)[0] = 3;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 3;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 1;
    /* @m2c src:5 */
    st = mlc_op_add(&x, &m2c_k2, &__e1);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_mul(&__e1, &m2c_k4, &__e3);
    if (st != MLC_OK) { return st; }
    /* @m2c src:5 */
    st = mlc_op_sub(&__e3, &m2c_k5, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&__e1);
    mlc_array_free(&__e3);
    mlc_array_free(&m2c_k2);
    mlc_array_free(&m2c_k4);
    mlc_array_free(&m2c_k5);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3714 */
/* @m2c source_sha256:ccb888b1b9b8c41d687ba13ec96d5307e50baee949cc6acd6d4b779cecf2ec06 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3714(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 2;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f3715 */
/* @m2c source_sha256:6c9d7e89ffc99809d3c2058eb9d51b47ae32bfff05323600867935ead7754d18 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f3715(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 9;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}


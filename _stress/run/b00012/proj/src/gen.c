/* b00012 —— 由 m2c 生成，勿手改 */
#include "b00012.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4954 */
/* @m2c source_sha256:dc02fbf713dba705901eea0ec0eb419778e681bf6c27683f51ca231c0fdcbff7 */
mlc_status m2c_f4954(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4955 */
/* @m2c source_sha256:1d2927a459149e8f3b0f8bbe0c2048922b418f991386fd8dfeaab26b20cda618 */
mlc_status m2c_f4955(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4956 */
/* @m2c source_sha256:6c47bf3453353153b891bb7e9bb6022fe1c421bdb6ccd221d7851c92538910a5 */
mlc_status m2c_f4956(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4957 */
/* @m2c source_sha256:a78db4b9cd084b77a78f9fb4f2d4ccfe93d8e7186656cdd7677a98b6f6dc9015 */
mlc_status m2c_f4957(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4958 */
/* @m2c source_sha256:cc64ebd3c896bc1f998ca579b4d90f15652f08916c1d60b49464c3f13faf0394 */
mlc_status m2c_f4958(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4959 */
/* @m2c source_sha256:667ade2590019af6b9f99c89c7e41342d7e761d516b5a19d4b6cae6c28d6e535 */
mlc_status m2c_f4959(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4960 */
/* @m2c source_sha256:f288989aaf29db0b976498a38c75c3905c9f085cfa968d5240a043d20fae47ca */
mlc_status m2c_f4960(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4961 */
/* @m2c source_sha256:bafdd72bd435fa911f5441bab5983c35f12efbcd66d416d4e905419f1b5e78d4 */
mlc_status m2c_f4961(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4962 */
/* @m2c source_sha256:00577bfc50ace9b0b65599e56589c0f5ffc3892665858d460438221af7b0fb26 */
mlc_status m2c_f4962(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4963 */
/* @m2c source_sha256:e5a41766b79b6e41ff44ac5dc252c767acd9e527d2c7a97e9d5c14d609d353de */
mlc_status m2c_f4963(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4964 */
/* @m2c source_sha256:2a932920dab1cffaa7d8578063760d4b4036eecf4cd011ae8346dc4830e57f05 */
mlc_status m2c_f4964(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4965 */
/* @m2c source_sha256:ce6d47a7c643310528e80ac19dac403ac86c526bddbc27cc9205b88b4644f2e6 */
mlc_status m2c_f4965(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4966 */
/* @m2c source_sha256:b16d964681d68001d0001e2d93f3ffba204150c2ad6d17cba1ad746bf80f841a */
mlc_status m2c_f4966(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4967 */
/* @m2c source_sha256:eae2941121300290c3c0cb1c1a0e18f63ec62da9a0abf8184f28db7e202b17d4 */
mlc_status m2c_f4967(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4968 */
/* @m2c source_sha256:f88a759e1bd9a838a51e0897620c3fd99181f15b98d892a5b10da684a507c596 */
mlc_status m2c_f4968(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4969 */
/* @m2c source_sha256:8ec1dd86ff73863a9c4c99791a744bbeba91b7c64e6c2eba18291c76b6f3ddf4 */
mlc_status m2c_f4969(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4970 */
/* @m2c source_sha256:79e62b51464b4b66d1caa0a94ded648d692c94877c643cbd4efec1b20e0436ff */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4970(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4971 */
/* @m2c source_sha256:8a326d8cd53601802a09153af3a2328ca7073a35c49a73e36f86bf7c5fb4bc52 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4971(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4972 */
/* @m2c source_sha256:364d8efeac887034edae3f5d315574e0e703d63bbae0de2a9cbd66158bf4ef1b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4972(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4973 */
/* @m2c source_sha256:3624926f18d3570f4d861c766e82b6e839aeb6d3b2ff92657664db828b804fd4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4973(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4974 */
/* @m2c source_sha256:aea6afcb55eeec1faff7ab722c16c0a28b946631d01c5b388edfeed61cba8d56 */
mlc_status m2c_f4974(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4975 */
/* @m2c source_sha256:c3c21bfbf7475f7df9d3dfb32e144bf3e7886631e57bd9d7af96926c000daf30 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4975(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4976 */
/* @m2c source_sha256:b042e54c4c2af190a1f58f87a7de6a92e372aeda3183d071bc303ebb40511b99 */
mlc_status m2c_f4976(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4977 */
/* @m2c source_sha256:eddd5305b0c13ea80b5517cd2a0e673c634217a23d772369d9f46ae8356d72d5 */
mlc_status m2c_f4977(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4978 */
/* @m2c source_sha256:64f0321995c98d0e9764d77b9c069b012825a20efc26b4a8d135ffd8de28a564 */
mlc_status m2c_f4978(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4979 */
/* @m2c source_sha256:cb8a1a2959196a6cec9cd849375cfaac700409d7a71bb72e2675c05965b0dedc */
mlc_status m2c_f4979(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4980 */
/* @m2c source_sha256:57d17d0d1f083bcdde3a8b070a144c9e97130c743df2131f393333e00e87bf1e */
mlc_status m2c_f4980(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4981 */
/* @m2c source_sha256:bec269f7aeb1f3054aab1c4558454469c62b4bc4b140643baf68ff748c394858 */
mlc_status m2c_f4981(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4982 */
/* @m2c source_sha256:b19fededececcbeb2c64ef658a89cb61c4f944e6977586c9ec1b2f4931dc92fc */
mlc_status m2c_f4982(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4983 */
/* @m2c source_sha256:4add6ec09715145e7bf8b6cfa7d5a4b527297f4e02a9fcab0ce78df33612caeb */
mlc_status m2c_f4983(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4984 */
/* @m2c source_sha256:83eec978d4ac6e523d54ba6e516195ab8dfdf504a703f3857b7f16a49775f4e0 */
mlc_status m2c_f4984(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4985 */
/* @m2c source_sha256:3389e0f2d87e5622c76cec83ca7f87eefc0f6713baded429051f19c326fed0e9 */
mlc_status m2c_f4985(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4986 */
/* @m2c source_sha256:99386776021e4e78032f3d1fcdd15d0958df14d594b45f53858eb42a000f0d7a */
mlc_status m2c_f4986(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4987 */
/* @m2c source_sha256:958c4252c828e3c5e3173ed048896de39d8510e5ef79d8858ecff8da5480b738 */
mlc_status m2c_f4987(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4988 */
/* @m2c source_sha256:a0c65b9c943a87b36d8c1e38098d3337e766d3c9204647bb423e9005e42e17fd */
mlc_status m2c_f4988(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4989 */
/* @m2c source_sha256:377a5ba47c94f7517a9a8018e8ca181306a05eade4e545bfa1f29b1b3119035b */
mlc_status m2c_f4989(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4992 */
/* @m2c source_sha256:53102100a21ae4f4c548bbc54a7db1d9b8ec8459fa5ad3c8091cafc769ade87b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4992(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4993 */
/* @m2c source_sha256:f899c8b5fe19d23c800b303efac729cdc97eea2ea0374b459077a49ecd07e4ab */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4993(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k2.data)[0] = 5;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 1;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 6;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4994 */
/* @m2c source_sha256:292f3b1cb623eff4c6e9708b8dcd5dbc23859efc297cde668f48112e0bd917bc */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4994(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4995 */
/* @m2c source_sha256:58ac3cedaabc8e84510a7e2d410984f3bb1d306ee55ad5162889348348868645 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4995(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4996 */
/* @m2c source_sha256:4f45ac45a99f7326a4713710e44b6a3bf23232f16f396e2f3dbf9b200a5ddcc2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4996(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4997 */
/* @m2c source_sha256:40ac73e284f7e03dfc79f68a98eb3bdf7f3d41c04c78530290acef80e5633747 */
mlc_status m2c_f4997(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4998 */
/* @m2c source_sha256:5305f1f8c1b73ae5eef6f3bca77979bee7ac62ee28c19de1d010fe414841d92c */
mlc_status m2c_f4998(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4999 */
/* @m2c source_sha256:09b1c707fc6e1b74f6cbcf7f083652a7d7085dbd51bec307a4c36e217cfe1d3a */
mlc_status m2c_f4999(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5000 */
/* @m2c source_sha256:0e2ed1ec7f5bca361d8c251248487135aa0d8d5cc8e20128080e12dbd9ef48d4 */
mlc_status m2c_f5000(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5001 */
/* @m2c source_sha256:687bb825ae534bd892fb9568ebacdb26c338a04707de01ea1669ab0ba851b9b8 */
mlc_status m2c_f5001(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5002 */
/* @m2c source_sha256:61c14f086d5364584d048a3c46d50dc64f599a955a5f0ba92517dead4da46a58 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5002(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5003 */
/* @m2c source_sha256:1876e8c49378e28650a9b2ed889fa3f014abafb76d967f0e92fe250908e4ffbf */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5003(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5004 */
/* @m2c source_sha256:a0a0c18768e306eefe61b7eb302ec4602ce47245a29d379d739bc330eabd9264 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5004(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5005 */
/* @m2c source_sha256:835275c5be610ac9019e69ddb2b16d8acc25358a1ccbc33dab1ee559d19615c0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5005(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5006 */
/* @m2c source_sha256:084753bff96c6972b3a08c098cd8c21c697789e321db28dc9c5bac55767a3b8f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5006(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5007 */
/* @m2c source_sha256:8a7fd174463861c3773b4d8af2ae2be18496f1cd06f6cf8df313ab31d40629ba */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5007(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5008 */
/* @m2c source_sha256:2ef3366d0aa365b6aa1faa2727a2b647a94a09c276e91e3ccd2ff8dc2a2005e4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5008(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5009 */
/* @m2c source_sha256:d09836fda1efa72541777aac3602b4e9644cf656f055726e0fc45d055790e211 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5009(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5010 */
/* @m2c source_sha256:a3b2fe23d1ff580205f648f4c45fa07be100145771e431d40345c039e72275b6 */
mlc_status m2c_f5010(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5011 */
/* @m2c source_sha256:c383536f708275c37b0d9b417a3b509033f3a32ad32409314057945fc3db8513 */
mlc_status m2c_f5011(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5012 */
/* @m2c source_sha256:2d9b1a5c98f84a2765a96b5f8f254abe9fac3c0b2f01fd496120cf4cb83372db */
mlc_status m2c_f5012(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5013 */
/* @m2c source_sha256:5059cbbabefc9abee34fe322ba073b80ecb4b5bc5ba8fb9e39b4e36d91ac6dbd */
mlc_status m2c_f5013(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5014 */
/* @m2c source_sha256:8c911b522e9f2dee5ca0b4f9354b415d6a451366609a5178feab4c62c1cb62ac */
mlc_status m2c_f5014(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5015 */
/* @m2c source_sha256:2743251470ee563f3f8c838244ac472edcfe9969f223e66bf055a77309cb682d */
mlc_status m2c_f5015(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5016 */
/* @m2c source_sha256:15db924e27b9831f4ffe278aee2002c991aef218c5073f104e3d8285ef70b2f7 */
mlc_status m2c_f5016(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5017 */
/* @m2c source_sha256:ac49132ba967aa54b42f62bb3530fe3fc76b8e641c7d82e3f8c26e9f467603c1 */
mlc_status m2c_f5017(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5018 */
/* @m2c source_sha256:4331cdc1274c8d7c2ccc69e0a8bc23870965cd7317abfaa1df0a22afda3f4383 */
mlc_status m2c_f5018(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5019 */
/* @m2c source_sha256:91202d492989550bb1774728e8a3cf4ca0c8f007b4ba596829ac4a5d6a9da72d */
mlc_status m2c_f5019(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5020 */
/* @m2c source_sha256:5921da51aece2ba89ad0ed82ada52327352243a9d8d5824e9bca2c31be973043 */
mlc_status m2c_f5020(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5021 */
/* @m2c source_sha256:84fef8193d348974827b617e3e1e98920f04c676b57a6819156bf776157960af */
mlc_status m2c_f5021(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5022 */
/* @m2c source_sha256:2124de635daff3fc8865706cf48e5b967e53dc169411fa8d72f0b06f13a80fa4 */
mlc_status m2c_f5022(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5023 */
/* @m2c source_sha256:692742dd6af34c50bc591b70d57b6b1519277dd586f18b36b3053d5edab9da0c */
mlc_status m2c_f5023(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5024 */
/* @m2c source_sha256:5f60d624db8bacd6b1366ed63037b1a39e26934ef8b0ae4ea3238d4b3267a6a2 */
mlc_status m2c_f5024(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5025 */
/* @m2c source_sha256:68422181e4ec96237602620d106855b23cb8e6438cc313057c4e639f3aabea39 */
mlc_status m2c_f5025(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5026 */
/* @m2c source_sha256:da4c2c8a65ffea2e86697275b1a53ee3d94b5138cfbe29f65f36fcca12fe33bf */
mlc_status m2c_f5026(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5027 */
/* @m2c source_sha256:3c6c2780a629bf135514c546d9d275c3bc9ce4e1551f67383e730eb8cc8ce16a */
mlc_status m2c_f5027(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5028 */
/* @m2c source_sha256:59ca3a21810444ad1ee0a445dcff9f4f2aab30cd886e29e995f2f1f55b0cb573 */
mlc_status m2c_f5028(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5029 */
/* @m2c source_sha256:6fe8c7e24f7b8d1093eb9f59e4b38efcf9740798e958a06ee6e27784f0a6339a */
mlc_status m2c_f5029(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5030 */
/* @m2c source_sha256:f7353bacf7b59d389296471176109b34e82d3833c88adce7fa65a816f0bdb86c */
mlc_status m2c_f5030(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5031 */
/* @m2c source_sha256:0266b97eaf33478c95844a143fb76e7f7342af3fce387891419ab564d3cf5f0f */
mlc_status m2c_f5031(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5032 */
/* @m2c source_sha256:39c67015154bd5366ddb7efc7035966eb27c65f37d83e1237febab0bfc43636e */
mlc_status m2c_f5032(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5033 */
/* @m2c source_sha256:7101109fd05471e4e096bdff779d0c7e882f423b953945d547c6f4135fa628f5 */
mlc_status m2c_f5033(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5034 */
/* @m2c source_sha256:e7e7d151ac7a10abc81f6a7dbaabe6c72c7a02b06786ece86ad34dd0614a6ba9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5034(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5035 */
/* @m2c source_sha256:3700342f5b115af5505d0651544a55f7ccb002a006c07120f3705c1052c2c27f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5035(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5036 */
/* @m2c source_sha256:cf31d37223705859d5322674418a7bafc098b003d57aa26e4d8010f2325f3346 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5036(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5037 */
/* @m2c source_sha256:22fa2c599ed439cd9a86920816154bfa13dc0231be752a15050116ed936b4006 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5037(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5038 */
/* @m2c source_sha256:7c258a116ac0585a88c09812778586cb8b759a01abe6f336c32854e52bee2eb5 */
mlc_status m2c_f5038(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5039 */
/* @m2c source_sha256:3d385b29acc8e995bf722a5d8213275e0c977daeedc241ca8cf72f9dd588b6cd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5039(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5040 */
/* @m2c source_sha256:18869c6e9135d7244f7326eeda06098efb92c0fa88e6607fb91df6b3f6d91881 */
mlc_status m2c_f5040(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5041 */
/* @m2c source_sha256:70a46bacd6e6b22610de65c0ed5a73639ccf1e5ec488600e02188d86d4bd7fe3 */
mlc_status m2c_f5041(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5042 */
/* @m2c source_sha256:1ba12cac35f78006a7697a78b7ac158be4b1a89cbe62605cd831c7779c13f4a0 */
mlc_status m2c_f5042(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5043 */
/* @m2c source_sha256:90c305c0b894a62a3db4a8a902f9b1ababf8ca94647612d7a410375eb7bb2d91 */
mlc_status m2c_f5043(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5044 */
/* @m2c source_sha256:4808b167e3841cd10feaa021c7cad3736837f9c64a0be37a4fed209e733f00c5 */
mlc_status m2c_f5044(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5045 */
/* @m2c source_sha256:2de6727bbc7596b1ecaf47378be0dcecd6b2ff93ca5e390baa5ba20ed6361fbe */
mlc_status m2c_f5045(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5046 */
/* @m2c source_sha256:a0bfd905b90e6407b616ded11c21fba92756e00a894d05ea5f3d0e820ace85fd */
mlc_status m2c_f5046(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5047 */
/* @m2c source_sha256:57c90c0f00ba0e563f145525351787c290afd11b4e81b027ceed364cedf2e1c1 */
mlc_status m2c_f5047(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5048 */
/* @m2c source_sha256:5a7c5d6dc5825bd0d0d786a00618f0aed1d142aea7204ad744885444172bf8fd */
mlc_status m2c_f5048(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5049 */
/* @m2c source_sha256:febf2c0f9527bfa6e2109c4253f305f4277b5420e09e7a48396f856e8d8da209 */
mlc_status m2c_f5049(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5050 */
/* @m2c source_sha256:30a40dace8a39b7f95851311f7f2c37e8de3b1c4e83aaf195cce673ae5612064 */
mlc_status m2c_f5050(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5051 */
/* @m2c source_sha256:2300d2f7252c3c2726a8cfca8ec46210e1885dd90c07ac3d3d0b192cbe9eb178 */
mlc_status m2c_f5051(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5052 */
/* @m2c source_sha256:513a0fe178ef79f370bf79e720412088dec58cfa67b003a94142fd6392632f80 */
mlc_status m2c_f5052(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5053 */
/* @m2c source_sha256:de83ceb0feba7a4fe54ac2c032015a5e7474b6a289252574e81767f126ef4e5e */
mlc_status m2c_f5053(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5056 */
/* @m2c source_sha256:dc82bdbe51125989c9934c3bf4413a662de2d4174cf7245e54a4c5a70d147fad */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5056(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5057 */
/* @m2c source_sha256:64c09e3c73993cf6e62f9ce390c11d0c845faff6ca3bae89250f70c4c204881d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5057(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k2.data)[0] = 4;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 4;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5058 */
/* @m2c source_sha256:378ca48aafc90a78a9726c26b26c3e24c7364b209975d8eaf77b1d0a3de99316 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5058(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5059 */
/* @m2c source_sha256:c08a9bf702b85a3b9f5e8de5f6a10a5c759ec8331f01d796491d5f0b0b72a66d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5059(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5060 */
/* @m2c source_sha256:02d7b95120316da2cb5c974e03f76243a0f2e9d26052f329a79b6064fe7a8983 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5060(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5061 */
/* @m2c source_sha256:53bef16becd7e1f9bfeed9806e604ac6fc7a2637162f5e1f9c1351fb6e5fe864 */
mlc_status m2c_f5061(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5062 */
/* @m2c source_sha256:909cd5f5fbaa757a3ea6e459f011f6eef69d31f21f11b9069a95cd92e7f40cb7 */
mlc_status m2c_f5062(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5063 */
/* @m2c source_sha256:7a4a04b3fe6ed86175fa5c30afa6d1c77fc5d4b488e4a010331ed1cb6283e775 */
mlc_status m2c_f5063(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5064 */
/* @m2c source_sha256:1bc18dab70481b9b94ec0134af073ee6680f7eef0cb6fc05e1724d5e53c76050 */
mlc_status m2c_f5064(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5065 */
/* @m2c source_sha256:b5d94bc4d45e6bc4915ce54aa2e65d1e61ff0282a912d1d460985b6c938987ff */
mlc_status m2c_f5065(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5066 */
/* @m2c source_sha256:9a4b8fcc5234517f450527126e9a8c1b7f2ab4ad72653d166c097a18332d3ee9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5066(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5067 */
/* @m2c source_sha256:f3b956839b4c70c1a482cffb815bca0528f2e1bd942cd1fbf0cdc04196c86a71 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5067(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5068 */
/* @m2c source_sha256:4ec8f3099bd08cb61fe80003a628e4f41be90d97b311f90c4766ff04b2edc6bd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5068(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5069 */
/* @m2c source_sha256:d381de43b0bea87c2aa119162d25b3a8fb9e48ef2281b7e7f9208dd47dd7cea7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5069(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5070 */
/* @m2c source_sha256:7bebb698f03dd6c17f39128e432cb19ecf8d8b06eb0aa15619ffe9015959f3cc */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5070(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5071 */
/* @m2c source_sha256:acb5c6da430039f5b1525e763563834ce268903c035f93050025a2aec6576d5b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5071(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5072 */
/* @m2c source_sha256:71a989d098503192efc3d4bc0236f22d1cd52340a099b44d064118590876f650 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5072(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5073 */
/* @m2c source_sha256:f506f1089a81bc9a7afbf414bafe00906ccf2a2a40a89fb258d9ac7472728d8d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5073(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5074 */
/* @m2c source_sha256:6d05991ea8761fadb3a6845aa86b6b27ff94215e1a24b6d73754fc916c24e828 */
mlc_status m2c_f5074(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5075 */
/* @m2c source_sha256:e058d17e177571f7faf7790f24a99fa685442504a3231771218b44465dcd78c9 */
mlc_status m2c_f5075(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5076 */
/* @m2c source_sha256:6a61460ccc31d6d3cea9b4f89a3b8893e7d831ebe7f41e5ee56a4a98e19a37f0 */
mlc_status m2c_f5076(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5077 */
/* @m2c source_sha256:e97ce7a919db1cd6ecd7ee176f8d0acc2b6731ba0145ff9f11f46e6f80abcf70 */
mlc_status m2c_f5077(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5078 */
/* @m2c source_sha256:d9e74c0601f9ce86e934e4cb6af37b85140fdadb4e01d41991e0bea9cc2f98c0 */
mlc_status m2c_f5078(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5079 */
/* @m2c source_sha256:be750d43add35129322e7f064eafa93f2c5675e8b9ee33333053d9fc93edc114 */
mlc_status m2c_f5079(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5080 */
/* @m2c source_sha256:3651795e46a66e24902423a61b24fa3b0525f4b60edb61973a8c9a66c1224110 */
mlc_status m2c_f5080(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5081 */
/* @m2c source_sha256:fc0e89a82c51078a76abc96b75f6332c56759e5e8bf21366ec217bc44946cfb1 */
mlc_status m2c_f5081(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5082 */
/* @m2c source_sha256:4a80e5e6f7ced97e8dc6b8481aefb5c1df839f8821ab3a707171d88e9f456898 */
mlc_status m2c_f5082(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5083 */
/* @m2c source_sha256:0bcb103d8ee1675c18ff94667b40d455a9355ee0e3057b044f94a19fd90af760 */
mlc_status m2c_f5083(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5084 */
/* @m2c source_sha256:149e48cdca2bc86d3fea745cbfc07e671bbc0ee975825ea5621324902e95de38 */
mlc_status m2c_f5084(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5085 */
/* @m2c source_sha256:91b93eff84b71fd6215ec0e018e721fd04e448a45abbc04a641bceddf66886e2 */
mlc_status m2c_f5085(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5086 */
/* @m2c source_sha256:2566fb62c186d5040e1c73b84a4523783c545b56e6a2ff12ee3a31d4fca39f1f */
mlc_status m2c_f5086(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5087 */
/* @m2c source_sha256:ccd7a0b880c19924dbb91be83df39ceec81e09b900bd7554d5ffe26cef042dd3 */
mlc_status m2c_f5087(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5088 */
/* @m2c source_sha256:78b0bbaa5d4814d426a9e3449599084a9abd3cba2922ac64a4bf9f18e39cbbce */
mlc_status m2c_f5088(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5089 */
/* @m2c source_sha256:0344a12f990fd8c30b1ab8e166b00f0d0a7db3a13e12b8a1465d8b3f8c8c4828 */
mlc_status m2c_f5089(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5090 */
/* @m2c source_sha256:3dcdc986ead7a1bee90d75ef6c139f48d1d648637073c4917f595e290681773b */
mlc_status m2c_f5090(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5091 */
/* @m2c source_sha256:c23f10b766da0f2bff31e11cfcc2cdcc73e53310168f7de8a68d6ad28301f214 */
mlc_status m2c_f5091(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5092 */
/* @m2c source_sha256:b3a8c2e2ec2fb74574eb27523fc67217196082128169ec20133ce1d4a2701871 */
mlc_status m2c_f5092(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5093 */
/* @m2c source_sha256:73cb93efba14a2d4254066958c543ae282af807d21bda127098f50abda1721a4 */
mlc_status m2c_f5093(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5094 */
/* @m2c source_sha256:7dec9d004782d7adc49afacdef8512d6f9698565d40fd596c3d563ddb6bde2aa */
mlc_status m2c_f5094(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5095 */
/* @m2c source_sha256:0b8db8a72b733c3cdac3072c18715232165e36e32f941976aec1037e06a44406 */
mlc_status m2c_f5095(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5096 */
/* @m2c source_sha256:e959af5ac78f1991ccda411cbeada243cc4442f8dc0a5d3ce4165a66e0ae3155 */
mlc_status m2c_f5096(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5097 */
/* @m2c source_sha256:94c6701363f0a04b7c1df4437a3194002ab6d2e0b83045d50855d633d9f68a0f */
mlc_status m2c_f5097(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5098 */
/* @m2c source_sha256:2e5db48395eae9269d6184ea185c2355e726d34774d42f350a2b90cd8df08ec7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5098(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5099 */
/* @m2c source_sha256:96882a4f368bac03f8f1af15b019f7cceff45e675f127780de1b035aad924e69 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5099(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5100 */
/* @m2c source_sha256:4e86872d71749e623c981965ef334b878f6c5d331635a51b09a43f982cd5cb39 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5100(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5101 */
/* @m2c source_sha256:bea91915b169680804365804bd25d89a7309563523be003c013a34b700ed5314 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5101(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5102 */
/* @m2c source_sha256:fa16091d573ada4c25e76c5ef77be7d7c8ee08f3dd01a5fa1291f5bf338a1ca3 */
mlc_status m2c_f5102(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5103 */
/* @m2c source_sha256:dcb7bc3fa58974180497345db283f96f5eee1e4c5e638b29dc6e760007c9ac9b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5103(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5104 */
/* @m2c source_sha256:0672b8718ce2f9c7402fc9aa0c414b7bf97254a6ed7febc2e9c7e07df3a0bf1a */
mlc_status m2c_f5104(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5105 */
/* @m2c source_sha256:f4ae65f39742273d146a8ac8023bcc3407f294e2e9b510fbf53a3a6f06fc2fc8 */
mlc_status m2c_f5105(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5106 */
/* @m2c source_sha256:f5cc1906769d04046041687d152da90e3774483d1311ac1dc68b27f8967e01ec */
mlc_status m2c_f5106(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5107 */
/* @m2c source_sha256:f30b53431e446024cd9398347cd7b9b990e962d89cfe919447304606e07aa6dd */
mlc_status m2c_f5107(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5108 */
/* @m2c source_sha256:1b262a299a175b5f8e2b09259feb8b134667257b474da38c06a5ef4c4c5f02c2 */
mlc_status m2c_f5108(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5109 */
/* @m2c source_sha256:b6a67ff38d398195c45b8880b7f9cd6814a0750ea210edfb4997d63f15f71317 */
mlc_status m2c_f5109(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5110 */
/* @m2c source_sha256:06e277b28e9cd9f6f555790e76b7d4caa2b086815c41862e418af4f7831b1035 */
mlc_status m2c_f5110(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5111 */
/* @m2c source_sha256:376e58c6c44218b0e69866e3ad9baf244277151e96c48648401b8fa233a4c2b1 */
mlc_status m2c_f5111(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5112 */
/* @m2c source_sha256:cd26ca221aaa20fa5eaf2787a44dc5b5f1ca5bdb948a9a1716411d66dac6e2ee */
mlc_status m2c_f5112(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5113 */
/* @m2c source_sha256:9d40d6a9c31938b0f385a0d30e1cf6ed7f6a096910261688a8ad0c6a04742dde */
mlc_status m2c_f5113(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5114 */
/* @m2c source_sha256:c4c9c2ce249d01b6a7c4a6273c558160d71383abfa42fa511aae82be5b809320 */
mlc_status m2c_f5114(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5115 */
/* @m2c source_sha256:afb389141c04bff77b54b628fba47d02799f62b014074764dcc50e1f6cfbb747 */
mlc_status m2c_f5115(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5116 */
/* @m2c source_sha256:207d2ee93a1e9038fc98f7d69473d9463c6a1dd86869e944ff6f301843d84a9d */
mlc_status m2c_f5116(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5117 */
/* @m2c source_sha256:9baea4ed1adb4cac6670a125a35bcfce55ece6d390bc17c6829950381d5f2551 */
mlc_status m2c_f5117(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5120 */
/* @m2c source_sha256:8303ea90dabd3c2ad8e3a7f349091732b87090b8578be07c6f65638fc065ed2a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5120(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5121 */
/* @m2c source_sha256:8662b0411f111e300a41c8b1ac1e74579c06cbc50381d6954fc562ec23a36bb1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5121(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k2.data)[0] = 8;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 4;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5122 */
/* @m2c source_sha256:608bca5d0d412faa9e75ae5e94ee021ee715a25f029f8811c51d5a6401be704e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5122(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5123 */
/* @m2c source_sha256:b969755300f7ff75ac1aa9869cf3a8b6991280e285bcd83bf1774f97dd4240b5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5123(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5124 */
/* @m2c source_sha256:304abbebda20eaadfce93cd7a76def74e4795fe5147c81860eb04abda0a68983 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5124(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5125 */
/* @m2c source_sha256:d4f077e1a5c22fb7cad6eca3951c52f74c9d90f3dce4d8c9f714ff738610f423 */
mlc_status m2c_f5125(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5126 */
/* @m2c source_sha256:cd2404464318b6fae78b305f28f83742784d203886b740531c28bcb45f00a5a8 */
mlc_status m2c_f5126(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5127 */
/* @m2c source_sha256:a570b66144c14faceec72c7f513c761a6ad4838b80428aeb6d4533e24898ce86 */
mlc_status m2c_f5127(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5128 */
/* @m2c source_sha256:c881e32040c8845f836a2f9b02400c4d0237902c5fd8b34b4a842ab2e7be156c */
mlc_status m2c_f5128(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5129 */
/* @m2c source_sha256:0d9b71d4be9a1eacd5aedcdd6d432514a68ab07cb78348ccc17e495586c836d4 */
mlc_status m2c_f5129(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5130 */
/* @m2c source_sha256:88cef5e98403a02e304cedd9d45aa6da3da2238f074b11822fedad63c19350d2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5130(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5131 */
/* @m2c source_sha256:48dfcba250fd02e3fccc4f41b3e82f3049656fa275151516f7fa65ba86c84ae4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5131(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5132 */
/* @m2c source_sha256:f7fe23f7aa05cc79976f1e0c2d8285fee0ba01a309b1745caea19baec20e9168 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5132(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5133 */
/* @m2c source_sha256:33f377f1266e2f97cd4c319f1e8aa3b067954c5b014112ecfd82aafa5baf30bb */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5133(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5134 */
/* @m2c source_sha256:76dc73d67a5131246d99ae939eccf58a749520a4422036e2167af0ed238f23d3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5134(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5135 */
/* @m2c source_sha256:4b1550ee5025a722f51f9db26967a6788e427a3e6b33468f4991fd95d1fec175 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5135(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5136 */
/* @m2c source_sha256:167bcb2d6a59fd8df2dcce08cd0d136d7733f4199de42c64fdc195e0259ca4e7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5136(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5137 */
/* @m2c source_sha256:2603adeece80231442e1e24746339edf2e3e625c7ad4f85d33f9b31999b6aa1b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5137(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5138 */
/* @m2c source_sha256:9a51531f3e186b65879534a401ff1b2743a47e33a63b4ce0a5cc9a2507e078b4 */
mlc_status m2c_f5138(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5139 */
/* @m2c source_sha256:ae7141ec3d147ac083c1fc93e5acc3698dbb58c9cbd0b6e83d5de4e242533ce8 */
mlc_status m2c_f5139(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5140 */
/* @m2c source_sha256:a96dfb259c9969f8a7981bde4b34568e84011cf440cb243174335a61bbcadee4 */
mlc_status m2c_f5140(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5141 */
/* @m2c source_sha256:9034e268ab4bc8bfffd1dd44fbcee95d23ff984a09acadb8637296c5c39559a8 */
mlc_status m2c_f5141(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5142 */
/* @m2c source_sha256:d6a15fe5850f27183a66218f6c53c9a60692eb84de65842e390acc727e5b7ba6 */
mlc_status m2c_f5142(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5143 */
/* @m2c source_sha256:c532ee5fd17ceca05fcc9162a349680c8527c8f31f8e33bdb5e07b6bf91a07df */
mlc_status m2c_f5143(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5144 */
/* @m2c source_sha256:03eb189c8112bdab90056d91a98676700b0b59857fea9065fecd19335be70ea1 */
mlc_status m2c_f5144(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5145 */
/* @m2c source_sha256:5d56e9ac40b07824bfe70891c209587e734756b4b4c3efe019b221986cc5141d */
mlc_status m2c_f5145(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5146 */
/* @m2c source_sha256:34ca694000df89e78b108376bb0abd2b6df7a83521acc4f613783cd2fd15be05 */
mlc_status m2c_f5146(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5147 */
/* @m2c source_sha256:e5e807e8803383d9337db0298a57acdd6fd4b44714050d53bd6b446f82fed7ad */
mlc_status m2c_f5147(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5148 */
/* @m2c source_sha256:e7ed28877fc13f0f9243b1288d91b00b7200d912b279c7381dbf0770064ed802 */
mlc_status m2c_f5148(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5149 */
/* @m2c source_sha256:b3423fa1a5b066f6fc4f88d6be0cea8160f51290aa184e475ec16754360b70a4 */
mlc_status m2c_f5149(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5150 */
/* @m2c source_sha256:42d6e85890425d7eec803e5aae1ae78d23cb91b3ae7b9f39aa71f70a513160a7 */
mlc_status m2c_f5150(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5151 */
/* @m2c source_sha256:0dc5a9af915ba1add5e0256141f25bd46aaa10bf0bac1ded1eb3e73504835fc4 */
mlc_status m2c_f5151(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5152 */
/* @m2c source_sha256:46071ced01be83ce2d7511cd60ccfe74767749323cacc8ca28d7d5c72bd48ab6 */
mlc_status m2c_f5152(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5153 */
/* @m2c source_sha256:1d94ea8b18f951f6bb3553f194103118a4f2bfbfb346d4a501131f6bfeea3ae3 */
mlc_status m2c_f5153(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5154 */
/* @m2c source_sha256:44d48f88e4283c8e9297c411164a5f29fce90f390d7cd28e2974fca7fa1b0463 */
mlc_status m2c_f5154(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5155 */
/* @m2c source_sha256:6ce478197e9cd5aa74c267e3b8a53df01f5f843553f18331422af6d882181a5c */
mlc_status m2c_f5155(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5156 */
/* @m2c source_sha256:52d2eb59012e3204cd4e8d99dbd40b11323dbbcca002433a485e61047a7447c6 */
mlc_status m2c_f5156(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5157 */
/* @m2c source_sha256:00a6823356b7027ffeaf5a367f9b085f8717b0393ea24f895356de6f4632236a */
mlc_status m2c_f5157(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5158 */
/* @m2c source_sha256:deb4182ebdfd871f403e3cd19eeeb30639487e9d408a01fbe2ef682f55f0449c */
mlc_status m2c_f5158(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5159 */
/* @m2c source_sha256:a48f70647aed94c40317dd1df218a90e312c255e56c0afab4523873ab3b9b811 */
mlc_status m2c_f5159(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5160 */
/* @m2c source_sha256:915846b8b2479ded9eb4bfe58d6fa5af649ed3788ac842d1fa5f701fb8c94eec */
mlc_status m2c_f5160(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5161 */
/* @m2c source_sha256:921aa744d5a6923be86dfa5baab031a72e2e1874f545fb5d6752c949ee78687b */
mlc_status m2c_f5161(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5162 */
/* @m2c source_sha256:4f601d0f1e64e25d8a0f28e17bfb222924aa6f103123918f4258019a330d75f3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5162(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5163 */
/* @m2c source_sha256:eaeb8732fa499912bdf7bde277c2299fa95eade89229c9f89a2ed918f46f476d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5163(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5164 */
/* @m2c source_sha256:cc94395750d5af53412e0f67c504ed3cec8275f112cdf80a47e654909f26323e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5164(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5165 */
/* @m2c source_sha256:8ebbe60441ba071e6d8e7b00176737628f1c02ce8acd180c01447945685117d4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5165(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5166 */
/* @m2c source_sha256:43746f15644bdb7eeb34843f0c7ec124a13dc94ee13e4359b36af2063c92863c */
mlc_status m2c_f5166(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5167 */
/* @m2c source_sha256:1d21cad588ad27a18867f18ae95ac947e0e61c913da7b8af55a0e797b207f7f1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5167(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5168 */
/* @m2c source_sha256:fd59f00ce669789e2ac16e4ae3d2e06169ff16f2224e74ee645b564372a6d0a6 */
mlc_status m2c_f5168(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5169 */
/* @m2c source_sha256:ad00b2b0e578b32e6012654f9e3ae26ecf8473e4d91e23959891467f1f35412d */
mlc_status m2c_f5169(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5170 */
/* @m2c source_sha256:bfe112d44bf641fa1b17c1911f97e79361a7cc58ea90c5f31acd6a15a41cec27 */
mlc_status m2c_f5170(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5171 */
/* @m2c source_sha256:7bc90d869cfe7861ab57153aa9dc09422dfc8cf6e06d720e2b878ce7a3904691 */
mlc_status m2c_f5171(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5172 */
/* @m2c source_sha256:12822b768ab948a9605c1c3551b5fa70c957dd95700e64e94164800cc2ca5c55 */
mlc_status m2c_f5172(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5173 */
/* @m2c source_sha256:f496b55abc496c29d4888a17e9e7d11a6e0d5cfc55641ad6614c7401c5bbfa43 */
mlc_status m2c_f5173(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5174 */
/* @m2c source_sha256:d74b7a3dcfedb69f84a30f8fe3365e2283ec417e77dbf38c3b010c405702cd3e */
mlc_status m2c_f5174(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5175 */
/* @m2c source_sha256:1f0509b6cfc504bc79e69aa572426c6b1d288041e27e76aefdb25bda0fbd4b23 */
mlc_status m2c_f5175(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5176 */
/* @m2c source_sha256:18fb94aa6f901d82384639bb4b64245139326f71e7bd3118ca624da6546f0888 */
mlc_status m2c_f5176(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5177 */
/* @m2c source_sha256:ad9aca64f6ceb3bea655c6baaac7c6b4de25a2bd03be9d82c3e67dbb912d2538 */
mlc_status m2c_f5177(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5178 */
/* @m2c source_sha256:750aacdb8957253ed4e9fd333558b28a846502b1efdb5eae5e812fc77b97fef4 */
mlc_status m2c_f5178(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5179 */
/* @m2c source_sha256:b2a31fd7b2676c8c10a98bd040447fd4efa9141a122b42769123b3a06f8d9fed */
mlc_status m2c_f5179(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5180 */
/* @m2c source_sha256:5771c6b48bb17540f997ad12263efe2a2e2c0088297dd747afe9375dbabea982 */
mlc_status m2c_f5180(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5181 */
/* @m2c source_sha256:a37d135e0d73c6566d43022b45ec9a75a0c2a07a0dafe942b54857f9cf610217 */
mlc_status m2c_f5181(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5184 */
/* @m2c source_sha256:74655bd2c7cd5899c5d58390b2321998515543973e07448339a7c0312067c0c5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5184(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5185 */
/* @m2c source_sha256:ae91f86bb27313359bd0905c4f942ba0b8a230642e95857de0f63923d04f459b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5185(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k2.data)[0] = 0;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 4;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5186 */
/* @m2c source_sha256:ca743f869251dbc07237e5a9804f7e17166f8606c5129bb0e75e187eabf45acc */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5186(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5187 */
/* @m2c source_sha256:32d8df2471ce036acbafc96e0f8349b7de921d21da5a8a7591a1a29f30d4b043 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5187(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 4;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5188 */
/* @m2c source_sha256:2a8091cfb8b3af506bd709d41b34fb2c1b8e065075964b5a8cdfbe6061428ff9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5188(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5189 */
/* @m2c source_sha256:5627c79f8975f01a73b234dcfc8bf0876681692eca78baf08f0f91fab0af272b */
mlc_status m2c_f5189(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5190 */
/* @m2c source_sha256:436a71afbc65909a770a51df5ce4ba5699d0ab6aa6c5b66ad947fac8b9eb1aa1 */
mlc_status m2c_f5190(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5191 */
/* @m2c source_sha256:5ea0308b722940c95eeb34785e11d0eaed1f51c33c335da7ce79c54c91a3c6ca */
mlc_status m2c_f5191(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5192 */
/* @m2c source_sha256:3fbe921ecc607b0d911cd7abdc737cf28e4f30577d8d26296cd4671dba6eaddb */
mlc_status m2c_f5192(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5193 */
/* @m2c source_sha256:1c90132409c60fb872f83f7e9af7b456f5e87751561853febfca3f075b215e3a */
mlc_status m2c_f5193(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5194 */
/* @m2c source_sha256:350922d8464a26edfd58a36009be4c41c787d50789a961215b811b80382357a6 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5194(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5195 */
/* @m2c source_sha256:578da1421401cd7f87509a71bb4d26920f43b95b9cfcab2e3beca3369947dc9f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5195(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5196 */
/* @m2c source_sha256:dd3227aab9c4db6548b07f3bbcfc0352ad9bdafe369afe639bff16fd976ce999 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5196(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5197 */
/* @m2c source_sha256:c67d2bc0ff42250406e6e5fc58498a97c119b444da67e3ece8f4432ffbf2ffbd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5197(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5198 */
/* @m2c source_sha256:5ba20090ba59ccdf5a70a98844aea7cd60c9cd2c4ad3b0d2f4df34b9605b600e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5198(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5199 */
/* @m2c source_sha256:50bd5f1aeac3c8eb01986b30f9d060236208d2224a14474f67992fac029cef9d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5199(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5200 */
/* @m2c source_sha256:dc402c1a70602c91197f13b8408b7f0571bae273fc7f12e8251275ffd1117c13 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5200(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5201 */
/* @m2c source_sha256:c9bed934c3ce5985a343b8a5b4f09ba93b246a5052a22005a5c5dcf5ce9366c5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5201(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5202 */
/* @m2c source_sha256:e146e53dedc57a5bba5bdc95194d64a10df42747211996fa25e35f1ffbfb5a87 */
mlc_status m2c_f5202(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5203 */
/* @m2c source_sha256:1d44729ab6986f08d65f8d27f3dfbc7865969771ccf5d42a4bf32251771d8024 */
mlc_status m2c_f5203(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5204 */
/* @m2c source_sha256:4953913087475bd61fd2e432d707f7daa4f2dd2c9150ca4d1a00cea0aa7403cc */
mlc_status m2c_f5204(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5205 */
/* @m2c source_sha256:c20d0b7b5eb0d9e0eed9aa435748c03fb7d2d32186c0fc861073d3af4e145868 */
mlc_status m2c_f5205(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5206 */
/* @m2c source_sha256:4e3459131f262ed66c0a5137d6ed5d583e307273123e751d2b7fff3bc15baff6 */
mlc_status m2c_f5206(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5207 */
/* @m2c source_sha256:914179cf1f47f2fcbd4f17419efcde5bc15917e1b25d5c410aed451c4d2851d7 */
mlc_status m2c_f5207(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5208 */
/* @m2c source_sha256:03ed948f206872f9d7d8f87acfc042c251790d8544e644bd9830f0a94c8b7d95 */
mlc_status m2c_f5208(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5209 */
/* @m2c source_sha256:b6f5e6e77e5f854be08f531755756c1268261e4d28db473ea596ba538c032612 */
mlc_status m2c_f5209(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5210 */
/* @m2c source_sha256:951ac767b89c8fbb83b86ac29b054ee8f6c50057693931f2bd325d4535dbea95 */
mlc_status m2c_f5210(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5211 */
/* @m2c source_sha256:2b68f09d4846635f7a65357a40300d0756fd3a83aac816caeee2f4097abbcf1f */
mlc_status m2c_f5211(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5212 */
/* @m2c source_sha256:e4a451c67c8874d2a18e00ff37f309e93939f6a425455f4ed58a600887586a13 */
mlc_status m2c_f5212(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5213 */
/* @m2c source_sha256:9e4cbb442d4d60baabc359820b404ef022ed9a5edc3fed9ee2cbe09ad69fbb97 */
mlc_status m2c_f5213(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5214 */
/* @m2c source_sha256:c91a492324c8695b0790db196f4d4c53078631daa964f041f2a7443aa48dcac0 */
mlc_status m2c_f5214(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5215 */
/* @m2c source_sha256:e0edf9cdd65f14e89006f403d1cbb7106e42fce4ab87faa7fc0c4f98a59adb8e */
mlc_status m2c_f5215(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5216 */
/* @m2c source_sha256:4f17d8a1e97b05f2a28bf299dbe79ce6015800d5d356993b3154fab0216b3105 */
mlc_status m2c_f5216(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5217 */
/* @m2c source_sha256:5ae55efc24570efeaf7669cef300005e531a946d566750bdb347b19a899911b0 */
mlc_status m2c_f5217(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5218 */
/* @m2c source_sha256:4608f95c52e0962efdd93e24b530375dce4b5eaabf6f42473f21ebb4e1ca062f */
mlc_status m2c_f5218(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5219 */
/* @m2c source_sha256:acd9f6f527a53c7c673912d32f55c2b445cc5419d1d934d5af3e564839b8f9ca */
mlc_status m2c_f5219(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5220 */
/* @m2c source_sha256:d326a0a825b74123c03fd4ae608060ab516ce99937157e993f2b12139829ff41 */
mlc_status m2c_f5220(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5221 */
/* @m2c source_sha256:1d240fa18e88f86608834b905e0e1264370c864a01fade156638af2e081cae59 */
mlc_status m2c_f5221(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5222 */
/* @m2c source_sha256:4d4b4f12483c794797809bf57e697d115d4679f6e6f0e717114d61a4cc2c0cdb */
mlc_status m2c_f5222(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5223 */
/* @m2c source_sha256:1ac0eee19e9d1b8b6be0cd90bac4ab0cbf0e34fc297ba0faa63bc374ed1403f8 */
mlc_status m2c_f5223(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5224 */
/* @m2c source_sha256:14780df81127e565a131b883d3b4e9c8a33c2ad73d1f9b73cb1db607b2c83da0 */
mlc_status m2c_f5224(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5225 */
/* @m2c source_sha256:13a6cf5a8dda5c441b76316abed60b7f068eaaff1b31dad1610d591f5e0466e8 */
mlc_status m2c_f5225(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5226 */
/* @m2c source_sha256:0a827465c2f9f510a6bac62d53e9033ce7a2c169a0cb7de4345af3e61bfc4d0b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5226(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5227 */
/* @m2c source_sha256:dcf3fdf5e2a19aa31283ed20a8d78e2a4e492b75f5eb8184485ca584cb80431c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5227(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5228 */
/* @m2c source_sha256:d8ab47c0d61dccc7e6b5773e17441a6649200b7e914097024da45426383ddcb2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5228(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5229 */
/* @m2c source_sha256:ec276da494aa53daa29bf2f76cea0adcad2a8b3ec264a86abad811a481453529 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5229(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5230 */
/* @m2c source_sha256:c6bd6a95d513e375dea6b5ac9dac5a606aba1ed1eba71949b044de745052553e */
mlc_status m2c_f5230(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5231 */
/* @m2c source_sha256:3773712f01afccddbe4ced49030931650bb2d60d873a5b8a3c58003ed3e5f105 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5231(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5232 */
/* @m2c source_sha256:fb44652e0c13d4ecb1a2d9ec5d5328f6f5f7e67314b6e384293ec93dc9794884 */
mlc_status m2c_f5232(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5233 */
/* @m2c source_sha256:e979ca91feaa31eb38da24f0a5f0064b322ecb44442a7f7d089baf880c312f73 */
mlc_status m2c_f5233(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5234 */
/* @m2c source_sha256:0612f1329c137a0b64f9652deae0a222ab35fc8ee3c760782c76ea273a84350d */
mlc_status m2c_f5234(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5235 */
/* @m2c source_sha256:de9fa15943677e806168f8765e313339331bacea0a3df92c177ecd36772a7850 */
mlc_status m2c_f5235(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5236 */
/* @m2c source_sha256:49c71f96f76feccb487d2d3930a8769be5c36fecdc1ebbb3ce65f578b329802a */
mlc_status m2c_f5236(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5237 */
/* @m2c source_sha256:fc81e16add12a42ef717c882785730d565fc1ef2cda820c8b7488a743b6aa2ca */
mlc_status m2c_f5237(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5238 */
/* @m2c source_sha256:1df4888edd968a1f7585038f43bec22cc5b13ed6c670ca4c1e75e3fbd91f57f6 */
mlc_status m2c_f5238(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5239 */
/* @m2c source_sha256:d1abfd193a998e956eb7dfa4aa24ae37f55f20723f976d4f836d810f58c6375e */
mlc_status m2c_f5239(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5240 */
/* @m2c source_sha256:96299b63f1c139245f5ba351ae353c1fac4a6da4fd998c3565e55f3c623d4d2f */
mlc_status m2c_f5240(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5241 */
/* @m2c source_sha256:e35edf7c0d15bfb76511766b6e8167fdfd4daadbcbb890b83e3527d4c521b28c */
mlc_status m2c_f5241(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5242 */
/* @m2c source_sha256:8ac8bbd99031435e9551037b5164dfb8b8dcbe2167c6b55ef9017b3c5e77abd6 */
mlc_status m2c_f5242(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5243 */
/* @m2c source_sha256:058c62c26adca2f827dc3144c961b9e6f2dd1ba8a0325a63562b2797149482c0 */
mlc_status m2c_f5243(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5244 */
/* @m2c source_sha256:7f7d0f32ba1602a91969d1382f48b83899e59da10674224c0dc6368ccb9cca0a */
mlc_status m2c_f5244(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5245 */
/* @m2c source_sha256:fed7da454c7d378240a7d24249e73c131e202d71c5714c42cbd1811b63470f73 */
mlc_status m2c_f5245(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5248 */
/* @m2c source_sha256:f9002623e53581858d5c4fd23162f7d3eef6bfbfcce977e8d01d06574c4bb62c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5248(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5249 */
/* @m2c source_sha256:a38c3544356e82d257536c7a3271a5afd8309eaec1c856efb369b7c4e21659ca */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5249(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k2.data)[0] = 8;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 5;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5250 */
/* @m2c source_sha256:080dd870a151e8c4c6630b3714daba9ba4c384d6ef1a5db19e17b85fd8c8d67f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5250(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5251 */
/* @m2c source_sha256:7217294f71ee914fe177510f9bae324649c78b64f32e1a9a40ce78b7193aad2e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5251(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5252 */
/* @m2c source_sha256:592a5cb12059af46870f47ff33935a63baf69963d9a2875f8a053095cfc9cc5d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5252(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5253 */
/* @m2c source_sha256:4a5680ae418a34dfee9f1f90b6a4b242dfdfd0ae2d8140da41135b646f4a3310 */
mlc_status m2c_f5253(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5254 */
/* @m2c source_sha256:47ba5e4ed9aca1ba645256d74ddf55f0d28d6dcd6c658c68327f0c715cbcbff6 */
mlc_status m2c_f5254(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5255 */
/* @m2c source_sha256:afa777ad946bf330064934cfe905bc2e7986e065bf274758eb3ce15256618516 */
mlc_status m2c_f5255(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5256 */
/* @m2c source_sha256:7fcc8c531399174ffa096b6bfe6bad112666d0f7bbc4fae81120752c55790b18 */
mlc_status m2c_f5256(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5257 */
/* @m2c source_sha256:b40d7be8291b5649bcb092f8f56cdecb6149bbe16023ff079a4586c54020eeed */
mlc_status m2c_f5257(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5258 */
/* @m2c source_sha256:d42777a75a58d635869d01559b488827f9ceea45de4a008feef7460c46ee352d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5258(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5259 */
/* @m2c source_sha256:03f67fb75ae0ae405bb18e1ea21164c7cb8f2f27e20cb5910901ff41d407cb3a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5259(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5260 */
/* @m2c source_sha256:9cad33d66f610fa9a2563f2c937c56af287d60361776a7c0eedd664a33ab7f67 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5260(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5261 */
/* @m2c source_sha256:1dab5e126c09c30075dbde833be1ded1b431b8a5ee45107662a9a30420ec7519 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5261(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5262 */
/* @m2c source_sha256:119ce099829201363d36dddc42d1289b1185bdc7a43e54c034053b3acf740c3e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5262(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5263 */
/* @m2c source_sha256:6049f349e1ca8a6eae6a8b2cba9e7aaec0bb0d29ce546fffbd8fb79a3c4464f8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5263(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5264 */
/* @m2c source_sha256:9381dae3565151a980b2104fa8982f3b3b1ba595533a11eb8cc565a76e89c1bf */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5264(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5265 */
/* @m2c source_sha256:21f87a1a4e55c1ec651ee7b5eb01466aa5f5747bb3477ec1bc49a7b16eab5bd5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5265(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5266 */
/* @m2c source_sha256:bef01b40856db61a445a0a7b908133d840d3ed277be16eccb7952c01cbeebb8e */
mlc_status m2c_f5266(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5267 */
/* @m2c source_sha256:db0559efe0f0250f9c043339450663a188e8770bf026073244e9174bde039ab6 */
mlc_status m2c_f5267(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5268 */
/* @m2c source_sha256:63b098b3361476bdac87ea727eb568cfa7bc29c4c7bf4ffafb8ab28c505133e3 */
mlc_status m2c_f5268(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5269 */
/* @m2c source_sha256:e1a865915bb6784bb9ea67ca566fd06ddc868ddc2e0c32c52395c550049bb0d3 */
mlc_status m2c_f5269(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5270 */
/* @m2c source_sha256:938e4f36329953803ce02a7c44876b7503a04a4cddb4a47246fd1be11e00fbbd */
mlc_status m2c_f5270(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5271 */
/* @m2c source_sha256:618ec108aab47482ea7af0952bd29e4cf50bf923835631f80082c2bf16c58453 */
mlc_status m2c_f5271(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5272 */
/* @m2c source_sha256:f68156e8d2608f996a20c6a9d5b034c1176361edcc1cf10d811f4d985dac5b94 */
mlc_status m2c_f5272(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5273 */
/* @m2c source_sha256:82aada13acccbb10e01b244ff2c1017587e97cae89e328c4ddffa4c064538e82 */
mlc_status m2c_f5273(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5274 */
/* @m2c source_sha256:73557fbca093d06b1c489beeddb32ba81a5a62925ca7b152356d5e704e41030a */
mlc_status m2c_f5274(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5275 */
/* @m2c source_sha256:38b1aea822663bbb7119f32301b09503b3862e9acf9de59797fafd59828eca24 */
mlc_status m2c_f5275(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5276 */
/* @m2c source_sha256:082ad78842c3a74fd3a86f98ec1865021bdb40c2c920f58c5c72c97bae1ede99 */
mlc_status m2c_f5276(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5277 */
/* @m2c source_sha256:1565d9a8ee51a9418fe9a402e1177904f4b92ef85d1bdf45543fbc9b01b14a7f */
mlc_status m2c_f5277(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5278 */
/* @m2c source_sha256:7bf4c04fbbf4d6fe6687bf3e5a1ea97503df07d0d901e31dab99f998f52a2782 */
mlc_status m2c_f5278(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5279 */
/* @m2c source_sha256:bf56127452b546f7ae58089cd2ce0922e1c92c74bf882d90ddd00a0764d4c289 */
mlc_status m2c_f5279(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5280 */
/* @m2c source_sha256:eb19871ec870da35826422cbecfc412ccbb8dce5c5429dfd246d1eb2e07767e6 */
mlc_status m2c_f5280(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5281 */
/* @m2c source_sha256:f6be9073852e8946f05ee8067bf81920a9895ac3330f7563fc1c7c1a3b021e85 */
mlc_status m2c_f5281(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5282 */
/* @m2c source_sha256:cc3efe38549d6ea894168032fd54c4805c580fc1cb51e39cd19f3b8917705b22 */
mlc_status m2c_f5282(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5283 */
/* @m2c source_sha256:45226d4116d53da814916f671a417f2c39fa240e7c4bc14b26df36c5f4179508 */
mlc_status m2c_f5283(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5284 */
/* @m2c source_sha256:bddd523e27b7e6056ca40c314e1f6c56e630cd508737396213bb24f5864a772c */
mlc_status m2c_f5284(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5285 */
/* @m2c source_sha256:486629f40303e6ff9ad2b6f309e7350e3809646f80d98ea27eb9ae15751f6998 */
mlc_status m2c_f5285(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5286 */
/* @m2c source_sha256:ecefdfe8dfb20aeec8f385704997d8f812a6894d2480e02d43510029073d0896 */
mlc_status m2c_f5286(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5287 */
/* @m2c source_sha256:738bfc0f0ad45987270d7bb44a378981feac066f2b8e4f2508e42fca0f26c406 */
mlc_status m2c_f5287(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5288 */
/* @m2c source_sha256:ae360a3fb8d2980c237d0f22f66b8437cbeadfc0a2f79a88b016ff1937e11b9d */
mlc_status m2c_f5288(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5289 */
/* @m2c source_sha256:7dd2075dfd2ef70b9105c388217c1cda9c97fd21c89adef0fe4e145fab2f7d7b */
mlc_status m2c_f5289(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5290 */
/* @m2c source_sha256:80a942051f31e5946421425a81bffc847c728d9b9f72fe8243c99537c086c7ef */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5290(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5291 */
/* @m2c source_sha256:cea3f3f7efd10b4789e0922cdccb057e7bfec98f5cbbac52a03a5d94038154ae */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5291(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5292 */
/* @m2c source_sha256:da3b7476e08590334f788cd76e367e527092640b7eea087bed8f7de41a24c221 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5292(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5293 */
/* @m2c source_sha256:b52d10f64c76a12003c2e41c5da70db7b4224d53c9038b93c06e9c01bd996270 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5293(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5294 */
/* @m2c source_sha256:4768f9230079479268ba7c5e4f4b807c54c6826371e917401d74f9a624bae1a4 */
mlc_status m2c_f5294(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5295 */
/* @m2c source_sha256:13b77deffe2cc57fdf7507f3e36a2c99313163f4d01c57ec283bcdb15460b274 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5295(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5296 */
/* @m2c source_sha256:f3401b763975498087e642e169610247f0cd4e3ee59a54dac4face022192d857 */
mlc_status m2c_f5296(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5297 */
/* @m2c source_sha256:5d8472d703151cd428eec4e5df2abb145d81502c3026182449bf774d30c453d5 */
mlc_status m2c_f5297(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5298 */
/* @m2c source_sha256:c7e0996bd14330632090fb5454bc8a4a397c76fc4af52c166cd4e99ddda6abea */
mlc_status m2c_f5298(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5299 */
/* @m2c source_sha256:f270ed3471d98494af21b45850fdba035110592708edcea07a2ee337c5c78b87 */
mlc_status m2c_f5299(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5300 */
/* @m2c source_sha256:d9823bc57a8b3c5365701dec7179c31c0486828887d7168498f1feb40e7b6714 */
mlc_status m2c_f5300(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5301 */
/* @m2c source_sha256:a0d11735752f6030218ed819554a2a6b869654a14662695ddb0e9454cc73a39a */
mlc_status m2c_f5301(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5302 */
/* @m2c source_sha256:b86822297a73c08822e098332aea0602518337cea5a2f5d0b545d03a833011e9 */
mlc_status m2c_f5302(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5303 */
/* @m2c source_sha256:0659f0070aaabe02ebb355801f73dbd3198bc35634099c3f29ca66e8af8a5cd1 */
mlc_status m2c_f5303(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5304 */
/* @m2c source_sha256:e6d04e11c382c032ef2f616218e840bbf4b1ecd0c5a3562728d1ab6c27d17950 */
mlc_status m2c_f5304(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5305 */
/* @m2c source_sha256:3a2bb35be16c1127261889803eaae78f09649fd12a2cdabc7a39f33cc18ef267 */
mlc_status m2c_f5305(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5306 */
/* @m2c source_sha256:09201bc5b3b03b247dd1c7a4a7f1a23cb73fe62afa381a946ee68d9fa37d875d */
mlc_status m2c_f5306(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5307 */
/* @m2c source_sha256:bc031379865c902ab93a9d2c1bd2a29beb22cd9d107580ba4e899dab6baebd61 */
mlc_status m2c_f5307(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5308 */
/* @m2c source_sha256:0b084c2926cf452ad78aefdb84284d23cc65bb722afd592986cf665370213107 */
mlc_status m2c_f5308(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5309 */
/* @m2c source_sha256:061746b6e08e211cb223ada3efc36de9daa0ea06b8615b222da74cec91d4fd88 */
mlc_status m2c_f5309(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5312 */
/* @m2c source_sha256:7d1c726bb875dcc8b2013b884c89b4250b9a67d1a9dfca12a002f1eb33fb38d2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5312(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5313 */
/* @m2c source_sha256:c8201623f5beb6d9630e39f9bc8a7f8918543f91c6362e0e3db759854ddfda25 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5313(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 3;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5314 */
/* @m2c source_sha256:bf7cf839bcafa5275076dca88d24b3e27acc79bfc285d74ecca95cbb03ee510d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5314(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5315 */
/* @m2c source_sha256:0887cf9a778790af584e371b93f84ad887cbdfb45d3ccc8af484512334a88d5e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5315(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5316 */
/* @m2c source_sha256:54e143d3b61652570d4a3fd834d01e1f3702a9887118f6a051a5250dfe979a95 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5316(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5317 */
/* @m2c source_sha256:ffce9155561bd96482435456f891a9554026f3b7279cbb518c901dfc5d123874 */
mlc_status m2c_f5317(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5318 */
/* @m2c source_sha256:6d162503cc4df9634531386b49d7b550dfcd298c4ae8f2cc04b8fdefc02eb5ab */
mlc_status m2c_f5318(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5319 */
/* @m2c source_sha256:3777f552ca951992bb1f6d7b43d4800581edefd39fc8ecab1c7fe4c31da3c61a */
mlc_status m2c_f5319(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5320 */
/* @m2c source_sha256:722d5b5775a26022a19226d1c2281a574413b3da867a40364b32cbfc15d2f07b */
mlc_status m2c_f5320(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5321 */
/* @m2c source_sha256:c6b66bb67385c89052645fbd9b7337f54dd7c731d5768b8391d2e9f83549b020 */
mlc_status m2c_f5321(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5322 */
/* @m2c source_sha256:0bb9a6ed933faaee5d48e009cc67374fc835ad4269265e12533466942a3245eb */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5322(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5323 */
/* @m2c source_sha256:3c549387db3e00e9cb98ae51272af5ed744022f0f238fa3f591b42c457a98d1c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5323(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5324 */
/* @m2c source_sha256:82c5cb640aff35d88e6ff92d58ae6bbde4e74c436c67976f4f3c32d0b3aae57c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5324(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5325 */
/* @m2c source_sha256:28a139be8d865a5d4df7ec56dcc5c7c4107d74cad8e071ab5ba3130f78929356 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5325(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5326 */
/* @m2c source_sha256:cb8d17dc54c53dc3f61032f78da3473b8eb66f35e26896c6a6de4fc06306b704 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5326(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5327 */
/* @m2c source_sha256:4ee738f9e1326ed6d67c2808048923a9f02e8a38fe4e795304c3c23cdb361f7f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5327(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5328 */
/* @m2c source_sha256:11ce567c134c2053cd32846d62bca87dcd927a8f074d418634e6112216f339ee */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5328(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5329 */
/* @m2c source_sha256:6473ee73cb956c4f405f188795c993c102f633c8f2428fe7ca8aa9e4177a30d0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5329(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5330 */
/* @m2c source_sha256:5789f351a9ee0fcd1f248994b4e82cffde0ac830bd99930408de1526d137d34e */
mlc_status m2c_f5330(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5331 */
/* @m2c source_sha256:b8f78202f13e8a63d5a9d9c6f35c9394acd86dfdb6f6d6f0cfd7db41aafee630 */
mlc_status m2c_f5331(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5332 */
/* @m2c source_sha256:a2d48e668eb44661f650282c0f9cd7517aa59bc2871c5780b1e0a45a3b1f06f5 */
mlc_status m2c_f5332(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5333 */
/* @m2c source_sha256:179628c4b4987889070449e869fa81a00b731e232e163d73dcf45fc08f258320 */
mlc_status m2c_f5333(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5334 */
/* @m2c source_sha256:79dca9c6961d1f42246dbcf3dcf361ac79f7e7ef4a621521df43de5482e7eb6d */
mlc_status m2c_f5334(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5335 */
/* @m2c source_sha256:5035375271cb294d5f1d4bb4274d1f5f375a0c84156dc6f3937522e633ff5906 */
mlc_status m2c_f5335(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5336 */
/* @m2c source_sha256:4b97e6cfc2aa6d74d384c245cd954ccf6c9bfe6f04078778846c3efcd486f650 */
mlc_status m2c_f5336(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5337 */
/* @m2c source_sha256:32afd48dedf7561ee3436ff115a74fc415f7551f88214ac70aa1b3693fd8c939 */
mlc_status m2c_f5337(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5338 */
/* @m2c source_sha256:473369017c1537fd52a48e72cc17ae04854e6f59224a0cc051e4f658b4be13b2 */
mlc_status m2c_f5338(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5339 */
/* @m2c source_sha256:e0f4810b42b12e95362159563c5eff7f8088fc2b7329d4069b96c11621c9f21f */
mlc_status m2c_f5339(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5340 */
/* @m2c source_sha256:1ef48a714b630f7d57519b2bed3a474c70c08dd3d36357fe00cf72e92bfe7566 */
mlc_status m2c_f5340(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5341 */
/* @m2c source_sha256:d7cee7f17e79a7db4b5b311f2efe3373ea7144adf1854e4f8698a322143e7786 */
mlc_status m2c_f5341(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5342 */
/* @m2c source_sha256:7d01977cb0f6c22d8f494281d9aaffe31007dbb99e1828644ca94e72a3b9a2be */
mlc_status m2c_f5342(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5343 */
/* @m2c source_sha256:d847e33185b384dbe72ad7b717664bfee9d96fbcd6c0148ff76c8cb1b19b0d2f */
mlc_status m2c_f5343(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5344 */
/* @m2c source_sha256:6d00d215a427919c1a4199212487e62c7dae68470d59c3ae65a2f003e9b7a7a8 */
mlc_status m2c_f5344(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5345 */
/* @m2c source_sha256:17d150f5d3e70022142b092de8464c4a16544a320474adf48277551ee3d63a96 */
mlc_status m2c_f5345(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5346 */
/* @m2c source_sha256:7626e50df43d4e44e20d3c279a30b6ac14680e5b611705ea8bb63a35764ece52 */
mlc_status m2c_f5346(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5347 */
/* @m2c source_sha256:d24d72acf11d26933c169d1ea7dbe78f058c5a2aed6a96e436f679cf947574e7 */
mlc_status m2c_f5347(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5348 */
/* @m2c source_sha256:b51febba646dc4e7ed24bdefe96be4d8bae2d3dfda996ccc285af74ede70dcd6 */
mlc_status m2c_f5348(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5349 */
/* @m2c source_sha256:4880b4193624ee7578076f0ba68de4a18527395b3297566fffe8f3f741c85265 */
mlc_status m2c_f5349(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5350 */
/* @m2c source_sha256:5c3d224f04ef1a06f9415b12167afe10ecf418a2ec38de33191f827752bb3db2 */
mlc_status m2c_f5350(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5351 */
/* @m2c source_sha256:26a36d0557a33d45227eb141273efe55a9218f6e827a2903e6fc1bb0d6a45773 */
mlc_status m2c_f5351(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5352 */
/* @m2c source_sha256:7619c46c41a4e70a7a06edf99015e48e4ca69050a2347e90aaa9c4e6ea6ebf80 */
mlc_status m2c_f5352(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5353 */
/* @m2c source_sha256:15ae61df047b0e7912b600aadd521d40e0ffb9558da696c47783e643940c2e8a */
mlc_status m2c_f5353(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5354 */
/* @m2c source_sha256:ce814453c0a9b60245f56123b8942f197b7cf5e63c057c21d13a65329fb1f0dd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5354(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5355 */
/* @m2c source_sha256:3ff155208a70008b249cf981007bb8765ee6f91ea9fc4a396b2bc86a77ee5067 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5355(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5356 */
/* @m2c source_sha256:0538be818949c8c62ec3308cde6099b571ba26c2d733419957ffe9b55c658c0b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5356(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5357 */
/* @m2c source_sha256:b931db95b6a67b795a00d232a3db93bd3f3e957aa8b06c3cb57e01b74f0357e9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5357(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5358 */
/* @m2c source_sha256:4470e99331604b45ffec9e313ac4b5c6db52c6990d6d61471c7b8d300cc93864 */
mlc_status m2c_f5358(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5359 */
/* @m2c source_sha256:6217b93ef1067af63bc2efd0fe96a0f752b6239adf6645e46e304edb7fb37243 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f5359(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5360 */
/* @m2c source_sha256:1f597cb2c61682f4bc3af137a0f389f17752b2d0b5ff898b5b4d8328cb14281c */
mlc_status m2c_f5360(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5361 */
/* @m2c source_sha256:d7b8d8f654a086fb53769e431497aee364333a7c31cd6ba9a39bd179dbb7acf4 */
mlc_status m2c_f5361(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5362 */
/* @m2c source_sha256:520bfb029a5cbc1e178d0ab469dbbbe050fc109cc82ed91fd4d4a23def2bf79c */
mlc_status m2c_f5362(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5363 */
/* @m2c source_sha256:794af2c3129b6e177affda04725039649eeb176612bdc000ef85a733d75fb663 */
mlc_status m2c_f5363(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5364 */
/* @m2c source_sha256:4354f812958617c6cb1dfda04beccbbcad4eaa1b26d361d75637114a3bc904ed */
mlc_status m2c_f5364(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f5365 */
/* @m2c source_sha256:74a67ffaf8948e8ead252231b98652cc7f85465ed40d0e5b60f674f39d765a62 */
mlc_status m2c_f5365(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}


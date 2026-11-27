/* b00049 —— 由 m2c 生成，勿手改 */
#include "b00049.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20232 */
/* @m2c source_sha256:e2564c25a8415f20cc25db4d84c608f841cfe441af4c8b2991b5f1eb626508ff */
mlc_status m2c_f20232(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20233 */
/* @m2c source_sha256:ac966c3abc9958963ea7b95f713b20db4493fd3c66485420df3d3117e1b79472 */
mlc_status m2c_f20233(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20234 */
/* @m2c source_sha256:600c69afb6470c42c6619cf49412ece907437d4f8659023539b67ff080b6c954 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20234(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20235 */
/* @m2c source_sha256:d901e508737883b4747fa1acc4e1a8ae6c962ae627ea78ba946a0ed6f50c552c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20235(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20236 */
/* @m2c source_sha256:2c53728fcebe3965fc46647c0c6ff26c61d74a92d1e9982bc33857e857ea8f32 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20236(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20237 */
/* @m2c source_sha256:a6f5bf416fdead6a1da2ce54d75a9eb027d7a537bbad37d01ec20c43cfd75d53 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20237(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20238 */
/* @m2c source_sha256:99f7681390ecf76349d32c56f3e4a318dd4d288d5ff57fb131d483c8942efcb3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20238(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20239 */
/* @m2c source_sha256:069645826e3d01c1aaf0177e5f98f33f3a2ece4397b2f33020c96dd39432e330 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20239(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20240 */
/* @m2c source_sha256:34e7ce574e99b53c212df0ab185088a5cfb6975d44ca65be9f4626bb5e81a0c6 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20240(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20241 */
/* @m2c source_sha256:891596a58585074be8f6caf39f575f183c3aa060bec1d363312815168f1e888e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20241(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20242 */
/* @m2c source_sha256:88f9914d04b6040824bb602c2baf2c73b20a581bababeb134090ad855a11cc4e */
mlc_status m2c_f20242(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20243 */
/* @m2c source_sha256:39393dccb297626abecc711c852feaf13c5d75611de8f0e7dff3c84307e9ca88 */
mlc_status m2c_f20243(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20244 */
/* @m2c source_sha256:19f83b9f80965eb968fa3a66518379cfdc1cf49a25ce5001313c5708c7746dca */
mlc_status m2c_f20244(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20245 */
/* @m2c source_sha256:4bb6c171a97fd91ba8b2190d1021ee4c08b84b3613e2a522b9ca97a5678892a3 */
mlc_status m2c_f20245(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20246 */
/* @m2c source_sha256:05d505e3f1be611f7e025c376473bbdac6b20377856fdc110991a10ebcfc9631 */
mlc_status m2c_f20246(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20247 */
/* @m2c source_sha256:2903da983f5bd538dc3ce5ff15f3a9c6aacc8e8a3efa67e133f6606fcf815fb3 */
mlc_status m2c_f20247(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20248 */
/* @m2c source_sha256:d82d3c580a7031f32367cbd0ac2c544b5192480643b5044cedc67795f82910ca */
mlc_status m2c_f20248(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20249 */
/* @m2c source_sha256:b85cca7a640ab974a654be5ea6575b8b31bc15106f77185b78bf81c23a0ba5fd */
mlc_status m2c_f20249(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20250 */
/* @m2c source_sha256:fc9a652d85e34583956bb5ec863e9ede621799851ef4e19ade012633d6f607f2 */
mlc_status m2c_f20250(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20251 */
/* @m2c source_sha256:cd8d59fa130ad44438d0b295fb4617fc1e4175a199592c12c02a2dd193b6e09d */
mlc_status m2c_f20251(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20252 */
/* @m2c source_sha256:4dbf31b27e2288c8b5220f4417fc836843c1cb9a3cf1d6e791d567e70ea01757 */
mlc_status m2c_f20252(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20253 */
/* @m2c source_sha256:50ec3f9982ef707806c5e3a38e2c2531fd38348ab0bc1a8dc5553c1a67714e5b */
mlc_status m2c_f20253(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20254 */
/* @m2c source_sha256:e74fc14128039cdab06022dd724184454fea18f7ef216f84f5f6a391b0495f9f */
mlc_status m2c_f20254(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20255 */
/* @m2c source_sha256:0d6edd5dbcf6d48ed9be0bb52333f7f122b06eea09551cc7a4c032e15fe9fe1f */
mlc_status m2c_f20255(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20256 */
/* @m2c source_sha256:7e09968dfddeebd9abbbedfb8adf000b5bafd5d326456a3ba913308cd971bb2d */
mlc_status m2c_f20256(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20257 */
/* @m2c source_sha256:5e6cfbbf7a9289b2594b2571271d8489212907cbaa7062367a4e99f107b16337 */
mlc_status m2c_f20257(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20258 */
/* @m2c source_sha256:5a4706426964101d33f53014c72cdf7ce7e70dce34a45bf11425bb3bf743580c */
mlc_status m2c_f20258(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20259 */
/* @m2c source_sha256:c68bdb17420977ead6db199ced11317127f22087ab6a963801810ef160d898c4 */
mlc_status m2c_f20259(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20260 */
/* @m2c source_sha256:4adf902cafbabb55d03d2988a233230daace425004f6debef8b0748851809127 */
mlc_status m2c_f20260(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20261 */
/* @m2c source_sha256:49d8c6c35b74987b4decebc151f438fd7d79ece285f6755e08a828f3b500d13f */
mlc_status m2c_f20261(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20262 */
/* @m2c source_sha256:60eb852efd43e601cea883ccdcb2b324a4df1f974cd8858b2ce284697d17ef36 */
mlc_status m2c_f20262(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20263 */
/* @m2c source_sha256:a1be3b0a6359a0297ddc064197f608846b8f75c874c2a3cd74894b7a68e7d2b8 */
mlc_status m2c_f20263(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20264 */
/* @m2c source_sha256:a7153ad2be18ed21b00a367c63274f1c5bdb65630b3ebfc930b389ccfc46d524 */
mlc_status m2c_f20264(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20265 */
/* @m2c source_sha256:70138bb8341e8854c96f3d624c461a14101bfc46352bb530517fe520783267e6 */
mlc_status m2c_f20265(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20266 */
/* @m2c source_sha256:980bceed571ede9fc6d8bdf66822031f08f871da591a3396273f76e4c4a0e8f2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20266(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20267 */
/* @m2c source_sha256:38faf69cd74bc5e4ac5e7b5d1affff61e4f45209fb939cf4fa93bcf526f2f915 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20267(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20268 */
/* @m2c source_sha256:512c2fb2fb539bf764c7cc3ae7d3a420d0c086e6553fa606c6ab92ef78324168 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20268(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20269 */
/* @m2c source_sha256:88ef063d9dc9b740755fdb4edfccc5a6c160d33cf52b52e593c72ea761355ab2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20269(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20270 */
/* @m2c source_sha256:3ef953ea9ae443ead578143228db86ce0e852157d8affab3084490bb43e90b46 */
mlc_status m2c_f20270(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20271 */
/* @m2c source_sha256:52fe1b7cbdc4fe898deb32dc4ed17035647b2d559400a5f0cc9003c53f577147 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20271(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20272 */
/* @m2c source_sha256:47b8bc1efd4aa5c077b19fcfecaf2d40d89c10b11a9db401ad60f1f5d07eb827 */
mlc_status m2c_f20272(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20273 */
/* @m2c source_sha256:389ab82ecdf16dbb112173dfe7487f3c017a4368d7a58c89e5662f4b8127d036 */
mlc_status m2c_f20273(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20274 */
/* @m2c source_sha256:32d2482ac3ca3aea868f159bcf9979312179d6187f4d2868f17c5a8010591fef */
mlc_status m2c_f20274(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20275 */
/* @m2c source_sha256:dd6569e93d6606961cbf76e17bf019b972eb930a283dc2bc9cf4f0689f1fc3f8 */
mlc_status m2c_f20275(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20276 */
/* @m2c source_sha256:10828c4d18a54095f9077eacefa185d2d366d67b94b351e54ee286e70fab8f07 */
mlc_status m2c_f20276(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20277 */
/* @m2c source_sha256:4e7d82d602404de719e88fc1d899592e2bf5a1a48b82541f144c73b14dd8843e */
mlc_status m2c_f20277(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20278 */
/* @m2c source_sha256:d728a9a1b01200b58a009137999aac2d6951799c20029f51fd0db838cc0ef5b6 */
mlc_status m2c_f20278(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20279 */
/* @m2c source_sha256:4e1d8be885e3191b896f2ff5b1f86aaa339f3ad9c69a4b795b67f7a5ed5af1f1 */
mlc_status m2c_f20279(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20280 */
/* @m2c source_sha256:d978d0974fc2e78b60ec46be7934baf73fba319208a468918e8657d49c379ce9 */
mlc_status m2c_f20280(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20281 */
/* @m2c source_sha256:f18fbaaaf83606709c92ad49fed0c7cf980d3426e7d795bc44c5d7cf46cd4aec */
mlc_status m2c_f20281(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20282 */
/* @m2c source_sha256:f431cd5f2d370ec41ce7b5b1c505d181db385b9d88c226db93274288f538127f */
mlc_status m2c_f20282(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20283 */
/* @m2c source_sha256:4e036da6847812defb6de40db2aa33a02074c89e7273389b0f79a58772173618 */
mlc_status m2c_f20283(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20284 */
/* @m2c source_sha256:88f68a638412be31d4dee39d131352787db0b99b6061ada8e783e0ee039a1110 */
mlc_status m2c_f20284(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20285 */
/* @m2c source_sha256:f73629bf124dc07256d4ef1182c259d2379b320dc034858d2e418110f5fe1ab2 */
mlc_status m2c_f20285(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20288 */
/* @m2c source_sha256:ac2c2fae2f3c7d9b92de27fc989cf1116709b22219430cc9375f9403b3e7203a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20288(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20289 */
/* @m2c source_sha256:33bc9a1744797e963a919c491b974d45e974de059a2f14ef18a937d73e7b340d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20289(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k5.data)[0] = 0;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20290 */
/* @m2c source_sha256:3144fbc402479eb92ba2a9b2eb46af9e611245c08ee253daa9029c4920917ccd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20290(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20291 */
/* @m2c source_sha256:c60bd4c06a39e73400bdb5517625393b3d422baf46edf5be57eb595fbce796e1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20291(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20292 */
/* @m2c source_sha256:ca8a2e5f910c35763a5056855c62f0292a9b7eb1a528e0af147c955ded422c15 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20292(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20293 */
/* @m2c source_sha256:636536e4d637a54a31bb74f69bee93ccbf27e99171529762dcce9d8e5b1a531e */
mlc_status m2c_f20293(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20294 */
/* @m2c source_sha256:ac73f811c034098a184673e6a04189d8088058d9b0664d1abafb9002d1ed3635 */
mlc_status m2c_f20294(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20295 */
/* @m2c source_sha256:03ad8a3a3d97ef5628de5448203661e41858b6fd65fb5d31a63e36222ed34086 */
mlc_status m2c_f20295(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20296 */
/* @m2c source_sha256:f113fc11abe366f49b7b2438d29941153315ad2fdc4a1a45164c5ae8781cb5d4 */
mlc_status m2c_f20296(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20297 */
/* @m2c source_sha256:b163f2fb4cacceadd26d778578af50eb07a633b9245523ef8109fd5a284e8531 */
mlc_status m2c_f20297(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20298 */
/* @m2c source_sha256:d6a8f325f70cb90403317121234aec9458fd1931c6c7c6130d1d6dc09d639c5d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20298(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20299 */
/* @m2c source_sha256:2a3a74bd128fac7fb3a66b8c45602e8de85008d8760d5864ca0ea5b5e9b73931 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20299(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20300 */
/* @m2c source_sha256:d565ab92b869f0842594c5ce2f6d6b2c2cd4fcfddc5a116230f0bdfa95263413 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20300(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20301 */
/* @m2c source_sha256:48aa4c736bce77580a12cfc4a58eedb9cfec337c5ba0d8c3bc722a69e14d5105 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20301(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20302 */
/* @m2c source_sha256:4d8fc73e1c8e22ed518e698fbeb0acaa6194574c6cff6d968988f6b1eb938f8f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20302(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20303 */
/* @m2c source_sha256:1a1ffa05f328ef4565fe842ba7141ff4828ed2bfd7d925315a115e921cd1abc0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20303(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20304 */
/* @m2c source_sha256:05949505dc110976eabc88b5b4eab49ca68fab141056a4adab8b907ba1950dde */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20304(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20305 */
/* @m2c source_sha256:8650448b545b860673acd0314c9b790934ad66860d615a38e81a516a3451e70a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20305(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20306 */
/* @m2c source_sha256:103d0fa7672a681e37d48151b5ea5732bf48bb7484889b7d53eac4c2b312d635 */
mlc_status m2c_f20306(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20307 */
/* @m2c source_sha256:46bdfb200edbeab7da7b4e1a929d5b1a4d9c9112a92f66e772086b09757660e5 */
mlc_status m2c_f20307(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20308 */
/* @m2c source_sha256:b9774576e3f952513216a53e9719188cda627acca324362643f7d7d581e01598 */
mlc_status m2c_f20308(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20309 */
/* @m2c source_sha256:da83e1e83f483f82023f56a0c8aa89edd576bc2a0b139ae6352513ab62c9f38a */
mlc_status m2c_f20309(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20310 */
/* @m2c source_sha256:48a5da156efcdf4200d57be82860df0bbe5cd57088710d650a0e1ebc8f0982db */
mlc_status m2c_f20310(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20311 */
/* @m2c source_sha256:e85e3501bfca22f34c5383cdfce69be7d9e377383685b319d603ce0c94004702 */
mlc_status m2c_f20311(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20312 */
/* @m2c source_sha256:8cf1be5e2c99684af4ed7fc930ca351917344da2bd9edc7b014918e172d8e473 */
mlc_status m2c_f20312(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20313 */
/* @m2c source_sha256:bb3fa10a45b37b47c524b68b385d65f312b8cb7bbda5805793f31b1ddab842b4 */
mlc_status m2c_f20313(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20314 */
/* @m2c source_sha256:64c8606469a5352f610fc6c49018f6c5b92ff627a82209be5acc810ae6564032 */
mlc_status m2c_f20314(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20315 */
/* @m2c source_sha256:f2c45c7e453432419405caa2d53cb84f22ed37c9b7191e69d9ec03f5a14c9dcc */
mlc_status m2c_f20315(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20316 */
/* @m2c source_sha256:225d4b1ee5ceccc404363346348275cad8b56a60f398a0ff8ac89b321bde567c */
mlc_status m2c_f20316(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20317 */
/* @m2c source_sha256:b667e598dec0d089d29faee6e3711f5ac20ccbf4cd081eb925a193c20f098050 */
mlc_status m2c_f20317(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20318 */
/* @m2c source_sha256:ecb4828640995485003d87373a8f46cf2d819062b3539eae43e61cf0fbae8744 */
mlc_status m2c_f20318(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20319 */
/* @m2c source_sha256:f3f3451773fb01ba7cff261a30d229ef8235c1490a0f9a15bd3533a0ba54650d */
mlc_status m2c_f20319(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20320 */
/* @m2c source_sha256:8f9773aeb579c53f7b924fd256d952f89af2d24cef7e0cf0e345a3b857553ba1 */
mlc_status m2c_f20320(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20321 */
/* @m2c source_sha256:b5f6ce65c72684983f37f968837616a89757123b5f14cea4a2e4623e6e61fea0 */
mlc_status m2c_f20321(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20322 */
/* @m2c source_sha256:344f3798cbd97eb58885a6fce00f729f5b7769562c2f5c9d63d7e98c93753b2c */
mlc_status m2c_f20322(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20323 */
/* @m2c source_sha256:bdca4ca47a83aa70fd4e8bcd5d8d672759eb26929cfe4b28869a102fcea1e86c */
mlc_status m2c_f20323(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20324 */
/* @m2c source_sha256:d759f898c2be8c28456a43ef99605275178a55cb6a57f6bcc2b6066e294147a4 */
mlc_status m2c_f20324(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20325 */
/* @m2c source_sha256:90d6d0bd9d60481f5778971cd305ef8620f326508eccc89a3f17592e3a3b542f */
mlc_status m2c_f20325(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20326 */
/* @m2c source_sha256:959fefa36b9841340179fe249bc0646d98a621c97f56cbe88e4fa88a085ba300 */
mlc_status m2c_f20326(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20327 */
/* @m2c source_sha256:570c2bf750113a366b6c322d28a13a7a075456ce1b528b7a39a98b44e6bb8801 */
mlc_status m2c_f20327(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20328 */
/* @m2c source_sha256:c98f8993c1b6b814a2d8c23f61ca6eba2d07c05b1ececa0a02f03e13841847b2 */
mlc_status m2c_f20328(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20329 */
/* @m2c source_sha256:24d40c631e1cae307910614223e8113bf2e5223bdab9a366756b333ea39d191b */
mlc_status m2c_f20329(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20330 */
/* @m2c source_sha256:cd1261b74da0ab2446d3f62de5adb86a721d5bffcaeaa259452f55e14b59be72 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20330(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20331 */
/* @m2c source_sha256:c5f5c3362d87d5b1f473272a4bc85a3948e9a782e0e46e84beeb44b35d76c914 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20331(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20332 */
/* @m2c source_sha256:9c51c4c1c7ca3f909ae300eb1227e92e80456bb98caa685409b21a4fba71361a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20332(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20333 */
/* @m2c source_sha256:88b64c39a76964b3c1b219abcb7db615306657a194729241fad4bb6e1e5238e1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20333(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20334 */
/* @m2c source_sha256:9b16e4cf1803e28230c5b1653d1108f2de5851597d04eaf3bc6ad3cc304b6cc4 */
mlc_status m2c_f20334(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20335 */
/* @m2c source_sha256:7614e04459a65b7c576c53f1835873e53556d20992be5db35338df6041b15b9a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20335(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20336 */
/* @m2c source_sha256:b8b0dd4dca6afb712a77ff28a6f6eabe197fe3bbfee5c40a01ba6b3fccbc8239 */
mlc_status m2c_f20336(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20337 */
/* @m2c source_sha256:357478c3fb28a9ae19c579d15a34e45b33d0417d0888a1524def33353c081b1e */
mlc_status m2c_f20337(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20338 */
/* @m2c source_sha256:aaa803094604fc6f868d79bbb7dd594598bcb017a12232f8aa6dde093ee9da56 */
mlc_status m2c_f20338(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20339 */
/* @m2c source_sha256:b79a3ba38ecfab7acf8bebf837fe89fb6825c1a1c833b188127b959a99797235 */
mlc_status m2c_f20339(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20340 */
/* @m2c source_sha256:eb1807b1c2923c7bcbb40483335b10d0ac8ee9085166e696d4aa2df5e08d40af */
mlc_status m2c_f20340(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20341 */
/* @m2c source_sha256:64913cf278026d4bf1090461c7aa2d718683335c16267bbb941b25ba5d7cdec7 */
mlc_status m2c_f20341(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20342 */
/* @m2c source_sha256:74b90c1491b9cf45f4f0fd8ea449d20f3c33e46a0cf06a145c9b7a89e7c87d2c */
mlc_status m2c_f20342(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20343 */
/* @m2c source_sha256:d8ee8f1b03249437bf47778a48ae5da607bcf4a3edcd202ad373a3ffba0f7d97 */
mlc_status m2c_f20343(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20344 */
/* @m2c source_sha256:2a3823b25bfe3512754ae2ce5011071a7e2c123f366d4a64e17810f5bfc1d485 */
mlc_status m2c_f20344(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20345 */
/* @m2c source_sha256:00d95196d6deaf42619bc4ec00ba16ec8b42c75369e001971a393ae5e5ac139d */
mlc_status m2c_f20345(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20346 */
/* @m2c source_sha256:5972c5ef6041b71f8836baa2f8922db4f550c34e0737c94d6849fcb3660875f7 */
mlc_status m2c_f20346(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20347 */
/* @m2c source_sha256:b5c4a1f70196110492fbacf861cab9b4c46706fe622b6c924e59c2348662df2d */
mlc_status m2c_f20347(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20348 */
/* @m2c source_sha256:818aa42d282eaf000849425eaf2ca42989f1192fdab72d589e7542be3dfb5334 */
mlc_status m2c_f20348(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20349 */
/* @m2c source_sha256:f65113a0e0bac1fd95efbac54f76ca2b1729bb863477ea8e7d62660af99b95bd */
mlc_status m2c_f20349(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20352 */
/* @m2c source_sha256:48057de08b6280c07ccbb5c751065456b6e39f5c49a9c5d2599357d053518e4f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20352(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20353 */
/* @m2c source_sha256:0080f693609e5e6ffb0464fb4923ad0a4afcfe8c6361b270be7bb9163a88ab70 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20353(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 1;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20354 */
/* @m2c source_sha256:5e5149d1e1a3f4eac53983a80ee89a375da0e90bdb186969793ac524579c6c03 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20354(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20355 */
/* @m2c source_sha256:7315095b83b13f4eb11fc5dab731e413db63dd2b6311195ac942b6ca136b93e5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20355(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 8;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20356 */
/* @m2c source_sha256:e9d7fd77ddd0eaf6abbf16e5e14b79c9c963c8a6ace02c8da0311318b28e694d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20356(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20357 */
/* @m2c source_sha256:fefd91f9831856fe64162474608404471846a47267a92fe6ca284eaa40ff7f41 */
mlc_status m2c_f20357(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20358 */
/* @m2c source_sha256:936e1602c81fc1d7e22305458dd649ed0523ccaab9b55c2ae0bbea9bd34ee846 */
mlc_status m2c_f20358(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20359 */
/* @m2c source_sha256:41db286a9e7e95459166066b3048c874f1e5766c605365a31bff19b546ee45a2 */
mlc_status m2c_f20359(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20360 */
/* @m2c source_sha256:62be568ff340ac2ac5e61a81d269e527ff67fdcd6b2e34ed9a20d5dc62cf1f9c */
mlc_status m2c_f20360(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20361 */
/* @m2c source_sha256:cb405c2ede9fc261736bf5b4e3ff399b08eceed23eb3992d3a05abc79e2f29c7 */
mlc_status m2c_f20361(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20362 */
/* @m2c source_sha256:fcbd83f8ce6d1d7a8a3f7ee72479d57df0be9ac30996fc776ce77fb21df830b9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20362(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20363 */
/* @m2c source_sha256:cc72b1ffc76a0df3cd84c3c586ac13f7e19d7102575dc23414ed0257cfade516 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20363(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20364 */
/* @m2c source_sha256:e3c930fee588787eee00a5eb0070417caf81451681adf441cb3d29a2b7da5b66 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20364(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20365 */
/* @m2c source_sha256:8e95a1d5d1624bfcab933500ac82a03c366ca13bfa079d375229ebbcf796544f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20365(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20366 */
/* @m2c source_sha256:3a3f1f191efbe33e8c76f715ecf8b90ea3814272f680d102369552112551939f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20366(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20367 */
/* @m2c source_sha256:468d620afc09782446e623627576d578ee9b70d4ec6df3cc9382af428d43cd23 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20367(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20368 */
/* @m2c source_sha256:bc710f8582b926179a4a7e5e653dcc6d5b230c849d1591db8d4b775954948a7d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20368(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20369 */
/* @m2c source_sha256:f1988c779146d790501e7cdc5d69752e24ea03d3af49d6ca7a3ea4616a488375 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20369(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20370 */
/* @m2c source_sha256:4ebddf4d2af0a6b436e0030a2a6eb4210d2daf850f78e00cff85a063dc284e57 */
mlc_status m2c_f20370(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20371 */
/* @m2c source_sha256:3850dc583a3f395f53f24290cc5a7b0fbc427e4bfb7777f3375b5c80901aa080 */
mlc_status m2c_f20371(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20372 */
/* @m2c source_sha256:413822b6f9d172ffd43b2a8abe4320d54c3ef02708e5789aa7d3fb3264908a55 */
mlc_status m2c_f20372(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20373 */
/* @m2c source_sha256:7644e5b70a02e165ad8fdef45e0318b0475858c98319b9f7a878e03919bcdac7 */
mlc_status m2c_f20373(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20374 */
/* @m2c source_sha256:76d5a2df9736f944bd36d044facda7d0856f39f498ae6a12ea54b8b23bcc329a */
mlc_status m2c_f20374(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20375 */
/* @m2c source_sha256:e744254aaabed3359effda8582e7abb17d47576709d35942fae296e4dbf6d8c1 */
mlc_status m2c_f20375(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20376 */
/* @m2c source_sha256:13c530bc443890a01eed1bf4b73ca394bd51d054aee2e7270e5b7632b6f877fb */
mlc_status m2c_f20376(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20377 */
/* @m2c source_sha256:ef00f2bcab337d094a6ab32ebffed7b497062a3e4cb5fee34c85234daf8619f8 */
mlc_status m2c_f20377(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20378 */
/* @m2c source_sha256:7c9b77e4575d87e7a5a0047fafbdb7fce31ff3204c0f3e088ba383b556a9bd00 */
mlc_status m2c_f20378(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20379 */
/* @m2c source_sha256:d91043ebdb6db327aa3128b895eb758e084ce727f76648b98856e0ac4bd0c5d8 */
mlc_status m2c_f20379(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20380 */
/* @m2c source_sha256:f2fa50032dd1d3f1aea54ce1a013c6fc855dc914d39fdeb634f397d88e62262c */
mlc_status m2c_f20380(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20381 */
/* @m2c source_sha256:7170cba180738d5fe519be11ce7d21a3fd986b6ae9b9a11e2fc70bbaeb385e75 */
mlc_status m2c_f20381(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20382 */
/* @m2c source_sha256:597311954ab5918f48ba12726708ec33c5a201892ea1ee2707a6a2f3a0c18323 */
mlc_status m2c_f20382(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20383 */
/* @m2c source_sha256:8ae609fc99fd38852ed1c28a3df16d571e76ffbb26aece769f344a06d5ae41bb */
mlc_status m2c_f20383(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20384 */
/* @m2c source_sha256:57525d5cc7332af8eef3cba0d59ba83677cdba2580d424583b22b2dc5951f391 */
mlc_status m2c_f20384(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20385 */
/* @m2c source_sha256:070169cd972d370823b5a1a554fabac460d4acdc6ae0b82c766097e7001df031 */
mlc_status m2c_f20385(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20386 */
/* @m2c source_sha256:4ef36b1b5acd033f9ab086e0f6c760997cb41cc4bd1f056bf032365aabd77efa */
mlc_status m2c_f20386(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20387 */
/* @m2c source_sha256:709c50f85bfa33aa73a4bac2ac033b9744be3b9ff154d68a6ce1b19a6442d7dc */
mlc_status m2c_f20387(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20388 */
/* @m2c source_sha256:8a33d3dea882944b065413daa4f1e0214aa30132b6ca8b73f57a68d2e8acdee2 */
mlc_status m2c_f20388(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20389 */
/* @m2c source_sha256:9223b99359266533b1e49f08727ed7851f070e387386e91eabf655e087ad2c64 */
mlc_status m2c_f20389(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20390 */
/* @m2c source_sha256:9eb63b9470f2b1a59e9d759b2550b014bc124eec298f34a94b79a6874330e227 */
mlc_status m2c_f20390(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20391 */
/* @m2c source_sha256:a6d39621eb3be36b0fc58fd23e070238b6dec7d2def4866663de79d5790762e1 */
mlc_status m2c_f20391(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20392 */
/* @m2c source_sha256:be813a4fec29139d7293174b3dbf4e9cc37cf6ad34c62d3ba8c12650eab6db6c */
mlc_status m2c_f20392(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20393 */
/* @m2c source_sha256:1712721d05ad3d3b130533324942ab7a48a8f03b97809d0ca07b913913abf7d0 */
mlc_status m2c_f20393(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20394 */
/* @m2c source_sha256:615d8de8b66226394ac9517e6fb979e141c48a31c23f5ac1296bdd2582bf02b4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20394(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20395 */
/* @m2c source_sha256:7de30268d14234c3b752a2839985fe90e2184cd5f44f5661bb459cc655a644e2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20395(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20396 */
/* @m2c source_sha256:afc0e091465d98c80815f33ce416c3d7b58ffe28fde557fee40fa7526ddc47d4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20396(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20397 */
/* @m2c source_sha256:d72036443d9115dd4795ad004aba8fe878a3e6f71dc25478facc8c12fa778d6a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20397(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20398 */
/* @m2c source_sha256:d4505d05c5a43243a32266d45cf8af2e07a2ddf26a8cd1253902e80eebf2adfd */
mlc_status m2c_f20398(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20399 */
/* @m2c source_sha256:17bb407dddcea4fb898cfd9ad3b18815e2e6f62d944f03bf66fe0f0f9d8d0661 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20399(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20400 */
/* @m2c source_sha256:ce40d6ea65827f91a3a82d98a569b670bb94f16f50b89001683c65c5596925e4 */
mlc_status m2c_f20400(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20401 */
/* @m2c source_sha256:9868cce6f14eb4bf7c069aa0faa90c2e7a5d7aef70699b6b70ec1863207e4aa6 */
mlc_status m2c_f20401(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20402 */
/* @m2c source_sha256:33ce3c626dceb7f7fb69f93d0d11130f56a47604450598581c61824887bc9e43 */
mlc_status m2c_f20402(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20403 */
/* @m2c source_sha256:b557eb158d75122a3dfdec97bc6e3d31a3bb78ced74856e69fc43bd8a8e2e9a2 */
mlc_status m2c_f20403(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20404 */
/* @m2c source_sha256:37c9a7e6e5afd45794a2246fcb485a9cf2a447becb87c7f43908451b87c15f69 */
mlc_status m2c_f20404(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20405 */
/* @m2c source_sha256:54ded8401502699ba7e488ef826f8e94987ebd9911eb321ed91c67df35eb3202 */
mlc_status m2c_f20405(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20406 */
/* @m2c source_sha256:d7b4edbd3644a50a6201e9d9ad6881be2e79c8a427672a7a63b51f0fb94e189f */
mlc_status m2c_f20406(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20407 */
/* @m2c source_sha256:8fe483ef4f129a3f453f85894051388f000d9b1860edcf784e2a0b7ff0609f9d */
mlc_status m2c_f20407(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20408 */
/* @m2c source_sha256:29917e3925268bb0124574b560d2c73ef6efe5519dc4a326283c0eee8319079e */
mlc_status m2c_f20408(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20409 */
/* @m2c source_sha256:b963ba049bde6997b69f7ec7d455a8f79a6532e6012f9b96b538142afcce505d */
mlc_status m2c_f20409(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20410 */
/* @m2c source_sha256:4e823ec0701c07ce8a7ef1a59854bc9bf96884a2a9fddf3b44ab9012c42b36c3 */
mlc_status m2c_f20410(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20411 */
/* @m2c source_sha256:7660dab6d34969845374205cfd4c047b74bde60cde09e3353182f0ebba7ee59d */
mlc_status m2c_f20411(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20412 */
/* @m2c source_sha256:69e3c01aac934e4698ad4d66bd8d83cfe0eb9759484bb6e4e79dd713af856212 */
mlc_status m2c_f20412(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20413 */
/* @m2c source_sha256:1740da532df45566c7c6b9012681df2b1dfbecd8be83c82888a30a4327c1a9eb */
mlc_status m2c_f20413(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20416 */
/* @m2c source_sha256:07c49de874a0279854b043e1a6625619cc71cfe6bd4016db9299c3f734d2f217 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20416(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20417 */
/* @m2c source_sha256:7a43bcc820af7617b86147526e5b6868870339478c8362443168fb5a8245af99 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20417(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 2;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20418 */
/* @m2c source_sha256:15dd86d8aa66881cedf0d4a0d33b86fac01da7b3cea231a04bd87c40be177aff */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20418(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20419 */
/* @m2c source_sha256:b26eb7f3c5f9c530664e25448efd7ec17e231c2bccc727738ed655d6d2cb2896 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20419(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20420 */
/* @m2c source_sha256:f20c9d90df0a65ec433b15291d81c4353c22b9662a6ac3a730cd47a51eb6d4bc */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20420(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20421 */
/* @m2c source_sha256:5990c305b51846f1624418a3ef6a69537c1216fa24788a27408e5af7c66b1b17 */
mlc_status m2c_f20421(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20422 */
/* @m2c source_sha256:66b41e842d6ab795069dad89504555c3edab97482688fc2943395f16fe14360f */
mlc_status m2c_f20422(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20423 */
/* @m2c source_sha256:e637253446cadc5ee92db3f11e5399b71b971eb80b92334772306a2c7667dc5c */
mlc_status m2c_f20423(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20424 */
/* @m2c source_sha256:c3e982e83aa021922577f672bce1f690e31e373b28ff09675fac40944b7f7223 */
mlc_status m2c_f20424(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20425 */
/* @m2c source_sha256:89803b015d2e2e5edd3393c57517b68be2ffc59f86277ff5c8d7663fc4fd3b38 */
mlc_status m2c_f20425(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20426 */
/* @m2c source_sha256:be2c01d389542e7c3804b516b22028bbcd7ebba30a650897f0c17e2afb760481 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20426(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20427 */
/* @m2c source_sha256:0f05715676ffeb04194bb272404ee5ac6eb01ac2d9f0451de24e7a70cbe3f3ef */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20427(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20428 */
/* @m2c source_sha256:52b2bd9cd014f6d694c51e67e0d7edd5f04f8e7efc0b2394fb7996eccb3f0d3b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20428(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20429 */
/* @m2c source_sha256:fc46d58bc4f8df9a23dcec0e237c971f2749530732621ec1feda8102976a34c2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20429(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20430 */
/* @m2c source_sha256:5ab7b18917e3d40aeb78edf0b7e242fcf86656db93b962621097a7f13fbf5d97 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20430(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20431 */
/* @m2c source_sha256:b9cbaeb38f7d2c8ef78aa66ec10d3e85a61cb9888c59e20bba8c911507d738fe */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20431(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20432 */
/* @m2c source_sha256:d576d3dbe97cf1bb5574874a67647db29574702188bd914e4f3ecd26bdb5bb5b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20432(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20433 */
/* @m2c source_sha256:58a6ceae259afbfd8129c018b501d587927d2e53c30c66284647557dfa9c5312 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20433(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20434 */
/* @m2c source_sha256:8105100228b9fc0e07e3a10f907b014a0bd3fb39bd578d71b145ecc8fb709e49 */
mlc_status m2c_f20434(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20435 */
/* @m2c source_sha256:d2edd93563d411796867c1a32a379bab17546afe50a758988879a3c36956f3e4 */
mlc_status m2c_f20435(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20436 */
/* @m2c source_sha256:2edb6312e6c915ad78dd65a8ba82c867dd4a0a8641306f218c6ee9510661d6f6 */
mlc_status m2c_f20436(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20437 */
/* @m2c source_sha256:860622add41e8590612fc541ba9a777ae15d4bba7c2ec5e57851de1e919103ce */
mlc_status m2c_f20437(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20438 */
/* @m2c source_sha256:c4ced9b5e5ae94ba38cbadf610838ca627cb668aa7c94fcdcf5d8ffd755b027a */
mlc_status m2c_f20438(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20439 */
/* @m2c source_sha256:e7f4bbd3d5677467435fed0c574b16eb28a6b1930dbb8b7934c71378db6a5578 */
mlc_status m2c_f20439(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20440 */
/* @m2c source_sha256:c5d68467d5a063acb36a30dc87ccf22844ce04fc17572fa783f50f21dacd39b9 */
mlc_status m2c_f20440(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20441 */
/* @m2c source_sha256:d2b20a022ae1059dccd5e48b6c2c033c9c682cc6fb4362b5cf41509ad2daffad */
mlc_status m2c_f20441(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20442 */
/* @m2c source_sha256:f42e137818fe5e5eff19fe026b3524f2f07e634d465fb4bda29159477c46bc1d */
mlc_status m2c_f20442(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20443 */
/* @m2c source_sha256:e63fbb6014b473fca16d70614733bfe5552c20ef2174a5fc4faeea383452b38e */
mlc_status m2c_f20443(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20444 */
/* @m2c source_sha256:821aab81f2a9e4bcc6638ca044776b93bbd8ac41d14c4e51056dd186bce9bf81 */
mlc_status m2c_f20444(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20445 */
/* @m2c source_sha256:fa88cda5db4b826889db43ba35f19cece539c972bb8482b50abcc6352834921b */
mlc_status m2c_f20445(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20446 */
/* @m2c source_sha256:6d45cd498f1139a03114f543beee61217ae2db386a2b681ea16b4b392f03afdc */
mlc_status m2c_f20446(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20447 */
/* @m2c source_sha256:c070219a249b14a841379f4d61acbc19e97db1a0d44561616c22268cb98b4334 */
mlc_status m2c_f20447(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20448 */
/* @m2c source_sha256:2dbcadb3c86fda06d00267256dc4418f52aa5cd1bc6e10bac488b463b9b7841f */
mlc_status m2c_f20448(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20449 */
/* @m2c source_sha256:0d438f2d6c34e49e5e880c4902ace51fe4ca455efa9f4fd8b4ba8fdb7bc8eced */
mlc_status m2c_f20449(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20450 */
/* @m2c source_sha256:530eae6ce72beb9661bb8321fa5b87e9f941a7e506987b07d9d0e05f6af6522e */
mlc_status m2c_f20450(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20451 */
/* @m2c source_sha256:b97967e6d80ce3eb4d54d6c693285d29a0fd6ab2098aa4aa322652dda2c46d11 */
mlc_status m2c_f20451(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20452 */
/* @m2c source_sha256:be3a95ebe05ff79a1a20af7b8e70d2034602b09c16c23af10f2e122567ae21b6 */
mlc_status m2c_f20452(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20453 */
/* @m2c source_sha256:fbe7b25b5868b836a1fc611f40c1a4595bc275bde18fa71f84571129ac78b8bf */
mlc_status m2c_f20453(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20454 */
/* @m2c source_sha256:32a2bd208d10e7abf9729efa0f618cdeebd58144a135fb90f3e1bacda04258bd */
mlc_status m2c_f20454(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20455 */
/* @m2c source_sha256:b3f4d810c7a7e18eb6f3369fbb6d68061c85950826e3c56c82d213450fcdf063 */
mlc_status m2c_f20455(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20456 */
/* @m2c source_sha256:e45284b24e9410f972e312839192f28fc1bb61073186bc132688614aa19123a3 */
mlc_status m2c_f20456(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20457 */
/* @m2c source_sha256:79ac1c3fdd1eaffbffab196b6eb890d0d16f175de29e3ca38606b20f0e663670 */
mlc_status m2c_f20457(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20458 */
/* @m2c source_sha256:99749a7fb117c2bc9191e6323637a3830187b854271ab22ce587d3c5212efa68 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20458(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20459 */
/* @m2c source_sha256:47d94ef13402d54d7e316c237c976e946321d5483c5db13f7f2c79c187882570 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20459(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20460 */
/* @m2c source_sha256:4efb84f1a1859d64ed519495ee6a0da0f54a9406c023b7c53417d4591fb16e54 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20460(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20461 */
/* @m2c source_sha256:96380f242c2d74b4c9e9221d5ac110adc41ae8803c4bfb3dbfc54fb4b6e56de7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20461(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20462 */
/* @m2c source_sha256:8b3a62e99f14b9fda1bbdd936453aaebc60c035b96dcab3f19cda3fb1df819df */
mlc_status m2c_f20462(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20463 */
/* @m2c source_sha256:591b221f3e90554b24e66939dd97db175b282b92c7bdc85df79067324a898d63 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20463(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20464 */
/* @m2c source_sha256:9b0b7d792ba911db74a68c8bf1029931b73dda2e730e6d582f485dd5a164081a */
mlc_status m2c_f20464(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20465 */
/* @m2c source_sha256:cc1a8f9801f1ad1fca7ada3f2d1f71cb5dad486366439cce046c2eaad41a6bd3 */
mlc_status m2c_f20465(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20466 */
/* @m2c source_sha256:1b45253bcd619919a652b9c4974aac5081ba1b01c047377f5c069879d42259d0 */
mlc_status m2c_f20466(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20467 */
/* @m2c source_sha256:d6118988786647df5e263d453610fc3eea8d9c7dc0075bbaa36d6e78591031d1 */
mlc_status m2c_f20467(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20468 */
/* @m2c source_sha256:d6d320a37af0d052d34dcd8b3a7d1558a154d8f841c2d13bd9929e00a25c9b24 */
mlc_status m2c_f20468(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20469 */
/* @m2c source_sha256:8d857557505f8384648add46e12929a3ca6177840777197abd221757e7969d35 */
mlc_status m2c_f20469(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20470 */
/* @m2c source_sha256:82c1bb2eda738baf2b64c2f5a56cb2fe5074ed96e8e9cfd33a210f4a11af58ee */
mlc_status m2c_f20470(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20471 */
/* @m2c source_sha256:f951b6bc4ea4c66783992b2116965ffebab82d03200cacc031ecf28e3703ddae */
mlc_status m2c_f20471(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20472 */
/* @m2c source_sha256:91c2b8fde697ade00eab63aab7331ba7bb690bbad2da7b870e8cb0f6972dd7a9 */
mlc_status m2c_f20472(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20473 */
/* @m2c source_sha256:0e6a4fb3dcb154ed972968939a9e8a8eea6432ce407ecd2b4b6525c9bb53adde */
mlc_status m2c_f20473(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20474 */
/* @m2c source_sha256:2e5d753f0c6f46c0d7f05e4a21220096454989f0392778e77f72b7822644e365 */
mlc_status m2c_f20474(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20475 */
/* @m2c source_sha256:9817e788eb8d272523a361012db2f89d46be983eb952893b9b05c2573b5c759a */
mlc_status m2c_f20475(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20476 */
/* @m2c source_sha256:7ae011b377dc06b66f02c77c17b89605cdf55a40c58142a699f4df3971a2e2f7 */
mlc_status m2c_f20476(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20477 */
/* @m2c source_sha256:56395aa9c7cf790389616e57c03c9885439671ce99f932696705c061b1baae5e */
mlc_status m2c_f20477(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20480 */
/* @m2c source_sha256:b62ed45ac46a2068922c89624dd3c7ea8870b6e75615b096cbf9ec705061907b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20480(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20481 */
/* @m2c source_sha256:b39ec0553b95c63c65dfa8bdc4f1a93bb4e6c74de716877b474c901b52b7989e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20481(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20482 */
/* @m2c source_sha256:abbadee8db6b498fee41ef6b6484d88335c8e87becc368e2b9dfcd32d9497c1b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20482(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20483 */
/* @m2c source_sha256:26bf338dfec3d0fc2775c9d3e9a5900299548111ae35d6cdd91fc573a21f604b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20483(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20484 */
/* @m2c source_sha256:5e75d687661e49f538ae077ee65e9bcdd63442f6bbc855ae291806ff5337a0d6 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20484(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20485 */
/* @m2c source_sha256:5c5dda4a9563d0aa7ee514b133a5cbb28dd333e526adb876895cffb505b1399e */
mlc_status m2c_f20485(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20486 */
/* @m2c source_sha256:85988f7a56deffb1253ea88c4504bbc1af5dfb433f1ef376302cde45ee3d9c2f */
mlc_status m2c_f20486(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20487 */
/* @m2c source_sha256:71d0f48723ec012aefdd0c10595bfb1c30402a26bd797e316fb1e326c1332064 */
mlc_status m2c_f20487(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20488 */
/* @m2c source_sha256:176b33ab09bc24900aa235c628b1889880a381753d9b384c1f6bd002df7bb7d8 */
mlc_status m2c_f20488(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20489 */
/* @m2c source_sha256:27fe73e89e6737c510f99ad966e4c55745cf1f9b20479f92845dabb218b9c635 */
mlc_status m2c_f20489(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20490 */
/* @m2c source_sha256:79631798ea56550c10b468e08fa85e46a89645afcc1df932460cf50bfd8b0a40 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20490(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20491 */
/* @m2c source_sha256:a809e4e14511d2475d45d5b25c5972536d2b8bf0abda63126fa50917425d861e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20491(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20492 */
/* @m2c source_sha256:a9e2a53c5b4900ce6d75813ab57c42972b6d7c0694589e7db74930dbfd1fab82 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20492(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20493 */
/* @m2c source_sha256:647fc0841aab216fffaac651ef12f474de33dfbc3129412efb9ec44ffbcfce04 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20493(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20494 */
/* @m2c source_sha256:50e3521e2af41c8abbc6db112bc76e2fa9a99c1cb208ab903588767916854621 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20494(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20495 */
/* @m2c source_sha256:e0fd4d10b79dc80fe3772ad4082c60f0ea89164ea99153a2e9dc75dc2c6525d5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20495(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20496 */
/* @m2c source_sha256:490b8c60d61e8e32ba52386e04dfe0cfc2425bc675ed590309f1619c3b9da71f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20496(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20497 */
/* @m2c source_sha256:c40c7e64e4c89ec108086d96595fbcea4fa4d0c6e19afb966f65286bff928f03 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20497(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20498 */
/* @m2c source_sha256:7fa3e5f828a7f7dadf265f9428109aa02a167e9ef0422a9c90aceb71793dcac8 */
mlc_status m2c_f20498(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20499 */
/* @m2c source_sha256:796926b7d45c0345abc27c3c17914bdce828fdf9cb9b799f6105e9df258f2ffc */
mlc_status m2c_f20499(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20500 */
/* @m2c source_sha256:5221adf6bb8d3da4790acb903e5bf9f382998f5b290f8cc1823e3c3c9a51e33c */
mlc_status m2c_f20500(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20501 */
/* @m2c source_sha256:67ba4f76c6267f8109df854675aad8010965e45b30d5303cc2e5b807ee6b5e6c */
mlc_status m2c_f20501(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20502 */
/* @m2c source_sha256:e6bcb0d7f706d707f5d8a09b1cc09440bf48c5a06a721006a4e550b4398f2517 */
mlc_status m2c_f20502(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20503 */
/* @m2c source_sha256:f6dcfb8fb180bc9cc31c61bbc608ea545f30e00714cf598fc0160cace586df50 */
mlc_status m2c_f20503(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20504 */
/* @m2c source_sha256:9927da0ec4d8620a5bb08c49308896faf5d85b7b69320f7bc9a9d35ba66e5f8e */
mlc_status m2c_f20504(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20505 */
/* @m2c source_sha256:77c693de660f47907ed1e9e74c96f674db40a692263402b40a2030035cf98847 */
mlc_status m2c_f20505(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20506 */
/* @m2c source_sha256:5f8e6da579ca4a4cf608998ba4c99036103f56a049ab2dba14a2516148bcac47 */
mlc_status m2c_f20506(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20507 */
/* @m2c source_sha256:4c680348afa63ce2764a6ae70eb06f4d11c080df8b64405db9abfa13ad8584bf */
mlc_status m2c_f20507(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20508 */
/* @m2c source_sha256:7942e8c55a2be2d0ee25a7020724a3bc30574701cd2a321b4ce030447e27739b */
mlc_status m2c_f20508(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20509 */
/* @m2c source_sha256:3db6faceac24e62eb31c5821c5ba5c9b88bae3cc517188a910f1bdd120fab097 */
mlc_status m2c_f20509(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20510 */
/* @m2c source_sha256:e58d3ca7c2f2abb791607c7f0e1031586de78724f3a176a6b0381c3ee6a223d4 */
mlc_status m2c_f20510(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20511 */
/* @m2c source_sha256:0df507c07990f81edc1f17291f517b8a826eaa3ccef0a8c29dff01cad78472c7 */
mlc_status m2c_f20511(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20512 */
/* @m2c source_sha256:536d7535e8a4529b3e801fb03de01b710c6f44e855a5c57a4454544790a4f7b5 */
mlc_status m2c_f20512(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20513 */
/* @m2c source_sha256:a7df7120a7bb16f98d547505e9915495d3bd15cc8d04d20c31b895066ec069c1 */
mlc_status m2c_f20513(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20514 */
/* @m2c source_sha256:9c5238aef8abd1a7f76dda15ef311bcf0f01c197e9429b3b2abb8e8f14b41417 */
mlc_status m2c_f20514(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20515 */
/* @m2c source_sha256:c175f31ef614637a11a61df29f2c7892fde24d88f398044b4841f7eeb3cde9de */
mlc_status m2c_f20515(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20516 */
/* @m2c source_sha256:54ffe458fd35928f56862f56132fea2a4da2606e14a184938079042b8adbe8c0 */
mlc_status m2c_f20516(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20517 */
/* @m2c source_sha256:edbf45e9bf12c9779c528afab1888688eb91b4ad765ef063f62f2cd21d1ff80d */
mlc_status m2c_f20517(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20518 */
/* @m2c source_sha256:8ff1acf0f3e18a0a5223a11390b1197781c93a90b148f38a4ca08c6e2979dcdd */
mlc_status m2c_f20518(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20519 */
/* @m2c source_sha256:4a2f32051a2dff65a8708ce5f6589ee0c025aa8850cfc6e2b8697c2612f15ce6 */
mlc_status m2c_f20519(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20520 */
/* @m2c source_sha256:cbcbc4d8e9f40eca6f3197b1b5cca0b6e847bad25a59e9e747dcc21f435b2a35 */
mlc_status m2c_f20520(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20521 */
/* @m2c source_sha256:1db2c55b4b46120940a657a53bc5a1d69ebacdc16179d903a4d98223cf2e54c7 */
mlc_status m2c_f20521(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20522 */
/* @m2c source_sha256:5ccc58bf00f36b24c3ce57055c6bd3571beb2f2e12145711f8f5f586aecad870 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20522(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20523 */
/* @m2c source_sha256:db38386ef7c0b6a9e6ee27fb250d0dd383193e51043d568d017e1853491ea996 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20523(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20524 */
/* @m2c source_sha256:1114fe7d99a77989682e92416a6e4d94560beef379d96478d0addde7dda6e2d5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20524(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20525 */
/* @m2c source_sha256:9031bb9273071b033371f41e0bdbd35c2fd16e8176ee1681d316bbeab16bd696 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20525(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20526 */
/* @m2c source_sha256:22464b9d522bba334aec9a4babb216b5867dd927d4f7bc0b5ed3120194b20ddf */
mlc_status m2c_f20526(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20527 */
/* @m2c source_sha256:eca139b2895f31383782786b2fb8901e5ff0d05711372dcf2bf2e7b1e0949b17 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20527(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20528 */
/* @m2c source_sha256:2e81e0ae7c7618728a9b2b50a3071e7b3efd39cc3855478a666c839e00acf251 */
mlc_status m2c_f20528(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20529 */
/* @m2c source_sha256:69c0e675684ee2d9fe5903afdf32bfb45ef1660622924fa9a9297d4372ae58ca */
mlc_status m2c_f20529(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20530 */
/* @m2c source_sha256:b2d2b351537a6409f0ebb423edf208c9a6d36f3538cbc0a6aaba74297c661baa */
mlc_status m2c_f20530(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20531 */
/* @m2c source_sha256:7894dcd6a32053af8637c2c780fc9bfce37159e216cf907a37a682e88933bb58 */
mlc_status m2c_f20531(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20532 */
/* @m2c source_sha256:cabae67b7fd7801d33ba773d566f60d21af589576a0e288aae6fa3a5e1ddd5f3 */
mlc_status m2c_f20532(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20533 */
/* @m2c source_sha256:2a2b168bb55a0a65aab914545134fceb1e55950cecea5addd1dc582220d3b543 */
mlc_status m2c_f20533(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20534 */
/* @m2c source_sha256:6ad1e9d8a27f22b4cae8c256d28a10b4416ec82e3c8e1eb00a6808fbcc0023b9 */
mlc_status m2c_f20534(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20535 */
/* @m2c source_sha256:f154a858106c760973bd1397f575d63c812a1ac993ec040860bf21916028c7ac */
mlc_status m2c_f20535(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20536 */
/* @m2c source_sha256:862322bb64fe2cc8aa69158d61f011d4bc9489a110d6b9a1765e0a8553cd03bd */
mlc_status m2c_f20536(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20537 */
/* @m2c source_sha256:5dd3afb08074dc93b08b460adc84858d8b2576f532a09012f0ea5d10469981e9 */
mlc_status m2c_f20537(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20538 */
/* @m2c source_sha256:3778972eac6eed60f4b718ce470a1683d2a1dd7ec99a8b41f1f23b8bf4984c5f */
mlc_status m2c_f20538(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20539 */
/* @m2c source_sha256:4506ee50f03a0c272190f77c005a38fd9ccf3c8d2307039e031e4a5911ffb786 */
mlc_status m2c_f20539(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20540 */
/* @m2c source_sha256:76d11012e45adfb6cf04b7b5fa2db313e1316060f845d6abee825e8a3ed23b9b */
mlc_status m2c_f20540(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20541 */
/* @m2c source_sha256:e1d41e1335093ceec6f4f127cb065e5d1631a4d2e48d0c05b96997ab15f55ef0 */
mlc_status m2c_f20541(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20544 */
/* @m2c source_sha256:5281d92559f14efcc0a411337409877a811eeead4ad424db8df59d658184bbaa */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20544(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20545 */
/* @m2c source_sha256:e6d5e62deceac7dd97175022fca867641296fed1b9bef71385349545917e80ab */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20545(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 1;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20546 */
/* @m2c source_sha256:c60afcc9f539084c5d76672ba073e1a66097b1a28155cafd5b821105a0e8929c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20546(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20547 */
/* @m2c source_sha256:b67d40012c7a24804391af3b2e9a12b1c7849df7c944c9dc31d90874b456dd11 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20547(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20548 */
/* @m2c source_sha256:eba9c9769eaa34a508ce3dabc447828c56812ee4475f940c791f3ecb95546bef */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20548(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20549 */
/* @m2c source_sha256:2836c7010e0e3a64a31ab11db103be98d11b9c6275b19ec8550ded059c2446fe */
mlc_status m2c_f20549(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20550 */
/* @m2c source_sha256:b793f4088a95a6d5a83e8df1ac10113e97905983a061b11ca864aa84dfc88014 */
mlc_status m2c_f20550(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20551 */
/* @m2c source_sha256:47544449a20089b97f9b8d631f0728c10e083cd92789b8a7a756f0848bd68fea */
mlc_status m2c_f20551(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20552 */
/* @m2c source_sha256:b1ee6d1a601e69edde6361c5cd0e36c29a0196831e3eedfb22bda25fd71aa3d1 */
mlc_status m2c_f20552(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20553 */
/* @m2c source_sha256:c5915e35010e6e4eb3e88159ad873883cda2160f180e6405f374451119a4c870 */
mlc_status m2c_f20553(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20554 */
/* @m2c source_sha256:cc9d69b587f4759bfa686898e23f859640a84cbd9d1c00065d3e46edc4c85c92 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20554(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20555 */
/* @m2c source_sha256:a58ab2521326b15df3003985765562f1f475d9a092636e97771d8fbc536ebc1f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20555(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20556 */
/* @m2c source_sha256:3622da7e1d313ca994dc102e39a37113676b019b6645616a1f8684a7cc8dc085 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20556(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20557 */
/* @m2c source_sha256:f7a3d53b05d9d2fd8238141a42a4306ed64ea06db66e0e7f8f4992452735b743 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20557(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20558 */
/* @m2c source_sha256:9f3da336a8c571d3ccc30db54204a61abef1a102dcd6ec2d098af3be12f78f85 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20558(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20559 */
/* @m2c source_sha256:7c0220a835badcac14cddc037f06415c55b28d1dd00bb7063691132c7d093b7b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20559(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20560 */
/* @m2c source_sha256:e9711e07aa7a777bd3f34718ae2ecb2020ef6e2b91f1397645fb288f711af272 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20560(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20561 */
/* @m2c source_sha256:7bd0375d86eb7c6a3217f8b6281a630598b09c23850592148143c6b1000e4ebc */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20561(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20562 */
/* @m2c source_sha256:01736121fcb002e0ce43e275b98ca9943a0bf5773940f424dfb1811ad2b15f85 */
mlc_status m2c_f20562(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20563 */
/* @m2c source_sha256:b3695dc1622626ba5c360bb3ec761330fe127950eb0765b141901f3b5401be15 */
mlc_status m2c_f20563(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20564 */
/* @m2c source_sha256:de9711811b101293eef3856fa27bc9b75e920a482525313f1dad4c5b5300a6ed */
mlc_status m2c_f20564(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20565 */
/* @m2c source_sha256:d0a2fe2044415f28998a433cfa97ace7a31b3af6e1b9aa81eb7ec8a8ce3b8fce */
mlc_status m2c_f20565(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20566 */
/* @m2c source_sha256:661c2dc44772337fc5d5805d4394e4c4bbcd9df7e02ffe6836b1ab2c1a6c5dac */
mlc_status m2c_f20566(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20567 */
/* @m2c source_sha256:28fba422adfa0a032117ff1276ef91467bb49aba95d05c27f942c26afc8a632c */
mlc_status m2c_f20567(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20568 */
/* @m2c source_sha256:50bdfe9cce64b7f7ab64103a1c136a6380e0bebd1a3fd64f8e817110002b186f */
mlc_status m2c_f20568(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20569 */
/* @m2c source_sha256:a629344065be0c2a881f29de24b0be027db966fd76002313a3ae7ec247b36379 */
mlc_status m2c_f20569(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20570 */
/* @m2c source_sha256:abfe5a34a11c20ab03b81c05f70cbd068d5a35e954d213624396534d9f3740d9 */
mlc_status m2c_f20570(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20571 */
/* @m2c source_sha256:5ad0e7b857dd3520aa63f2fafb52b612b21e4aa8c76dd45cf75a0b988bb6cbd3 */
mlc_status m2c_f20571(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20572 */
/* @m2c source_sha256:32ad7bf64a90efd2760a13f4144225aae7d9b94aeee22b7d6ca2640cee5fb536 */
mlc_status m2c_f20572(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20573 */
/* @m2c source_sha256:b3e1a9c76cf9e5cf3f85c8e353a76f8cb113cea9ba2de28bc07aaaafe561da0d */
mlc_status m2c_f20573(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20574 */
/* @m2c source_sha256:1f3ca0814f64df12f079c0b9c8b02577f6ccca1e2dc590c5fa4032372bf33341 */
mlc_status m2c_f20574(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20575 */
/* @m2c source_sha256:9814a4650cf86c153247f0ee0729942e0e253adc6b3e32d80f5ed59c4e00e4fc */
mlc_status m2c_f20575(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20576 */
/* @m2c source_sha256:16927cb2bbd4cbc9d9335671e54a88edf2889dd36ca100be05978226b9056f4d */
mlc_status m2c_f20576(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20577 */
/* @m2c source_sha256:6cbf7a26f203279e23baf7228f4c7e0f34b1c4fad588908fda08b637f4d2b102 */
mlc_status m2c_f20577(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20578 */
/* @m2c source_sha256:3a483abff3caf493fa9f25d5f57b8c53259ef00e2a7df5af64b8ac3f2029cbd5 */
mlc_status m2c_f20578(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20579 */
/* @m2c source_sha256:762bd22708d52e449fa4598a16ef8a49048265f315fab7e616700ea2ce40db05 */
mlc_status m2c_f20579(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20580 */
/* @m2c source_sha256:9bc0c60cec277af09224ed5ca708659271a2070c7c09f5c3a0f67fdd0b0ddba8 */
mlc_status m2c_f20580(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20581 */
/* @m2c source_sha256:72eb64775de89f4c2b7dedf6582564f2777b997b1a1b4a9092d399bb22535d0e */
mlc_status m2c_f20581(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20582 */
/* @m2c source_sha256:6066054511129751d502026e4747c713e75ae2676f841314309fe74395dfaf5b */
mlc_status m2c_f20582(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20583 */
/* @m2c source_sha256:e59295e0535a3186ee4f8689e95ea24b306f493332cd45b309e6de7a8a4ef3f6 */
mlc_status m2c_f20583(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20584 */
/* @m2c source_sha256:7954aca6701985a30bb22508319547d1f9008bc8b6c0a2c78c4b6dd37ed51a61 */
mlc_status m2c_f20584(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20585 */
/* @m2c source_sha256:787b5fed53911dd814eb12f92985e92c78811388ef7cd48e2e04ab7797719e65 */
mlc_status m2c_f20585(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20586 */
/* @m2c source_sha256:0d7541d9ed61dce93c726311f5b2cdf7a1c643622440c766850ad07a46b23b4c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20586(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20587 */
/* @m2c source_sha256:d052f3ac5624b3e3fc85523691983b88f9b3990e44f28e15fe3fa5691fdf5f43 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20587(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20588 */
/* @m2c source_sha256:454497836b3a18083cc8b885ce756c96f9ac0281509f52ddd5a91cb67712e638 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20588(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20589 */
/* @m2c source_sha256:0a0be3382612265a57bb32b736a3aed77b4922b102fb70e718e279a2f6f90a73 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20589(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20590 */
/* @m2c source_sha256:3b870b4245ce1ef3f8fb4408072565a93568a8cbe187b840731df03b1f0f9b3e */
mlc_status m2c_f20590(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20591 */
/* @m2c source_sha256:7170418d8d8bd3295bc33d60d57e1a0b09796d186d0d60e473f9e1d8240a5a01 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20591(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20592 */
/* @m2c source_sha256:9028b3743e1e98b35da7fe78ff70ddcf8ca4f4bbfa177bc0f8610c57ce123427 */
mlc_status m2c_f20592(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20593 */
/* @m2c source_sha256:159030d6a21e49bba45bd8e8bc7dc4ed885253d45aed8c99f5e08b338906ecb1 */
mlc_status m2c_f20593(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20594 */
/* @m2c source_sha256:ecd15db791708ad0e8e3ee30fa6c662f22f0d9a196ba6e72ac23233784a242dd */
mlc_status m2c_f20594(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20595 */
/* @m2c source_sha256:1a85aaef87cbab63e5df828af3d07c8cf5af38e4720cc982a5066b73c69928a0 */
mlc_status m2c_f20595(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20596 */
/* @m2c source_sha256:b5c4b5fe2f14079852652ac8b840566fe678d8bf2c5ea664ccd33453d022f08d */
mlc_status m2c_f20596(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20597 */
/* @m2c source_sha256:246d336c81f92f852b2bd6968941337f0f7ce66636cd2790585ba6c2c93a269d */
mlc_status m2c_f20597(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20598 */
/* @m2c source_sha256:21ecdf3320fc6f95a05505bbb01dfe323190792679a11ba1c200cc5ab67b5f6f */
mlc_status m2c_f20598(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20599 */
/* @m2c source_sha256:c0bd4e184cdfc8597ebbc7eef3d39e83316a57795cddd44cc6ce08c85e4544c8 */
mlc_status m2c_f20599(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20600 */
/* @m2c source_sha256:8520820b63cc2ab3c159b5f22d382d3de8fda1ed16d0ad9b5ffa5ed43b42fc12 */
mlc_status m2c_f20600(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20601 */
/* @m2c source_sha256:bf6cca2a0cc8a5d970365d9b91927d661907b6437368bfa91b9c83841b3870e8 */
mlc_status m2c_f20601(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20602 */
/* @m2c source_sha256:4c26910d5d233ec56a3d7c3c166fc2fdd3bae878f4df4825326ddfde5d14ad7d */
mlc_status m2c_f20602(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20603 */
/* @m2c source_sha256:cad48e7605890b12b0f9616a7870608795b26a5d886c7f06c774e030ad8bee2f */
mlc_status m2c_f20603(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20604 */
/* @m2c source_sha256:e7f9de853d6ffdd9aae6397dd5a369a6abd926a4c01991232d64c5e06f723024 */
mlc_status m2c_f20604(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20605 */
/* @m2c source_sha256:ddef17bc27a5a1229373e605979dcbe20813e66edf477ba3e1c27690b1437fc3 */
mlc_status m2c_f20605(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20608 */
/* @m2c source_sha256:19f160678d5e7505194ef845a528f95e9dc5c63c2a028b159f59366f22f9b335 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20608(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20609 */
/* @m2c source_sha256:58aa9b0642790e3b25beb7f265b5629bc5008248caf9322f09909b0600e7525b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20609(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 1;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20610 */
/* @m2c source_sha256:394d6cad3db4c5a5fda136a2342c67454f96ff21c9075343b3f1a670f85eb662 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20610(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20611 */
/* @m2c source_sha256:5615ac25fc30917b5faae24f132acd0cc57d21b6b030650c8609bdaebcf75a15 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20611(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20612 */
/* @m2c source_sha256:5dfd27c26027fc35a1754b186755d865b2a7711aea123fc26d8ad248d01909e0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20612(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20613 */
/* @m2c source_sha256:9b552f3432b53fd2b2409c0713a1c4d2e3f87fb96541ca3a68eafb807d608f29 */
mlc_status m2c_f20613(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20614 */
/* @m2c source_sha256:f8ded0a88de902e53b0aecf82509a6079e37e54cc473f8c92811a444d443edd8 */
mlc_status m2c_f20614(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20615 */
/* @m2c source_sha256:8e63b1b0164d4388be16dd70a1dfae4effc5333212caad7d7e6392fa77f4ced7 */
mlc_status m2c_f20615(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20616 */
/* @m2c source_sha256:83223a083b6f0f321c54375c6abebee701f446692f60c9cf81040c0aadce9331 */
mlc_status m2c_f20616(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20617 */
/* @m2c source_sha256:2a0b3d7a96dea1379a8c7588e435c45d36872b9dad6c3523a5f5663fb0b22dff */
mlc_status m2c_f20617(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20618 */
/* @m2c source_sha256:33dcd00d161d54ab111ab3d9899fc409f16d3a521a7ff1fcf53aedbff2cbb7ff */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20618(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20619 */
/* @m2c source_sha256:323f505839ecd385c3a0d63e89f8d8e63ba3a8cb355dcf40280cc03f5447404b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20619(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20620 */
/* @m2c source_sha256:e6795dd4f81f80ecc325814738d5ce4feb129ee037a66f86cd1715c0b9c991f8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20620(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20621 */
/* @m2c source_sha256:9423615e89b0201a71ff2e08dde4a577ebefacec7e3ebb1fd13b975839f6b9a3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20621(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20622 */
/* @m2c source_sha256:22bc96b824209cc3ba5890f80fbf38e3000bcd0805f3f45433cf52c61cfc85f5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20622(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20623 */
/* @m2c source_sha256:5ebfdb7fc28a7656971d4bbe162fa10596ad302c054faa75bfe9eb5ad7a746d6 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20623(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20624 */
/* @m2c source_sha256:26b5869c64f17ca9946f8324c98dd115dd23c9c6186d67088dcfa4349e4da54e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20624(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20625 */
/* @m2c source_sha256:53c9ca59d54947b5a7709e3493501df4a9c445d3c0a42289e47d898e863ef125 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f20625(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20626 */
/* @m2c source_sha256:ce3c3d58227d7344ace40d30311f995533378c326fe4fde596c2b8887b482035 */
mlc_status m2c_f20626(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20627 */
/* @m2c source_sha256:01ec9800bc5ed0e5969cc281a7ff68ce0289c12c022148084b1b3eeec8be60a9 */
mlc_status m2c_f20627(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20628 */
/* @m2c source_sha256:8d524f5a7b679586d25247f17229992c9f1c4fc4070fc04ae2a46507fc37867b */
mlc_status m2c_f20628(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20629 */
/* @m2c source_sha256:5ef907038b27d67f4c8e473d79d54539a6dd19a9a5f828ecab6454e9f07f2450 */
mlc_status m2c_f20629(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20630 */
/* @m2c source_sha256:da433acf1535b2e817fce65185ececdb2617102386d357810460f447d512a0dd */
mlc_status m2c_f20630(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20631 */
/* @m2c source_sha256:1b50b06293c9cd620e0352db6575b31f22170b7ac445d69cef903fc66270b1e1 */
mlc_status m2c_f20631(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20632 */
/* @m2c source_sha256:d5f1d77154c4c908a9699e69ab0925b53a407b17b2bdbac206f2d2357f1dbd97 */
mlc_status m2c_f20632(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20633 */
/* @m2c source_sha256:e69e19566fe4debb53af583fe50f3a8aa7a065d6ada26190c6ce3589e45e210e */
mlc_status m2c_f20633(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20634 */
/* @m2c source_sha256:71d5c4d2d8894481eb61af802915c620d09f9a34a44b2a01b066915ba4dd5175 */
mlc_status m2c_f20634(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20635 */
/* @m2c source_sha256:ba6e185bd75bfa2f16ef7e116e5145df67615c5855e38ac1168b8eba714ac33a */
mlc_status m2c_f20635(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20636 */
/* @m2c source_sha256:8393d4fa8d0524cd081ab47b7e3bc2dc6a496152eb9174057e989247bd33319c */
mlc_status m2c_f20636(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20637 */
/* @m2c source_sha256:4ab3d280ef5b1b216e756601b0f1ff7809274aa17876d44ddb9663024fb6c59b */
mlc_status m2c_f20637(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20638 */
/* @m2c source_sha256:2d9f0b9eb4b9680261320e3c9be660be96b0f29f705099148178fbbc6ee85c22 */
mlc_status m2c_f20638(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20639 */
/* @m2c source_sha256:558a3c36c3b127e3fce63939767c64ced69c0657e251b617ffb53642c4bb6ea4 */
mlc_status m2c_f20639(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20640 */
/* @m2c source_sha256:9f70fc66c88e59d05f5b7f1898a4ba42b79ea56cde17c19c0939d5bfb3e3c2fb */
mlc_status m2c_f20640(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20641 */
/* @m2c source_sha256:b84db6333f533208a3573925b34a1792501c4a643ff4970c7dd46e00408e47ec */
mlc_status m2c_f20641(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20642 */
/* @m2c source_sha256:e05e1ea9d9be6b52d285302230ec67b9ee85affcd77a9b93ce7b44f926ade966 */
mlc_status m2c_f20642(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f20643 */
/* @m2c source_sha256:4ae272fcb0748f3a85c89e5f153a7ead7dbef92709299313559e8690fcb220bb */
mlc_status m2c_f20643(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}


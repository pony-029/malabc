/* b00010 —— 由 m2c 生成，勿手改 */
#include "b00010.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4128 */
/* @m2c source_sha256:ab49247becd086c259ce963d0319be25529c3136b729961336f4b6b045435089 */
mlc_status m2c_f4128(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4129 */
/* @m2c source_sha256:89375b848526862172c27a7b6e3cc44b9192006c8ae7b3894caab2481af3b193 */
mlc_status m2c_f4129(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4130 */
/* @m2c source_sha256:5c539339f832c284d58edc1156d3cee028fa0d6775c0ac2b072cb59aa4ddef63 */
mlc_status m2c_f4130(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4131 */
/* @m2c source_sha256:29ea31719b4a3ef8baabefe7ca01eca1a7ae2a46911b8a0a5eb36c2b5b78bf56 */
mlc_status m2c_f4131(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4132 */
/* @m2c source_sha256:31a177f8ef2935c339ba640142d103388ed552e078334c8535bafba28c72fcb8 */
mlc_status m2c_f4132(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4133 */
/* @m2c source_sha256:632670006df394f1678d582402a886968c05662481c364b334704d7de3d34730 */
mlc_status m2c_f4133(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4134 */
/* @m2c source_sha256:800aae2d926779403704c3f909cb20778df43b2ce03be15a2a08a93b623de507 */
mlc_status m2c_f4134(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4135 */
/* @m2c source_sha256:611550d5721745a0ac0462c6350b0b8a298abe1f501ba82659b6bb34733e98db */
mlc_status m2c_f4135(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4136 */
/* @m2c source_sha256:67390513f540da9ce7c8f24fd32c0455a769faf0f45ef09f782d6e202a2c85b9 */
mlc_status m2c_f4136(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4137 */
/* @m2c source_sha256:430b854ac8983b5a33b91821b3a34f6b3b1d2d4bb75efd1137cade143f378e09 */
mlc_status m2c_f4137(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4138 */
/* @m2c source_sha256:c9d552db9693167c2d3989863f7ba0ab2edd5893cedb36b07f0c17f8109aa4e6 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4138(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4139 */
/* @m2c source_sha256:58de31a9ce15f7d73d8b06e97b36487a251beca212c824816c8a154e2003034c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4139(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4140 */
/* @m2c source_sha256:ccc6c76b99ff6b440a3ec2e247188aeb7f947f9cd0a1ecf56e2b41675afb4449 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4140(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4141 */
/* @m2c source_sha256:865e1a6d3e1e86a2c65f921746017e2a0e2de7564a1638c0351d6167208d68db */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4141(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4142 */
/* @m2c source_sha256:09f5788bb3cbe5a8ea29166a296944f7100b3fdc0df663790ac0d46ae934ee93 */
mlc_status m2c_f4142(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4143 */
/* @m2c source_sha256:6e9880f17edb6a90f2c96817ca18352303f01b9af1d61be62967678f1a500e39 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4143(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4144 */
/* @m2c source_sha256:aabef9e4f4c0b3776481e69aa1306b32004731342fd0633fec1f3ea2f2bcd855 */
mlc_status m2c_f4144(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4145 */
/* @m2c source_sha256:b99a8e65335c9c44119e98519462c4a2cbf4ba1f4615d0f94920e5b68a1acf5d */
mlc_status m2c_f4145(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4146 */
/* @m2c source_sha256:e8b9f254cff82f302728dabe68b51a9ccde3268099e74f73b730bdc386fa4519 */
mlc_status m2c_f4146(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4147 */
/* @m2c source_sha256:5c42b2c546be60f3c5564e42d2c06212604662a83508b7646bd64b66d47afd8e */
mlc_status m2c_f4147(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4148 */
/* @m2c source_sha256:c045fab357b1276d4b9793f58cfcb39ff9cc47c85fe1cc5317ae6d3b685df794 */
mlc_status m2c_f4148(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4149 */
/* @m2c source_sha256:140e867a5b7a6badc65439ad9be1bfd9ec14a06a82be0be4b692f5eef1152a7d */
mlc_status m2c_f4149(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4150 */
/* @m2c source_sha256:43338c59657675100255ab347871d1c051544e048a165ad527ef5c0ddf89b277 */
mlc_status m2c_f4150(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4151 */
/* @m2c source_sha256:fcf459ad049e1750c6c7c9f172e47d356bb82b235245bfaa02e5a94db0717d24 */
mlc_status m2c_f4151(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4152 */
/* @m2c source_sha256:ede3c4fea04a23d0540db2eeb8bef23ef753507ec6ed83f5de8a6588d9923ae3 */
mlc_status m2c_f4152(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4153 */
/* @m2c source_sha256:6652d8729243299211a5c213fd5a04ec1251bdc7491f740a2d4fb1842e42e644 */
mlc_status m2c_f4153(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4154 */
/* @m2c source_sha256:d29fc983a27a4bbe5ac1ce7853ad23a45851efb58205310a611407cc5a91a38a */
mlc_status m2c_f4154(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4155 */
/* @m2c source_sha256:5f6460278891416a90ec33acf13f149eab9e1f4e9f6ec17a482fcb751c3f6167 */
mlc_status m2c_f4155(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4156 */
/* @m2c source_sha256:75677ebf312a652fcf40a571992b17e4f0ae2f45984459f8c97a136a78dd8fde */
mlc_status m2c_f4156(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4157 */
/* @m2c source_sha256:f33f54d10aabb978519a9d433cb27460092ce565c7c878995df31c9aa2423532 */
mlc_status m2c_f4157(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4160 */
/* @m2c source_sha256:d213a0169000c6a29d826d76f5c8168658ebf88285c0c9fd415a154b88bfe810 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4160(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4161 */
/* @m2c source_sha256:943917cd0fe5744dea988faa23aaed5ef3ea2dc8959cbf2190029aa9b24059bc */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4161(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k5.data)[0] = 5;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4162 */
/* @m2c source_sha256:d6dd2498b1adfc7b0e4ae12f7db81d5493b649e5961f40c4ff73eadcf2ad8eb8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4162(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4163 */
/* @m2c source_sha256:399a695a7ff30391e5c7b819a2c8eaca625bb89bd93e1918fe208b5d41cfac48 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4163(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4164 */
/* @m2c source_sha256:cd41b480c15fa5bec29d535dab4a5fafc2db201ec30d656cd0b05698bab1c2b9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4164(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4165 */
/* @m2c source_sha256:2d678ec243e8cb06fdc616bde2735d2af5844e3397703f78c8ae705b806374c0 */
mlc_status m2c_f4165(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4166 */
/* @m2c source_sha256:28a0623598d2dce310ec5e0635a25c7b5310cdd2f3bd8c3962a1eb7eeb2de0ff */
mlc_status m2c_f4166(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4167 */
/* @m2c source_sha256:869686db7315dce3fd89dd0228cad3da0a898b9b871b00324b831af2421e15d7 */
mlc_status m2c_f4167(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4168 */
/* @m2c source_sha256:4b065eb772c9839f5e19f0b956ca30d86f3a75305624db6acf26a8948200f428 */
mlc_status m2c_f4168(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4169 */
/* @m2c source_sha256:36978e977f70623c9f3cab0f5d9c84a415373e86925e73b517ef68265b1bf1f2 */
mlc_status m2c_f4169(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4170 */
/* @m2c source_sha256:df95b7be2531cac5e7aa72b9722cebe9566da19662d02e1f49bfaaa7cb72d380 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4170(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4171 */
/* @m2c source_sha256:eb4e69475753d14f2d9a72f61678f90a5d78a913a6b0a08e2db0f66fb974cc16 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4171(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4172 */
/* @m2c source_sha256:bc641f4f2884bfa08de73a63d26f0f0d5bbbd9ffa8279da81007df3760a56e31 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4172(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4173 */
/* @m2c source_sha256:68f70a5fe8b11c970049b983b54c98f10924fcb74c2f435576c1c055771b50db */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4173(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4174 */
/* @m2c source_sha256:839de9a1b432f0ab1a448b9d9c3a19985b4e888d9d854f1d6d17b0c02e001f29 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4174(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4175 */
/* @m2c source_sha256:2f7b013436dcf0f9060c8d655b2226149b2f24e77abbc4287ada7e4ee40ee289 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4175(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4176 */
/* @m2c source_sha256:0a00b4866cc5c4c0d45c88bf376a34ba172dcf68785fecf2f72f32e0a09a72ea */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4176(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4177 */
/* @m2c source_sha256:3c6440837defe240d077f0f2eb513efb1f8a70d9eabec2604f7f8f1b53cc24ea */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4177(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4178 */
/* @m2c source_sha256:6d93ccce83875607a0e5563dc25b9ea6a653acc0e7ddbef13c21b573f29596a3 */
mlc_status m2c_f4178(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4179 */
/* @m2c source_sha256:f723b7bd9368b72836826527419fce00df5eb25212f30e821bdaa433086b5b04 */
mlc_status m2c_f4179(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4180 */
/* @m2c source_sha256:1cfe2821cf78850a343a491ff5bbf989b2910fd020a7274c8adaf23c66d4a110 */
mlc_status m2c_f4180(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4181 */
/* @m2c source_sha256:b944d6920268016deccf71b6989a4be634835de1e5d6d04b25d1942d39c05a1f */
mlc_status m2c_f4181(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4182 */
/* @m2c source_sha256:8488e30ed2bfdd6f1a153dc69dffb3e742df998af5bda8d95545c9734d064ef8 */
mlc_status m2c_f4182(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4183 */
/* @m2c source_sha256:1a902e14224c77e2759ef837f7506765dd231fee96866948e989d6ea87b11d96 */
mlc_status m2c_f4183(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4184 */
/* @m2c source_sha256:efb88107e8762a57ae8bd3f6fb827410d31ca489540cbbdfed54c605d2075e65 */
mlc_status m2c_f4184(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4185 */
/* @m2c source_sha256:78ddbfb84416503fd0b818803424a1b6419819e99c6fe9ee5f30dfcf3016eb94 */
mlc_status m2c_f4185(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4186 */
/* @m2c source_sha256:bfb5faa17f82261d70fe17a4f76b379bb9934a4313327bc915bf9b0a95117b6d */
mlc_status m2c_f4186(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4187 */
/* @m2c source_sha256:60fe5a49f06b59b59a6353c8d60396b2df4734a9ca60f1a920bd72c4ad5918fa */
mlc_status m2c_f4187(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4188 */
/* @m2c source_sha256:de02ea9d6ea8953a945925ed5eab11db616daa8c23b475abd299d39b6ba42408 */
mlc_status m2c_f4188(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4189 */
/* @m2c source_sha256:503c26158e41bcd340dc0563ed8be6113297a3f1b1fe8a80b3409dcc6aa23586 */
mlc_status m2c_f4189(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4190 */
/* @m2c source_sha256:e1cb0c058002fe5c05a19f91c7b90fdce17a9cf6f5968f741645ef091734f8cf */
mlc_status m2c_f4190(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4191 */
/* @m2c source_sha256:d793947554c1218f17e9effa19f3be479dc4f22d6f6a402e052b50c2e6987570 */
mlc_status m2c_f4191(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4192 */
/* @m2c source_sha256:be59e98f2c44caac57ffecb77e5961ccbda2234ee906f0cc93213b9bdcbb492c */
mlc_status m2c_f4192(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4193 */
/* @m2c source_sha256:f4ec5c2db4bb27a9658ec96d54225593a7d78152f097c972b31a4dfa59ebf95b */
mlc_status m2c_f4193(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4194 */
/* @m2c source_sha256:17689dd4215287061ea822d65d828d3255bdd9404970e9e27c375ba7ae3e5d28 */
mlc_status m2c_f4194(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4195 */
/* @m2c source_sha256:50dc0f2305c551825a5571d7fa4ef142fca2a754421930fbeaecaca8d6de185a */
mlc_status m2c_f4195(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4196 */
/* @m2c source_sha256:a4aa37797c753cbc24b55b839409b9dadf841d5f41ac420e77c64d7d6c6a4aee */
mlc_status m2c_f4196(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4197 */
/* @m2c source_sha256:db27b421a0c780b528e3dc3ebe2218efca6c199f85cfca684be486ccc714eb11 */
mlc_status m2c_f4197(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4198 */
/* @m2c source_sha256:2f56cb58c7e98cdbd3cc1712979f0a64eeb8aca2f6e062c4101cdb87c43355ef */
mlc_status m2c_f4198(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4199 */
/* @m2c source_sha256:90b186d685e762dbacdcb3fc9c38888d21d0733410d919b46a3b312842c92fd8 */
mlc_status m2c_f4199(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4200 */
/* @m2c source_sha256:c8b1077a163480e7ed03a3458087127ed66ec4a077fd2319030f5e87c365b971 */
mlc_status m2c_f4200(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4201 */
/* @m2c source_sha256:201169a9f56e2e0d376ec66014758681ab3c9d7584cec04d46fd1fc3a360a197 */
mlc_status m2c_f4201(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4202 */
/* @m2c source_sha256:2962b6241cd056322b955819bf780ed27d97075cfe04058472c3af48031910b7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4202(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4203 */
/* @m2c source_sha256:a66aee738ea5b5288b97d991dc167ffad780a698bb8286eaaf80a1c5f6c171c0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4203(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4204 */
/* @m2c source_sha256:7236823f1fe959090d7bdc585e276d7e5356824313656695110099ef094934a5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4204(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4205 */
/* @m2c source_sha256:f0a6107aba28e0cdf90c9586c7683a91d40980da9f4b12f54aad1cc3039962ac */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4205(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4206 */
/* @m2c source_sha256:d12743b158c63d9464a29b0f885e1f5c728571c565348bcc4a88262150451df0 */
mlc_status m2c_f4206(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4207 */
/* @m2c source_sha256:a2777f91bdc0a3111fe8fd360d19c0642f063c059e1583d34fc154f2fae9b326 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4207(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4208 */
/* @m2c source_sha256:7402250d17d19a29182d6391ca7795a01d80bbd193d9b18e633ce33a07d02441 */
mlc_status m2c_f4208(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4209 */
/* @m2c source_sha256:701afe91e23243cbb089c1fa99b6e88d80cf1284cfb404c22bc0691e5b0b6632 */
mlc_status m2c_f4209(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4210 */
/* @m2c source_sha256:1adce4173c5a389b44b9143dc7322e6298b5c0cc99bb9796f715d46b138d4359 */
mlc_status m2c_f4210(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4211 */
/* @m2c source_sha256:f2be761611d2f2efd1565006faae05cd51a47db7f0f6195cac0a309660cc25e3 */
mlc_status m2c_f4211(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4212 */
/* @m2c source_sha256:2100acf9ea9f7b17ef04c5c28a854a81c73a52f20ef16efbcba0395a25834775 */
mlc_status m2c_f4212(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4213 */
/* @m2c source_sha256:8f00addc522e4ae211d77d042e822ed01000f5b9640ed09e3846b92200485581 */
mlc_status m2c_f4213(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4214 */
/* @m2c source_sha256:860441a26feea7dbbbf4b4c10244dca549700e154dcb7e33a884c7c494b773da */
mlc_status m2c_f4214(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4215 */
/* @m2c source_sha256:05e1bf3ee60ddf71bf7f9b9f651a4f04b62a3c9b5c8a0ec166dae81fcefcb5fb */
mlc_status m2c_f4215(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4216 */
/* @m2c source_sha256:8e8addd2a0d28909624195c8e5b86f7a3cacf466250311625ba47e890d2545bc */
mlc_status m2c_f4216(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4217 */
/* @m2c source_sha256:61db23c27d75b5ee06d9c6a9eeb72615bef1f9f33517f3a063885373e64e90ef */
mlc_status m2c_f4217(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4218 */
/* @m2c source_sha256:1aeb03ece63016a2e2fb6ae9540a3062440f789be0aeed7b40f9bcaf800ce0c1 */
mlc_status m2c_f4218(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4219 */
/* @m2c source_sha256:1df0083684df72a13edcd28f17215aec50db41da0f61bb08696ea4d43c633377 */
mlc_status m2c_f4219(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4220 */
/* @m2c source_sha256:2be7fa09a0aa2997614f330181d9eb1046813bdb9e5b920b6ee65ec61d4ac1a9 */
mlc_status m2c_f4220(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4221 */
/* @m2c source_sha256:5e01456270e946a50701b02561fdd41641d2bd66d8ca8ef420440f7768be8726 */
mlc_status m2c_f4221(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4224 */
/* @m2c source_sha256:69c61758eda5e2a318e9b9d8946cf6401688ad0a482b1537d02b0b5059463352 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4224(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4225 */
/* @m2c source_sha256:dec626469707da3e45ea938ce6f64c6bbf6c85a026c433ab8908b21c5f65ad8a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4225(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4226 */
/* @m2c source_sha256:33f337b14a3995ef7e8b2f01054b3fa9aa21a0d02e9a62a8d914be831be2099f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4226(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4227 */
/* @m2c source_sha256:7d732eb93e3abd24e098269802314260e8e43d834adae8297ac94383fbb81eca */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4227(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4228 */
/* @m2c source_sha256:b3bd6bf5d26211d40149c55e9c4f71cf548ee205d296f6fe05102e1cfc6ba007 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4228(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4229 */
/* @m2c source_sha256:a740cb78e43c958ca8f9a449b0124d664a6559393fb505479a37d38b751d61ea */
mlc_status m2c_f4229(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4230 */
/* @m2c source_sha256:2b411f9254c4c569fb67f929c92ac914ee870f41402aa7d65fe71af0aa3bf09e */
mlc_status m2c_f4230(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4231 */
/* @m2c source_sha256:0e87757dbf9d8b1cfb5928d540fcb739c002963b1c4099cec10fff63994f04cc */
mlc_status m2c_f4231(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4232 */
/* @m2c source_sha256:8825453730e82c2fb3e2f3dd176780a568056b7b2dd5991edd59afe7b820bf86 */
mlc_status m2c_f4232(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4233 */
/* @m2c source_sha256:60ca3e64d9253b59759aa4856ed292d12423b85c64717a2fe5e8f2b614c386f4 */
mlc_status m2c_f4233(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4234 */
/* @m2c source_sha256:cbb79931dda9d20472c97aef9e710d782e319f4f88d3247b3cf552ce550622ca */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4234(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4235 */
/* @m2c source_sha256:ae0f23c03335ee3988feb1f879be3bdfac225483b7d836cc551bc871a315c99e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4235(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4236 */
/* @m2c source_sha256:297e1d77bf4ea4985cfd05a2dd26a1fe9ca1c496118e363092a268fd62059d75 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4236(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4237 */
/* @m2c source_sha256:d3d0c1693356846ebd5725e1488f99d238f6d543d6ec841bb2c6761e094f7fdf */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4237(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4238 */
/* @m2c source_sha256:cf39b8e09db936407614563d131283529eff07180532cb2527bc0a6ff7791aba */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4238(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4239 */
/* @m2c source_sha256:23aa60cbfda96b1ab5315b77823b7b542b97b074e16f02a360ae1ed7a4f34634 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4239(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4240 */
/* @m2c source_sha256:2986870d302635b84f024130c4d73214802264db662cfecaac715c7dec5f4939 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4240(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4241 */
/* @m2c source_sha256:d7ac63416d0da16ffe258168b143baeb911bd4a6a9b54ab14f15d5093aeda33f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4241(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4242 */
/* @m2c source_sha256:f13cc91f2f9bfe03617b2111465a123325d8a8fb9920ed61cc2fd6059353bc73 */
mlc_status m2c_f4242(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4243 */
/* @m2c source_sha256:47e61cd13fb2937e05e04983afc37d83bbca8e40c863f83f2179a7f8ecab0be7 */
mlc_status m2c_f4243(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4244 */
/* @m2c source_sha256:37b391af327263c6badde69ac2c534a3369d2457650fb3c5a7bbeb40578ca954 */
mlc_status m2c_f4244(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4245 */
/* @m2c source_sha256:67ed866b34b6a1788c06e2a2c03542a523bfd94334510c5996d9fb7f58be89a5 */
mlc_status m2c_f4245(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4246 */
/* @m2c source_sha256:ed36fdf264b35088727d7954d1146cff7386ef4f3d81afc783f7ebfea53f0fea */
mlc_status m2c_f4246(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4247 */
/* @m2c source_sha256:5b2afe55779a4cad4189615804191cf8629fc40618df0675903367a2857082f2 */
mlc_status m2c_f4247(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4248 */
/* @m2c source_sha256:f932a8b0cf66c172ff9dcdfb6c2163bf8dc5f0c707ba32e9f87af6a78d386b5a */
mlc_status m2c_f4248(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4249 */
/* @m2c source_sha256:cdce79b78ecda9dcec4a26cda13dafe25adf96cc33777646d360977a5b0f5f90 */
mlc_status m2c_f4249(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4250 */
/* @m2c source_sha256:63d70133833c04b7f0de65b38b0b6d2e7a3ffee0ec190f97438fe2174f9e2206 */
mlc_status m2c_f4250(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4251 */
/* @m2c source_sha256:d125683cb1007cd7cd71b05f93c991e48c38a35f195bc965abd38dac18016d96 */
mlc_status m2c_f4251(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4252 */
/* @m2c source_sha256:d7e3fb716b4becb4faa8c28474413edab4a35bfa170e7abd8fdb92b17829751c */
mlc_status m2c_f4252(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4253 */
/* @m2c source_sha256:2a421ac597c91376334face1e39c52f2c1660820d608bc063d965505d0c1ad2b */
mlc_status m2c_f4253(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4254 */
/* @m2c source_sha256:f9f67abd01e1b15d2a16f372fa20624bcb2ffc395407e0532b8ea4aac8396ba6 */
mlc_status m2c_f4254(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4255 */
/* @m2c source_sha256:2e44f78058011d591111f3c7af5f63bb2ffc63f654211e657ceb006dac47d6a2 */
mlc_status m2c_f4255(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4256 */
/* @m2c source_sha256:4ea80fc3d1c417310eefdf59a06fc18ec78c5b120438fb0881ccb5cf396e6f5c */
mlc_status m2c_f4256(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4257 */
/* @m2c source_sha256:c6293acda4ea49dbe04cc7fa6c722e4a1b29f7867e21fa18b9d35758238c3989 */
mlc_status m2c_f4257(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4258 */
/* @m2c source_sha256:e4429c4467406b9111fcf11588351eeff8313235eee93759d981be121a830b82 */
mlc_status m2c_f4258(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4259 */
/* @m2c source_sha256:4d89b11e1e212f5d972b176e47f6f8a397ef646ef5e3965af05115f5439d2e77 */
mlc_status m2c_f4259(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4260 */
/* @m2c source_sha256:82697dc0e9d286c7e7bb0b5b2e33c0ad2d5716f1f135390a816cf749dd93d58f */
mlc_status m2c_f4260(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4261 */
/* @m2c source_sha256:c5a9fbbec37d19fce71ecf22da9a83d5eb637251e1d56282b40bf37aec993b7a */
mlc_status m2c_f4261(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4262 */
/* @m2c source_sha256:c56d3daef7dd29bc1d2d55dcdd2243ab773c03b067d029df32150ba660cb4455 */
mlc_status m2c_f4262(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4263 */
/* @m2c source_sha256:2ec79711b6c3be904a104d3d6e71e3648dfe7a4ece8cf982e23e8187fe97b0e9 */
mlc_status m2c_f4263(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4264 */
/* @m2c source_sha256:fbdc2f173586bb631aa6cc4c53f4f0fef77303b8fd9018cc611a731a12024fa5 */
mlc_status m2c_f4264(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4265 */
/* @m2c source_sha256:3df96f6ed8b5026faad61ff90f076868a7fa1b5f921ca08ee8b65abb7b8806d4 */
mlc_status m2c_f4265(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4266 */
/* @m2c source_sha256:b51450969c69133a8a02c31ab289d659efffeef4d8f0d6b7e2e0792afd179613 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4266(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4267 */
/* @m2c source_sha256:fc75648a9b0d4a52ae9cac845411cc00bc3a6c5d4dce579b150e566ab3edf1cd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4267(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4268 */
/* @m2c source_sha256:6eae1d9a11b60a112f80ac65437c4b226a29596c936811c9e88f989186d92993 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4268(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4269 */
/* @m2c source_sha256:986bdae5605e9d3a9a12c4a0f39765627d0a557cfcf69e3b58a7e94e2e97d481 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4269(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4270 */
/* @m2c source_sha256:8fdc23905ffd567fc91639d494fb1ddc8fc5e058063a15953c4a551c7bb73cbc */
mlc_status m2c_f4270(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4271 */
/* @m2c source_sha256:278c979d671cdc41f078a00c8fdfcc60c56909e1b5ca16be18937bd83bc58081 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4271(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4272 */
/* @m2c source_sha256:ae53f505926e6d146efa01e8b6836e2f05be1e4419a3fa9bb4ca600081e83d8c */
mlc_status m2c_f4272(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4273 */
/* @m2c source_sha256:ab394ed06b5bc06ed08d2b98b53fefa7f2042ec45520e56e08500e22c0cd7520 */
mlc_status m2c_f4273(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4274 */
/* @m2c source_sha256:1721ccf55718d1e447744b838a17b20d64a78538d2cfe4fa9b08ac8633b365a5 */
mlc_status m2c_f4274(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4275 */
/* @m2c source_sha256:e5b04ddb60b2d71499f008016b6808c796ecb94e14485c3b5feca5518040a71b */
mlc_status m2c_f4275(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4276 */
/* @m2c source_sha256:4735bcb22bbd9cd41f1b8ea266554cd49960c234fd3eb5f77c54c0ecd7a99242 */
mlc_status m2c_f4276(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4277 */
/* @m2c source_sha256:153ab92d3e786d1c01ad3ccf841f159df069d990ba94e5c592755ff25745f26f */
mlc_status m2c_f4277(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4278 */
/* @m2c source_sha256:7a4a7f1bdefcd4da05560b546aa347802d9ef60c2be93110baa8c3598551cd6d */
mlc_status m2c_f4278(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4279 */
/* @m2c source_sha256:15e3d97682d49938e16c01edf9de911fca7e526a0a942e60bb276cef1303f03a */
mlc_status m2c_f4279(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4280 */
/* @m2c source_sha256:7d22fecd2b24f205b816627e4344b786f90b1747a89999a4c70452d309af861c */
mlc_status m2c_f4280(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4281 */
/* @m2c source_sha256:02b6c1b3d8ce81a9b155516532dd376a1c0a604898120c9db3b00a61e586f9ee */
mlc_status m2c_f4281(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4282 */
/* @m2c source_sha256:8af228b1fc3488803fa32732fa369e560f1092e62a7a317ff433a0eacd6960e9 */
mlc_status m2c_f4282(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4283 */
/* @m2c source_sha256:663c9dac54800114d944ac438bff2e25d98302b63d73bef5efa320f6c804fa46 */
mlc_status m2c_f4283(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4284 */
/* @m2c source_sha256:9c02a16f42d6c50403be4313aef699f1a6cafcdffbea37f66f6f31e9c1558a5a */
mlc_status m2c_f4284(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4285 */
/* @m2c source_sha256:b4c39c8087349f8f4b01cb153d621fa7999e24c88608dc0e0565078d42c86c38 */
mlc_status m2c_f4285(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4288 */
/* @m2c source_sha256:c566655936cd58979a339bed1c490c64efb8128242cf2246addee04b19f01070 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4288(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4289 */
/* @m2c source_sha256:d2a8d688b76b94140fb9153af6f532da8a7464bce0408ee27819e6721dfbc942 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4289(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4290 */
/* @m2c source_sha256:0f16b3ec69f462882f5582de3309655ce762f8df8b17fa35c7a253a3fd24c35e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4290(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4291 */
/* @m2c source_sha256:56b217efed9807e369bd4098757f463daf39ea7bfa0497706477a2e2d9b4196f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4291(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 3;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4292 */
/* @m2c source_sha256:73a5367921ca2c2bfbd5340c6097a1f85dd3aeaca0f62119debd46dcf870ca23 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4292(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4293 */
/* @m2c source_sha256:2791a3e0117e50c208e1d119af26db5768f8839dddae92bae4d9c7d96b1e8f27 */
mlc_status m2c_f4293(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4294 */
/* @m2c source_sha256:2b2c15c1304c3caebc4f80aa3c59f258d4c112e581386c60b2ced5ead501360b */
mlc_status m2c_f4294(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4295 */
/* @m2c source_sha256:8d74e795925906cb152dfdf22e372a9d1e245a234d2d0cfb989843eb600553a2 */
mlc_status m2c_f4295(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4296 */
/* @m2c source_sha256:9181d7371624818ea5d5152aecf4591c6d6bfa7e72928a08a3093c0e1dcab673 */
mlc_status m2c_f4296(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4297 */
/* @m2c source_sha256:abc5ff7c3b8b8c60fcc350ea435e633a670d21cae3026e8563722bcb76a8ecdc */
mlc_status m2c_f4297(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4298 */
/* @m2c source_sha256:5bfedc39eb98ce5574054ba46d841ee0839dfab145a8ad41611b9d1869fbc11e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4298(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4299 */
/* @m2c source_sha256:0ca3527bde00b4eeb9114f84928a36387f1ad3c5d9e06e2b0243dc12ced2d518 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4299(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4300 */
/* @m2c source_sha256:62826b136b59977ef6aebb7e256c3587644cd6f836509ca59b3088acb78832c1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4300(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4301 */
/* @m2c source_sha256:511c8d973cd36ac4fe4e99f48ed12ea9af0fe91881f0c14daae8a5c9e06c9c3b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4301(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4302 */
/* @m2c source_sha256:6b88eceda29fed145b3c3cf20adb5ae18c490f56dc37774d30c2fc7325ea044c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4302(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4303 */
/* @m2c source_sha256:25c66e949aedee6c4fc625349e4c43dc0ceb79ac951eee4515ea407f0e35bf60 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4303(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4304 */
/* @m2c source_sha256:7652817ebabbe37c3de262a0fb40621da560ced123a6d09b48072036632ed0fe */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4304(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4305 */
/* @m2c source_sha256:99fda21d220733ee81070efd48050b3c01d1408e15c9fa66cd357a26ecd4e14d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4305(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4306 */
/* @m2c source_sha256:b09a07c0fa2c0431917a0f4c07e7a771fe370708043877cbe5da6b8f6c316898 */
mlc_status m2c_f4306(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4307 */
/* @m2c source_sha256:3c9a488c5722d5bd0b1332adf1bd27281cd6d54f6a2f1d213698c245b781fdd0 */
mlc_status m2c_f4307(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4308 */
/* @m2c source_sha256:768daef64049bf20d7b4e7a729e1952176ba616e609fafcfa150ba4b04fe50b0 */
mlc_status m2c_f4308(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4309 */
/* @m2c source_sha256:60ed3f7c9773d7484a3cab9c2d4aed833441b823f7681d5ad0217046beb0882a */
mlc_status m2c_f4309(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4310 */
/* @m2c source_sha256:730a45f23b7b0e32a12e14acc6cec6d152b79901fff57e7703f3dd8b6d96ede8 */
mlc_status m2c_f4310(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4311 */
/* @m2c source_sha256:1f33e24f8ca05c523c96c3d52307c2f79968a9819748e3b147c46afad3015df7 */
mlc_status m2c_f4311(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4312 */
/* @m2c source_sha256:5b45c1dd1d0e9ea439d991f4c1d9bd93b2f81ef7e2cade9846d09224d4f6b41b */
mlc_status m2c_f4312(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4313 */
/* @m2c source_sha256:4693596f5016dc2a9605bea6508cfad93633bb44c6d9d75d67210d621d91005a */
mlc_status m2c_f4313(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4314 */
/* @m2c source_sha256:e2e8271247c02ecc37884e056d157f966683ccd8e0977a60b3069ebffd8b9c53 */
mlc_status m2c_f4314(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4315 */
/* @m2c source_sha256:fdce50627fa4094d244356083e992bf2b40906794bf8e022b13b201534858df4 */
mlc_status m2c_f4315(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4316 */
/* @m2c source_sha256:c4a0e97a9b3ace39399c38344879bf36c919211eeebf6846c890ae290656cd36 */
mlc_status m2c_f4316(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4317 */
/* @m2c source_sha256:a9ad1ffcfe5ef271be2f06c34f17a31439db6d2bf8ca0e287a7cc8dadd6a0f82 */
mlc_status m2c_f4317(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4318 */
/* @m2c source_sha256:137fe4e082d80c2071ef8d18c2cc987e80ff88bca7c4293e00fe0458577dae5c */
mlc_status m2c_f4318(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4319 */
/* @m2c source_sha256:3b36418b40f4220032bc23c3a63c1bcb1e62f489a2cbd18967c309119141e2d3 */
mlc_status m2c_f4319(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4320 */
/* @m2c source_sha256:55921aee854e0c4d6715e7d50ec7e5d15db1fe370a2a8b61c95f219d07dfbd03 */
mlc_status m2c_f4320(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4321 */
/* @m2c source_sha256:034e1e70be9fe2a0f5e8e445bfeccf7c33667879f4462aee413d924865c282df */
mlc_status m2c_f4321(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4322 */
/* @m2c source_sha256:b9a26273f36be82e0b651770bb18dff4c6efccf0179d1a166f863b35f3c233d6 */
mlc_status m2c_f4322(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4323 */
/* @m2c source_sha256:46a41ef286126cb95e7432b56d6cc58613ce600621c1bb6f526fac8b2353c6df */
mlc_status m2c_f4323(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4324 */
/* @m2c source_sha256:1841ea37448a49a62d907a89b6c8be8525782b0f2c41ac36c452ccac1bed0273 */
mlc_status m2c_f4324(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4325 */
/* @m2c source_sha256:62c3607bcf86de20fcab474ddcdbe7b83389e888c5457f9a6609e47f35b3ec94 */
mlc_status m2c_f4325(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4326 */
/* @m2c source_sha256:ae627daba435c4b9c4d444636aebf221644f8e7ae1a2b19088107ce29ae05450 */
mlc_status m2c_f4326(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4327 */
/* @m2c source_sha256:ed02e191f04cc518ab21785197dff9a3745bff116bc6d308900227426206a877 */
mlc_status m2c_f4327(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4328 */
/* @m2c source_sha256:ba669062952faeee68552d34e4dc50a92e01cd404952a603851023184ac8e427 */
mlc_status m2c_f4328(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4329 */
/* @m2c source_sha256:868d8865bd8a3bbd2a885a172efee2f74773e0d32b60a1eb3a8243e893fddef8 */
mlc_status m2c_f4329(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4330 */
/* @m2c source_sha256:af71d07cd077aa431986addbf01f5e1cd5aee8900d150264d8de8ffb3c4e7d26 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4330(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4331 */
/* @m2c source_sha256:ef08a0b0ba6f92b7094d1c0d33180562bdc4c094cc8c1a539bbd6f6fa9ac6151 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4331(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4332 */
/* @m2c source_sha256:c242f114d6e183a6fa24c11ee2e3edbf52649b023ed9e8b765d81c68919f53c4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4332(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4333 */
/* @m2c source_sha256:0c1885ffcb2c8a322c27668bb9a34314f8f81816d6ece1bc7416272ef0529dd8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4333(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4334 */
/* @m2c source_sha256:422666a5cafd2636fbb74cb3b9c6b592ca07a644844378535e11110f52106033 */
mlc_status m2c_f4334(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4335 */
/* @m2c source_sha256:543bbde284e5a0dd374d5a249527557cc4dc702d0a704d29e945a856728a0627 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4335(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4336 */
/* @m2c source_sha256:3a3a26dd83496c38ec1f37e30caaddeb047df823d549f173177dd7e87c36eb36 */
mlc_status m2c_f4336(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4337 */
/* @m2c source_sha256:50711e8e6caea251e5ed6b1ba0e95779c4c4c52301632cf00b38aa5b782bbe25 */
mlc_status m2c_f4337(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4338 */
/* @m2c source_sha256:ba233e6b9449d401ef11238d3b9e4ee3b7ac020bd00bda40c6bd00bb46ea1ad1 */
mlc_status m2c_f4338(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4339 */
/* @m2c source_sha256:bc2c0b09a673b313dad86002604ea525f93b3a6d429c21e1281d86b468445663 */
mlc_status m2c_f4339(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4340 */
/* @m2c source_sha256:f3be252ff906719cfbc5e15171fb1e22fb9d709124a76ea20030e75cab6d7483 */
mlc_status m2c_f4340(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4341 */
/* @m2c source_sha256:26d4d5ff19b2c3ef06a33351200eca69a2b88cc2c2ef37d21ac63afc789b30f1 */
mlc_status m2c_f4341(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4342 */
/* @m2c source_sha256:8ed0f98ae6c63aeae9d004584436c8bd57dab3ec7cc4e63ff28c746708b3af4c */
mlc_status m2c_f4342(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4343 */
/* @m2c source_sha256:198b68abde63748146a4eaf506bb422112882e40f5611aa221c5140272f5f634 */
mlc_status m2c_f4343(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4344 */
/* @m2c source_sha256:4ac13443b925556b507f5e3c6a0891bcb47875ee1102f0672e327f339201555b */
mlc_status m2c_f4344(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4345 */
/* @m2c source_sha256:85e7fa469ea183688a0e15fbcca02b3ad1329d2e6063c92ca2b98a79e6c3d1ad */
mlc_status m2c_f4345(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4346 */
/* @m2c source_sha256:1c0f58825683a89b0d4ce80432812eed26f4507e8ec48b896f345c0990612394 */
mlc_status m2c_f4346(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4347 */
/* @m2c source_sha256:0f3833372a3bbe7a2e3816cc594b17d65b2391f7ae48157b7d21cb546c35c5d7 */
mlc_status m2c_f4347(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4348 */
/* @m2c source_sha256:9adb6c4a765399cd05ff8ea2218693e6b8470963a54d4b5436248af7d11adf30 */
mlc_status m2c_f4348(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4349 */
/* @m2c source_sha256:bb08d069c25a5e2f7acd482555c7fe82693c7816dc39b39abb9a1dbeed9147b3 */
mlc_status m2c_f4349(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4352 */
/* @m2c source_sha256:e126bf425ec67284d54c602068fcfa355c6e26515614374e54d3c5e29268f1b6 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4352(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4353 */
/* @m2c source_sha256:74cade1629bbc1ed28631597571694776e039f30392dcd45d3e5d3dd1ab3b478 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4353(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 1;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 5;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4354 */
/* @m2c source_sha256:285307b91b2bb5bc6510ec6bef023c89efd2851107c4783f55b20b4102b52165 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4354(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4355 */
/* @m2c source_sha256:17174d5c3e8c8f23fc472c39ec4d42c2d72254b44c99d13b65b6545c632deed3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4355(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4356 */
/* @m2c source_sha256:a2015fbbde07bd4621effa4d04cb8d5e84b84fcb78d3ce3a022adbac82091fe0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4356(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4357 */
/* @m2c source_sha256:463201e46f6f6d3ce61ef190f3d0936f753642838eaaebe15482df60005f8201 */
mlc_status m2c_f4357(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4358 */
/* @m2c source_sha256:4cbde34715e766bff020bcc32660f89b54e16ff479ad4b95a870b7e2561824d7 */
mlc_status m2c_f4358(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4359 */
/* @m2c source_sha256:0deea0384eb9c29d9787e7db7bbb23cfe1148b0fa8d626d75f90d3c5e9de2e51 */
mlc_status m2c_f4359(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4360 */
/* @m2c source_sha256:6973451fdc892ee05a2662898f2a33134ec302e39bee69be14d6c1e74ef6ffe0 */
mlc_status m2c_f4360(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4361 */
/* @m2c source_sha256:b4a2253c60ef17c1dd77d648defe910ed68f501c459af80333f7fba6a72ec202 */
mlc_status m2c_f4361(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4362 */
/* @m2c source_sha256:46e41ab35d074634e48cfb0427dffa578a75afefce8c8786e35511a39b5fc6ac */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4362(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4363 */
/* @m2c source_sha256:3eebf82dc617ef6376773b25771479e71d6c133faf7c0ed8892a2d6abf230be5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4363(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4364 */
/* @m2c source_sha256:a4d4e229005afd8eddcf2c66ed596f22fa6f042a89b1e94537948be7f9cd6148 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4364(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4365 */
/* @m2c source_sha256:3e9fc56f0cf0b9b7d442229c108d1e70c5d3dcda67d7fc7fe3a9d31862717668 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4365(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4366 */
/* @m2c source_sha256:94059ef38f4b2aafbeb1e2986056e065e5389b5e70dfcfd6570a6558dedd17a8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4366(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4367 */
/* @m2c source_sha256:77be8204009d036e47166b8ede9fe8df7546e7550364ea6355c88441274e8cfb */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4367(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4368 */
/* @m2c source_sha256:ca111d4d927655cdf1436919339b4d9020beda676c1950ae2ebcba50daad9d02 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4368(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4369 */
/* @m2c source_sha256:0b9eb7e7e532881aa02bef3f39e14eb6a9b4f586554ceb84f38cc9a77f757d58 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4369(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4370 */
/* @m2c source_sha256:6b28b21d8b662aeb75392b54f6795f6d08be7ccb75a518702e56b7f0cfd64cfc */
mlc_status m2c_f4370(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4371 */
/* @m2c source_sha256:37a2828166aabd0a6e6f39bfc32ac5d8844fd11f9693accf02d8e2d89c83e5ca */
mlc_status m2c_f4371(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4372 */
/* @m2c source_sha256:0226d2ccdcb920e14d3b7009cc491e1398b8e0bc353c7f5d2c876f27a4f8363f */
mlc_status m2c_f4372(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4373 */
/* @m2c source_sha256:d6ebfebc382bdf422075277cc14f70c7e27de63e9cb998d0e77769efacbbe986 */
mlc_status m2c_f4373(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4374 */
/* @m2c source_sha256:19bfebacbaee1ac9149400260b88201e1a436096cd1ba36e3f600f23ea4abc4c */
mlc_status m2c_f4374(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4375 */
/* @m2c source_sha256:5f322a1e3c1d41a64433ce4dd8c273e4986e1f40a35bb5071fff0c71bbe8b96d */
mlc_status m2c_f4375(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4376 */
/* @m2c source_sha256:940efb0f5742f13378c463373c2132c245281bfad02bb0dec6afd5f0712734ce */
mlc_status m2c_f4376(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4377 */
/* @m2c source_sha256:af126b76484fc08fda9d7219c1767696ec562f08389d506efa3d0bd8dce127d3 */
mlc_status m2c_f4377(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4378 */
/* @m2c source_sha256:bc70fe8fb2ba73a59ff3a17647d419fa593ecd59c5edffa09adec28b303605eb */
mlc_status m2c_f4378(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4379 */
/* @m2c source_sha256:fab940f89b0435db6749a489c84c0a51af923c9e58375277f69452d44485863a */
mlc_status m2c_f4379(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4380 */
/* @m2c source_sha256:b1f5c25c72a9c588a9372aa5beaad26230d7a62cc1c937702a19e24f827aff0c */
mlc_status m2c_f4380(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4381 */
/* @m2c source_sha256:6db2ff56a8f6080273d256f13806f8b7dc7f9ccb221190b26dd77ca543ef0303 */
mlc_status m2c_f4381(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4382 */
/* @m2c source_sha256:2b9440980a69b90a499c148e76c51975ec292b71bce5662b849896091571ec35 */
mlc_status m2c_f4382(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4383 */
/* @m2c source_sha256:1bea0759c468ac65a4431db77c216d74954ee4197dc7dca896a16f60b26abac4 */
mlc_status m2c_f4383(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4384 */
/* @m2c source_sha256:1d02bbfb5e645c1a30288cbe3eb4de0791650a50a995e18a498cb8d838a3afd6 */
mlc_status m2c_f4384(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4385 */
/* @m2c source_sha256:d4bad8990097fb9aeebdb90b49ce1a9731a52332bce4d471649586a5e7449ce8 */
mlc_status m2c_f4385(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4386 */
/* @m2c source_sha256:b19f11dbf5beef7ca917f2f9c39413d3c83db6a739d523b013423fd1cfbb5586 */
mlc_status m2c_f4386(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4387 */
/* @m2c source_sha256:daa55a1d3401c9c66364346548b2b883c8ce33f676f5e5a44b589630da671661 */
mlc_status m2c_f4387(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4388 */
/* @m2c source_sha256:65812481add0a74942583d6681fdd24dcc8ade155e071cb2b8cc239b395903f5 */
mlc_status m2c_f4388(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4389 */
/* @m2c source_sha256:cc2857d5906f4361be475141890f4149664eb5cc10a0d072f3ced09044ee656c */
mlc_status m2c_f4389(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4390 */
/* @m2c source_sha256:ee86be13d8617d03c191ca9c06fd3bdd75e873a819890615272eae5f2816efb2 */
mlc_status m2c_f4390(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4391 */
/* @m2c source_sha256:0142b1ca13281b586a4bcec16dad585ec17a6ca77a1b9c0f62790ce00104e308 */
mlc_status m2c_f4391(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4392 */
/* @m2c source_sha256:a9791ce7d7b33707887b27b836f2fa51ce61a01de566542edce27e61074786eb */
mlc_status m2c_f4392(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4393 */
/* @m2c source_sha256:fd8c0775cebff83a2a2f88ae4b5fb396d2df740cdc1358d73a0b9dbbb68f1198 */
mlc_status m2c_f4393(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4394 */
/* @m2c source_sha256:77105aeebb55cc11323f46a2b637e92d599c4efc8be5610037dc9056c37b90d5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4394(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4395 */
/* @m2c source_sha256:76173a89ec488fef14d821985d06f00b56dde28de8ce8c3062edbc0efe499acc */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4395(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4396 */
/* @m2c source_sha256:33d054e2344832fc7edd4a0d4568ba5014f1903c8697e1ccb592fb1e66b1dcb0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4396(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4397 */
/* @m2c source_sha256:3acab5e6ad84ea39c7d27fde0a4c1badbc42a8efe82c511d3c873d199eb6b261 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4397(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4398 */
/* @m2c source_sha256:b0058e402d876619706ddaf0dd48bc2b26cf3a835e45fbd55ba0869c4d0b1ce4 */
mlc_status m2c_f4398(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4399 */
/* @m2c source_sha256:f5c9b3b941ebfc228b81d697eef4bb9d180b1993f3d0a487aa64f03bf2ffd6fd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4399(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4400 */
/* @m2c source_sha256:804f900832ca3ff4aef120268c72e943fba60bcf3dfde7e4e49fbc0dfbb70cc8 */
mlc_status m2c_f4400(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4401 */
/* @m2c source_sha256:b754a753ae9bf9a7d3b0def65ad4624888f27246bc0d6cac2f4dcb7e6acd840a */
mlc_status m2c_f4401(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4402 */
/* @m2c source_sha256:652de06b28e2003ae97f06698df70a3f59d781f413e96a56e6463c077d01d93a */
mlc_status m2c_f4402(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4403 */
/* @m2c source_sha256:7b70928cb89236b8c8c4e877ca2422a62818a9c3287777eabcde56b6b02f93ae */
mlc_status m2c_f4403(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4404 */
/* @m2c source_sha256:c26006012b445f698c383b782faf103f253f6673eb4434d7ba87ee89289404bf */
mlc_status m2c_f4404(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4405 */
/* @m2c source_sha256:f19cd1a4ae26f04efe9041381a7b738e388d8c11252583e137cc0ef2595a3947 */
mlc_status m2c_f4405(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4406 */
/* @m2c source_sha256:345d37c5913fb32c13e35184fe2a5c54020ba9a33f82326c3eacacaea4f52ea3 */
mlc_status m2c_f4406(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4407 */
/* @m2c source_sha256:7773d04ed01c6648840dc9594c129a24d5c5fd61f0ccb13a5558bfd32f1cf89a */
mlc_status m2c_f4407(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4408 */
/* @m2c source_sha256:941a4f56c0be2c3a98087346269c1fd488b905b06afd52e17106c3627b1f620c */
mlc_status m2c_f4408(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4409 */
/* @m2c source_sha256:4518ef02fff8adcb614518bf300bfc33eabcaee3c0a0eeb237d5cab5b1d5b716 */
mlc_status m2c_f4409(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4410 */
/* @m2c source_sha256:b67f9a4f725e80928dc817b9630aebd4f6df25ee63913c392d9c816a2852f7e4 */
mlc_status m2c_f4410(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4411 */
/* @m2c source_sha256:ecbb88d0e40b6b42de2ce4c69d5a683910ebcbdeb42ee2a257a63c07e6307b5d */
mlc_status m2c_f4411(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4412 */
/* @m2c source_sha256:9c580b6ef0d9742a89fd2eff8dee54b8cce7a9f43909acfa061654dceafceb91 */
mlc_status m2c_f4412(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4413 */
/* @m2c source_sha256:b7a6033f68a05780a0a294903b1f68cca1686623fd05301ba0830f8406f6bc9d */
mlc_status m2c_f4413(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4416 */
/* @m2c source_sha256:e7825ecb453664f1c6e94971fd4a993f0de8b395a1e44fe1de54ac0a4e0ea219 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4416(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4417 */
/* @m2c source_sha256:c11bacb9383a22ffa79d5cf1207fcc00db09539f8547d5c3bb1bbe534690c06a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4417(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k2.data)[0] = 1;
    /* @m2c src:5 */
    mlc_array m2c_k4;
    if (mlc_array_init(&m2c_k4, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k4.data)[0] = 2;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4418 */
/* @m2c source_sha256:98db741c7e7d5303fbe0602de4ee862a2ef1068ed39e1a8f0b2c0610aaf98ccf */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4418(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4419 */
/* @m2c source_sha256:d32c1e1f98ae019f41b4123a9c010309ca00d88e0a8095fd493651067ef652d7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4419(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 3;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4420 */
/* @m2c source_sha256:7ba42c6ece9fa7a85b0a7ee5355c9904a6e142f2b32814031795f7e2ccf832d0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4420(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4421 */
/* @m2c source_sha256:057d5135d0cadd792489dc10786f1a3597556a2a044ca9bef05ab140bcda6a5b */
mlc_status m2c_f4421(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4422 */
/* @m2c source_sha256:4850bd56837b7ef879730753bea2d31c199c115d7849b5e3e847249ecac1e0d6 */
mlc_status m2c_f4422(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4423 */
/* @m2c source_sha256:6ff9e33bc67028e9bd343b3b5ca8f33282ec351abf3d85de767cd9198444e4c0 */
mlc_status m2c_f4423(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4424 */
/* @m2c source_sha256:5aac73ef45065fd97324052cc42f665e3eb71fbcd2048950b6468bf888d55391 */
mlc_status m2c_f4424(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4425 */
/* @m2c source_sha256:53d3dcaf44e6bba00cb35307be56a2a58dd54afb04ce3a955ab50415cac96793 */
mlc_status m2c_f4425(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4426 */
/* @m2c source_sha256:3f1ca8a3f36291f2309f3bf6464f0c0e429bc89f850e4f99ce019ae5dfe0d094 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4426(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4427 */
/* @m2c source_sha256:495cd8bb688ecac158910f81ec8fddb41dd653ddfb88ad4b106ef728eaf47ea4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4427(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4428 */
/* @m2c source_sha256:be4bd4c70aac10602da380a564ba20679956f60a27580c9fce03d091ade0b451 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4428(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4429 */
/* @m2c source_sha256:61234cd92f3b7d5f077190ba45b867b130bc8cd990d68a780445124b6e4d792b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4429(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4430 */
/* @m2c source_sha256:097c1d9e9fbdb6c70a0a013ac6653f13c3d141d086f77553e72df41112800d9a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4430(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4431 */
/* @m2c source_sha256:67bd4670de00188e1d90fd0d6ebb1dc9f9da24276ead3056c4c74be23ba2d1ea */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4431(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4432 */
/* @m2c source_sha256:d80e01de7055dc2c9ea09197c8e80c05863fea62e32b28e33135eafada43b6b3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4432(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4433 */
/* @m2c source_sha256:4b9548a76738a4ae6f7ecf76bcdcf3009e8c41bd179e2275b2f0c8af1d652977 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4433(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4434 */
/* @m2c source_sha256:6cc0363aa7c70f6beced3ff39041e87564825bd80182b68b77c8a36c3830adec */
mlc_status m2c_f4434(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4435 */
/* @m2c source_sha256:bd57d5bc9618d8974f5b8171844b10264556259ac8790c923644402e0cea5534 */
mlc_status m2c_f4435(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4436 */
/* @m2c source_sha256:3218be6d6cd804e9bcb41cbbb573a7d0c7f1ae665735a397f0ff9857e137fd78 */
mlc_status m2c_f4436(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4437 */
/* @m2c source_sha256:7e26a7cbce5ab80053996a0a92e01d84f58f5d3470e698b48d3d87728e70a7c2 */
mlc_status m2c_f4437(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4438 */
/* @m2c source_sha256:f44e32bbb602de0e8d7859fd8e8f4f56698a981cc257354d87213e80d5633299 */
mlc_status m2c_f4438(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4439 */
/* @m2c source_sha256:16c3997f8ea711f562a3633f2f1b5c57e7ab4537e393a8c159a668deda92e13a */
mlc_status m2c_f4439(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4440 */
/* @m2c source_sha256:9d4d900bc4b9b2b9e7c4d5487323450e7b4a2e47553514d3eb19d1a37e081f83 */
mlc_status m2c_f4440(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4441 */
/* @m2c source_sha256:6726a51ff103076aac8d9eb70dcb36316a44abc70edf66bd5a87003e68924222 */
mlc_status m2c_f4441(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4442 */
/* @m2c source_sha256:ebd9e81d357d4337a2c25a7239af123a6ac607aed82b4adcc25a0bedf208dd22 */
mlc_status m2c_f4442(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4443 */
/* @m2c source_sha256:16c3790898312976f658e4a0ed7b45041d55159a4175ebfc9a2f9fc3b4da8f93 */
mlc_status m2c_f4443(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4444 */
/* @m2c source_sha256:a0ed0f14399af6ec7cebaf3c2ea169e8cb3c0ff480476ce108174ac29e7e3736 */
mlc_status m2c_f4444(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4445 */
/* @m2c source_sha256:f5464966c766493ea2e8756a5b2150cbdb0075a85ca736077f3c12f8a11c9167 */
mlc_status m2c_f4445(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4446 */
/* @m2c source_sha256:c9b901f80843cd829f638d1b39f660dd9c0006cd318be419a276c12dac6d0115 */
mlc_status m2c_f4446(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4447 */
/* @m2c source_sha256:231fca9d09468f45df43a32d2b458abdc945e2604ab6b997a4738ee769ae53b6 */
mlc_status m2c_f4447(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4448 */
/* @m2c source_sha256:3f43aa1ca1ffbe4f3f5b11eb212897aa6e5470b128dbcac28516ac9d54d87f14 */
mlc_status m2c_f4448(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4449 */
/* @m2c source_sha256:0a0bfaa4a8640b5c1ae0aee7a3201d8ffb7a99845626e3a9c7ecef2bd7d00de9 */
mlc_status m2c_f4449(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4450 */
/* @m2c source_sha256:5b64853c23e3428dec57a9d97e8a4b11c19750f521cda89cb057ef67ecd56e9f */
mlc_status m2c_f4450(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4451 */
/* @m2c source_sha256:0460b1d3d0e48e2305a9e4051fabd568c4b4da351ca0454b140d4e54756bf1bf */
mlc_status m2c_f4451(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4452 */
/* @m2c source_sha256:eba77c7e3e1c42e39521f55e3b8730c79af51b62f48cf76b6be17498a3f5d7eb */
mlc_status m2c_f4452(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4453 */
/* @m2c source_sha256:370d70bcb0132416801e1bd9c2529e9099d17aff23a30fd00e786b9839930401 */
mlc_status m2c_f4453(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4454 */
/* @m2c source_sha256:31f38701fe07344db8f005f9ca8ba809b0370320fd16219a8f1183501e9c3184 */
mlc_status m2c_f4454(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4455 */
/* @m2c source_sha256:3c06c868dbec20b2652cf1e21d9cff8429f18f7953c5b62ae34d3449eed2a23f */
mlc_status m2c_f4455(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4456 */
/* @m2c source_sha256:c1936976035090a3502bc9a5f36202b4bb866d1f49415781b0f21216c14140c5 */
mlc_status m2c_f4456(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4457 */
/* @m2c source_sha256:14156dc2fda849ecff568abd8d813f4368efd0b54540125c9508e4d237d62003 */
mlc_status m2c_f4457(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4458 */
/* @m2c source_sha256:af5dffc5e31ecb095d80456db1184f6940ce271808a2de70c9bdfe89732270e1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4458(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4459 */
/* @m2c source_sha256:c2bf96775d3a68d68f0a10d377024e7f9f5c00a9968dfd31a36904549cb8f922 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4459(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4460 */
/* @m2c source_sha256:8f4792716196a0558604da424ecd25be876e1ba3e5c6310b796360925f6caf12 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4460(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4461 */
/* @m2c source_sha256:3532c52de692e34710f1a409035c1178cb9a5051e2594a4504e20374e77a8cd4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4461(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4462 */
/* @m2c source_sha256:5fc40749027f276a80dce1aadcf78ed8438dcb139b50047dc0b22c908583ab9c */
mlc_status m2c_f4462(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4463 */
/* @m2c source_sha256:579fd0ef1dd5d5a21780a611aa7ff8fd1c4303b975e17cc057f0b64e44549af3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4463(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4464 */
/* @m2c source_sha256:3b5ac82e883943a6c8861f0767f3c1c634b2b91145929899179bf33ffea35ec9 */
mlc_status m2c_f4464(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4465 */
/* @m2c source_sha256:6f5cbe8b4fb0ae0e56679217be7d5bf4ed0ece6745cc6575b52c7d8b4054e752 */
mlc_status m2c_f4465(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4466 */
/* @m2c source_sha256:188d8cb40718f0654d2628ef033a7cec09685d9a8a17a9c9abdbcf097b750fb7 */
mlc_status m2c_f4466(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4467 */
/* @m2c source_sha256:9f4a1c284852dbf6a0bd06257dd13b2ac7d0e9540a743172a2270624e6550554 */
mlc_status m2c_f4467(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4468 */
/* @m2c source_sha256:b8eef6702f97fda7efb807022ddac35558d8da9e8c3ef338b268fe06c0532a27 */
mlc_status m2c_f4468(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4469 */
/* @m2c source_sha256:5274f3a88e07daa90c0d6b8cc178b67779755fdbcc73d6a1a37d5c0b79adc5e1 */
mlc_status m2c_f4469(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4470 */
/* @m2c source_sha256:b1d13f8fd7e78bc51e113b8d7a61044a83c9f0be6c137eb05bfb69128e7fc594 */
mlc_status m2c_f4470(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4471 */
/* @m2c source_sha256:85f74f5884477e2226f852b1aa709409697ffcb0412ac062bb9e3b304a777e9b */
mlc_status m2c_f4471(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4472 */
/* @m2c source_sha256:07524c89df06ca7b205ce660de0ca006ff815744e980e988ad3dc39745e85ca6 */
mlc_status m2c_f4472(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4473 */
/* @m2c source_sha256:a20dca5277d0d68a69b6aafcd10188bcd8b1c238c390f1e31b8e70ad45b16b22 */
mlc_status m2c_f4473(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4474 */
/* @m2c source_sha256:3cbd02ea4e37514b9e83a11caa556b899ec88bdec7b0ef82ce35e2f84cb7723d */
mlc_status m2c_f4474(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4475 */
/* @m2c source_sha256:ae1c51e81492f8f3ac14c8159834bbb50e7d6deceea451478bd20220bfcdc4da */
mlc_status m2c_f4475(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4476 */
/* @m2c source_sha256:8d2dede7632ec6837e86a38376e656a29088120c6ddb58ec4995a144d3d6dabb */
mlc_status m2c_f4476(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4477 */
/* @m2c source_sha256:0f31a14d5db0ad2cfe5ae3aaf64f7e28a599e08c3b586ba4b6a992e6781d54c8 */
mlc_status m2c_f4477(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4480 */
/* @m2c source_sha256:b1c38ddd452bf78dbd662717b50df76d881d5708e637b603a7a0aba302d7a0b9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4480(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4481 */
/* @m2c source_sha256:e824184e2150db768dd20ea0d51be931d19da5044191cb7ba188acc9a12208f9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4481(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4482 */
/* @m2c source_sha256:21040cddcdf28a3279df827dd78db704c079b8c63ae652213ce723de1b70e017 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4482(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4483 */
/* @m2c source_sha256:87c0793b5bc0cd7d57206d8231aa97817984d81e14d1e36c015ecbcc76a5b942 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4483(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4484 */
/* @m2c source_sha256:1fda0469324382f5887df2080d422a3c789ee89ec5d6ab5e1f8a78c09f4ed6a0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4484(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4485 */
/* @m2c source_sha256:2b7b1edd0a0a9b3b2cd15b40fb56fcb6af64ef2d173415d7a55ff3275ba77454 */
mlc_status m2c_f4485(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4486 */
/* @m2c source_sha256:775b90bf4e8d38f06ac8cf550e0f1af910bc798ddacdbb3b75a79c45ebe13516 */
mlc_status m2c_f4486(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4487 */
/* @m2c source_sha256:226f5db41ee19f2c34c1c304830392226106623c8613fb1c52f19f8a55960f05 */
mlc_status m2c_f4487(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4488 */
/* @m2c source_sha256:d1187ef1bdd275d770d6916cf0d08dc6b035a2a71c4e7cdbb914d6ad16f51a44 */
mlc_status m2c_f4488(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4489 */
/* @m2c source_sha256:de770f70ca96acc4fae853981406e466e27ebd706f1eef116b884be9d195f24b */
mlc_status m2c_f4489(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4490 */
/* @m2c source_sha256:0f18fa6e668bcad5c948e2318fb0742c59ce6c209ea658fc2f3d78958f88f377 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4490(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4491 */
/* @m2c source_sha256:d2d0e4b8cae006bddbdd431c8066e3023a4066e0e357186ed16fa46daebd5430 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4491(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4492 */
/* @m2c source_sha256:7a6393a14ab0434c0e14e09085802b0443b384daed150caea783f1ea771da045 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4492(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4493 */
/* @m2c source_sha256:ecee4c6239497f606b44e46ce80ebf2144b9ece2ee3ad75c4b4170ae5e54fc63 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4493(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4494 */
/* @m2c source_sha256:ef9d408afc176d4bb0811f49e503c423c31120b0c353668513c77dfd3d09c312 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4494(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4495 */
/* @m2c source_sha256:8b4944f2fe60de3205f7bc95f8e140a8f0ed31c92d07f3b0525196df48afeaa7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4495(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4496 */
/* @m2c source_sha256:b0b1ac17c01b8c5a3edd8d8aa0682f5542023b11018fb49efbbce7afc6e6e0a9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4496(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4497 */
/* @m2c source_sha256:4542fe21c903ed3d4189f11369802b9f17df5b4b0c43c3a93eb37813f9f49f6f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4497(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4498 */
/* @m2c source_sha256:5dfc32908e00dbd4e5044072e2500fe180b5229f6d91219004dd093ec94ec2f2 */
mlc_status m2c_f4498(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4499 */
/* @m2c source_sha256:b6cb7798629491b5e41ddc6b1c80ccec4a9ac0bf5cb0dfc61f05594c9cf08761 */
mlc_status m2c_f4499(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4500 */
/* @m2c source_sha256:a26439379dc44f461ba4fad5a19e23c33d9059a25e40408cf6735258490af051 */
mlc_status m2c_f4500(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4501 */
/* @m2c source_sha256:8d7e038063717dcb889007b7de7c60705774b727aa4556921c046b46bc69b23c */
mlc_status m2c_f4501(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4502 */
/* @m2c source_sha256:0676de4c52f01dadfc1b75104e9f151266ad1566638522b27b800c834cce5237 */
mlc_status m2c_f4502(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4503 */
/* @m2c source_sha256:3a62e2240c261ecc07bcd1e7085e9187b20a16fe61185d44faaad21556702026 */
mlc_status m2c_f4503(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4504 */
/* @m2c source_sha256:b6b5e784b92495a6094206f2c8dea2222b856efdb405014c83d4c295fc8ca11f */
mlc_status m2c_f4504(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4505 */
/* @m2c source_sha256:841829f488db59e303f5571f68f3d19c76b71979721d2fd2d94f9d6e35ac5a01 */
mlc_status m2c_f4505(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4506 */
/* @m2c source_sha256:b66b4ea384f65586c4147e3f7b74725ae3b0babe964dafd31e0fe3cb54d0c7f2 */
mlc_status m2c_f4506(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4507 */
/* @m2c source_sha256:79293c81183afe486771ff870fe7aae20dba3a17fee399cdd3044e1e5229b44d */
mlc_status m2c_f4507(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4508 */
/* @m2c source_sha256:e45251db67842ee5fba356eed9bec56a8857dc4cf036a4f67e3812f8e65dda9f */
mlc_status m2c_f4508(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4509 */
/* @m2c source_sha256:322289ca4b373148469e1d35cf9eec867a22947afa6164cea14020a445ecef1c */
mlc_status m2c_f4509(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4510 */
/* @m2c source_sha256:7c63bf7fa215f1b4bd694838adee72c474c46ad23c17334063b2a9fd0c866dc7 */
mlc_status m2c_f4510(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4511 */
/* @m2c source_sha256:ab930db5ecbea12a56dd4a7f15a631e43d1ce05cc49702f44246bc8bbbad8f9f */
mlc_status m2c_f4511(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4512 */
/* @m2c source_sha256:a9e2aad7e08b1459ed5d13143dd2f7cd3a91ed763aba161d6508d4bef82f301a */
mlc_status m2c_f4512(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4513 */
/* @m2c source_sha256:f6f063d836da5f348e5cbd9445c0b9d6e70d53d97cceccf0aca04c6b8c793239 */
mlc_status m2c_f4513(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4514 */
/* @m2c source_sha256:f00e45413cb07154d8b074aaacef5869069ecaa893ec0a55438bfa2e50a78336 */
mlc_status m2c_f4514(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4515 */
/* @m2c source_sha256:5beaffbd69235b9b2e3e7a3d1ca5c741992610c827117d97b66a2770eee9281c */
mlc_status m2c_f4515(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4516 */
/* @m2c source_sha256:b32f3e927cab07251195ecaaa37c60bfb5ded4c3448a9fd1f74f72dc2a42c4fd */
mlc_status m2c_f4516(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4517 */
/* @m2c source_sha256:c1a57fa84b53272c52fc01400d38ecd14cd8f34f62436820560f2281174c15cf */
mlc_status m2c_f4517(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4518 */
/* @m2c source_sha256:4ec2abfb86c7e79fd30d4cc264f444d631c74ee40fb5a83df6e6010b0d86175b */
mlc_status m2c_f4518(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4519 */
/* @m2c source_sha256:b8c05ed04b1f63d16ff209130f572617158297a51711b6af9bc40293b92afb96 */
mlc_status m2c_f4519(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4520 */
/* @m2c source_sha256:08eb6aa47bf3d1c9ed30db2739495661c7dbf5f49734d250c490f784da189277 */
mlc_status m2c_f4520(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4521 */
/* @m2c source_sha256:bbb50ebf288395789d12a63a80cfce814cf3b3272ed2730224aac40ecb250ace */
mlc_status m2c_f4521(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4522 */
/* @m2c source_sha256:9efb519d66845ceb3b3e98624169768c9f65c4c1c4f66a42b1da22d6d3294e85 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4522(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4523 */
/* @m2c source_sha256:c75497e1c6ecadc0119d1f999a2e31acdf4e1d7f6e0b27d07acb38f9f87111ab */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4523(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4524 */
/* @m2c source_sha256:eda97f082e8bda004e0d62b84d34c04e7d30f321e9f7ad282e68828a6547a49e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4524(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4525 */
/* @m2c source_sha256:243265925c6c0b6ca24f89eb504a9993bc30403aed6f15f5451d82ed7ab5f9c1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4525(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4526 */
/* @m2c source_sha256:8a17735ba434e29a9889c7da1bb1d0e681e60d010deaa40005d5d33499949228 */
mlc_status m2c_f4526(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4527 */
/* @m2c source_sha256:0eee4c4399a631cf439cb4280d5bdfe53f2238ab5c5f629819f8e565241deb86 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f4527(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4528 */
/* @m2c source_sha256:525096bfd65686ace16c9f1afea2a732d487c389e55c6033bd23bc13a7895036 */
mlc_status m2c_f4528(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4529 */
/* @m2c source_sha256:c65addb917f9e752d4669d69f58d2a2b19cdf05d1f99a4f452f886699e42eb02 */
mlc_status m2c_f4529(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4530 */
/* @m2c source_sha256:b51ce0f47c2f4c4b1c4a51373be40c920162bf66f98248445fc353911041eb4b */
mlc_status m2c_f4530(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4531 */
/* @m2c source_sha256:f32685a7bd15d96e76032179cdd67e01d8770d5d782ea3ea37c5f108f4ce111f */
mlc_status m2c_f4531(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4532 */
/* @m2c source_sha256:fee3fdc891e5c625c2dc42b43d68b3a403d17bb816a2148505b2e72d08954374 */
mlc_status m2c_f4532(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4533 */
/* @m2c source_sha256:a078f730a13563a8b513d96c271f55733313e73ecdf72fcb5989d2e00c0b0c4a */
mlc_status m2c_f4533(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4534 */
/* @m2c source_sha256:e6436d64833c302b81859236afb66702c81c77338747431eab2b4f04fb784072 */
mlc_status m2c_f4534(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4535 */
/* @m2c source_sha256:b79949581f9cf976db4a1413ce7094017019ecb9365999853b3dc66f0d7083ed */
mlc_status m2c_f4535(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4536 */
/* @m2c source_sha256:9e9a43cb5ecc1bae32b29a665beedf93e1b957c71a996d7a7a8e85c4998459ba */
mlc_status m2c_f4536(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4537 */
/* @m2c source_sha256:a2398445ffbad7a76fb2c2702e22205fa45ed83d8c7cd59fc28edaad5b95066c */
mlc_status m2c_f4537(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4538 */
/* @m2c source_sha256:50fc2f07561a5413e1b4398d7c78c2532b36993ce5c808e11fef4ea02892a2f0 */
mlc_status m2c_f4538(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f4539 */
/* @m2c source_sha256:91d34a9a7e1436d64f8ac9b327f31ad0f93aa00cd1e2af425644f52724579cc3 */
mlc_status m2c_f4539(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}


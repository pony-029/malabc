/* b00020 —— 由 m2c 生成，勿手改 */
#include "b00020.h"

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8258 */
/* @m2c source_sha256:2765610be5119b64f4f0ee9a5528ffff7b3e5a7b7bf42f0997618f667b9a2bf9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8258(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8259 */
/* @m2c source_sha256:3c903f842f27b93ce024460b9e428c50b30e2b2a976769ac9a650faa71482004 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8259(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 5;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8260 */
/* @m2c source_sha256:00cd94b6729019c0f90f4eb5ab5ba864494815d3ca4f687b7a03b649409563b9 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8260(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8261 */
/* @m2c source_sha256:80417006178b8ca5f1431a7440a23ae46fb73c719d4c08487c66014512817570 */
mlc_status m2c_f8261(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8262 */
/* @m2c source_sha256:65374b234990e395cd0e4499e54c765450b5ca4f3267c9e2394cf3c07c63443a */
mlc_status m2c_f8262(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8263 */
/* @m2c source_sha256:f5701940c167d598da34df2d06eec14bf85d03dcde528f15fde9b493082393a3 */
mlc_status m2c_f8263(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8264 */
/* @m2c source_sha256:3d7878454e63a11b3721ff0d74fb6c3da97e6008f07895564f29713a33eeae9d */
mlc_status m2c_f8264(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8265 */
/* @m2c source_sha256:75097dabdf96136cf05a2543d33fe710e893e5d1a6429f63a65a278c4ce6b5ea */
mlc_status m2c_f8265(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8266 */
/* @m2c source_sha256:ef75450032d3486dc7f4fb0bb2fa825b498562202b5c3a0f270dd9d64740645c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8266(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8267 */
/* @m2c source_sha256:6bc49f44e9944274ec935c566f4c50fbb683aa226b5a7b8fc26b7554ee1bd8cb */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8267(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8268 */
/* @m2c source_sha256:695c9925af03215a80d1a510431be023f302f9cab361cb2c31e7f0f93b848577 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8268(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8269 */
/* @m2c source_sha256:cfbce383c1d6df0ac2bff9f37ed09db44eb0429314b396927ff64de29ac58bb8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8269(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8270 */
/* @m2c source_sha256:596e5249c9c7691629925a41329a207b95ec24fa835817346703aa2585638f01 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8270(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8271 */
/* @m2c source_sha256:3c4b7624e6c70d21392d4b0f919295a42dae3976588979e6b5b5fbff6adcc7e2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8271(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8272 */
/* @m2c source_sha256:58052d761260e5cbc0b1abd85bb190834c2da44dc91b8c34ae04b01b3398c8e3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8272(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8273 */
/* @m2c source_sha256:86eca8878e26879c4e5b84e8688574c0e073a14d0f89ad9122a397894c9f0ebe */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8273(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8274 */
/* @m2c source_sha256:baaf400fb766f907b5afc786105994bc93bbb43efa4a7f97ccb2badbc950b501 */
mlc_status m2c_f8274(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8275 */
/* @m2c source_sha256:a4ddeea5af8de2b5b5fbc34b211beae004d1aca20921595d6a6373fb1f065b75 */
mlc_status m2c_f8275(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8276 */
/* @m2c source_sha256:19aa75d66aae2877d6c0d16f21c4b8f1c7636f73634c970cabe3f624ca514903 */
mlc_status m2c_f8276(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8277 */
/* @m2c source_sha256:53db780f5fbed14b19f6932a5395a91707eac3a792ab6aaff9ce417eb5f9ba7c */
mlc_status m2c_f8277(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8278 */
/* @m2c source_sha256:ea21620f0215667f1c3ac3a6bfa4ada6204d78be0355e4024226159775632e04 */
mlc_status m2c_f8278(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8279 */
/* @m2c source_sha256:c69d83a34206b0e9089481ee2e2c651f529ba1292e8412896296a8cb98d35748 */
mlc_status m2c_f8279(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8280 */
/* @m2c source_sha256:d602bfb4e9d0e5f7087521d8e3ab41b8894ca61ab3eaa3e0397f34ca1851a338 */
mlc_status m2c_f8280(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8281 */
/* @m2c source_sha256:80762cb7be594149352d82538cd80fd5f0faa0905d8a50a61803b8bed6daddfd */
mlc_status m2c_f8281(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8282 */
/* @m2c source_sha256:47242c2b9a0a1e84c44f253b41787759767f0d658f059622c81107241673adf0 */
mlc_status m2c_f8282(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8283 */
/* @m2c source_sha256:e9144387f89a22807044049f135c2af6c714f5b6b35d5c3fcf1888de2349092c */
mlc_status m2c_f8283(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8284 */
/* @m2c source_sha256:b794b98aded434476cbe373411a35d31a83dc51e9c957814218a99fd91456716 */
mlc_status m2c_f8284(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8285 */
/* @m2c source_sha256:e59859c6e02bd8dd23fd154ce3d6d18760031539617ee8a94a853fa2c2c59d8e */
mlc_status m2c_f8285(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8286 */
/* @m2c source_sha256:1d59533ddaa244d40f45447313b7272ca09cbd2ad0f6d9d37af7ae5703e61344 */
mlc_status m2c_f8286(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8287 */
/* @m2c source_sha256:1659ad16c8d3162d5bf504d9fc030c0c17564664ea53b7c6f52d04b895063a51 */
mlc_status m2c_f8287(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8288 */
/* @m2c source_sha256:007efde20285bb442fd74ba5b8f17288cec51e01565443f1d2f61722c9122629 */
mlc_status m2c_f8288(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8289 */
/* @m2c source_sha256:fc4e433ce96df5529b328a36530a979caf9dc00050730285d4c06758ebfd567d */
mlc_status m2c_f8289(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8290 */
/* @m2c source_sha256:d48d401f8221cc069f8c23a23807ee34f3f7d97813a4b6de22995ff5b4176da2 */
mlc_status m2c_f8290(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8291 */
/* @m2c source_sha256:b34cca4ba2373793e1fbddf557f4ba29e72ea966a68263e11e08c52ac205e5c8 */
mlc_status m2c_f8291(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8292 */
/* @m2c source_sha256:4b4dd3181742b7e40177e3da85c4743a2958558fa0bbf0061f4e140cf939a495 */
mlc_status m2c_f8292(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8293 */
/* @m2c source_sha256:6ad8e2f89803b49fda335cf2c95c542eedddb4cf42c3d4fe21c6acfcf310b670 */
mlc_status m2c_f8293(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8294 */
/* @m2c source_sha256:6d034ff7bb3909e904d2b4f338308277b2958d705de110d3c16c503fe82990fd */
mlc_status m2c_f8294(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8295 */
/* @m2c source_sha256:fc82e5c661e939d95254ef9061a814a9bb77db1e7311c8e9b8f6127b1630cd79 */
mlc_status m2c_f8295(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8296 */
/* @m2c source_sha256:7644915d2149a684dff4f019de590fdb8bdaded7b609bcea9eaefd5da9e5ab58 */
mlc_status m2c_f8296(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8297 */
/* @m2c source_sha256:9799ed9691341706fdc553668a0b8d33df6677881ce6d161a74f29aedb0ad09e */
mlc_status m2c_f8297(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8298 */
/* @m2c source_sha256:c26f358110936a6ca9c48d0e48d540012865a1cb31db14322b7d1e23c5b30a2f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8298(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8299 */
/* @m2c source_sha256:80922a36c6a106c5047dbb331e3ff4f7e761f3e6e726233dd583fc4cd35165f5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8299(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8300 */
/* @m2c source_sha256:f9d8caf43a578138f94b1d083388b80f21f744495db202dd28e6db112f318f60 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8300(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8301 */
/* @m2c source_sha256:d9b7644254f630bf7cd4311b916ce7ae4e381c3a3de13e9b7862b4d20f2ac14d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8301(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8302 */
/* @m2c source_sha256:569d329a11808aeae00b14b9b57049962d6cabe5bdcd00c282bd3df8f0a8fee0 */
mlc_status m2c_f8302(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8303 */
/* @m2c source_sha256:97587e4e6b98860a301786103856e1c0ce862e8968b7b5947d812229565dab78 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8303(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8304 */
/* @m2c source_sha256:14e221911eeb2fb127b3135634c5417a3277803ca73321313d4f7888ba281816 */
mlc_status m2c_f8304(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8305 */
/* @m2c source_sha256:77e974cb5a6f5d26fd0133e98c67f106ce421cb988cb4513655dfa769bee6d9f */
mlc_status m2c_f8305(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8306 */
/* @m2c source_sha256:57e3a9109c06a559b0026e6a57a3f4625ded7536048fcd441840f2db07f11b12 */
mlc_status m2c_f8306(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8307 */
/* @m2c source_sha256:28cc1e9cda7d8a088d84b23000fa6a088f1cace79705d5bc5a6a3e121f07f116 */
mlc_status m2c_f8307(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8308 */
/* @m2c source_sha256:3169a7e5cb82fbef4b26e98da118c7601add68d0a43aee6f56ea167fa9d5487d */
mlc_status m2c_f8308(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8309 */
/* @m2c source_sha256:9d0125f849ecb210c698dd592f9df5fed305a7b1e3d55eca6febf21caaf460bd */
mlc_status m2c_f8309(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8310 */
/* @m2c source_sha256:d41f0d3ca840209d0d91e821c84d712bf58b8530ffe7db2845de53036cec6cbf */
mlc_status m2c_f8310(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8311 */
/* @m2c source_sha256:33038976bd3dc872618a72973bd483cd461743923ec5098ceb280ccb9f373379 */
mlc_status m2c_f8311(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8312 */
/* @m2c source_sha256:c1e029524ca409011cea8576b568b58f80e7fee65d87a10c1354881d6548fd9e */
mlc_status m2c_f8312(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8313 */
/* @m2c source_sha256:ba930cbef89879f2c8e908748e4784b0fe825f1bd458fd68cc167e55ba74480d */
mlc_status m2c_f8313(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8314 */
/* @m2c source_sha256:9f330b6b759954ad2e69e0f99f20bafaca8db35ae3d15fc800e7a2258784aec6 */
mlc_status m2c_f8314(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8315 */
/* @m2c source_sha256:6eb4e3c056db684073382140d38d523490681eea218a98ef190fa9b6909c284a */
mlc_status m2c_f8315(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8316 */
/* @m2c source_sha256:9334ea25f05b2296c5f274eb8fe4573cdbd5c78f6fbf660c77ae0fa9ec9ddccc */
mlc_status m2c_f8316(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8317 */
/* @m2c source_sha256:45107c824e5f0684504ad75d2a229de15b4153a94ab8b639fcc9ab298144115a */
mlc_status m2c_f8317(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8320 */
/* @m2c source_sha256:6ce4e738214273f4a9ba92c3617ae7165572fae03989906216994992c1b0bf29 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8320(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8321 */
/* @m2c source_sha256:fdff1e86b42935b0b8bca780aa927393e8752f529b24a37dfc7a799c8487e2ae */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8321(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8322 */
/* @m2c source_sha256:a490442b155e8dc00072ce5d876666fbd48f75d7a4cb32ba40839ddc27634750 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8322(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8323 */
/* @m2c source_sha256:13f1ec0a2508f953a4f179f6eb020c9f773b7dc0f7fa6572d8b4e20e4a76d278 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8323(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8324 */
/* @m2c source_sha256:a8375c4dad0020e7db8c6d266d0b166bef62068034fcb4a114debcb70290f733 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8324(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8325 */
/* @m2c source_sha256:625393caf893faf37aee3bcd791c688f84158d7bdfcbd38228f8adb19a21009f */
mlc_status m2c_f8325(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8326 */
/* @m2c source_sha256:97beff8d00520a7762235b339d0cdbb26787b2db493349cc314f1c6070de6864 */
mlc_status m2c_f8326(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8327 */
/* @m2c source_sha256:0528eadf1fa12b5e151f15590265fd8ec548a5a4c21b5b1e285979e9efd68bb3 */
mlc_status m2c_f8327(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8328 */
/* @m2c source_sha256:48eb0abed0bac2339eb219e1d704a39c7012018cf5cd93145be30013f4b31b39 */
mlc_status m2c_f8328(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8329 */
/* @m2c source_sha256:3ffa064492110cf9f096ceaa768d3d855ea47053cf1b1783e79b65379fb6f55c */
mlc_status m2c_f8329(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8330 */
/* @m2c source_sha256:431c4bda411e774cb4fde60769c44b1c0ea55f17aab54b7e6d907c14055ec83b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8330(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8331 */
/* @m2c source_sha256:f3882c177944c1dca7bba2793318818be1b4c0f54407726659de5b18a2e43287 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8331(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8332 */
/* @m2c source_sha256:c697de84c9e1c1912c88df888593fcb033c8c2643d11e42bdc56e76df2afd77e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8332(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8333 */
/* @m2c source_sha256:18172152c731acee05de8b20502f6e578a026b904d8eb41090857feb552ca744 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8333(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8334 */
/* @m2c source_sha256:62aa5a85d5966e765674237bad8e022c7742d3b65d5cf98a5b8c3bb600102900 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8334(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8335 */
/* @m2c source_sha256:da2de1a92d9009756c71620909e3c91c703790c3dbf30e378d463b012a874eed */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8335(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8336 */
/* @m2c source_sha256:ac9899209131191c8a9866f6b87072c93a4b30a51b49c5ff493b3f7973022ed2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8336(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8337 */
/* @m2c source_sha256:ab831bf2f868e23b49191d2eebeef8cbbbe04956792d567aca2b0def510e60a3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8337(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8338 */
/* @m2c source_sha256:909129ab24f142b08e49899c90d8a5b31aa04deb9bbe43bde201c40ffdc34f0c */
mlc_status m2c_f8338(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8339 */
/* @m2c source_sha256:6aa8c580e63bbe0f2c5c51a365387c5e338755ee4cb3caab0024957f070ab797 */
mlc_status m2c_f8339(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8340 */
/* @m2c source_sha256:7f273c091bcf40c03725b0fd7ed7d1705636e8cfd079134be55dca3f33ed41c2 */
mlc_status m2c_f8340(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8341 */
/* @m2c source_sha256:551622e6e7e86d0aeac9bb5eefe41f8591d329a6c077835a6dda7b1708d251c8 */
mlc_status m2c_f8341(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8342 */
/* @m2c source_sha256:5bfba53139a27fb5c828550743added176bbdb32991d331aa99be0b2b268283e */
mlc_status m2c_f8342(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8343 */
/* @m2c source_sha256:7c0144464c82153408ee84354ea66e1788446a858317ef342b7573064b588dd8 */
mlc_status m2c_f8343(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8344 */
/* @m2c source_sha256:731aee91024ef2dbd8941bcdf759598650e17a3e921bdbae7d1155e0965e7f4d */
mlc_status m2c_f8344(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8345 */
/* @m2c source_sha256:26dca6249eb9674c30b9707d7b33c331f45e52ab993227a29e35b2084f70d3f1 */
mlc_status m2c_f8345(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8346 */
/* @m2c source_sha256:2ceb045420c64b4da3636e04fc6e4b439fdfa06fdc1bb21c9830487dcfeede99 */
mlc_status m2c_f8346(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8347 */
/* @m2c source_sha256:4916ff6f4cf70345128bfd2267b12d6c7f8a2dd3be01c61f0241556490d5f1be */
mlc_status m2c_f8347(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8348 */
/* @m2c source_sha256:50a76dbf0a2948d9a39f2210c34ded1230d6027b43999920353f9e3a9c7efe95 */
mlc_status m2c_f8348(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8349 */
/* @m2c source_sha256:d6112e7e00327f602630fecf0da8783db3c68754cfc4de3ab2147ea46cb6173d */
mlc_status m2c_f8349(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8350 */
/* @m2c source_sha256:3e00f600a02747b094dc562206311e419063c365ed35606afde740e48d08f8a5 */
mlc_status m2c_f8350(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8351 */
/* @m2c source_sha256:2255389d1cf6848b3da65826b3e2aa18356ca3bbb6fa7ce2ade7135233475d11 */
mlc_status m2c_f8351(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8352 */
/* @m2c source_sha256:9ef1a530948f5f59c312fa5c4ae2be52f0cf0274c5ca0b03018b8200fca0746d */
mlc_status m2c_f8352(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8353 */
/* @m2c source_sha256:e7536a5781ceb9dcd7a6bf46384cebebdb4a76e72afe7c19f95842a55d8aeb87 */
mlc_status m2c_f8353(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8354 */
/* @m2c source_sha256:28f0fcc44e669cdccde9a20d764ac2cfa56e1557bca4351e1627c8c9a619aad2 */
mlc_status m2c_f8354(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8355 */
/* @m2c source_sha256:9eaa6ef5792ae8237936bc331e21fd1291ae8e78b7758c041db2bf6efe273614 */
mlc_status m2c_f8355(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8356 */
/* @m2c source_sha256:28ea82ec24e62b07698bb24d1c4cc8612a5044b44c5c4fb58d6324b039557db8 */
mlc_status m2c_f8356(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8357 */
/* @m2c source_sha256:2766ebeff6701504e78823671169de97cb5d847c0d89a2e69637ae007d73db03 */
mlc_status m2c_f8357(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8358 */
/* @m2c source_sha256:0f3718c4b35a4137a9b22738c660fd1f3c3f2fb33d12821a3d8ca2423d014d2a */
mlc_status m2c_f8358(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8359 */
/* @m2c source_sha256:fe7ac3bc4734a4c1d78a8d4d1aaeac1a239a9a1345de81d119314b50ad7d219b */
mlc_status m2c_f8359(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8360 */
/* @m2c source_sha256:cad458831aa608bac56e46a30c190ff240e4bd5e943d2a3f67dd90a97a5ffcba */
mlc_status m2c_f8360(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8361 */
/* @m2c source_sha256:839448f4c1d80b44ac1546c4622c122601dda42beeaf0271fc600cc250ebbb23 */
mlc_status m2c_f8361(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8362 */
/* @m2c source_sha256:83912788f83d0fb288367946e629fd9b83b6d4fc9551d210542789a6ffa06211 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8362(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8363 */
/* @m2c source_sha256:ab92c59992c3790b6019f4defb5f7e38a2ab118d8db69b210275824dee0b57f4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8363(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8364 */
/* @m2c source_sha256:bb812f860fc5e750a737fb0efff3dd194c744d0f1f73fe0506db61c7b70f1d67 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8364(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8365 */
/* @m2c source_sha256:eea0ff06620dc91f4def8d262a17a5cabee5e151e298933027cca4f7337bb1c0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8365(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8366 */
/* @m2c source_sha256:11efba0bd3c981a6ef9659192c4c7a70ffa537b29770d98c228c2603730a414c */
mlc_status m2c_f8366(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8367 */
/* @m2c source_sha256:6bc4bee61b4efcaffd65c0e691bbe988b2d03f1ee8ee1bc163bacec438224a25 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8367(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8368 */
/* @m2c source_sha256:103b95452187526e80d6f40099c58c27aafea258c8b0fd65ade805bc3729a249 */
mlc_status m2c_f8368(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8369 */
/* @m2c source_sha256:4524b6823817ebec56f4acef77f85443ffa6035f75dfd727f7ec4b756ef37a10 */
mlc_status m2c_f8369(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8370 */
/* @m2c source_sha256:8f267de01024ab06f22ab2acc3c75954cbf28cac660e28c9539b3da4f4d737d6 */
mlc_status m2c_f8370(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8371 */
/* @m2c source_sha256:3c52b06ec6cb36931c4405d5a438ffa966ff1d91f1cf65826c1287941f8e271f */
mlc_status m2c_f8371(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8372 */
/* @m2c source_sha256:021f0b310badf6d115e8329475a4d1800c0aeb8b17d220f24a881b0753383739 */
mlc_status m2c_f8372(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8373 */
/* @m2c source_sha256:c8d28216da1c1bd1cd8e9813987deee1cef852b96d33627f6b2a310bf00c3543 */
mlc_status m2c_f8373(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8374 */
/* @m2c source_sha256:93edd0b79841f0c5f6f3a5609c22805b66e1ecac55d4119507c085de4fcff8a0 */
mlc_status m2c_f8374(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8375 */
/* @m2c source_sha256:2358d57b818b61a16a3f148019834dabbcd81495c853d561f1f95ac82da1a75c */
mlc_status m2c_f8375(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8376 */
/* @m2c source_sha256:07e36909b67331071e17f55d6c4fa1e745c040a2ac67a9118db7d51bb544edc6 */
mlc_status m2c_f8376(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8377 */
/* @m2c source_sha256:a0a5704fab25ca457a55ed92499eff70682c4db86251d13b8d293c3c3562e7b3 */
mlc_status m2c_f8377(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8378 */
/* @m2c source_sha256:cf6c6d9990ca592f4d0fd627789bbaa24eaed9365399e4bb7e6560ce3f777d81 */
mlc_status m2c_f8378(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8379 */
/* @m2c source_sha256:59f2a46282b45c0a3a0d519a0f3a09eb7628be04568ec9079413990aedf65770 */
mlc_status m2c_f8379(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8380 */
/* @m2c source_sha256:2224d156329294dd08713f82fb1f030a0123115b6f55c5982e75eaa2db6dcc5e */
mlc_status m2c_f8380(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8381 */
/* @m2c source_sha256:393f3f7642b5f7563f84e4f15b740a4f226b0c7026b6a9811a78261217770697 */
mlc_status m2c_f8381(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8384 */
/* @m2c source_sha256:09adb4d4d449d0fff19e17898ee9c16d269112fc2221ae020541383127c232b5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8384(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8385 */
/* @m2c source_sha256:69eb8b0043aefb4334d0a1759d8066aaa7c0ee88986068fc931db937db2aafcf */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8385(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8386 */
/* @m2c source_sha256:a92724238117a41edbf7212382213947d73058124482e2e5a47d2ee8195bd74b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8386(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8387 */
/* @m2c source_sha256:2a3cf34b82c764d1bbf4759dcb0ed351e855c52b5c45338f67b4cefce91bb8f3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8387(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    mlc_array m2c_k1;
    if (mlc_array_init(&m2c_k1, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k1.data)[0] = 5;
    /* @m2c src:5 */
    st = mlc_op_mul(&x, &m2c_k1, y);
    if (st != MLC_OK) { return st; }
    mlc_array_free(&m2c_k1);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8388 */
/* @m2c source_sha256:a43e90c3a67d831f8473b233020458ba8013b6d0cbeaa4abae1817731667929a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8388(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8389 */
/* @m2c source_sha256:5b2e71a5a6c6eb21b207627deb813de41fce07f49c6da01170552c246d182eca */
mlc_status m2c_f8389(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8390 */
/* @m2c source_sha256:52ad98fbcdaaa5ca790f1f0a3326c2fe414c22760c8c3ee08e40379a0e3170f3 */
mlc_status m2c_f8390(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8391 */
/* @m2c source_sha256:62a938f7f4d0b93adeaed926a2ab78906e451d5070e78a350824ca79ada08a81 */
mlc_status m2c_f8391(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8392 */
/* @m2c source_sha256:c2c5d76cffc51c92d496085ecf3a35c104d3415433823d17a8a17d164eb4202a */
mlc_status m2c_f8392(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8393 */
/* @m2c source_sha256:48e58b545b947641d426c4099151faf8d1c3e2b05c4efcd2a36336c3a4be85cf */
mlc_status m2c_f8393(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8394 */
/* @m2c source_sha256:1885db4a3d698d5950ef120b603e3230b0aef82a76d2e251d96008338be3c315 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8394(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8395 */
/* @m2c source_sha256:98382c394695c651468cd6d83d64be2843dad1c12c03acc9be58b704675e3bad */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8395(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8396 */
/* @m2c source_sha256:640c22e55bb0edc703d52412fa8e14e3d705dc9e57ff9b563336930226dd30e2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8396(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8397 */
/* @m2c source_sha256:df2754aeb24714a7464e09bfc6954ad1849b4ccacd4445e561b54fcc36e95757 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8397(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8398 */
/* @m2c source_sha256:850631adf28d2e44fb7550605715502250fefb0e2ec8b12b418d2f8fec887467 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8398(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8399 */
/* @m2c source_sha256:ddacc2b7d862de9e7ef9c64894959938f59d0b862521f08ba620027bf1e9f9ee */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8399(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8400 */
/* @m2c source_sha256:ebd1c433428575984133716ab08891f3193156fc351723fa6daf8a51f27f47d7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8400(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8401 */
/* @m2c source_sha256:9e32b297185392ab0fd9a8f2c8e2d0712b9da6cf2867366d4fe62171f8dd0146 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8401(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8402 */
/* @m2c source_sha256:16c3c5c9a22835fa83d027849a62e6ce7e55eb05606bf702cc9cc779911c2b4f */
mlc_status m2c_f8402(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8403 */
/* @m2c source_sha256:0f1bdc388f6eb7e4879dabca8da2c143f2db7a9bb4658fbd5341748ba4b098ea */
mlc_status m2c_f8403(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8404 */
/* @m2c source_sha256:572349da152722f60c842fe8fd39f933f52e50677d655338fe8a02ecb5493186 */
mlc_status m2c_f8404(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8405 */
/* @m2c source_sha256:442ef225ed0a2a7f4af8df99693803f9530095b649e6e829687a715fb30bc3e1 */
mlc_status m2c_f8405(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8406 */
/* @m2c source_sha256:a88fd0ce32acde32aa7f250fdf77eeac9a024fd7427e404c9384df48b183d472 */
mlc_status m2c_f8406(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8407 */
/* @m2c source_sha256:377fb29cc0052863ad9ccdb982c6d9eaeea75e17c21e6a469dc669731322d111 */
mlc_status m2c_f8407(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8408 */
/* @m2c source_sha256:469c942a3517507c3cca685af0f513a86ceb8492a95ed9062573b547d468df93 */
mlc_status m2c_f8408(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8409 */
/* @m2c source_sha256:95857827c18d6e37bbeae00923354e1476271ca3d733b38756be7a874c3f0d99 */
mlc_status m2c_f8409(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8410 */
/* @m2c source_sha256:3c7fb9de6f515057b29a823ef822e63bb5adbb600f4a9e5c45dc182a77ba5903 */
mlc_status m2c_f8410(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8411 */
/* @m2c source_sha256:15a827c11370c2422c7fa4724202c0258f5b83ac8d6ec87455c4356b7abf5f3f */
mlc_status m2c_f8411(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8412 */
/* @m2c source_sha256:2abae9fa8ec4241ce56e19094401c8e9b1c696f423ec8777eb847e7445aec3bf */
mlc_status m2c_f8412(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8413 */
/* @m2c source_sha256:4d676cc009f52c25bf11f1dc176a67d8a54672d6e32c64cf4c7ec3756a0b2807 */
mlc_status m2c_f8413(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8414 */
/* @m2c source_sha256:ce6231b392fa6d89fbe2c74136dfb2bb106ab2804bb712ef0cee87d81cb1a1f9 */
mlc_status m2c_f8414(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8415 */
/* @m2c source_sha256:df70eab49c9c228067db32fa2d56577ba4f7c21dd854c05460f2f0d75134d47b */
mlc_status m2c_f8415(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8416 */
/* @m2c source_sha256:a011ea7e9a30214b020b803fc5cc5ae0daa19e44b9081d1d086df1d6603f22cc */
mlc_status m2c_f8416(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8417 */
/* @m2c source_sha256:6bc855bb7bf2e4748c65b1dd08cf3eb65d8ab1274b35ea104e5ba243f6cb2524 */
mlc_status m2c_f8417(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8418 */
/* @m2c source_sha256:a62b16ef4d16259903fb1f1b171d7cc559d250faa443e045c43167ab565b0f39 */
mlc_status m2c_f8418(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8419 */
/* @m2c source_sha256:3e716c52c81580f881fd999e39fd3b08691eb5e8a4cbb498ad521b0229da1ec7 */
mlc_status m2c_f8419(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8420 */
/* @m2c source_sha256:369b96971cc8fce0812184e0a4a778b2e8416cdc079ce034b16fa2691c8165e3 */
mlc_status m2c_f8420(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8421 */
/* @m2c source_sha256:47d036de6a5b2c4219eed15dd6892e4b026d2c195bc6bd46b65fff1938bcf4f5 */
mlc_status m2c_f8421(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8422 */
/* @m2c source_sha256:94fc18e0bc3e1f62cd4ebeb2739d793fe90623221941c046bc7a067b444dd3a4 */
mlc_status m2c_f8422(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8423 */
/* @m2c source_sha256:9a32cd39c16392c48e3cfb3268ff9df78087b9964b3bca6eb08841022846de6f */
mlc_status m2c_f8423(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8424 */
/* @m2c source_sha256:e3ca5743893e242d0d19e038da74eea3ba799a4a6f3935e9a461bdade33084c3 */
mlc_status m2c_f8424(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8425 */
/* @m2c source_sha256:31d9bd6069f911f0d6f6dd842c09e31c07200676d583c6ae85334d812364d3b9 */
mlc_status m2c_f8425(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8426 */
/* @m2c source_sha256:2b63ed34f141a1519a2ad78a907ae4a35808b14616b95fcb0a7a1a92b4fc8027 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8426(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8427 */
/* @m2c source_sha256:b10f76083409040819c65b45a92f4e840cafdc7a36a0abbe055159393e7a741c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8427(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8428 */
/* @m2c source_sha256:e71b8fd18b8801b96e24db390ef7b544d6fb84396f1b65285f94914420156c34 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8428(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8429 */
/* @m2c source_sha256:472587983fbf0de214fe480c2db76963f5e260ee3ad22133a00caf07d8a14d58 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8429(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8430 */
/* @m2c source_sha256:5ec4e34bf0c8963e1ce12993aa06ffd34a3d6f31e0ed9801b901f6fd570f15eb */
mlc_status m2c_f8430(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8431 */
/* @m2c source_sha256:f919e9c4d8d92b7bfde8df45172458432b15f4eb5343d5295dd8dcc04f5ec404 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8431(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8432 */
/* @m2c source_sha256:9ba2459cee5343a1ac1f564992ac9f71bbfe7a368ea21abb03ee41ef1e3d261d */
mlc_status m2c_f8432(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8433 */
/* @m2c source_sha256:50aca8edf5c39708587c3696573dc7c721e208acced3e32ac634753efd6d6852 */
mlc_status m2c_f8433(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8434 */
/* @m2c source_sha256:47f7235487189474927d886158a99c7e6aa44abbf49b31a6e8b1a64a3f65554b */
mlc_status m2c_f8434(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8435 */
/* @m2c source_sha256:3dfba9241b6101c89168b90549ba724d95fb711df9f05f1d23910e6410eced7a */
mlc_status m2c_f8435(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8436 */
/* @m2c source_sha256:3fa0bd0661dfa81f80f465051c220f0156429b2429416cbe8a5aa9825692831a */
mlc_status m2c_f8436(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8437 */
/* @m2c source_sha256:75564353cac55cab59edaeb9161936d781649c9833f32ae159af7f0a562d1015 */
mlc_status m2c_f8437(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8438 */
/* @m2c source_sha256:6ac24f555e2712368d44e3ce35efbbc9718dc36fef928a1b1dd6cf22e78fa85d */
mlc_status m2c_f8438(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8439 */
/* @m2c source_sha256:b32441fd6fa57ae7e680a0600b53798d11925360cd1f28c79553bbbaae200bb4 */
mlc_status m2c_f8439(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8440 */
/* @m2c source_sha256:5cc042daad3a480de0dd56a11b234902df1fda28da14714ac201afa812ead607 */
mlc_status m2c_f8440(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8441 */
/* @m2c source_sha256:bc02a8481496540b1a5d51bdea86316ef2776abc37080500c866e5bf616b3b03 */
mlc_status m2c_f8441(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8442 */
/* @m2c source_sha256:dd5134d114a619ccacfd76c288630dc2d916c5ea2aa24450b958cc8eb5895c71 */
mlc_status m2c_f8442(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8443 */
/* @m2c source_sha256:9779cb899bf517b82b73e38accf41b939c9999b889c291ee280151f9f24e4cb7 */
mlc_status m2c_f8443(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8444 */
/* @m2c source_sha256:b323a115724c7a127302048f39a86f357fa4639f80c1f469541ced86c0de3419 */
mlc_status m2c_f8444(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8445 */
/* @m2c source_sha256:76cb004bdd31c3dce55236adc04b12336b827e7e80c2a6f3e28e015ad59ce9c7 */
mlc_status m2c_f8445(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8448 */
/* @m2c source_sha256:99b61385706d894ce9101433fb7e73d3bd3291e6f7f4ca4b33a14d847633b357 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8448(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8449 */
/* @m2c source_sha256:745829dface2fd66268e542b187b6664dca315f0c23dc703f47f03a8509a7d99 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8449(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8450 */
/* @m2c source_sha256:90214950dc358261b69b2bd660970ea357c8fab4138363cc187fb94e7453fc71 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8450(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8451 */
/* @m2c source_sha256:92f5e8478a3c53ab84a5e552f44de44effdca4852c3e4296922f47945f572a31 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8451(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8452 */
/* @m2c source_sha256:0e0870e82430ca0bf031b13c4663b8c0995346d5798357141b22834a995da553 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8452(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8453 */
/* @m2c source_sha256:b0dca553e460d54d0bd2106511ec681504f00c3319fa447805472962bb0c7ba3 */
mlc_status m2c_f8453(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8454 */
/* @m2c source_sha256:960e401156a9c9d21e9e0c776262a6bf141b95a798b505e3a67f86fcfba6dc42 */
mlc_status m2c_f8454(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8455 */
/* @m2c source_sha256:dc2568508f21020a54a266839532bd30d66d8389d8571865c6077500e6ea63d7 */
mlc_status m2c_f8455(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8456 */
/* @m2c source_sha256:9213bf271114f9be83becd6ba1408f32265b46938f25def778f57c3bbb920fb2 */
mlc_status m2c_f8456(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8457 */
/* @m2c source_sha256:61600e01fc13e8559dad0a1a053d95f4bf3eacde74c5714157b1d3966409e854 */
mlc_status m2c_f8457(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8458 */
/* @m2c source_sha256:78236c572e24687fadd64923153c72502e86350eab101d82d613c6bbbd9a29c5 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8458(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8459 */
/* @m2c source_sha256:e53ef1c5e3e99cffbb92f9947647c08862af0975a284b3324a646e6932f13cfe */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8459(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8460 */
/* @m2c source_sha256:fe71e903fa9fb6c7156fa87a387172568b79d5611331cc9501f887daeedbcecb */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8460(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8461 */
/* @m2c source_sha256:d5e7a34e7ec7bf01a50e1d37d99a45a0a58834a97653e91f5c0cd6bdba5b086e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8461(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8462 */
/* @m2c source_sha256:799ac720183ce98778329ab6d24da9bf5ab8b853c9b23eb61f6b29f0d838c951 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8462(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8463 */
/* @m2c source_sha256:83fdd2009be9afcba6012e692f84370e1bfeedb13e69f8e8a81c0d39aa68aae3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8463(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8464 */
/* @m2c source_sha256:66663beaf4e9911d69b089be564de20bb4e3f0fdcabd80673eca7787f7f5de5e */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8464(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8465 */
/* @m2c source_sha256:4e95a69c50b84efec00aea064ffcdc48654471890340a0b3a54346d18896a719 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8465(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8466 */
/* @m2c source_sha256:27ff16f478f99b653e70b2aec663d675e1b01bec771f129742eed7001969dbe1 */
mlc_status m2c_f8466(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8467 */
/* @m2c source_sha256:2f67d866c0bbb09c207cb89984ac7c7eeeac050531cade203e0e58002cf1d1bd */
mlc_status m2c_f8467(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8468 */
/* @m2c source_sha256:d86702fe04f9f2db8890887bfd8a037e19dc86ccb2b66da6f4400b6e8833d52a */
mlc_status m2c_f8468(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8469 */
/* @m2c source_sha256:f3ec9a76da9ebb76512363db3c170a47d72989e3ff85e7371c83f8771db2e362 */
mlc_status m2c_f8469(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8470 */
/* @m2c source_sha256:64ddd6fc93538f404badc9779ec5126f5573c47d7669e08d3b0c79eefdb34551 */
mlc_status m2c_f8470(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8471 */
/* @m2c source_sha256:34c0f823854e53322559ac70ac479d9b0b48640239854f35021c05de136c4b84 */
mlc_status m2c_f8471(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8472 */
/* @m2c source_sha256:85ccbaf1124c99f761bd64075a63550e5593b3f46e29ab36718dcfdb3ed206ee */
mlc_status m2c_f8472(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8473 */
/* @m2c source_sha256:e4fece6afe8d030d91a7986f2f6e47cc224c78ce07441f73317a3bc9bc19eddf */
mlc_status m2c_f8473(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8474 */
/* @m2c source_sha256:77557524e661e84906c9ab96c1ac7c2baa7e1bbd5b02e1a70a90b93967adf148 */
mlc_status m2c_f8474(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8475 */
/* @m2c source_sha256:4f49b6c21fddadc124d407bd31c86aee51879856bb240a9a918838c41bb66adf */
mlc_status m2c_f8475(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8476 */
/* @m2c source_sha256:0be75527f2572878aa19c85a7caad0afacf1cd83b7c6c98f1840c311341959ad */
mlc_status m2c_f8476(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8477 */
/* @m2c source_sha256:bbc01cc6f7f876cb63ac09f947dd5f065c257f6081781b1459b0aa4bb77fb5ec */
mlc_status m2c_f8477(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8478 */
/* @m2c source_sha256:e3594d8d39d445dcb437e5906f86abf9488f8243886ceeecc105bd73e4795d19 */
mlc_status m2c_f8478(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8479 */
/* @m2c source_sha256:be0637fcf8b7fca369cf176ef3851176a5ce523e1487c40578aa3f3f82e3bac3 */
mlc_status m2c_f8479(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8480 */
/* @m2c source_sha256:6438ca7bf6557d183b4d725da107ffef24cd08d0357174cdd5fe8f9e3b10398e */
mlc_status m2c_f8480(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8481 */
/* @m2c source_sha256:6d4075673c9aa5ed5d85b098af4a3974cc7327c00df1f3fd107d0c909e7fc03a */
mlc_status m2c_f8481(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8482 */
/* @m2c source_sha256:ffd417391dbdf76280c81683c955c43801ac7d6f9fe1fb9e796c0568c50b397b */
mlc_status m2c_f8482(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8483 */
/* @m2c source_sha256:c708f3bd3828a2028f1b94cf78500a37adb61902177bed9fb37569d6c4892a96 */
mlc_status m2c_f8483(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8484 */
/* @m2c source_sha256:a256167ca07cbe84f12d1b06a6df9959aa665b9eb03c773a5f45383c8b48ea81 */
mlc_status m2c_f8484(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8485 */
/* @m2c source_sha256:0175484c8455bde1e928bd37f3ed2142734c554a199ec532f7e7ef626c5fff4c */
mlc_status m2c_f8485(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8486 */
/* @m2c source_sha256:7d66d4fb80224eb5a71759d337b73da9b09df47565405e5ae81fb673311e4c66 */
mlc_status m2c_f8486(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8487 */
/* @m2c source_sha256:4dc6b4974658c6cacc764cb84e60223cfd3918d7fd9c92e72d7c7f1b8898e8bb */
mlc_status m2c_f8487(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8488 */
/* @m2c source_sha256:cfe46a54bde78ad7fc34ebf22699f43fa2bd0635112cf0983364dfd5985c557f */
mlc_status m2c_f8488(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8489 */
/* @m2c source_sha256:051207c8900e9dff84f0a3048aa1bc5068f400a3d168c5c7b757126ae72788a4 */
mlc_status m2c_f8489(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8490 */
/* @m2c source_sha256:6dfbfb723e958ff041f1ecdf892ad61679f2585bafd3d27f9c71bf6d9d89566f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8490(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8491 */
/* @m2c source_sha256:f64f337e773821feb8af22b80246da390c3a1e0f3d1b07fe004a6c35916f6e89 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8491(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8492 */
/* @m2c source_sha256:557f292df1db39848327c1306686fb2e5874c06e46cd752a71dc4c0e523119fe */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8492(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8493 */
/* @m2c source_sha256:fcffd854c2a5ca0fa034e061f9adc5224a5a0169e085d3c0c26ac8260c393d79 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8493(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8494 */
/* @m2c source_sha256:bd070c38bcc32e13990ef9bed959decabfeaa00aea29a8954d54b6a926ad8e47 */
mlc_status m2c_f8494(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8495 */
/* @m2c source_sha256:31d1d1c986fd0e702650d8fd2bd87135b68e4aa7fbda594292fe4177c6eaba67 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8495(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8496 */
/* @m2c source_sha256:075145ed1f20292b29d4ee628aba919a93e55ec456f3777078d31320ae074970 */
mlc_status m2c_f8496(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8497 */
/* @m2c source_sha256:531a2633cc54981c79c19b0bff116be8339efcab9f45a24ca2001271f8b55a29 */
mlc_status m2c_f8497(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8498 */
/* @m2c source_sha256:ecac72a5f1d145c902c0509f6518cc7505dc4850f550a1b167058855c03ebdca */
mlc_status m2c_f8498(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8499 */
/* @m2c source_sha256:1b9dc8a13c766008aa63a41b90a8399a3be74ae756f2fe46acf468314ecaf026 */
mlc_status m2c_f8499(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8500 */
/* @m2c source_sha256:107d165f875cf96416caaea186a04ace76ded61999629255e023ab42c5c26b00 */
mlc_status m2c_f8500(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8501 */
/* @m2c source_sha256:7423454264a6dadfdb4339f0f98962173927008037b32ab1ebb21353d6be4123 */
mlc_status m2c_f8501(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8502 */
/* @m2c source_sha256:ccb64789eb753cd23066fdb3dda76d9b89352bcf604b55087a4a310dbfca9626 */
mlc_status m2c_f8502(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8503 */
/* @m2c source_sha256:f169c3d65739e86429bf6215f9f579bc9400d21d9a7e97b3ab8eb41480f1f8bc */
mlc_status m2c_f8503(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8504 */
/* @m2c source_sha256:2017bb3641785f1f4b81ff24887142fcc7c70d6faaecff1602d4db9a37697f4f */
mlc_status m2c_f8504(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8505 */
/* @m2c source_sha256:76eb8c3a3eb0b20f9a56cc17fa8229b9860b53e7680841c8565f3787289217d1 */
mlc_status m2c_f8505(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8506 */
/* @m2c source_sha256:88c9093a14c8291e9e3ca5c8d18e90eda6176f94e3954231da124f9ce16bfe5d */
mlc_status m2c_f8506(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8507 */
/* @m2c source_sha256:200f79ce0ded785339570e04dbac691b75376a61d6d7f117e2e343073f9ac564 */
mlc_status m2c_f8507(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8508 */
/* @m2c source_sha256:1af594514b3971284c22baac08f758d8497e25bb19552cea67cd0d27db629209 */
mlc_status m2c_f8508(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8509 */
/* @m2c source_sha256:e1314e701f49f77d7ae6dfd7fc3b0de116cf4322fc73ed67a2823dbbc8b4352f */
mlc_status m2c_f8509(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8512 */
/* @m2c source_sha256:b30243205aaa877820d444835d2db109ac1146be0b2903ce2e31c34ace35e014 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8512(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8513 */
/* @m2c source_sha256:684dfb78370af1fe4c33044f4053451f447a10da495393e2bbce6957797c2ea0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8513(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 3;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 7;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8514 */
/* @m2c source_sha256:a737b71b2098b7788dbd601b0d26d82a3e249c427a83accb104c36d9d15c02a4 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8514(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8515 */
/* @m2c source_sha256:954f9693f10b075e3505ca8759e6abcf0877eed16762aef874f069194e9210f8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8515(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8516 */
/* @m2c source_sha256:fd95b0658602a72a82af9b0868e60ac0010b204c19e49ce277d28b345ed0439a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8516(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8517 */
/* @m2c source_sha256:66d757e667936003b2114d03b20e9a15e7122c3d5bb606c451f6d2e27ceb17d0 */
mlc_status m2c_f8517(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8518 */
/* @m2c source_sha256:3d4d8b513cc3bd5e6b882f0940d86b69885f469cf83e715f43a4bc3390f983fc */
mlc_status m2c_f8518(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8519 */
/* @m2c source_sha256:506df0c87479939436ead4d2b23053b4e76f787a7253b8d00f65750e5a8c191b */
mlc_status m2c_f8519(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8520 */
/* @m2c source_sha256:5fa8732a10060cddb1344e0c2d8d2d4d231ab263f1ff903ef5c95bf59c26f052 */
mlc_status m2c_f8520(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8521 */
/* @m2c source_sha256:180846487a95ec3a170e5289c2385fb624be4b8ddcbf624a265b78dc2d3f598e */
mlc_status m2c_f8521(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8522 */
/* @m2c source_sha256:a92969f912847ca2bc6de8daefd28dab62b0fb5a2b6c22823f4d5ce0ce826352 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8522(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8523 */
/* @m2c source_sha256:f0b85f1fcaa40f1eb3c6f89e55ced5be0cb5fc7fb86129ee9f2aa95988715964 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8523(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8524 */
/* @m2c source_sha256:8f20c9ad01afb9b6695af65043bbc94a37c159c8fa94844115757d3bfab9f7c2 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8524(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8525 */
/* @m2c source_sha256:af03ecc3f73e01fc4a226564a5396fe5650cfe46ba16dcda1cf3686ee81a331d */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8525(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8526 */
/* @m2c source_sha256:46a1e57ab91563966e7c237b7aa91afba82f3b04f54f8fd300a4d254d0cc6dd7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8526(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8527 */
/* @m2c source_sha256:c880984bf2a3ebb34f1a9b14ff7fa50f42cc0f33fe6d23f2d21a9d2ac59409de */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8527(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8528 */
/* @m2c source_sha256:da66700f974284e4708def617f0bc9ba620389b00115a35d7866a3ab07bbc18f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8528(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8529 */
/* @m2c source_sha256:0c22b0b12751c0df7757174dcfd49d3d74c6d54fd98e38e75a13ad248ed6b050 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8529(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8530 */
/* @m2c source_sha256:deb9d491fdcb4ad9b7d7327cfbe681c6aa9e63383df7e87035b4cccf41dae0a0 */
mlc_status m2c_f8530(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8531 */
/* @m2c source_sha256:904b618b13cf9ccb8fd8f6952c1046cfcf1460d0c0985edc658ffd6c63cf524c */
mlc_status m2c_f8531(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8532 */
/* @m2c source_sha256:5ceaa63301cf49ecef2bc263fa41f4b2cd9ecb55a59bf9cf508ae509fa5022da */
mlc_status m2c_f8532(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8533 */
/* @m2c source_sha256:1a8182e9a4f78c0385423b1c0447662e6c3c8423d4e022e4b25797e900f91107 */
mlc_status m2c_f8533(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8534 */
/* @m2c source_sha256:ba02ba4f24233600ef5bf150cfb89afa1484003ecf22a5ad7c585f27d5e36204 */
mlc_status m2c_f8534(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8535 */
/* @m2c source_sha256:cabe378e6a6681fc1a9a18f5bc03a3f1c7d8a7c95a9e866b88385268756a99f6 */
mlc_status m2c_f8535(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8536 */
/* @m2c source_sha256:5efd226a52eed499bdb53b26edc33fe3b1057e3dc445a4ee98379533714e18e2 */
mlc_status m2c_f8536(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8537 */
/* @m2c source_sha256:8cbee70c0b66e0cb4f627d8b27a2e1dc9860f6246429375d102b8e4b42811f79 */
mlc_status m2c_f8537(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8538 */
/* @m2c source_sha256:47b4ea94e19ac7fb87beb47611d28f8be38803a88362596297f97b1e9fab9d53 */
mlc_status m2c_f8538(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8539 */
/* @m2c source_sha256:d315a48cb1da88e9965dba68a246f5cc48594b8495026c761e8cea44b80ddc22 */
mlc_status m2c_f8539(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8540 */
/* @m2c source_sha256:6feef61e8b54b87fa945521017927f3e0a6d5a844d0cfee553b2b9d29a6e05fb */
mlc_status m2c_f8540(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8541 */
/* @m2c source_sha256:8ec73c70e8cac1f2527c31915e0cf61e8f4f05c8bed43fabfe00f77efe639227 */
mlc_status m2c_f8541(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8542 */
/* @m2c source_sha256:5994ee2ea90d5bba8c02e7310444b1f2230f3c4bc79ac2ce7c6c165ad3cdb27e */
mlc_status m2c_f8542(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8543 */
/* @m2c source_sha256:6f3fd5db02cc965c40240d49d93455f03c7f5fb814ec30d7fefb5faa1127cd14 */
mlc_status m2c_f8543(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8544 */
/* @m2c source_sha256:74f7db639620c3a315555e669978a2f78a1daa94920145cb645505342975c491 */
mlc_status m2c_f8544(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8545 */
/* @m2c source_sha256:66ab64e46b4398833e4f4ebb32451824c4a1a7292aa0de66a0713ddaeb9249ff */
mlc_status m2c_f8545(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8546 */
/* @m2c source_sha256:2f16c35e42d02c604ce97e96d403a5a6c375f028a0027701461a78646f1d8c85 */
mlc_status m2c_f8546(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8547 */
/* @m2c source_sha256:be075af7d563f3b87eea88fa4e2dd45ac8f3835db7017e4cde3e79b9feae8d56 */
mlc_status m2c_f8547(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8548 */
/* @m2c source_sha256:aec2923eba945e931aec2e6e5d916089041b862280f6e6886d864232569a15d2 */
mlc_status m2c_f8548(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8549 */
/* @m2c source_sha256:2a6d67481b4054c08b8f09d75c8fced5b026b80a05df9300b5439a7d1b40644b */
mlc_status m2c_f8549(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8550 */
/* @m2c source_sha256:3714815ad3744e46911da3497e631c9851734e97ecf78af91d3393bc6d689712 */
mlc_status m2c_f8550(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8551 */
/* @m2c source_sha256:7fea336a7eefca905b49ceeac1ba45ac9f95a66a537993dce1d05248643df98e */
mlc_status m2c_f8551(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8552 */
/* @m2c source_sha256:e17a722c649ebe8ee8e86b3cd48a95ffdd40334514d0350d1cadfc44fefca42f */
mlc_status m2c_f8552(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8553 */
/* @m2c source_sha256:9ae58f6ed7c3cb945ffdc70db7ff143a15885dea3e0a644b54d784d7a12b6360 */
mlc_status m2c_f8553(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8554 */
/* @m2c source_sha256:5c748f1c970514517ba1176d40f1711966ad93684df99cb84816da2e85a22bda */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8554(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8555 */
/* @m2c source_sha256:82ad16ac35997bf9a087d9bf0d250a6002f149abc33a16b026fb4ce143062521 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8555(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8556 */
/* @m2c source_sha256:d7738bca46fb77181df8a1a1d52f295c3cbe1f42202672c348519422b38150ab */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8556(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8557 */
/* @m2c source_sha256:db348ad076472560dea85fe273448544c5561f4b1ec679f4cbc670184de53001 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8557(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8558 */
/* @m2c source_sha256:02d8a3b52f2298347c23449d27fb356610e169190f502c0bb1458e7d58806b12 */
mlc_status m2c_f8558(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8559 */
/* @m2c source_sha256:ef00f0134f12cfb6691fcb118fa9e8751df8e8540fba83b99baa75b0ac2d82d8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8559(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8560 */
/* @m2c source_sha256:f30c655f7216ba6a89f46919f5f890adaf77daa0d5f1bf0e7e79d78a3b9c4d20 */
mlc_status m2c_f8560(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8561 */
/* @m2c source_sha256:2792841abb7e612aa52f5a34eaf7944464410b4f0f9395fb3130fd256ef5df6f */
mlc_status m2c_f8561(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8562 */
/* @m2c source_sha256:1e6f813e2d854df8add0aa0f47160b8a8b46cf606247558767caf995ac9e4a78 */
mlc_status m2c_f8562(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8563 */
/* @m2c source_sha256:29a9301883cc7599a0b103d1e155adba4cc9b95306cd7532e5bf3c80e4540794 */
mlc_status m2c_f8563(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8564 */
/* @m2c source_sha256:2997553b1f9420ef3f41af2f0f28e9995ce8c6f61b691f4b65ed85345f65dd76 */
mlc_status m2c_f8564(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8565 */
/* @m2c source_sha256:e6dbbffad149c2c848350e88700e353c8efb55b870cae45dc3051f5ff975e5ea */
mlc_status m2c_f8565(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8566 */
/* @m2c source_sha256:fda80b086cc5f8a12a1307dfc9d95f6d884cbe79ec59abde13101d19fab68762 */
mlc_status m2c_f8566(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8567 */
/* @m2c source_sha256:c8e0f48c8701182ea42adab115540c172ed80ccdfe98c2e641b75160a1c33967 */
mlc_status m2c_f8567(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8568 */
/* @m2c source_sha256:e5f6ba266120741b16ed4d4aeda03eff2bc61d749185d9a39e7910499759f435 */
mlc_status m2c_f8568(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8569 */
/* @m2c source_sha256:fb0064e6209922f79701e9ba698e60b3ff339b6883b957a9b3f1cdbb7584a785 */
mlc_status m2c_f8569(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8570 */
/* @m2c source_sha256:cb4244ab97ae239c8636ea3202fffe2c935911ef0d3a14947785eff093eee588 */
mlc_status m2c_f8570(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8571 */
/* @m2c source_sha256:8fb769bfe578c8d7623d7e7c83a82ea4ba35c09c694e6e10f88020ef0351a595 */
mlc_status m2c_f8571(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8572 */
/* @m2c source_sha256:a1f0f653797ac721c904208d18183c32fa73fb952239aa857f90d72ccf9efff0 */
mlc_status m2c_f8572(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8573 */
/* @m2c source_sha256:5cc7f71ac9ac6d27b1b350e56e22f72590d43eca0170c607da04de286547686f */
mlc_status m2c_f8573(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8576 */
/* @m2c source_sha256:3150520ab3eab8137841ad626cd5865c78a0a177827c430247dde1579f8c7c10 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8576(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8577 */
/* @m2c source_sha256:b4758d927002b657c0fc1d13bb61e223e941b1e6b02f3e2bbb6bffeb3987a743 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8577(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 5;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8578 */
/* @m2c source_sha256:614f2ee5c0daba800fd8e642e50eb7d8d7975bf13996c5a08fcedea8c2ba0f07 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8578(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8579 */
/* @m2c source_sha256:2b159cd8eac6f443cd2a9042088f0ab6ec0bb9f3a41c3cbf96546aa9c20b6e9f */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8579(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8580 */
/* @m2c source_sha256:affd92bc31bfc803d2928547d215f85610d28ceb5f617134334231574e5ce822 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8580(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8581 */
/* @m2c source_sha256:b7277e521cbc79ec6c0c05ef7df73385b9eb139832e8c014c13791b2eae3738f */
mlc_status m2c_f8581(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8582 */
/* @m2c source_sha256:9c3e1b68ca9a77e0f82a8768b1d349b99d24d974f481d140283155f2bd4b63bb */
mlc_status m2c_f8582(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8583 */
/* @m2c source_sha256:481cebe2e397915bf537f8b88908691ce04093e83a0440279505a206b3b9ebed */
mlc_status m2c_f8583(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8584 */
/* @m2c source_sha256:76d18765667459f7207bcd3a6c8677e4346bb393c3a03cc6d56d9998d544a74f */
mlc_status m2c_f8584(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8585 */
/* @m2c source_sha256:7b0034aa2fcdbea03b5ff7df37a264588a41c916a63ed73b073d0c3049809196 */
mlc_status m2c_f8585(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8586 */
/* @m2c source_sha256:35b647fbf5913cec3c5a743bb798416f546e8a45effcfed1304c34603534621b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8586(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8587 */
/* @m2c source_sha256:03397560d9ae5d07df841ed6b1f6ec2a9888530c9b5c29c20e54d030505a66c8 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8587(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8588 */
/* @m2c source_sha256:96f7ba4e8fa309bc07efab31e12c3d205adacab316fa405686b05d8551950711 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8588(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8589 */
/* @m2c source_sha256:13d73c1fc500de01532ce2f655f63bf26d213eaea6de8271f4b8738ba8cf0ec3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8589(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8590 */
/* @m2c source_sha256:5514504874fa97e4734eb3b10a27827e8e56af4e3e93e41d9f365fb27fe82bfd */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8590(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8591 */
/* @m2c source_sha256:70f8ef1f66d2f94ae30bc8af6a085b365f9699a5daec500df92f0d9f4a2a5df1 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8591(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8592 */
/* @m2c source_sha256:61477152b6811cbeae2f5af10716fb2bd41400e5dd1cb9c8813d87998689a876 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8592(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8593 */
/* @m2c source_sha256:20a38f207aaed76de541097d03b735f46adabe60827838d9cc29d368bbc27d64 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8593(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8594 */
/* @m2c source_sha256:fc814c4931fed117df432b00e242b15cbce8c0e82f7384336b21d60722f14cce */
mlc_status m2c_f8594(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8595 */
/* @m2c source_sha256:d1b8305ad1966ed8f32a07f9841157f9fa70984bb29aa2e5052e51bff16a332e */
mlc_status m2c_f8595(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8596 */
/* @m2c source_sha256:bba6a58dbd02bd460214ecfa1e50471c68a3ad89082b0e6743a46e0d38a9e851 */
mlc_status m2c_f8596(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8597 */
/* @m2c source_sha256:6a0893a1e53b7b84cccb79c5b41886c72c3d27fe11d5bb44bc60087a78a95ef3 */
mlc_status m2c_f8597(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8598 */
/* @m2c source_sha256:6eace37b5033ce6710e9fc912d4719f6ac0e7d86726bde27f48b17ea0ddd6f82 */
mlc_status m2c_f8598(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8599 */
/* @m2c source_sha256:f90a7f238c4c949b0c504eeba886edbe41acba09e65746651711423e97a4de28 */
mlc_status m2c_f8599(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8600 */
/* @m2c source_sha256:aa38e28d6186498676a44d667f10532308cddf8febbc6e534d70bfb2b7542c4a */
mlc_status m2c_f8600(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8601 */
/* @m2c source_sha256:28476b7e1f4221de5c121d781ca87c0bc75abc7522fa11334569d569c696c753 */
mlc_status m2c_f8601(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8602 */
/* @m2c source_sha256:a6f684637001aa5f3c702edc98699b6f07db2ce1f0f65c655b2d144d6ad71a4c */
mlc_status m2c_f8602(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8603 */
/* @m2c source_sha256:ecbe456c45455e662c7c7a4e2ba27ec9aa33784101f3cc3d72e67020d3f26538 */
mlc_status m2c_f8603(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8604 */
/* @m2c source_sha256:1a08c34592926db9dc0297ab005e07155502a6569d3bcaefd0345d688728de9f */
mlc_status m2c_f8604(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8605 */
/* @m2c source_sha256:7fd6ceceeafe79d7e73be7b79687e0bc9d6451acf484db68abebfb14c34b0b24 */
mlc_status m2c_f8605(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8606 */
/* @m2c source_sha256:6c4fe22efa49b5e393489d877a192ba7f12b8051d89000f28503c1f5971e5716 */
mlc_status m2c_f8606(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_mask_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8607 */
/* @m2c source_sha256:d8f9cccfaa209cfaf56dafbd6536aeccb687012e06fad5649d490092910f09ff */
mlc_status m2c_f8607(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_find_alloc(&x, 0, 0, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8608 */
/* @m2c source_sha256:10ac73c0dd1b55f6b8a1ccd61dba2e205fe4ed655543a49b8b082a7a83c483bc */
mlc_status m2c_f8608(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    int64_t __n1 = 0;
    /* @m2c src:2 */
    __n1 = (int64_t)((double *)k.data)[0] + 0;
    st = mlc_op_fill_alloc(1, __n1, 0, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8609 */
/* @m2c source_sha256:d1606c659f365d06b6fad060bb84695aec522c971194cac081b9aa753beef24e */
mlc_status m2c_f8609(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8610 */
/* @m2c source_sha256:5b90a576cf4a5b10b637cdb6295ba837b6d7de15474db2d9569a92a50f26ff93 */
mlc_status m2c_f8610(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_vcat_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8611 */
/* @m2c source_sha256:8e3b46c832f4571359a99d26dae5a10753d294a500471bacbe51a2419557fcf4 */
mlc_status m2c_f8611(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* @m2c src:2 */
    st = mlc_op_setdiff_alloc(&x, &x, y);
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8612 */
/* @m2c source_sha256:951b0f7c2b77f988f0ebdbe7074cce0bcdc83bf86aa28e1e639137ad8fa40fc3 */
mlc_status m2c_f8612(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8613 */
/* @m2c source_sha256:2bd17e4b26d3a75fd77619e559fea60e5fc43d8261666f83d55c0e416ec523a3 */
mlc_status m2c_f8613(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8614 */
/* @m2c source_sha256:491d39252a4967f5c61ecac187286cd45e562b416f70219f88d3fc7308a884d5 */
mlc_status m2c_f8614(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8615 */
/* @m2c source_sha256:fb89e30ece540925586498176691285005de9cfbb17e5437d97d044fb9a952eb */
mlc_status m2c_f8615(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mul(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8616 */
/* @m2c source_sha256:0caef3f9da0cf912abccbb8105118b00a7b83bbd5baf49071f764db57ca59d7d */
mlc_status m2c_f8616(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8617 */
/* @m2c source_sha256:287ebd4dfc11348f4664b7e5287b056bba7946d261f897c0713a645d308a5b8f */
mlc_status m2c_f8617(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8618 */
/* @m2c source_sha256:14c7528b1655165b2767e566bf430959699cbdf3a5a67e51c210f4e9e0f5684c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8618(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_ceil(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8619 */
/* @m2c source_sha256:f92e7c4fcf02ba17d5bafc3fa143dcf657946dc85bfa456da6879252b94274e3 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8619(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_tan(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8620 */
/* @m2c source_sha256:d72f4f8d5ec89bb68533d28c191f04cf702567c50b3934d75653f93975d0aaac */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8620(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log2(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8621 */
/* @m2c source_sha256:56678d8376f168e5d08dc289db95f904d54adca452a17a692cf6f097b6126dc0 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8621(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log10(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8622 */
/* @m2c source_sha256:7214fb2aef2f83a9b7956d5fdd371c59bad34c27cbd8d8515e298fa8e3da6900 */
mlc_status m2c_f8622(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8623 */
/* @m2c source_sha256:a6c7b9693668e244acb1e24673c64e081e05f00b5085b41cdb8ebe5a92b3cfab */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8623(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_div(&x, &k, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8624 */
/* @m2c source_sha256:eb169d87bb7f3aef7344b5ae94550bdb37dd9a031427f46222eaabc1c9847d71 */
mlc_status m2c_f8624(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8625 */
/* @m2c source_sha256:072cff8e820cac385ab09b57bdf1d6bce5332e0e42df6478653eecb1c181299a */
mlc_status m2c_f8625(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8626 */
/* @m2c source_sha256:b81d51482ea24f7a4196bc7daf06fdc36ab05f700ccbf970f5b04d8478c109ff */
mlc_status m2c_f8626(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8627 */
/* @m2c source_sha256:00e2c5903825fa1582b2c3f1a36fb509d59964d1159018fff5bc2cea8460e51e */
mlc_status m2c_f8627(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8628 */
/* @m2c source_sha256:d4ca4e5a8300c05e8a1b81c55574ea0a55051d7a7b0d8d24c7380a64b75e32bf */
mlc_status m2c_f8628(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_colrange(&x, (int64_t)1, (int64_t)2, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8629 */
/* @m2c source_sha256:02053f260f40973438f457985996d98c08ccf442fd19cfc4134e3fd83c4ade17 */
mlc_status m2c_f8629(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    int64_t __j1 = 0;
    int64_t __j2 = 0;
    /* @m2c src:2 */
    /* TODO(setb): __j1 的操作数不是 i64 标量 */
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8630 */
/* @m2c source_sha256:89704283efc8bed08eeb324a7daf75461ce209265bf32e85ba6c45e236a4ebb0 */
mlc_status m2c_f8630(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal(&x, &x, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8631 */
/* @m2c source_sha256:29e509280cea8f55099c9d50f1882b552bc980d7d2d84725df4c1dcc40a75add */
mlc_status m2c_f8631(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    if (mlc_op_isequal_k(&x, 1, y) != MLC_OK) { return MLC_ERR; }
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8632 */
/* @m2c source_sha256:f27e41b2b24a4df9cc21461e46cb9e673f2b9ff87117fa704005dbb49750f628 */
mlc_status m2c_f8632(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8633 */
/* @m2c source_sha256:18fad398957fbc011a7a2ee6355218104b11209f9987918183d503f117bfb589 */
mlc_status m2c_f8633(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8634 */
/* @m2c source_sha256:f05f962c797b48e9e906dd94c604b6a39f7890d3e1a44c87ae0ed1a1a5775d36 */
mlc_status m2c_f8634(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isnumeric(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8635 */
/* @m2c source_sha256:1a3679d40895674b7b3cd5196ccab427877a07a1170572784a845c25c7e023ca */
mlc_status m2c_f8635(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isreal(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8636 */
/* @m2c source_sha256:b2c31927d0e2a697517e538cae47c6bfb47b453e54a36465578bbbe6e50f72c2 */
mlc_status m2c_f8636(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_nnz(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8637 */
/* @m2c source_sha256:f6eeda901a1f5834e3fb9b8926ed07c0cc4f6cc1fb404d45f3a1051ed40c3836 */
mlc_status m2c_f8637(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8640 */
/* @m2c source_sha256:8e363235d75257735e41027e84a90082d2f1c3b2b8b1678d6708e47c2e8a80ef */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8640(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8641 */
/* @m2c source_sha256:51b348233a5a7075c71110eca1a7ae1d6f04acfd17a9bcd3c8f1ec430edb3a9c */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8641(mlc_array x, mlc_array k, mlc_array *y) {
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
    ((double *)m2c_k4.data)[0] = 1;
    /* @m2c src:5 */
    mlc_array m2c_k5;
    if (mlc_array_init(&m2c_k5, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    ((double *)m2c_k5.data)[0] = 7;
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8642 */
/* @m2c source_sha256:f1bcaba707279f127c0d44b83ba798fd59b4e9618ef638e071884097d29eaa1b */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8642(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8643 */
/* @m2c source_sha256:f075cbf3e2314d2189b3372e6fe2f5841feb790e4173c6018d46c3e868d71735 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8643(mlc_array x, mlc_array k, mlc_array *y) {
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

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8644 */
/* @m2c source_sha256:c4d5b346844919c1d7ad42dccf9fbbc516e514801deb062b8b7b8f7c3a3b5e46 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8644(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_add(&x, &x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8645 */
/* @m2c source_sha256:b8dfc5afbd0cf1ee30234aafe63fc80a7eac06af582fde5b30f7426e3cf207fe */
mlc_status m2c_f8645(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_sum(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8646 */
/* @m2c source_sha256:2c1111b6a767798f22effcf32f4d4d89018fe5875f153aea9af70ede8173669e */
mlc_status m2c_f8646(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_mean(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8647 */
/* @m2c source_sha256:0af97c5c671b6babd83a7c4afa20dbdccb82a87b7680f24616c44ccd667d92b1 */
mlc_status m2c_f8647(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_max(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8648 */
/* @m2c source_sha256:27ed9a67e648a671d6c320b61642634b7a5b68df79debd12327431f7c56361c5 */
mlc_status m2c_f8648(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_min(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8649 */
/* @m2c source_sha256:66a33e472bab695aa2741e9c9d47dc5798d0cc2f3debcc5c70d44e53d8063b46 */
mlc_status m2c_f8649(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8650 */
/* @m2c source_sha256:5d5b0454c4471f37b9519ee01768f9f18036805cdf4169fa638b655e50c77787 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8650(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_abs(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8651 */
/* @m2c source_sha256:c446333de89579d8993c7d77c7c1231b24f287dc9245f14fe81c7d71af449b91 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8651(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sqrt(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8652 */
/* @m2c source_sha256:ae06d1348d04f54773d53b5dd6bc87cb50b8c9fc05c24dd167c008e3580fa639 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8652(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_sin(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8653 */
/* @m2c source_sha256:bcfcb2cfc158ed03d8a9c3923237688a58ef556ae38549d00c9579c52058bd73 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8653(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_cos(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8654 */
/* @m2c source_sha256:b51e0bd5d4ac6ba3a84d9c5f8a0f7fbb3c9982debcc5501323ee37012bf5e648 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8654(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_exp(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8655 */
/* @m2c source_sha256:38ee92534d94af19e638eb00c2547913825c307eceb78fb72bd386a59f05c878 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8655(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_log(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8656 */
/* @m2c source_sha256:8232b38deb8a0867c785a60cc8e27652e96c6746b036fa5b4624734246ec86a7 */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8656(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_floor(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8657 */
/* @m2c source_sha256:3b38318568152d5d3ce8386a280347b624fc28e1f67cf8fc93906773f46d977a */
/* @m2c arg-shape x 4 */
/* @m2c arg-shape k 4 */
/* @m2c ret-shape y 4 */
mlc_status m2c_f8657(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:5 */
    st = mlc_op_round(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8658 */
/* @m2c source_sha256:45df0838ad95dcc9f474a29a8b08324620da56f1d3ddb236cfe6754ae347996e */
mlc_status m2c_f8658(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8659 */
/* @m2c source_sha256:95029fe5804b47689cb40885d7588137e9ee0f3bfe56eb0726a1fa524d7cf58b */
mlc_status m2c_f8659(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_numel(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8660 */
/* @m2c source_sha256:9edbd69218d2adbae7d75d7330c82eb2b38e70213ecd8b2439c5780dcfb4c39c */
mlc_status m2c_f8660(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_length(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8661 */
/* @m2c source_sha256:78c8e5124b63f93b5949571c059bacd48638df75caf0583d5e76580092878760 */
mlc_status m2c_f8661(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_size_dim(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8662 */
/* @m2c source_sha256:48ce75ddea4c16bed873e619dd1ed9275c2109201a37931f5a454ae25687f323 */
mlc_status m2c_f8662(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_isempty(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8663 */
/* @m2c source_sha256:837cc06a61e949feaf340acb6d5c1010d00aa06d04c833d770ec60784caaf623 */
mlc_status m2c_f8663(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_all(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8664 */
/* @m2c source_sha256:99615e80ceef694a8cdcfead6724df4c9f4ce1b0f82ee14070c399235ea98639 */
mlc_status m2c_f8664(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_any(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8665 */
/* @m2c source_sha256:597b0515d9f2395d94c6ed946541c44b2df51a5b98e85211596069e698270923 */
mlc_status m2c_f8665(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){1}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_index(&x, (int64_t)1, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8666 */
/* @m2c source_sha256:67ee00def48fdcc3812b0be6e484226fa179c3905e6e2ca3c20aa8284886db13 */
mlc_status m2c_f8666(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8667 */
/* @m2c source_sha256:b4a2f78fc4943997e19ccc0d9ea317f39bba9608b3521ce1838af5522c1d781f */
mlc_status m2c_f8667(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8668 */
/* @m2c source_sha256:7a87ff168acee8b21511e1a756cf0319aa6e642ee7ef956a069bf4fe9cf67b7f */
mlc_status m2c_f8668(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    if (mlc_array_init(y, MLC_F64, 1, (int64_t[]){0}) != MLC_OK) { return MLC_ERR; }
    /* @m2c src:2 */
    st = mlc_op_transpose(&x, y);
    if (st != MLC_OK) { return st; }
    return st;
}

/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：f8669 */
/* @m2c source_sha256:8cddddf878ab87c5c4d5024d4a87dd62f0409ac237ba505d720799e7f7683ad7 */
mlc_status m2c_f8669(mlc_array x, mlc_array k, mlc_array *y) {
    mlc_status st = MLC_OK;
    (void)st;
    /* TODO(ret): 推断不出 y 的形状（需要形状标注）*/
    return MLC_UNIMPLEMENTED;
}


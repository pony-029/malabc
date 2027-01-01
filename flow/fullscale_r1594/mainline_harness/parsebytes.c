#include "pb.h"
#include <stdio.h>
#include <string.h>
static void dump(const char *tag, const char *n, const mlc_array *a) {
    printf("%s.%s=", tag, n);
    for (int64_t i = 0; i < mlc_array_numel(a); ++i)
        printf("%s%.17g", i ? "," : "", ((const double *)a->data)[i]);
    printf("\n");
}
static int run_case(const char *tag, double lenv, const double *b, int n, double idxv) {
    mlc_array len={0}, bytes={0}, idx={0}, out={0}, idx_out={0};
    mlc_array_init(&len,MLC_F64,1,(int64_t[]){1}); ((double*)len.data)[0]=lenv;
    mlc_array_init(&bytes,MLC_F64,1,(int64_t[]){n}); memcpy(bytes.data,b,(size_t)n*sizeof(double));
    mlc_array_init(&idx,MLC_F64,1,(int64_t[]){1}); ((double*)idx.data)[0]=idxv;
    mlc_status st=m2c_parsebytes(len,bytes,idx,&out,&idx_out);
    printf("%s.status=%s\n", tag, mlc_status_string(st));
    if (st==MLC_OK) { dump(tag,"out",&out); dump(tag,"idx_out",&idx_out); }
    mlc_array_free(&len); mlc_array_free(&bytes); mlc_array_free(&idx);
    mlc_array_free(&out); mlc_array_free(&idx_out);
    return st==MLC_OK?0:1;
}
int main(void) {
    double a[4]={10,20,30,40};
    double b[3]={5,6,7};
    int bad = 0;
    bad += run_case("case1", 2, a, 4, 1);
    bad += run_case("case2", 1, b, 3, 2);
    bad += run_case("case3", 1, b, 3, 3);
    return bad ? 1 : 0;
}

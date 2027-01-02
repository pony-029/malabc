#include "ypush.h"
#include <stdio.h>
#include <string.h>
static void dump(const char *tag, const char *n, const mlc_array *a) {
    printf("%s.%s=", tag, n);
    for (int64_t i = 0; i < mlc_array_numel(a); ++i)
        printf("%s%.17g", i ? "," : "", ((const double *)a->data)[i]);
    printf("\n");
}
static int run_case(const char *tag, const double *si, int64_t n,
                    int64_t rows, int64_t cols, double pv) {
    mlc_array stackin = {0}, p = {0}, stack = {0};
    int64_t d2[2] = {rows, cols};
    if (n > 1 && rows == n)
        mlc_array_init(&stackin, MLC_F64, 2, d2);
    else {
        int64_t d1[1] = {rows};
        mlc_array_init(&stackin, MLC_F64, 1, d1);
    }
    if (n > 0)
        memcpy(stackin.data, si, (size_t)n * sizeof(double));
    mlc_array_init(&p, MLC_F64, 1, (int64_t[]){1});
    ((double *)p.data)[0] = pv;
    mlc_status st = m2c_push(stackin, p, &stack);
    printf("%s.status=%s\n", tag, mlc_status_string(st));
    if (st == MLC_OK) dump(tag, "stack", &stack);
    mlc_array_free(&stackin); mlc_array_free(&p); mlc_array_free(&stack);
    return st == MLC_OK ? 0 : 1;
}
int main(void) {
    double a[1] = {2.0};
    double b[1] = {4.0};
    double c[2] = {2.0, 3.0};
    int bad = 0;
    bad += run_case("case1", a, 1, 1, 1, 1.0);
    bad += run_case("case2", b, 1, 1, 1, 9.0);
    bad += run_case("case3", c, 2, 2, 1, 1.0);
    return bad ? 1 : 0;
}

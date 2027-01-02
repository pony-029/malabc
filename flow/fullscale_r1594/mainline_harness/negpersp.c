#include "npersp.h"
#include <stdio.h>
#include <string.h>
static void dump(const char *tag, const char *n, const mlc_array *a) {
    printf("%s.%s=", tag, n);
    for (int64_t i = 0; i < mlc_array_numel(a); ++i)
        printf("%s%.17g", i ? "," : "", ((const double *)a->data)[i]);
    printf("\n");
}
static int run_case(const char *tag, double x0, double x1) {
    mlc_array x = {0}, z = {0};
    int64_t d[1] = {2};
    mlc_array_init(&x, MLC_F64, 1, d);
    ((double *)x.data)[0] = x0;
    ((double *)x.data)[1] = x1;
    mlc_status st = m2c_negated_perspective_log(x, &z);
    printf("%s.status=%s\n", tag, mlc_status_string(st));
    if (st == MLC_OK) dump(tag, "z", &z);
    mlc_array_free(&x); mlc_array_free(&z);
    return st == MLC_OK ? 0 : 1;
}
int main(void) {
    int bad = 0;
    bad += run_case("case1", 2.0, 1.0);
    bad += run_case("case2", 0.0, 1.0);
    bad += run_case("case3", 1.0, 2.0);
    bad += run_case("case4", 3.0, 4.0);
    return bad ? 1 : 0;
}

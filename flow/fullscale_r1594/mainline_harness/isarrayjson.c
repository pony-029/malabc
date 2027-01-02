#include "isarr.h"
#include <stdio.h>
#include <string.h>
static int run_case(const char *tag, const double *v, int64_t n) {
    mlc_array data = {0}, isarr = {0};
    if (n > 0) {
        mlc_array_init(&data, MLC_F64, 1, (int64_t[]){n});
        memcpy(data.data, v, (size_t)n * sizeof(double));
    } else {
        mlc_array_init(&data, MLC_F64, 1, (int64_t[]){0});
    }
    mlc_status st = m2c_isarray_json(data, &isarr);
    printf("%s.status=%s\n", tag, mlc_status_string(st));
    if (st == MLC_OK) printf("%s.isarr=%.17g\n", tag, ((double *)isarr.data)[0]);
    mlc_array_free(&data); mlc_array_free(&isarr);
    return st == MLC_OK ? 0 : 1;
}
int main(void) {
    double a[3] = {1.0, 2.0, 3.0};
    double b[1] = {5.0};
    int bad = 0;
    bad += run_case("case1", a, 3);
    bad += run_case("case2", b, 1);
    bad += run_case("case3", 0, 0);
    return bad ? 1 : 0;
}

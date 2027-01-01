#include "signal_toolkit.h"
#include <stdio.h>
#include <string.h>
static void dump(const char *n, const mlc_array *a) {
    printf("%s=", n);
    for (int64_t i = 0; i < mlc_array_numel(a); ++i)
        printf("%s%.17g", i ? "," : "", ((const double *)a->data)[i]);
    printf("\n");
}
int main(void) {
    mlc_array sig = {0}, sp = {0}, nr = {0}, pf = {0}, out1 = {0}, out2 = {0};
    double s[6] = {1,2,3,4,5,6};
    mlc_array_init(&sig, MLC_F64, 1, (int64_t[]){6});
    memcpy(sig.data, s, sizeof(s));
    mlc_array_init(&sp, MLC_F64, 1, (int64_t[]){1}); ((double *)sp.data)[0] = 3;
    mlc_array_init(&nr, MLC_F64, 1, (int64_t[]){1}); ((double *)nr.data)[0] = 2;
    mlc_array_init(&pf, MLC_F64, 1, (int64_t[]){1}); ((double *)pf.data)[0] = 0;
    mlc_status st = m2c_timeSynchronousAverage(sig, sp, nr, pf, &out1, &out2);
    printf("status=%s\n", mlc_status_string(st));
    if (st == MLC_OK) { dump("signalSync", &out1); dump("angleVecSync", &out2); }
    return st == MLC_OK ? 0 : 1;
}

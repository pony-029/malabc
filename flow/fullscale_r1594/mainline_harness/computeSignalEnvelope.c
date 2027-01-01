#include "signal_toolkit.h"
#include <stdio.h>
#include <string.h>
static void dump(const char *tag, const char *n, const mlc_array *a) {
    printf("%s.%s=", tag, n);
    for (int64_t i = 0; i < mlc_array_numel(a); ++i)
        printf("%s%.17g", i ? "," : "", ((const double *)a->data)[i]);
    printf("\n");
}
static int run_case(const char *tag, const double *s, int n, double fsv, double pflag) {
    mlc_array sig = {0}, fs = {0}, pf = {0}, out1 = {0}, out2 = {0};
    mlc_array_init(&sig, MLC_F64, 1, (int64_t[]){n});
    memcpy(sig.data, s, (size_t)n * sizeof(double));
    mlc_array_init(&fs, MLC_F64, 1, (int64_t[]){1}); ((double *)fs.data)[0] = fsv;
    mlc_array_init(&pf, MLC_F64, 1, (int64_t[]){1}); ((double *)pf.data)[0] = pflag;
    mlc_status st = m2c_computeSignalEnvelope(sig, fs, pf, &out1, &out2);
    printf("%s.status=%s\n", tag, mlc_status_string(st));
    if (st == MLC_OK) { dump(tag, "signalEnvelope", &out1); dump(tag, "timeVec", &out2); }
    mlc_array_free(&sig); mlc_array_free(&fs); mlc_array_free(&pf);
    mlc_array_free(&out1); mlc_array_free(&out2);
    return st == MLC_OK ? 0 : 1;
}
int main(void) {
    double a[4] = {1,0,-1,0};
    double b[4] = {1,2,3,4};
    int bad = 0;
    bad += run_case("case1", a, 4, 2, 0);
    bad += run_case("case2", b, 4, 4, 0);
    bad += run_case("case3", a, 4, 2, 1);
    return bad ? 1 : 0;
}

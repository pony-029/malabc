#include "yamlcolon.h"
#include <stdio.h>
#include <string.h>
static void dump(const char *tag, const char *n, const mlc_array *a) {
    printf("%s.%s=", tag, n);
    for (int64_t i = 0; i < mlc_array_numel(a); ++i)
        printf("%s%.17g", i ? "," : "", ((const double *)a->data)[i]);
    printf("\n");
}
static int run_case(const char *tag, const char *s, double sp, double ep) {
    int n = (int)strlen(s);
    mlc_array inputstr = {0}, startpos = {0}, endpos = {0}, colonpos = {0};
    mlc_array_init(&inputstr, MLC_F64, 1, (int64_t[]){n});
    for (int i = 0; i < n; ++i)
        ((double *)inputstr.data)[i] = (double)(unsigned char)s[i];
    mlc_array_init(&startpos, MLC_F64, 1, (int64_t[]){1});
    ((double *)startpos.data)[0] = sp;
    mlc_array_init(&endpos, MLC_F64, 1, (int64_t[]){1});
    ((double *)endpos.data)[0] = ep;
    mlc_status st = m2c_yaml_find_colon(inputstr, startpos, endpos, &colonpos);
    printf("%s.status=%s\n", tag, mlc_status_string(st));
    if (st == MLC_OK) dump(tag, "colonpos", &colonpos);
    mlc_array_free(&inputstr); mlc_array_free(&startpos);
    mlc_array_free(&endpos); mlc_array_free(&colonpos);
    return st == MLC_OK ? 0 : 1;
}
int main(void) {
    int bad = 0;
    bad += run_case("case1", "key: value", 1, 10);
    bad += run_case("case2", "\"a:b\": c", 1, 8);
    bad += run_case("case3", "abc", 1, 3);
    bad += run_case("case4", "'a:b': c", 1, 8);
    bad += run_case("case5", "a\\:b: c", 1, 7);
    bad += run_case("case6", "k:v", 1, 3);
    return bad ? 1 : 0;
}

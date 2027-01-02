#include "yamlrem.h"
#include <stdio.h>
#include <string.h>
static void dump(const char *tag, const char *n, const mlc_array *a) {
    printf("%s.%s=", tag, n);
    for (int64_t i = 0; i < mlc_array_numel(a); ++i)
        printf("%s%.17g", i ? "," : "", ((const double *)a->data)[i]);
    printf("\n");
}
static int run_case(const char *tag, const char *s, double vs, double ve) {
    int n = (int)strlen(s);
    mlc_array inputstr = {0}, valstart = {0}, valend = {0}, valend_out = {0};
    mlc_array_init(&inputstr, MLC_F64, 1, (int64_t[]){n});
    for (int i = 0; i < n; ++i)
        ((double *)inputstr.data)[i] = (double)(unsigned char)s[i];
    mlc_array_init(&valstart, MLC_F64, 1, (int64_t[]){1});
    ((double *)valstart.data)[0] = vs;
    mlc_array_init(&valend, MLC_F64, 1, (int64_t[]){1});
    ((double *)valend.data)[0] = ve;
    mlc_status st = m2c_yaml_remove_comment_end(inputstr, valstart, valend, &valend_out);
    printf("%s.status=%s\n", tag, mlc_status_string(st));
    if (st == MLC_OK) dump(tag, "valend", &valend_out);
    mlc_array_free(&inputstr); mlc_array_free(&valstart);
    mlc_array_free(&valend); mlc_array_free(&valend_out);
    return st == MLC_OK ? 0 : 1;
}
int main(void) {
    int bad = 0;
    bad += run_case("case1", "abc # comment", 1, 13);
    bad += run_case("case2", "a#b", 1, 3);
    bad += run_case("case3", "\"a#b\" # c", 1, 9);
    bad += run_case("case4", "abcdef", 1, 6);
    bad += run_case("case5", "a  # b", 1, 6);
    bad += run_case("case6", "a\\#b # c", 1, 8);
    bad += run_case("case7", "abc#", 1, 4);
    return bad ? 1 : 0;
}

/* 由 m2c 生成的 C 自测（ctest）。 */
#include "demo.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static double m2c_rt_default(int64_t i) {
    static int inited = 0;
    static double scale = 1.0, offset = 1.0;
    if (!inited) {
        const char *s = getenv("M2C_INPUT_SCALE");
        const char *o = getenv("M2C_INPUT_OFFSET");
        if (s != NULL) { scale = atof(s); }
        if (o != NULL) { offset = atof(o); }
        inited = 1;
    }
    return (double)i * scale + offset;
}

static int m2c_rt_fail = 0;

static void m2c_rt_check(const char *cname, const char *fname,
                      const mlc_array *a, const char *want,
                      int64_t want_n) {
    /* 先比长度：动态形状下「长度对但内容错」与「长度就错」要分开报 */
    if (mlc_array_numel(a) != want_n) {
        printf("FAIL [%s] %s: 元素个数 %lld，期望 %lld\n",
               cname, fname, (long long)mlc_array_numel(a),
               (long long)want_n);
        m2c_rt_fail = 1;
        return;
    }
    char got[512];
    size_t off = 0;
    int64_t n = mlc_array_numel(a);
    got[0] = 0;
    for (int64_t m2c_ii = 0; m2c_ii < n; ++m2c_ii) {
        off += (size_t)snprintf(got + off, sizeof(got) - off,
                                " %.17g", ((const double *)a->data)[m2c_ii]);
        if (off >= sizeof(got)) break;
    }
    const char *trimmed = got;
    while (*trimmed == ' ') ++trimmed;
    if (strcmp(trimmed, want) != 0) {
        printf("FAIL [%s] %s: got[%s] want[%s]\n",
               cname, fname, trimmed, want);
        m2c_rt_fail = 1;
    } else {
        printf("ok   [%s] %s:%s\n", cname, fname, trimmed);
    }
}

int main(void) {
    return m2c_rt_fail;
}

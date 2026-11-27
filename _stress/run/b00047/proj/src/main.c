/* 由 m2c 生成的演示入口。
   输入优先级：夹具文件（按参数名）> 默认 a[i]=i+1 / 2。 */
#include "b00047.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 夹具：按**参数名**给值，例如  x = 10 20 30  */
#define M2C_MAX_NAMES 8
#define M2C_MAX_VALS 32
typedef struct { char name[64]; double vals[M2C_MAX_VALS]; int n; } m2c_rt_fix;
static m2c_rt_fix m2c_rt_fx[M2C_MAX_NAMES];
static int m2c_rt_nfx = 0;

static void m2c_rt_load(const char *path) {
    FILE *fp = fopen(path, "r");
    char line[1024];
    if (fp == NULL) {
        printf("fixture: cannot open %s\n", path);
        return;
    }
    {
        /* 跳过 UTF-8 BOM（EF BB BF）：Windows 记事本 / PowerShell 默认会写，
         * 不跳过的话它粘在第一行参数名前面，导致该参数**静默退回默认值**。 */
        int c0 = fgetc(fp);
        int c1 = (c0 == 0xEF) ? fgetc(fp) : -1;
        int c2 = (c1 == 0xBB) ? fgetc(fp) : -1;
        if (!(c0 == 0xEF && c1 == 0xBB && c2 == 0xBF)) {
            if (c2 >= 0) { ungetc(c2, fp); }
            if (c1 >= 0) { ungetc(c1, fp); }
            if (c0 >= 0) { ungetc(c0, fp); }
        }
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *p = line;
        char *nm;
        int k = 0;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '#' || *p == '\0' || *p == '\r' || *p == '\n') continue;
        if (m2c_rt_nfx >= M2C_MAX_NAMES) break;
        nm = m2c_rt_fx[m2c_rt_nfx].name;
        while (*p && *p != '=' && *p != ':' && k < 63) nm[k++] = *p++;
        while (k > 0 && (nm[k - 1] == ' ' || nm[k - 1] == '\t')) --k;
        nm[k] = '\0';
        if (*p == '=' || *p == ':') ++p;
        m2c_rt_fx[m2c_rt_nfx].n = 0;
        for (;;) {
            char *end = NULL;
            double v;
            while (*p == ' ' || *p == '\t' || *p == ',') ++p;
            if (*p == '\0' || *p == '\r' || *p == '\n') break;
            v = strtod(p, &end);
            if (end == p) break;
            if (m2c_rt_fx[m2c_rt_nfx].n < M2C_MAX_VALS) {
                m2c_rt_fx[m2c_rt_nfx].vals[m2c_rt_fx[m2c_rt_nfx].n++] = v;
            }
            p = end;
        }
        ++m2c_rt_nfx;
    }
    fclose(fp);
}

/* 返回该名字的值个数（0 = 没给）。 */
static int m2c_rt_get(const char *name, double *out, int max) {
    int i, k;
    for (i = 0; i < m2c_rt_nfx; ++i) {
        if (strcmp(m2c_rt_fx[i].name, name) == 0) {
            for (k = 0; k < m2c_rt_fx[i].n && k < max; ++k) out[k] = m2c_rt_fx[i].vals[k];
            return k;
        }
    }
    return 0;
}

static void m2c_rt_print(const mlc_array *a) {
    int64_t n = mlc_array_numel(a);
    for (int64_t m2c_ii = 0; m2c_ii < n; ++m2c_ii) {
        printf(" %.17g", ((const double *)a->data)[m2c_ii]);
    }
}

static double vals[M2C_MAX_VALS];

static int m2c_rt_run_all(void) {
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19406(x, k, &y);
        if (st != MLC_OK) {
            printf("f19406: %s\n", mlc_status_string(st));
        } else {
            printf("f19406:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19407(x, k, &y);
        if (st != MLC_OK) {
            printf("f19407: %s\n", mlc_status_string(st));
        } else {
            printf("f19407:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19408(x, k, &y);
        if (st != MLC_OK) {
            printf("f19408: %s\n", mlc_status_string(st));
        } else {
            printf("f19408:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19409(x, k, &y);
        if (st != MLC_OK) {
            printf("f19409: %s\n", mlc_status_string(st));
        } else {
            printf("f19409:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19410: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19411(x, k, &y);
        if (st != MLC_OK) {
            printf("f19411: %s\n", mlc_status_string(st));
        } else {
            printf("f19411:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19412(x, k, &y);
        if (st != MLC_OK) {
            printf("f19412: %s\n", mlc_status_string(st));
        } else {
            printf("f19412:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19413(x, k, &y);
        if (st != MLC_OK) {
            printf("f19413: %s\n", mlc_status_string(st));
        } else {
            printf("f19413:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19414(x, k, &y);
        if (st != MLC_OK) {
            printf("f19414: %s\n", mlc_status_string(st));
        } else {
            printf("f19414:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19415(x, k, &y);
        if (st != MLC_OK) {
            printf("f19415: %s\n", mlc_status_string(st));
        } else {
            printf("f19415:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19416(x, k, &y);
        if (st != MLC_OK) {
            printf("f19416: %s\n", mlc_status_string(st));
        } else {
            printf("f19416:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19417(x, k, &y);
        if (st != MLC_OK) {
            printf("f19417: %s\n", mlc_status_string(st));
        } else {
            printf("f19417:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19418: skipped (no shape)\n");
    printf("f19419: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19420(x, k, &y);
        if (st != MLC_OK) {
            printf("f19420: %s\n", mlc_status_string(st));
        } else {
            printf("f19420:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19421: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19422(x, k, &y);
        if (st != MLC_OK) {
            printf("f19422: %s\n", mlc_status_string(st));
        } else {
            printf("f19422:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19423(x, k, &y);
        if (st != MLC_OK) {
            printf("f19423: %s\n", mlc_status_string(st));
        } else {
            printf("f19423:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19424(x, k, &y);
        if (st != MLC_OK) {
            printf("f19424: %s\n", mlc_status_string(st));
        } else {
            printf("f19424:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19425: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19426(x, k, &y);
        if (st != MLC_OK) {
            printf("f19426: %s\n", mlc_status_string(st));
        } else {
            printf("f19426:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19427(x, k, &y);
        if (st != MLC_OK) {
            printf("f19427: %s\n", mlc_status_string(st));
        } else {
            printf("f19427:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19428(x, k, &y);
        if (st != MLC_OK) {
            printf("f19428: %s\n", mlc_status_string(st));
        } else {
            printf("f19428:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19429(x, k, &y);
        if (st != MLC_OK) {
            printf("f19429: %s\n", mlc_status_string(st));
        } else {
            printf("f19429:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19430(x, k, &y);
        if (st != MLC_OK) {
            printf("f19430: %s\n", mlc_status_string(st));
        } else {
            printf("f19430:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19431(x, k, &y);
        if (st != MLC_OK) {
            printf("f19431: %s\n", mlc_status_string(st));
        } else {
            printf("f19431:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19432(x, k, &y);
        if (st != MLC_OK) {
            printf("f19432: %s\n", mlc_status_string(st));
        } else {
            printf("f19432:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19433(x, k, &y);
        if (st != MLC_OK) {
            printf("f19433: %s\n", mlc_status_string(st));
        } else {
            printf("f19433:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19434(x, k, &y);
        if (st != MLC_OK) {
            printf("f19434: %s\n", mlc_status_string(st));
        } else {
            printf("f19434:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19435(x, k, &y);
        if (st != MLC_OK) {
            printf("f19435: %s\n", mlc_status_string(st));
        } else {
            printf("f19435:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19436(x, k, &y);
        if (st != MLC_OK) {
            printf("f19436: %s\n", mlc_status_string(st));
        } else {
            printf("f19436:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19437(x, k, &y);
        if (st != MLC_OK) {
            printf("f19437: %s\n", mlc_status_string(st));
        } else {
            printf("f19437:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19438: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19439(x, k, &y);
        if (st != MLC_OK) {
            printf("f19439: %s\n", mlc_status_string(st));
        } else {
            printf("f19439:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19440(x, k, &y);
        if (st != MLC_OK) {
            printf("f19440: %s\n", mlc_status_string(st));
        } else {
            printf("f19440:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19441: skipped (no shape)\n");
    printf("f19442: skipped (no shape)\n");
    printf("f19443: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19444(x, k, &y);
        if (st != MLC_OK) {
            printf("f19444: %s\n", mlc_status_string(st));
        } else {
            printf("f19444:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19445(x, k, &y);
        if (st != MLC_OK) {
            printf("f19445: %s\n", mlc_status_string(st));
        } else {
            printf("f19445:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19446(x, k, &y);
        if (st != MLC_OK) {
            printf("f19446: %s\n", mlc_status_string(st));
        } else {
            printf("f19446:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19447(x, k, &y);
        if (st != MLC_OK) {
            printf("f19447: %s\n", mlc_status_string(st));
        } else {
            printf("f19447:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19448: skipped (no shape)\n");
    printf("f19449: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19450(x, k, &y);
        if (st != MLC_OK) {
            printf("f19450: %s\n", mlc_status_string(st));
        } else {
            printf("f19450:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19451(x, k, &y);
        if (st != MLC_OK) {
            printf("f19451: %s\n", mlc_status_string(st));
        } else {
            printf("f19451:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19452(x, k, &y);
        if (st != MLC_OK) {
            printf("f19452: %s\n", mlc_status_string(st));
        } else {
            printf("f19452:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19453(x, k, &y);
        if (st != MLC_OK) {
            printf("f19453: %s\n", mlc_status_string(st));
        } else {
            printf("f19453:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19456(x, k, &y);
        if (st != MLC_OK) {
            printf("f19456: %s\n", mlc_status_string(st));
        } else {
            printf("f19456:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19457(x, k, &y);
        if (st != MLC_OK) {
            printf("f19457: %s\n", mlc_status_string(st));
        } else {
            printf("f19457:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19458(x, k, &y);
        if (st != MLC_OK) {
            printf("f19458: %s\n", mlc_status_string(st));
        } else {
            printf("f19458:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19459(x, k, &y);
        if (st != MLC_OK) {
            printf("f19459: %s\n", mlc_status_string(st));
        } else {
            printf("f19459:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19460(x, k, &y);
        if (st != MLC_OK) {
            printf("f19460: %s\n", mlc_status_string(st));
        } else {
            printf("f19460:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19461(x, k, &y);
        if (st != MLC_OK) {
            printf("f19461: %s\n", mlc_status_string(st));
        } else {
            printf("f19461:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19462(x, k, &y);
        if (st != MLC_OK) {
            printf("f19462: %s\n", mlc_status_string(st));
        } else {
            printf("f19462:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19463(x, k, &y);
        if (st != MLC_OK) {
            printf("f19463: %s\n", mlc_status_string(st));
        } else {
            printf("f19463:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19464(x, k, &y);
        if (st != MLC_OK) {
            printf("f19464: %s\n", mlc_status_string(st));
        } else {
            printf("f19464:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19465: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19466(x, k, &y);
        if (st != MLC_OK) {
            printf("f19466: %s\n", mlc_status_string(st));
        } else {
            printf("f19466:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19467(x, k, &y);
        if (st != MLC_OK) {
            printf("f19467: %s\n", mlc_status_string(st));
        } else {
            printf("f19467:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19468(x, k, &y);
        if (st != MLC_OK) {
            printf("f19468: %s\n", mlc_status_string(st));
        } else {
            printf("f19468:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19469(x, k, &y);
        if (st != MLC_OK) {
            printf("f19469: %s\n", mlc_status_string(st));
        } else {
            printf("f19469:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19470(x, k, &y);
        if (st != MLC_OK) {
            printf("f19470: %s\n", mlc_status_string(st));
        } else {
            printf("f19470:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19471(x, k, &y);
        if (st != MLC_OK) {
            printf("f19471: %s\n", mlc_status_string(st));
        } else {
            printf("f19471:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19472(x, k, &y);
        if (st != MLC_OK) {
            printf("f19472: %s\n", mlc_status_string(st));
        } else {
            printf("f19472:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19473(x, k, &y);
        if (st != MLC_OK) {
            printf("f19473: %s\n", mlc_status_string(st));
        } else {
            printf("f19473:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19474: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19475(x, k, &y);
        if (st != MLC_OK) {
            printf("f19475: %s\n", mlc_status_string(st));
        } else {
            printf("f19475:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19476(x, k, &y);
        if (st != MLC_OK) {
            printf("f19476: %s\n", mlc_status_string(st));
        } else {
            printf("f19476:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19477(x, k, &y);
        if (st != MLC_OK) {
            printf("f19477: %s\n", mlc_status_string(st));
        } else {
            printf("f19477:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19478(x, k, &y);
        if (st != MLC_OK) {
            printf("f19478: %s\n", mlc_status_string(st));
        } else {
            printf("f19478:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19479(x, k, &y);
        if (st != MLC_OK) {
            printf("f19479: %s\n", mlc_status_string(st));
        } else {
            printf("f19479:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19480(x, k, &y);
        if (st != MLC_OK) {
            printf("f19480: %s\n", mlc_status_string(st));
        } else {
            printf("f19480:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19481(x, k, &y);
        if (st != MLC_OK) {
            printf("f19481: %s\n", mlc_status_string(st));
        } else {
            printf("f19481:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19482: skipped (no shape)\n");
    printf("f19483: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19484(x, k, &y);
        if (st != MLC_OK) {
            printf("f19484: %s\n", mlc_status_string(st));
        } else {
            printf("f19484:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19485: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19486(x, k, &y);
        if (st != MLC_OK) {
            printf("f19486: %s\n", mlc_status_string(st));
        } else {
            printf("f19486:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19487(x, k, &y);
        if (st != MLC_OK) {
            printf("f19487: %s\n", mlc_status_string(st));
        } else {
            printf("f19487:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19488(x, k, &y);
        if (st != MLC_OK) {
            printf("f19488: %s\n", mlc_status_string(st));
        } else {
            printf("f19488:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19489: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19490(x, k, &y);
        if (st != MLC_OK) {
            printf("f19490: %s\n", mlc_status_string(st));
        } else {
            printf("f19490:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19491(x, k, &y);
        if (st != MLC_OK) {
            printf("f19491: %s\n", mlc_status_string(st));
        } else {
            printf("f19491:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19492(x, k, &y);
        if (st != MLC_OK) {
            printf("f19492: %s\n", mlc_status_string(st));
        } else {
            printf("f19492:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19493(x, k, &y);
        if (st != MLC_OK) {
            printf("f19493: %s\n", mlc_status_string(st));
        } else {
            printf("f19493:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19494(x, k, &y);
        if (st != MLC_OK) {
            printf("f19494: %s\n", mlc_status_string(st));
        } else {
            printf("f19494:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19495(x, k, &y);
        if (st != MLC_OK) {
            printf("f19495: %s\n", mlc_status_string(st));
        } else {
            printf("f19495:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19496(x, k, &y);
        if (st != MLC_OK) {
            printf("f19496: %s\n", mlc_status_string(st));
        } else {
            printf("f19496:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19497(x, k, &y);
        if (st != MLC_OK) {
            printf("f19497: %s\n", mlc_status_string(st));
        } else {
            printf("f19497:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19498(x, k, &y);
        if (st != MLC_OK) {
            printf("f19498: %s\n", mlc_status_string(st));
        } else {
            printf("f19498:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19499(x, k, &y);
        if (st != MLC_OK) {
            printf("f19499: %s\n", mlc_status_string(st));
        } else {
            printf("f19499:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19500(x, k, &y);
        if (st != MLC_OK) {
            printf("f19500: %s\n", mlc_status_string(st));
        } else {
            printf("f19500:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19501(x, k, &y);
        if (st != MLC_OK) {
            printf("f19501: %s\n", mlc_status_string(st));
        } else {
            printf("f19501:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19502: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19503(x, k, &y);
        if (st != MLC_OK) {
            printf("f19503: %s\n", mlc_status_string(st));
        } else {
            printf("f19503:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19504(x, k, &y);
        if (st != MLC_OK) {
            printf("f19504: %s\n", mlc_status_string(st));
        } else {
            printf("f19504:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19505: skipped (no shape)\n");
    printf("f19506: skipped (no shape)\n");
    printf("f19507: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19508(x, k, &y);
        if (st != MLC_OK) {
            printf("f19508: %s\n", mlc_status_string(st));
        } else {
            printf("f19508:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19509(x, k, &y);
        if (st != MLC_OK) {
            printf("f19509: %s\n", mlc_status_string(st));
        } else {
            printf("f19509:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19510(x, k, &y);
        if (st != MLC_OK) {
            printf("f19510: %s\n", mlc_status_string(st));
        } else {
            printf("f19510:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19511(x, k, &y);
        if (st != MLC_OK) {
            printf("f19511: %s\n", mlc_status_string(st));
        } else {
            printf("f19511:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19512: skipped (no shape)\n");
    printf("f19513: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19514(x, k, &y);
        if (st != MLC_OK) {
            printf("f19514: %s\n", mlc_status_string(st));
        } else {
            printf("f19514:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19515(x, k, &y);
        if (st != MLC_OK) {
            printf("f19515: %s\n", mlc_status_string(st));
        } else {
            printf("f19515:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19516(x, k, &y);
        if (st != MLC_OK) {
            printf("f19516: %s\n", mlc_status_string(st));
        } else {
            printf("f19516:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19517(x, k, &y);
        if (st != MLC_OK) {
            printf("f19517: %s\n", mlc_status_string(st));
        } else {
            printf("f19517:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19520(x, k, &y);
        if (st != MLC_OK) {
            printf("f19520: %s\n", mlc_status_string(st));
        } else {
            printf("f19520:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19521(x, k, &y);
        if (st != MLC_OK) {
            printf("f19521: %s\n", mlc_status_string(st));
        } else {
            printf("f19521:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19522(x, k, &y);
        if (st != MLC_OK) {
            printf("f19522: %s\n", mlc_status_string(st));
        } else {
            printf("f19522:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19523(x, k, &y);
        if (st != MLC_OK) {
            printf("f19523: %s\n", mlc_status_string(st));
        } else {
            printf("f19523:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19524(x, k, &y);
        if (st != MLC_OK) {
            printf("f19524: %s\n", mlc_status_string(st));
        } else {
            printf("f19524:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19525(x, k, &y);
        if (st != MLC_OK) {
            printf("f19525: %s\n", mlc_status_string(st));
        } else {
            printf("f19525:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19526(x, k, &y);
        if (st != MLC_OK) {
            printf("f19526: %s\n", mlc_status_string(st));
        } else {
            printf("f19526:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19527(x, k, &y);
        if (st != MLC_OK) {
            printf("f19527: %s\n", mlc_status_string(st));
        } else {
            printf("f19527:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19528(x, k, &y);
        if (st != MLC_OK) {
            printf("f19528: %s\n", mlc_status_string(st));
        } else {
            printf("f19528:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19529: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19530(x, k, &y);
        if (st != MLC_OK) {
            printf("f19530: %s\n", mlc_status_string(st));
        } else {
            printf("f19530:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19531(x, k, &y);
        if (st != MLC_OK) {
            printf("f19531: %s\n", mlc_status_string(st));
        } else {
            printf("f19531:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19532(x, k, &y);
        if (st != MLC_OK) {
            printf("f19532: %s\n", mlc_status_string(st));
        } else {
            printf("f19532:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19533(x, k, &y);
        if (st != MLC_OK) {
            printf("f19533: %s\n", mlc_status_string(st));
        } else {
            printf("f19533:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19534(x, k, &y);
        if (st != MLC_OK) {
            printf("f19534: %s\n", mlc_status_string(st));
        } else {
            printf("f19534:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19535(x, k, &y);
        if (st != MLC_OK) {
            printf("f19535: %s\n", mlc_status_string(st));
        } else {
            printf("f19535:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19536(x, k, &y);
        if (st != MLC_OK) {
            printf("f19536: %s\n", mlc_status_string(st));
        } else {
            printf("f19536:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19537(x, k, &y);
        if (st != MLC_OK) {
            printf("f19537: %s\n", mlc_status_string(st));
        } else {
            printf("f19537:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19538: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19539(x, k, &y);
        if (st != MLC_OK) {
            printf("f19539: %s\n", mlc_status_string(st));
        } else {
            printf("f19539:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19540(x, k, &y);
        if (st != MLC_OK) {
            printf("f19540: %s\n", mlc_status_string(st));
        } else {
            printf("f19540:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19541(x, k, &y);
        if (st != MLC_OK) {
            printf("f19541: %s\n", mlc_status_string(st));
        } else {
            printf("f19541:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19542(x, k, &y);
        if (st != MLC_OK) {
            printf("f19542: %s\n", mlc_status_string(st));
        } else {
            printf("f19542:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19543(x, k, &y);
        if (st != MLC_OK) {
            printf("f19543: %s\n", mlc_status_string(st));
        } else {
            printf("f19543:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19544(x, k, &y);
        if (st != MLC_OK) {
            printf("f19544: %s\n", mlc_status_string(st));
        } else {
            printf("f19544:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19545(x, k, &y);
        if (st != MLC_OK) {
            printf("f19545: %s\n", mlc_status_string(st));
        } else {
            printf("f19545:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19546: skipped (no shape)\n");
    printf("f19547: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19548(x, k, &y);
        if (st != MLC_OK) {
            printf("f19548: %s\n", mlc_status_string(st));
        } else {
            printf("f19548:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19549: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19550(x, k, &y);
        if (st != MLC_OK) {
            printf("f19550: %s\n", mlc_status_string(st));
        } else {
            printf("f19550:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19551(x, k, &y);
        if (st != MLC_OK) {
            printf("f19551: %s\n", mlc_status_string(st));
        } else {
            printf("f19551:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19552(x, k, &y);
        if (st != MLC_OK) {
            printf("f19552: %s\n", mlc_status_string(st));
        } else {
            printf("f19552:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19553: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19554(x, k, &y);
        if (st != MLC_OK) {
            printf("f19554: %s\n", mlc_status_string(st));
        } else {
            printf("f19554:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19555(x, k, &y);
        if (st != MLC_OK) {
            printf("f19555: %s\n", mlc_status_string(st));
        } else {
            printf("f19555:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19556(x, k, &y);
        if (st != MLC_OK) {
            printf("f19556: %s\n", mlc_status_string(st));
        } else {
            printf("f19556:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19557(x, k, &y);
        if (st != MLC_OK) {
            printf("f19557: %s\n", mlc_status_string(st));
        } else {
            printf("f19557:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19558(x, k, &y);
        if (st != MLC_OK) {
            printf("f19558: %s\n", mlc_status_string(st));
        } else {
            printf("f19558:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19559(x, k, &y);
        if (st != MLC_OK) {
            printf("f19559: %s\n", mlc_status_string(st));
        } else {
            printf("f19559:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19560(x, k, &y);
        if (st != MLC_OK) {
            printf("f19560: %s\n", mlc_status_string(st));
        } else {
            printf("f19560:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19561(x, k, &y);
        if (st != MLC_OK) {
            printf("f19561: %s\n", mlc_status_string(st));
        } else {
            printf("f19561:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19562(x, k, &y);
        if (st != MLC_OK) {
            printf("f19562: %s\n", mlc_status_string(st));
        } else {
            printf("f19562:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19563(x, k, &y);
        if (st != MLC_OK) {
            printf("f19563: %s\n", mlc_status_string(st));
        } else {
            printf("f19563:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19564(x, k, &y);
        if (st != MLC_OK) {
            printf("f19564: %s\n", mlc_status_string(st));
        } else {
            printf("f19564:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19565(x, k, &y);
        if (st != MLC_OK) {
            printf("f19565: %s\n", mlc_status_string(st));
        } else {
            printf("f19565:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19566: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19567(x, k, &y);
        if (st != MLC_OK) {
            printf("f19567: %s\n", mlc_status_string(st));
        } else {
            printf("f19567:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19568(x, k, &y);
        if (st != MLC_OK) {
            printf("f19568: %s\n", mlc_status_string(st));
        } else {
            printf("f19568:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19569: skipped (no shape)\n");
    printf("f19570: skipped (no shape)\n");
    printf("f19571: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19572(x, k, &y);
        if (st != MLC_OK) {
            printf("f19572: %s\n", mlc_status_string(st));
        } else {
            printf("f19572:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19573(x, k, &y);
        if (st != MLC_OK) {
            printf("f19573: %s\n", mlc_status_string(st));
        } else {
            printf("f19573:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19574(x, k, &y);
        if (st != MLC_OK) {
            printf("f19574: %s\n", mlc_status_string(st));
        } else {
            printf("f19574:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19575(x, k, &y);
        if (st != MLC_OK) {
            printf("f19575: %s\n", mlc_status_string(st));
        } else {
            printf("f19575:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19576: skipped (no shape)\n");
    printf("f19577: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19578(x, k, &y);
        if (st != MLC_OK) {
            printf("f19578: %s\n", mlc_status_string(st));
        } else {
            printf("f19578:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19579(x, k, &y);
        if (st != MLC_OK) {
            printf("f19579: %s\n", mlc_status_string(st));
        } else {
            printf("f19579:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19580(x, k, &y);
        if (st != MLC_OK) {
            printf("f19580: %s\n", mlc_status_string(st));
        } else {
            printf("f19580:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19581(x, k, &y);
        if (st != MLC_OK) {
            printf("f19581: %s\n", mlc_status_string(st));
        } else {
            printf("f19581:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19584(x, k, &y);
        if (st != MLC_OK) {
            printf("f19584: %s\n", mlc_status_string(st));
        } else {
            printf("f19584:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19585(x, k, &y);
        if (st != MLC_OK) {
            printf("f19585: %s\n", mlc_status_string(st));
        } else {
            printf("f19585:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19586(x, k, &y);
        if (st != MLC_OK) {
            printf("f19586: %s\n", mlc_status_string(st));
        } else {
            printf("f19586:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19587(x, k, &y);
        if (st != MLC_OK) {
            printf("f19587: %s\n", mlc_status_string(st));
        } else {
            printf("f19587:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19588(x, k, &y);
        if (st != MLC_OK) {
            printf("f19588: %s\n", mlc_status_string(st));
        } else {
            printf("f19588:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19589(x, k, &y);
        if (st != MLC_OK) {
            printf("f19589: %s\n", mlc_status_string(st));
        } else {
            printf("f19589:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19590(x, k, &y);
        if (st != MLC_OK) {
            printf("f19590: %s\n", mlc_status_string(st));
        } else {
            printf("f19590:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19591(x, k, &y);
        if (st != MLC_OK) {
            printf("f19591: %s\n", mlc_status_string(st));
        } else {
            printf("f19591:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19592(x, k, &y);
        if (st != MLC_OK) {
            printf("f19592: %s\n", mlc_status_string(st));
        } else {
            printf("f19592:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19593: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19594(x, k, &y);
        if (st != MLC_OK) {
            printf("f19594: %s\n", mlc_status_string(st));
        } else {
            printf("f19594:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19595(x, k, &y);
        if (st != MLC_OK) {
            printf("f19595: %s\n", mlc_status_string(st));
        } else {
            printf("f19595:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19596(x, k, &y);
        if (st != MLC_OK) {
            printf("f19596: %s\n", mlc_status_string(st));
        } else {
            printf("f19596:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19597(x, k, &y);
        if (st != MLC_OK) {
            printf("f19597: %s\n", mlc_status_string(st));
        } else {
            printf("f19597:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19598(x, k, &y);
        if (st != MLC_OK) {
            printf("f19598: %s\n", mlc_status_string(st));
        } else {
            printf("f19598:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19599(x, k, &y);
        if (st != MLC_OK) {
            printf("f19599: %s\n", mlc_status_string(st));
        } else {
            printf("f19599:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19600(x, k, &y);
        if (st != MLC_OK) {
            printf("f19600: %s\n", mlc_status_string(st));
        } else {
            printf("f19600:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19601(x, k, &y);
        if (st != MLC_OK) {
            printf("f19601: %s\n", mlc_status_string(st));
        } else {
            printf("f19601:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19602: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19603(x, k, &y);
        if (st != MLC_OK) {
            printf("f19603: %s\n", mlc_status_string(st));
        } else {
            printf("f19603:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19604(x, k, &y);
        if (st != MLC_OK) {
            printf("f19604: %s\n", mlc_status_string(st));
        } else {
            printf("f19604:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19605(x, k, &y);
        if (st != MLC_OK) {
            printf("f19605: %s\n", mlc_status_string(st));
        } else {
            printf("f19605:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19606(x, k, &y);
        if (st != MLC_OK) {
            printf("f19606: %s\n", mlc_status_string(st));
        } else {
            printf("f19606:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19607(x, k, &y);
        if (st != MLC_OK) {
            printf("f19607: %s\n", mlc_status_string(st));
        } else {
            printf("f19607:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19608(x, k, &y);
        if (st != MLC_OK) {
            printf("f19608: %s\n", mlc_status_string(st));
        } else {
            printf("f19608:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19609(x, k, &y);
        if (st != MLC_OK) {
            printf("f19609: %s\n", mlc_status_string(st));
        } else {
            printf("f19609:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19610: skipped (no shape)\n");
    printf("f19611: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19612(x, k, &y);
        if (st != MLC_OK) {
            printf("f19612: %s\n", mlc_status_string(st));
        } else {
            printf("f19612:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19613: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19614(x, k, &y);
        if (st != MLC_OK) {
            printf("f19614: %s\n", mlc_status_string(st));
        } else {
            printf("f19614:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19615(x, k, &y);
        if (st != MLC_OK) {
            printf("f19615: %s\n", mlc_status_string(st));
        } else {
            printf("f19615:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19616(x, k, &y);
        if (st != MLC_OK) {
            printf("f19616: %s\n", mlc_status_string(st));
        } else {
            printf("f19616:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19617: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19618(x, k, &y);
        if (st != MLC_OK) {
            printf("f19618: %s\n", mlc_status_string(st));
        } else {
            printf("f19618:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19619(x, k, &y);
        if (st != MLC_OK) {
            printf("f19619: %s\n", mlc_status_string(st));
        } else {
            printf("f19619:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19620(x, k, &y);
        if (st != MLC_OK) {
            printf("f19620: %s\n", mlc_status_string(st));
        } else {
            printf("f19620:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19621(x, k, &y);
        if (st != MLC_OK) {
            printf("f19621: %s\n", mlc_status_string(st));
        } else {
            printf("f19621:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19622(x, k, &y);
        if (st != MLC_OK) {
            printf("f19622: %s\n", mlc_status_string(st));
        } else {
            printf("f19622:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19623(x, k, &y);
        if (st != MLC_OK) {
            printf("f19623: %s\n", mlc_status_string(st));
        } else {
            printf("f19623:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19624(x, k, &y);
        if (st != MLC_OK) {
            printf("f19624: %s\n", mlc_status_string(st));
        } else {
            printf("f19624:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19625(x, k, &y);
        if (st != MLC_OK) {
            printf("f19625: %s\n", mlc_status_string(st));
        } else {
            printf("f19625:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19626(x, k, &y);
        if (st != MLC_OK) {
            printf("f19626: %s\n", mlc_status_string(st));
        } else {
            printf("f19626:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19627(x, k, &y);
        if (st != MLC_OK) {
            printf("f19627: %s\n", mlc_status_string(st));
        } else {
            printf("f19627:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19628(x, k, &y);
        if (st != MLC_OK) {
            printf("f19628: %s\n", mlc_status_string(st));
        } else {
            printf("f19628:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19629(x, k, &y);
        if (st != MLC_OK) {
            printf("f19629: %s\n", mlc_status_string(st));
        } else {
            printf("f19629:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19630: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19631(x, k, &y);
        if (st != MLC_OK) {
            printf("f19631: %s\n", mlc_status_string(st));
        } else {
            printf("f19631:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19632(x, k, &y);
        if (st != MLC_OK) {
            printf("f19632: %s\n", mlc_status_string(st));
        } else {
            printf("f19632:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19633: skipped (no shape)\n");
    printf("f19634: skipped (no shape)\n");
    printf("f19635: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19636(x, k, &y);
        if (st != MLC_OK) {
            printf("f19636: %s\n", mlc_status_string(st));
        } else {
            printf("f19636:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19637(x, k, &y);
        if (st != MLC_OK) {
            printf("f19637: %s\n", mlc_status_string(st));
        } else {
            printf("f19637:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19638(x, k, &y);
        if (st != MLC_OK) {
            printf("f19638: %s\n", mlc_status_string(st));
        } else {
            printf("f19638:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19639(x, k, &y);
        if (st != MLC_OK) {
            printf("f19639: %s\n", mlc_status_string(st));
        } else {
            printf("f19639:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19640: skipped (no shape)\n");
    printf("f19641: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19642(x, k, &y);
        if (st != MLC_OK) {
            printf("f19642: %s\n", mlc_status_string(st));
        } else {
            printf("f19642:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19643(x, k, &y);
        if (st != MLC_OK) {
            printf("f19643: %s\n", mlc_status_string(st));
        } else {
            printf("f19643:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19644(x, k, &y);
        if (st != MLC_OK) {
            printf("f19644: %s\n", mlc_status_string(st));
        } else {
            printf("f19644:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19645(x, k, &y);
        if (st != MLC_OK) {
            printf("f19645: %s\n", mlc_status_string(st));
        } else {
            printf("f19645:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19648(x, k, &y);
        if (st != MLC_OK) {
            printf("f19648: %s\n", mlc_status_string(st));
        } else {
            printf("f19648:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19649(x, k, &y);
        if (st != MLC_OK) {
            printf("f19649: %s\n", mlc_status_string(st));
        } else {
            printf("f19649:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19650(x, k, &y);
        if (st != MLC_OK) {
            printf("f19650: %s\n", mlc_status_string(st));
        } else {
            printf("f19650:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19651(x, k, &y);
        if (st != MLC_OK) {
            printf("f19651: %s\n", mlc_status_string(st));
        } else {
            printf("f19651:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19652(x, k, &y);
        if (st != MLC_OK) {
            printf("f19652: %s\n", mlc_status_string(st));
        } else {
            printf("f19652:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19653(x, k, &y);
        if (st != MLC_OK) {
            printf("f19653: %s\n", mlc_status_string(st));
        } else {
            printf("f19653:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19654(x, k, &y);
        if (st != MLC_OK) {
            printf("f19654: %s\n", mlc_status_string(st));
        } else {
            printf("f19654:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19655(x, k, &y);
        if (st != MLC_OK) {
            printf("f19655: %s\n", mlc_status_string(st));
        } else {
            printf("f19655:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19656(x, k, &y);
        if (st != MLC_OK) {
            printf("f19656: %s\n", mlc_status_string(st));
        } else {
            printf("f19656:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19657: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19658(x, k, &y);
        if (st != MLC_OK) {
            printf("f19658: %s\n", mlc_status_string(st));
        } else {
            printf("f19658:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19659(x, k, &y);
        if (st != MLC_OK) {
            printf("f19659: %s\n", mlc_status_string(st));
        } else {
            printf("f19659:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19660(x, k, &y);
        if (st != MLC_OK) {
            printf("f19660: %s\n", mlc_status_string(st));
        } else {
            printf("f19660:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19661(x, k, &y);
        if (st != MLC_OK) {
            printf("f19661: %s\n", mlc_status_string(st));
        } else {
            printf("f19661:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19662(x, k, &y);
        if (st != MLC_OK) {
            printf("f19662: %s\n", mlc_status_string(st));
        } else {
            printf("f19662:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19663(x, k, &y);
        if (st != MLC_OK) {
            printf("f19663: %s\n", mlc_status_string(st));
        } else {
            printf("f19663:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19664(x, k, &y);
        if (st != MLC_OK) {
            printf("f19664: %s\n", mlc_status_string(st));
        } else {
            printf("f19664:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19665(x, k, &y);
        if (st != MLC_OK) {
            printf("f19665: %s\n", mlc_status_string(st));
        } else {
            printf("f19665:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19666: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19667(x, k, &y);
        if (st != MLC_OK) {
            printf("f19667: %s\n", mlc_status_string(st));
        } else {
            printf("f19667:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19668(x, k, &y);
        if (st != MLC_OK) {
            printf("f19668: %s\n", mlc_status_string(st));
        } else {
            printf("f19668:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19669(x, k, &y);
        if (st != MLC_OK) {
            printf("f19669: %s\n", mlc_status_string(st));
        } else {
            printf("f19669:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19670(x, k, &y);
        if (st != MLC_OK) {
            printf("f19670: %s\n", mlc_status_string(st));
        } else {
            printf("f19670:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19671(x, k, &y);
        if (st != MLC_OK) {
            printf("f19671: %s\n", mlc_status_string(st));
        } else {
            printf("f19671:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19672(x, k, &y);
        if (st != MLC_OK) {
            printf("f19672: %s\n", mlc_status_string(st));
        } else {
            printf("f19672:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19673(x, k, &y);
        if (st != MLC_OK) {
            printf("f19673: %s\n", mlc_status_string(st));
        } else {
            printf("f19673:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19674: skipped (no shape)\n");
    printf("f19675: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19676(x, k, &y);
        if (st != MLC_OK) {
            printf("f19676: %s\n", mlc_status_string(st));
        } else {
            printf("f19676:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19677: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19678(x, k, &y);
        if (st != MLC_OK) {
            printf("f19678: %s\n", mlc_status_string(st));
        } else {
            printf("f19678:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19679(x, k, &y);
        if (st != MLC_OK) {
            printf("f19679: %s\n", mlc_status_string(st));
        } else {
            printf("f19679:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19680(x, k, &y);
        if (st != MLC_OK) {
            printf("f19680: %s\n", mlc_status_string(st));
        } else {
            printf("f19680:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19681: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19682(x, k, &y);
        if (st != MLC_OK) {
            printf("f19682: %s\n", mlc_status_string(st));
        } else {
            printf("f19682:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19683(x, k, &y);
        if (st != MLC_OK) {
            printf("f19683: %s\n", mlc_status_string(st));
        } else {
            printf("f19683:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19684(x, k, &y);
        if (st != MLC_OK) {
            printf("f19684: %s\n", mlc_status_string(st));
        } else {
            printf("f19684:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19685(x, k, &y);
        if (st != MLC_OK) {
            printf("f19685: %s\n", mlc_status_string(st));
        } else {
            printf("f19685:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19686(x, k, &y);
        if (st != MLC_OK) {
            printf("f19686: %s\n", mlc_status_string(st));
        } else {
            printf("f19686:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19687(x, k, &y);
        if (st != MLC_OK) {
            printf("f19687: %s\n", mlc_status_string(st));
        } else {
            printf("f19687:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19688(x, k, &y);
        if (st != MLC_OK) {
            printf("f19688: %s\n", mlc_status_string(st));
        } else {
            printf("f19688:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19689(x, k, &y);
        if (st != MLC_OK) {
            printf("f19689: %s\n", mlc_status_string(st));
        } else {
            printf("f19689:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19690(x, k, &y);
        if (st != MLC_OK) {
            printf("f19690: %s\n", mlc_status_string(st));
        } else {
            printf("f19690:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19691(x, k, &y);
        if (st != MLC_OK) {
            printf("f19691: %s\n", mlc_status_string(st));
        } else {
            printf("f19691:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19692(x, k, &y);
        if (st != MLC_OK) {
            printf("f19692: %s\n", mlc_status_string(st));
        } else {
            printf("f19692:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19693(x, k, &y);
        if (st != MLC_OK) {
            printf("f19693: %s\n", mlc_status_string(st));
        } else {
            printf("f19693:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19694: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19695(x, k, &y);
        if (st != MLC_OK) {
            printf("f19695: %s\n", mlc_status_string(st));
        } else {
            printf("f19695:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19696(x, k, &y);
        if (st != MLC_OK) {
            printf("f19696: %s\n", mlc_status_string(st));
        } else {
            printf("f19696:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19697: skipped (no shape)\n");
    printf("f19698: skipped (no shape)\n");
    printf("f19699: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19700(x, k, &y);
        if (st != MLC_OK) {
            printf("f19700: %s\n", mlc_status_string(st));
        } else {
            printf("f19700:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19701(x, k, &y);
        if (st != MLC_OK) {
            printf("f19701: %s\n", mlc_status_string(st));
        } else {
            printf("f19701:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19702(x, k, &y);
        if (st != MLC_OK) {
            printf("f19702: %s\n", mlc_status_string(st));
        } else {
            printf("f19702:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19703(x, k, &y);
        if (st != MLC_OK) {
            printf("f19703: %s\n", mlc_status_string(st));
        } else {
            printf("f19703:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19704: skipped (no shape)\n");
    printf("f19705: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19706(x, k, &y);
        if (st != MLC_OK) {
            printf("f19706: %s\n", mlc_status_string(st));
        } else {
            printf("f19706:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19707(x, k, &y);
        if (st != MLC_OK) {
            printf("f19707: %s\n", mlc_status_string(st));
        } else {
            printf("f19707:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19708(x, k, &y);
        if (st != MLC_OK) {
            printf("f19708: %s\n", mlc_status_string(st));
        } else {
            printf("f19708:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19709(x, k, &y);
        if (st != MLC_OK) {
            printf("f19709: %s\n", mlc_status_string(st));
        } else {
            printf("f19709:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19712(x, k, &y);
        if (st != MLC_OK) {
            printf("f19712: %s\n", mlc_status_string(st));
        } else {
            printf("f19712:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19713(x, k, &y);
        if (st != MLC_OK) {
            printf("f19713: %s\n", mlc_status_string(st));
        } else {
            printf("f19713:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19714(x, k, &y);
        if (st != MLC_OK) {
            printf("f19714: %s\n", mlc_status_string(st));
        } else {
            printf("f19714:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19715(x, k, &y);
        if (st != MLC_OK) {
            printf("f19715: %s\n", mlc_status_string(st));
        } else {
            printf("f19715:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19716(x, k, &y);
        if (st != MLC_OK) {
            printf("f19716: %s\n", mlc_status_string(st));
        } else {
            printf("f19716:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19717(x, k, &y);
        if (st != MLC_OK) {
            printf("f19717: %s\n", mlc_status_string(st));
        } else {
            printf("f19717:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19718(x, k, &y);
        if (st != MLC_OK) {
            printf("f19718: %s\n", mlc_status_string(st));
        } else {
            printf("f19718:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19719(x, k, &y);
        if (st != MLC_OK) {
            printf("f19719: %s\n", mlc_status_string(st));
        } else {
            printf("f19719:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19720(x, k, &y);
        if (st != MLC_OK) {
            printf("f19720: %s\n", mlc_status_string(st));
        } else {
            printf("f19720:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19721: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19722(x, k, &y);
        if (st != MLC_OK) {
            printf("f19722: %s\n", mlc_status_string(st));
        } else {
            printf("f19722:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19723(x, k, &y);
        if (st != MLC_OK) {
            printf("f19723: %s\n", mlc_status_string(st));
        } else {
            printf("f19723:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19724(x, k, &y);
        if (st != MLC_OK) {
            printf("f19724: %s\n", mlc_status_string(st));
        } else {
            printf("f19724:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19725(x, k, &y);
        if (st != MLC_OK) {
            printf("f19725: %s\n", mlc_status_string(st));
        } else {
            printf("f19725:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19726(x, k, &y);
        if (st != MLC_OK) {
            printf("f19726: %s\n", mlc_status_string(st));
        } else {
            printf("f19726:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19727(x, k, &y);
        if (st != MLC_OK) {
            printf("f19727: %s\n", mlc_status_string(st));
        } else {
            printf("f19727:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19728(x, k, &y);
        if (st != MLC_OK) {
            printf("f19728: %s\n", mlc_status_string(st));
        } else {
            printf("f19728:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19729(x, k, &y);
        if (st != MLC_OK) {
            printf("f19729: %s\n", mlc_status_string(st));
        } else {
            printf("f19729:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19730: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19731(x, k, &y);
        if (st != MLC_OK) {
            printf("f19731: %s\n", mlc_status_string(st));
        } else {
            printf("f19731:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19732(x, k, &y);
        if (st != MLC_OK) {
            printf("f19732: %s\n", mlc_status_string(st));
        } else {
            printf("f19732:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19733(x, k, &y);
        if (st != MLC_OK) {
            printf("f19733: %s\n", mlc_status_string(st));
        } else {
            printf("f19733:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19734(x, k, &y);
        if (st != MLC_OK) {
            printf("f19734: %s\n", mlc_status_string(st));
        } else {
            printf("f19734:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19735(x, k, &y);
        if (st != MLC_OK) {
            printf("f19735: %s\n", mlc_status_string(st));
        } else {
            printf("f19735:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19736(x, k, &y);
        if (st != MLC_OK) {
            printf("f19736: %s\n", mlc_status_string(st));
        } else {
            printf("f19736:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19737(x, k, &y);
        if (st != MLC_OK) {
            printf("f19737: %s\n", mlc_status_string(st));
        } else {
            printf("f19737:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19738: skipped (no shape)\n");
    printf("f19739: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19740(x, k, &y);
        if (st != MLC_OK) {
            printf("f19740: %s\n", mlc_status_string(st));
        } else {
            printf("f19740:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19741: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19742(x, k, &y);
        if (st != MLC_OK) {
            printf("f19742: %s\n", mlc_status_string(st));
        } else {
            printf("f19742:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19743(x, k, &y);
        if (st != MLC_OK) {
            printf("f19743: %s\n", mlc_status_string(st));
        } else {
            printf("f19743:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19744(x, k, &y);
        if (st != MLC_OK) {
            printf("f19744: %s\n", mlc_status_string(st));
        } else {
            printf("f19744:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19745: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19746(x, k, &y);
        if (st != MLC_OK) {
            printf("f19746: %s\n", mlc_status_string(st));
        } else {
            printf("f19746:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19747(x, k, &y);
        if (st != MLC_OK) {
            printf("f19747: %s\n", mlc_status_string(st));
        } else {
            printf("f19747:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19748(x, k, &y);
        if (st != MLC_OK) {
            printf("f19748: %s\n", mlc_status_string(st));
        } else {
            printf("f19748:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19749(x, k, &y);
        if (st != MLC_OK) {
            printf("f19749: %s\n", mlc_status_string(st));
        } else {
            printf("f19749:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19750(x, k, &y);
        if (st != MLC_OK) {
            printf("f19750: %s\n", mlc_status_string(st));
        } else {
            printf("f19750:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19751(x, k, &y);
        if (st != MLC_OK) {
            printf("f19751: %s\n", mlc_status_string(st));
        } else {
            printf("f19751:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19752(x, k, &y);
        if (st != MLC_OK) {
            printf("f19752: %s\n", mlc_status_string(st));
        } else {
            printf("f19752:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19753(x, k, &y);
        if (st != MLC_OK) {
            printf("f19753: %s\n", mlc_status_string(st));
        } else {
            printf("f19753:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19754(x, k, &y);
        if (st != MLC_OK) {
            printf("f19754: %s\n", mlc_status_string(st));
        } else {
            printf("f19754:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19755(x, k, &y);
        if (st != MLC_OK) {
            printf("f19755: %s\n", mlc_status_string(st));
        } else {
            printf("f19755:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19756(x, k, &y);
        if (st != MLC_OK) {
            printf("f19756: %s\n", mlc_status_string(st));
        } else {
            printf("f19756:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19757(x, k, &y);
        if (st != MLC_OK) {
            printf("f19757: %s\n", mlc_status_string(st));
        } else {
            printf("f19757:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19758: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19759(x, k, &y);
        if (st != MLC_OK) {
            printf("f19759: %s\n", mlc_status_string(st));
        } else {
            printf("f19759:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19760(x, k, &y);
        if (st != MLC_OK) {
            printf("f19760: %s\n", mlc_status_string(st));
        } else {
            printf("f19760:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19761: skipped (no shape)\n");
    printf("f19762: skipped (no shape)\n");
    printf("f19763: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19764(x, k, &y);
        if (st != MLC_OK) {
            printf("f19764: %s\n", mlc_status_string(st));
        } else {
            printf("f19764:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19765(x, k, &y);
        if (st != MLC_OK) {
            printf("f19765: %s\n", mlc_status_string(st));
        } else {
            printf("f19765:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19766(x, k, &y);
        if (st != MLC_OK) {
            printf("f19766: %s\n", mlc_status_string(st));
        } else {
            printf("f19766:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19767(x, k, &y);
        if (st != MLC_OK) {
            printf("f19767: %s\n", mlc_status_string(st));
        } else {
            printf("f19767:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19768: skipped (no shape)\n");
    printf("f19769: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19770(x, k, &y);
        if (st != MLC_OK) {
            printf("f19770: %s\n", mlc_status_string(st));
        } else {
            printf("f19770:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19771(x, k, &y);
        if (st != MLC_OK) {
            printf("f19771: %s\n", mlc_status_string(st));
        } else {
            printf("f19771:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19772(x, k, &y);
        if (st != MLC_OK) {
            printf("f19772: %s\n", mlc_status_string(st));
        } else {
            printf("f19772:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19773(x, k, &y);
        if (st != MLC_OK) {
            printf("f19773: %s\n", mlc_status_string(st));
        } else {
            printf("f19773:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19776(x, k, &y);
        if (st != MLC_OK) {
            printf("f19776: %s\n", mlc_status_string(st));
        } else {
            printf("f19776:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19777(x, k, &y);
        if (st != MLC_OK) {
            printf("f19777: %s\n", mlc_status_string(st));
        } else {
            printf("f19777:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19778(x, k, &y);
        if (st != MLC_OK) {
            printf("f19778: %s\n", mlc_status_string(st));
        } else {
            printf("f19778:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19779(x, k, &y);
        if (st != MLC_OK) {
            printf("f19779: %s\n", mlc_status_string(st));
        } else {
            printf("f19779:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19780(x, k, &y);
        if (st != MLC_OK) {
            printf("f19780: %s\n", mlc_status_string(st));
        } else {
            printf("f19780:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19781(x, k, &y);
        if (st != MLC_OK) {
            printf("f19781: %s\n", mlc_status_string(st));
        } else {
            printf("f19781:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19782(x, k, &y);
        if (st != MLC_OK) {
            printf("f19782: %s\n", mlc_status_string(st));
        } else {
            printf("f19782:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19783(x, k, &y);
        if (st != MLC_OK) {
            printf("f19783: %s\n", mlc_status_string(st));
        } else {
            printf("f19783:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19784(x, k, &y);
        if (st != MLC_OK) {
            printf("f19784: %s\n", mlc_status_string(st));
        } else {
            printf("f19784:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19785: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19786(x, k, &y);
        if (st != MLC_OK) {
            printf("f19786: %s\n", mlc_status_string(st));
        } else {
            printf("f19786:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19787(x, k, &y);
        if (st != MLC_OK) {
            printf("f19787: %s\n", mlc_status_string(st));
        } else {
            printf("f19787:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19788(x, k, &y);
        if (st != MLC_OK) {
            printf("f19788: %s\n", mlc_status_string(st));
        } else {
            printf("f19788:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19789(x, k, &y);
        if (st != MLC_OK) {
            printf("f19789: %s\n", mlc_status_string(st));
        } else {
            printf("f19789:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19790(x, k, &y);
        if (st != MLC_OK) {
            printf("f19790: %s\n", mlc_status_string(st));
        } else {
            printf("f19790:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19791(x, k, &y);
        if (st != MLC_OK) {
            printf("f19791: %s\n", mlc_status_string(st));
        } else {
            printf("f19791:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19792(x, k, &y);
        if (st != MLC_OK) {
            printf("f19792: %s\n", mlc_status_string(st));
        } else {
            printf("f19792:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19793(x, k, &y);
        if (st != MLC_OK) {
            printf("f19793: %s\n", mlc_status_string(st));
        } else {
            printf("f19793:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19794: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19795(x, k, &y);
        if (st != MLC_OK) {
            printf("f19795: %s\n", mlc_status_string(st));
        } else {
            printf("f19795:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19796(x, k, &y);
        if (st != MLC_OK) {
            printf("f19796: %s\n", mlc_status_string(st));
        } else {
            printf("f19796:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19797(x, k, &y);
        if (st != MLC_OK) {
            printf("f19797: %s\n", mlc_status_string(st));
        } else {
            printf("f19797:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19798(x, k, &y);
        if (st != MLC_OK) {
            printf("f19798: %s\n", mlc_status_string(st));
        } else {
            printf("f19798:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19799(x, k, &y);
        if (st != MLC_OK) {
            printf("f19799: %s\n", mlc_status_string(st));
        } else {
            printf("f19799:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19800(x, k, &y);
        if (st != MLC_OK) {
            printf("f19800: %s\n", mlc_status_string(st));
        } else {
            printf("f19800:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19801(x, k, &y);
        if (st != MLC_OK) {
            printf("f19801: %s\n", mlc_status_string(st));
        } else {
            printf("f19801:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19802: skipped (no shape)\n");
    printf("f19803: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19804(x, k, &y);
        if (st != MLC_OK) {
            printf("f19804: %s\n", mlc_status_string(st));
        } else {
            printf("f19804:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19805: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19806(x, k, &y);
        if (st != MLC_OK) {
            printf("f19806: %s\n", mlc_status_string(st));
        } else {
            printf("f19806:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19807(x, k, &y);
        if (st != MLC_OK) {
            printf("f19807: %s\n", mlc_status_string(st));
        } else {
            printf("f19807:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19808(x, k, &y);
        if (st != MLC_OK) {
            printf("f19808: %s\n", mlc_status_string(st));
        } else {
            printf("f19808:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f19809: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19810(x, k, &y);
        if (st != MLC_OK) {
            printf("f19810: %s\n", mlc_status_string(st));
        } else {
            printf("f19810:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19811(x, k, &y);
        if (st != MLC_OK) {
            printf("f19811: %s\n", mlc_status_string(st));
        } else {
            printf("f19811:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19812(x, k, &y);
        if (st != MLC_OK) {
            printf("f19812: %s\n", mlc_status_string(st));
        } else {
            printf("f19812:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19813(x, k, &y);
        if (st != MLC_OK) {
            printf("f19813: %s\n", mlc_status_string(st));
        } else {
            printf("f19813:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19814(x, k, &y);
        if (st != MLC_OK) {
            printf("f19814: %s\n", mlc_status_string(st));
        } else {
            printf("f19814:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19815(x, k, &y);
        if (st != MLC_OK) {
            printf("f19815: %s\n", mlc_status_string(st));
        } else {
            printf("f19815:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19816(x, k, &y);
        if (st != MLC_OK) {
            printf("f19816: %s\n", mlc_status_string(st));
        } else {
            printf("f19816:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f19817(x, k, &y);
        if (st != MLC_OK) {
            printf("f19817: %s\n", mlc_status_string(st));
        } else {
            printf("f19817:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc <= 1) {
        return m2c_rt_run_all();   /* 无夹具：默认输入 a[i]=i+1 */
    }
    for (int fi = 1; fi < argc; ++fi) {
        if (argc > 2) printf("=== %s\n", argv[fi]);
        m2c_rt_nfx = 0;            /* 每个夹具重新开始 */
        m2c_rt_load(argv[fi]);
        int rc = m2c_rt_run_all();
        if (rc != 0) return rc;
    }
    return 0;
}

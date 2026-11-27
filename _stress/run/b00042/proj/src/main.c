/* 由 m2c 生成的演示入口。
   输入优先级：夹具文件（按参数名）> 默认 a[i]=i+1 / 2。 */
#include "b00042.h"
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
        mlc_status st = m2c_f17340(x, k, &y);
        if (st != MLC_OK) {
            printf("f17340: %s\n", mlc_status_string(st));
        } else {
            printf("f17340:");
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
        mlc_status st = m2c_f17341(x, k, &y);
        if (st != MLC_OK) {
            printf("f17341: %s\n", mlc_status_string(st));
        } else {
            printf("f17341:");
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
        mlc_status st = m2c_f17344(x, k, &y);
        if (st != MLC_OK) {
            printf("f17344: %s\n", mlc_status_string(st));
        } else {
            printf("f17344:");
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
        mlc_status st = m2c_f17345(x, k, &y);
        if (st != MLC_OK) {
            printf("f17345: %s\n", mlc_status_string(st));
        } else {
            printf("f17345:");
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
        mlc_status st = m2c_f17346(x, k, &y);
        if (st != MLC_OK) {
            printf("f17346: %s\n", mlc_status_string(st));
        } else {
            printf("f17346:");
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
        mlc_status st = m2c_f17347(x, k, &y);
        if (st != MLC_OK) {
            printf("f17347: %s\n", mlc_status_string(st));
        } else {
            printf("f17347:");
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
        mlc_status st = m2c_f17348(x, k, &y);
        if (st != MLC_OK) {
            printf("f17348: %s\n", mlc_status_string(st));
        } else {
            printf("f17348:");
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
        mlc_status st = m2c_f17349(x, k, &y);
        if (st != MLC_OK) {
            printf("f17349: %s\n", mlc_status_string(st));
        } else {
            printf("f17349:");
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
        mlc_status st = m2c_f17350(x, k, &y);
        if (st != MLC_OK) {
            printf("f17350: %s\n", mlc_status_string(st));
        } else {
            printf("f17350:");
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
        mlc_status st = m2c_f17351(x, k, &y);
        if (st != MLC_OK) {
            printf("f17351: %s\n", mlc_status_string(st));
        } else {
            printf("f17351:");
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
        mlc_status st = m2c_f17352(x, k, &y);
        if (st != MLC_OK) {
            printf("f17352: %s\n", mlc_status_string(st));
        } else {
            printf("f17352:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17353: skipped (no shape)\n");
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
        mlc_status st = m2c_f17354(x, k, &y);
        if (st != MLC_OK) {
            printf("f17354: %s\n", mlc_status_string(st));
        } else {
            printf("f17354:");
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
        mlc_status st = m2c_f17355(x, k, &y);
        if (st != MLC_OK) {
            printf("f17355: %s\n", mlc_status_string(st));
        } else {
            printf("f17355:");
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
        mlc_status st = m2c_f17356(x, k, &y);
        if (st != MLC_OK) {
            printf("f17356: %s\n", mlc_status_string(st));
        } else {
            printf("f17356:");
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
        mlc_status st = m2c_f17357(x, k, &y);
        if (st != MLC_OK) {
            printf("f17357: %s\n", mlc_status_string(st));
        } else {
            printf("f17357:");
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
        mlc_status st = m2c_f17358(x, k, &y);
        if (st != MLC_OK) {
            printf("f17358: %s\n", mlc_status_string(st));
        } else {
            printf("f17358:");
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
        mlc_status st = m2c_f17359(x, k, &y);
        if (st != MLC_OK) {
            printf("f17359: %s\n", mlc_status_string(st));
        } else {
            printf("f17359:");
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
        mlc_status st = m2c_f17360(x, k, &y);
        if (st != MLC_OK) {
            printf("f17360: %s\n", mlc_status_string(st));
        } else {
            printf("f17360:");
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
        mlc_status st = m2c_f17361(x, k, &y);
        if (st != MLC_OK) {
            printf("f17361: %s\n", mlc_status_string(st));
        } else {
            printf("f17361:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17362: skipped (no shape)\n");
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
        mlc_status st = m2c_f17363(x, k, &y);
        if (st != MLC_OK) {
            printf("f17363: %s\n", mlc_status_string(st));
        } else {
            printf("f17363:");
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
        mlc_status st = m2c_f17364(x, k, &y);
        if (st != MLC_OK) {
            printf("f17364: %s\n", mlc_status_string(st));
        } else {
            printf("f17364:");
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
        mlc_status st = m2c_f17365(x, k, &y);
        if (st != MLC_OK) {
            printf("f17365: %s\n", mlc_status_string(st));
        } else {
            printf("f17365:");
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
        mlc_status st = m2c_f17366(x, k, &y);
        if (st != MLC_OK) {
            printf("f17366: %s\n", mlc_status_string(st));
        } else {
            printf("f17366:");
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
        mlc_status st = m2c_f17367(x, k, &y);
        if (st != MLC_OK) {
            printf("f17367: %s\n", mlc_status_string(st));
        } else {
            printf("f17367:");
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
        mlc_status st = m2c_f17368(x, k, &y);
        if (st != MLC_OK) {
            printf("f17368: %s\n", mlc_status_string(st));
        } else {
            printf("f17368:");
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
        mlc_status st = m2c_f17369(x, k, &y);
        if (st != MLC_OK) {
            printf("f17369: %s\n", mlc_status_string(st));
        } else {
            printf("f17369:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17370: skipped (no shape)\n");
    printf("f17371: skipped (no shape)\n");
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
        mlc_status st = m2c_f17372(x, k, &y);
        if (st != MLC_OK) {
            printf("f17372: %s\n", mlc_status_string(st));
        } else {
            printf("f17372:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17373: skipped (no shape)\n");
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
        mlc_status st = m2c_f17374(x, k, &y);
        if (st != MLC_OK) {
            printf("f17374: %s\n", mlc_status_string(st));
        } else {
            printf("f17374:");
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
        mlc_status st = m2c_f17375(x, k, &y);
        if (st != MLC_OK) {
            printf("f17375: %s\n", mlc_status_string(st));
        } else {
            printf("f17375:");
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
        mlc_status st = m2c_f17376(x, k, &y);
        if (st != MLC_OK) {
            printf("f17376: %s\n", mlc_status_string(st));
        } else {
            printf("f17376:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17377: skipped (no shape)\n");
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
        mlc_status st = m2c_f17378(x, k, &y);
        if (st != MLC_OK) {
            printf("f17378: %s\n", mlc_status_string(st));
        } else {
            printf("f17378:");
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
        mlc_status st = m2c_f17379(x, k, &y);
        if (st != MLC_OK) {
            printf("f17379: %s\n", mlc_status_string(st));
        } else {
            printf("f17379:");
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
        mlc_status st = m2c_f17380(x, k, &y);
        if (st != MLC_OK) {
            printf("f17380: %s\n", mlc_status_string(st));
        } else {
            printf("f17380:");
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
        mlc_status st = m2c_f17381(x, k, &y);
        if (st != MLC_OK) {
            printf("f17381: %s\n", mlc_status_string(st));
        } else {
            printf("f17381:");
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
        mlc_status st = m2c_f17382(x, k, &y);
        if (st != MLC_OK) {
            printf("f17382: %s\n", mlc_status_string(st));
        } else {
            printf("f17382:");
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
        mlc_status st = m2c_f17383(x, k, &y);
        if (st != MLC_OK) {
            printf("f17383: %s\n", mlc_status_string(st));
        } else {
            printf("f17383:");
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
        mlc_status st = m2c_f17384(x, k, &y);
        if (st != MLC_OK) {
            printf("f17384: %s\n", mlc_status_string(st));
        } else {
            printf("f17384:");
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
        mlc_status st = m2c_f17385(x, k, &y);
        if (st != MLC_OK) {
            printf("f17385: %s\n", mlc_status_string(st));
        } else {
            printf("f17385:");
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
        mlc_status st = m2c_f17386(x, k, &y);
        if (st != MLC_OK) {
            printf("f17386: %s\n", mlc_status_string(st));
        } else {
            printf("f17386:");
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
        mlc_status st = m2c_f17387(x, k, &y);
        if (st != MLC_OK) {
            printf("f17387: %s\n", mlc_status_string(st));
        } else {
            printf("f17387:");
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
        mlc_status st = m2c_f17388(x, k, &y);
        if (st != MLC_OK) {
            printf("f17388: %s\n", mlc_status_string(st));
        } else {
            printf("f17388:");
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
        mlc_status st = m2c_f17389(x, k, &y);
        if (st != MLC_OK) {
            printf("f17389: %s\n", mlc_status_string(st));
        } else {
            printf("f17389:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17390: skipped (no shape)\n");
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
        mlc_status st = m2c_f17391(x, k, &y);
        if (st != MLC_OK) {
            printf("f17391: %s\n", mlc_status_string(st));
        } else {
            printf("f17391:");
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
        mlc_status st = m2c_f17392(x, k, &y);
        if (st != MLC_OK) {
            printf("f17392: %s\n", mlc_status_string(st));
        } else {
            printf("f17392:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17393: skipped (no shape)\n");
    printf("f17394: skipped (no shape)\n");
    printf("f17395: skipped (no shape)\n");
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
        mlc_status st = m2c_f17396(x, k, &y);
        if (st != MLC_OK) {
            printf("f17396: %s\n", mlc_status_string(st));
        } else {
            printf("f17396:");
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
        mlc_status st = m2c_f17397(x, k, &y);
        if (st != MLC_OK) {
            printf("f17397: %s\n", mlc_status_string(st));
        } else {
            printf("f17397:");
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
        mlc_status st = m2c_f17398(x, k, &y);
        if (st != MLC_OK) {
            printf("f17398: %s\n", mlc_status_string(st));
        } else {
            printf("f17398:");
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
        mlc_status st = m2c_f17399(x, k, &y);
        if (st != MLC_OK) {
            printf("f17399: %s\n", mlc_status_string(st));
        } else {
            printf("f17399:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17400: skipped (no shape)\n");
    printf("f17401: skipped (no shape)\n");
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
        mlc_status st = m2c_f17402(x, k, &y);
        if (st != MLC_OK) {
            printf("f17402: %s\n", mlc_status_string(st));
        } else {
            printf("f17402:");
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
        mlc_status st = m2c_f17403(x, k, &y);
        if (st != MLC_OK) {
            printf("f17403: %s\n", mlc_status_string(st));
        } else {
            printf("f17403:");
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
        mlc_status st = m2c_f17404(x, k, &y);
        if (st != MLC_OK) {
            printf("f17404: %s\n", mlc_status_string(st));
        } else {
            printf("f17404:");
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
        mlc_status st = m2c_f17405(x, k, &y);
        if (st != MLC_OK) {
            printf("f17405: %s\n", mlc_status_string(st));
        } else {
            printf("f17405:");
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
        mlc_status st = m2c_f17408(x, k, &y);
        if (st != MLC_OK) {
            printf("f17408: %s\n", mlc_status_string(st));
        } else {
            printf("f17408:");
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
        mlc_status st = m2c_f17409(x, k, &y);
        if (st != MLC_OK) {
            printf("f17409: %s\n", mlc_status_string(st));
        } else {
            printf("f17409:");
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
        mlc_status st = m2c_f17410(x, k, &y);
        if (st != MLC_OK) {
            printf("f17410: %s\n", mlc_status_string(st));
        } else {
            printf("f17410:");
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
        mlc_status st = m2c_f17411(x, k, &y);
        if (st != MLC_OK) {
            printf("f17411: %s\n", mlc_status_string(st));
        } else {
            printf("f17411:");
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
        mlc_status st = m2c_f17412(x, k, &y);
        if (st != MLC_OK) {
            printf("f17412: %s\n", mlc_status_string(st));
        } else {
            printf("f17412:");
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
        mlc_status st = m2c_f17413(x, k, &y);
        if (st != MLC_OK) {
            printf("f17413: %s\n", mlc_status_string(st));
        } else {
            printf("f17413:");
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
        mlc_status st = m2c_f17414(x, k, &y);
        if (st != MLC_OK) {
            printf("f17414: %s\n", mlc_status_string(st));
        } else {
            printf("f17414:");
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
        mlc_status st = m2c_f17415(x, k, &y);
        if (st != MLC_OK) {
            printf("f17415: %s\n", mlc_status_string(st));
        } else {
            printf("f17415:");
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
        mlc_status st = m2c_f17416(x, k, &y);
        if (st != MLC_OK) {
            printf("f17416: %s\n", mlc_status_string(st));
        } else {
            printf("f17416:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17417: skipped (no shape)\n");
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
        mlc_status st = m2c_f17418(x, k, &y);
        if (st != MLC_OK) {
            printf("f17418: %s\n", mlc_status_string(st));
        } else {
            printf("f17418:");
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
        mlc_status st = m2c_f17419(x, k, &y);
        if (st != MLC_OK) {
            printf("f17419: %s\n", mlc_status_string(st));
        } else {
            printf("f17419:");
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
        mlc_status st = m2c_f17420(x, k, &y);
        if (st != MLC_OK) {
            printf("f17420: %s\n", mlc_status_string(st));
        } else {
            printf("f17420:");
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
        mlc_status st = m2c_f17421(x, k, &y);
        if (st != MLC_OK) {
            printf("f17421: %s\n", mlc_status_string(st));
        } else {
            printf("f17421:");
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
        mlc_status st = m2c_f17422(x, k, &y);
        if (st != MLC_OK) {
            printf("f17422: %s\n", mlc_status_string(st));
        } else {
            printf("f17422:");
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
        mlc_status st = m2c_f17423(x, k, &y);
        if (st != MLC_OK) {
            printf("f17423: %s\n", mlc_status_string(st));
        } else {
            printf("f17423:");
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
        mlc_status st = m2c_f17424(x, k, &y);
        if (st != MLC_OK) {
            printf("f17424: %s\n", mlc_status_string(st));
        } else {
            printf("f17424:");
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
        mlc_status st = m2c_f17425(x, k, &y);
        if (st != MLC_OK) {
            printf("f17425: %s\n", mlc_status_string(st));
        } else {
            printf("f17425:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17426: skipped (no shape)\n");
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
        mlc_status st = m2c_f17427(x, k, &y);
        if (st != MLC_OK) {
            printf("f17427: %s\n", mlc_status_string(st));
        } else {
            printf("f17427:");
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
        mlc_status st = m2c_f17428(x, k, &y);
        if (st != MLC_OK) {
            printf("f17428: %s\n", mlc_status_string(st));
        } else {
            printf("f17428:");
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
        mlc_status st = m2c_f17429(x, k, &y);
        if (st != MLC_OK) {
            printf("f17429: %s\n", mlc_status_string(st));
        } else {
            printf("f17429:");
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
        mlc_status st = m2c_f17430(x, k, &y);
        if (st != MLC_OK) {
            printf("f17430: %s\n", mlc_status_string(st));
        } else {
            printf("f17430:");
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
        mlc_status st = m2c_f17431(x, k, &y);
        if (st != MLC_OK) {
            printf("f17431: %s\n", mlc_status_string(st));
        } else {
            printf("f17431:");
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
        mlc_status st = m2c_f17432(x, k, &y);
        if (st != MLC_OK) {
            printf("f17432: %s\n", mlc_status_string(st));
        } else {
            printf("f17432:");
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
        mlc_status st = m2c_f17433(x, k, &y);
        if (st != MLC_OK) {
            printf("f17433: %s\n", mlc_status_string(st));
        } else {
            printf("f17433:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17434: skipped (no shape)\n");
    printf("f17435: skipped (no shape)\n");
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
        mlc_status st = m2c_f17436(x, k, &y);
        if (st != MLC_OK) {
            printf("f17436: %s\n", mlc_status_string(st));
        } else {
            printf("f17436:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17437: skipped (no shape)\n");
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
        mlc_status st = m2c_f17438(x, k, &y);
        if (st != MLC_OK) {
            printf("f17438: %s\n", mlc_status_string(st));
        } else {
            printf("f17438:");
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
        mlc_status st = m2c_f17439(x, k, &y);
        if (st != MLC_OK) {
            printf("f17439: %s\n", mlc_status_string(st));
        } else {
            printf("f17439:");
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
        mlc_status st = m2c_f17440(x, k, &y);
        if (st != MLC_OK) {
            printf("f17440: %s\n", mlc_status_string(st));
        } else {
            printf("f17440:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17441: skipped (no shape)\n");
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
        mlc_status st = m2c_f17442(x, k, &y);
        if (st != MLC_OK) {
            printf("f17442: %s\n", mlc_status_string(st));
        } else {
            printf("f17442:");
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
        mlc_status st = m2c_f17443(x, k, &y);
        if (st != MLC_OK) {
            printf("f17443: %s\n", mlc_status_string(st));
        } else {
            printf("f17443:");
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
        mlc_status st = m2c_f17444(x, k, &y);
        if (st != MLC_OK) {
            printf("f17444: %s\n", mlc_status_string(st));
        } else {
            printf("f17444:");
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
        mlc_status st = m2c_f17445(x, k, &y);
        if (st != MLC_OK) {
            printf("f17445: %s\n", mlc_status_string(st));
        } else {
            printf("f17445:");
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
        mlc_status st = m2c_f17446(x, k, &y);
        if (st != MLC_OK) {
            printf("f17446: %s\n", mlc_status_string(st));
        } else {
            printf("f17446:");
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
        mlc_status st = m2c_f17447(x, k, &y);
        if (st != MLC_OK) {
            printf("f17447: %s\n", mlc_status_string(st));
        } else {
            printf("f17447:");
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
        mlc_status st = m2c_f17448(x, k, &y);
        if (st != MLC_OK) {
            printf("f17448: %s\n", mlc_status_string(st));
        } else {
            printf("f17448:");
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
        mlc_status st = m2c_f17449(x, k, &y);
        if (st != MLC_OK) {
            printf("f17449: %s\n", mlc_status_string(st));
        } else {
            printf("f17449:");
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
        mlc_status st = m2c_f17450(x, k, &y);
        if (st != MLC_OK) {
            printf("f17450: %s\n", mlc_status_string(st));
        } else {
            printf("f17450:");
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
        mlc_status st = m2c_f17451(x, k, &y);
        if (st != MLC_OK) {
            printf("f17451: %s\n", mlc_status_string(st));
        } else {
            printf("f17451:");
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
        mlc_status st = m2c_f17452(x, k, &y);
        if (st != MLC_OK) {
            printf("f17452: %s\n", mlc_status_string(st));
        } else {
            printf("f17452:");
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
        mlc_status st = m2c_f17453(x, k, &y);
        if (st != MLC_OK) {
            printf("f17453: %s\n", mlc_status_string(st));
        } else {
            printf("f17453:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17454: skipped (no shape)\n");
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
        mlc_status st = m2c_f17455(x, k, &y);
        if (st != MLC_OK) {
            printf("f17455: %s\n", mlc_status_string(st));
        } else {
            printf("f17455:");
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
        mlc_status st = m2c_f17456(x, k, &y);
        if (st != MLC_OK) {
            printf("f17456: %s\n", mlc_status_string(st));
        } else {
            printf("f17456:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17457: skipped (no shape)\n");
    printf("f17458: skipped (no shape)\n");
    printf("f17459: skipped (no shape)\n");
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
        mlc_status st = m2c_f17460(x, k, &y);
        if (st != MLC_OK) {
            printf("f17460: %s\n", mlc_status_string(st));
        } else {
            printf("f17460:");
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
        mlc_status st = m2c_f17461(x, k, &y);
        if (st != MLC_OK) {
            printf("f17461: %s\n", mlc_status_string(st));
        } else {
            printf("f17461:");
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
        mlc_status st = m2c_f17462(x, k, &y);
        if (st != MLC_OK) {
            printf("f17462: %s\n", mlc_status_string(st));
        } else {
            printf("f17462:");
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
        mlc_status st = m2c_f17463(x, k, &y);
        if (st != MLC_OK) {
            printf("f17463: %s\n", mlc_status_string(st));
        } else {
            printf("f17463:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17464: skipped (no shape)\n");
    printf("f17465: skipped (no shape)\n");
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
        mlc_status st = m2c_f17466(x, k, &y);
        if (st != MLC_OK) {
            printf("f17466: %s\n", mlc_status_string(st));
        } else {
            printf("f17466:");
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
        mlc_status st = m2c_f17467(x, k, &y);
        if (st != MLC_OK) {
            printf("f17467: %s\n", mlc_status_string(st));
        } else {
            printf("f17467:");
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
        mlc_status st = m2c_f17468(x, k, &y);
        if (st != MLC_OK) {
            printf("f17468: %s\n", mlc_status_string(st));
        } else {
            printf("f17468:");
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
        mlc_status st = m2c_f17469(x, k, &y);
        if (st != MLC_OK) {
            printf("f17469: %s\n", mlc_status_string(st));
        } else {
            printf("f17469:");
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
        mlc_status st = m2c_f17472(x, k, &y);
        if (st != MLC_OK) {
            printf("f17472: %s\n", mlc_status_string(st));
        } else {
            printf("f17472:");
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
        mlc_status st = m2c_f17473(x, k, &y);
        if (st != MLC_OK) {
            printf("f17473: %s\n", mlc_status_string(st));
        } else {
            printf("f17473:");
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
        mlc_status st = m2c_f17474(x, k, &y);
        if (st != MLC_OK) {
            printf("f17474: %s\n", mlc_status_string(st));
        } else {
            printf("f17474:");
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
        mlc_status st = m2c_f17475(x, k, &y);
        if (st != MLC_OK) {
            printf("f17475: %s\n", mlc_status_string(st));
        } else {
            printf("f17475:");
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
        mlc_status st = m2c_f17476(x, k, &y);
        if (st != MLC_OK) {
            printf("f17476: %s\n", mlc_status_string(st));
        } else {
            printf("f17476:");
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
        mlc_status st = m2c_f17477(x, k, &y);
        if (st != MLC_OK) {
            printf("f17477: %s\n", mlc_status_string(st));
        } else {
            printf("f17477:");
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
        mlc_status st = m2c_f17478(x, k, &y);
        if (st != MLC_OK) {
            printf("f17478: %s\n", mlc_status_string(st));
        } else {
            printf("f17478:");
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
        mlc_status st = m2c_f17479(x, k, &y);
        if (st != MLC_OK) {
            printf("f17479: %s\n", mlc_status_string(st));
        } else {
            printf("f17479:");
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
        mlc_status st = m2c_f17480(x, k, &y);
        if (st != MLC_OK) {
            printf("f17480: %s\n", mlc_status_string(st));
        } else {
            printf("f17480:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17481: skipped (no shape)\n");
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
        mlc_status st = m2c_f17482(x, k, &y);
        if (st != MLC_OK) {
            printf("f17482: %s\n", mlc_status_string(st));
        } else {
            printf("f17482:");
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
        mlc_status st = m2c_f17483(x, k, &y);
        if (st != MLC_OK) {
            printf("f17483: %s\n", mlc_status_string(st));
        } else {
            printf("f17483:");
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
        mlc_status st = m2c_f17484(x, k, &y);
        if (st != MLC_OK) {
            printf("f17484: %s\n", mlc_status_string(st));
        } else {
            printf("f17484:");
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
        mlc_status st = m2c_f17485(x, k, &y);
        if (st != MLC_OK) {
            printf("f17485: %s\n", mlc_status_string(st));
        } else {
            printf("f17485:");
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
        mlc_status st = m2c_f17486(x, k, &y);
        if (st != MLC_OK) {
            printf("f17486: %s\n", mlc_status_string(st));
        } else {
            printf("f17486:");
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
        mlc_status st = m2c_f17487(x, k, &y);
        if (st != MLC_OK) {
            printf("f17487: %s\n", mlc_status_string(st));
        } else {
            printf("f17487:");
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
        mlc_status st = m2c_f17488(x, k, &y);
        if (st != MLC_OK) {
            printf("f17488: %s\n", mlc_status_string(st));
        } else {
            printf("f17488:");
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
        mlc_status st = m2c_f17489(x, k, &y);
        if (st != MLC_OK) {
            printf("f17489: %s\n", mlc_status_string(st));
        } else {
            printf("f17489:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17490: skipped (no shape)\n");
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
        mlc_status st = m2c_f17491(x, k, &y);
        if (st != MLC_OK) {
            printf("f17491: %s\n", mlc_status_string(st));
        } else {
            printf("f17491:");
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
        mlc_status st = m2c_f17492(x, k, &y);
        if (st != MLC_OK) {
            printf("f17492: %s\n", mlc_status_string(st));
        } else {
            printf("f17492:");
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
        mlc_status st = m2c_f17493(x, k, &y);
        if (st != MLC_OK) {
            printf("f17493: %s\n", mlc_status_string(st));
        } else {
            printf("f17493:");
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
        mlc_status st = m2c_f17494(x, k, &y);
        if (st != MLC_OK) {
            printf("f17494: %s\n", mlc_status_string(st));
        } else {
            printf("f17494:");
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
        mlc_status st = m2c_f17495(x, k, &y);
        if (st != MLC_OK) {
            printf("f17495: %s\n", mlc_status_string(st));
        } else {
            printf("f17495:");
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
        mlc_status st = m2c_f17496(x, k, &y);
        if (st != MLC_OK) {
            printf("f17496: %s\n", mlc_status_string(st));
        } else {
            printf("f17496:");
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
        mlc_status st = m2c_f17497(x, k, &y);
        if (st != MLC_OK) {
            printf("f17497: %s\n", mlc_status_string(st));
        } else {
            printf("f17497:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17498: skipped (no shape)\n");
    printf("f17499: skipped (no shape)\n");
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
        mlc_status st = m2c_f17500(x, k, &y);
        if (st != MLC_OK) {
            printf("f17500: %s\n", mlc_status_string(st));
        } else {
            printf("f17500:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17501: skipped (no shape)\n");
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
        mlc_status st = m2c_f17502(x, k, &y);
        if (st != MLC_OK) {
            printf("f17502: %s\n", mlc_status_string(st));
        } else {
            printf("f17502:");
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
        mlc_status st = m2c_f17503(x, k, &y);
        if (st != MLC_OK) {
            printf("f17503: %s\n", mlc_status_string(st));
        } else {
            printf("f17503:");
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
        mlc_status st = m2c_f17504(x, k, &y);
        if (st != MLC_OK) {
            printf("f17504: %s\n", mlc_status_string(st));
        } else {
            printf("f17504:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17505: skipped (no shape)\n");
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
        mlc_status st = m2c_f17506(x, k, &y);
        if (st != MLC_OK) {
            printf("f17506: %s\n", mlc_status_string(st));
        } else {
            printf("f17506:");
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
        mlc_status st = m2c_f17507(x, k, &y);
        if (st != MLC_OK) {
            printf("f17507: %s\n", mlc_status_string(st));
        } else {
            printf("f17507:");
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
        mlc_status st = m2c_f17508(x, k, &y);
        if (st != MLC_OK) {
            printf("f17508: %s\n", mlc_status_string(st));
        } else {
            printf("f17508:");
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
        mlc_status st = m2c_f17509(x, k, &y);
        if (st != MLC_OK) {
            printf("f17509: %s\n", mlc_status_string(st));
        } else {
            printf("f17509:");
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
        mlc_status st = m2c_f17510(x, k, &y);
        if (st != MLC_OK) {
            printf("f17510: %s\n", mlc_status_string(st));
        } else {
            printf("f17510:");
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
        mlc_status st = m2c_f17511(x, k, &y);
        if (st != MLC_OK) {
            printf("f17511: %s\n", mlc_status_string(st));
        } else {
            printf("f17511:");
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
        mlc_status st = m2c_f17512(x, k, &y);
        if (st != MLC_OK) {
            printf("f17512: %s\n", mlc_status_string(st));
        } else {
            printf("f17512:");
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
        mlc_status st = m2c_f17513(x, k, &y);
        if (st != MLC_OK) {
            printf("f17513: %s\n", mlc_status_string(st));
        } else {
            printf("f17513:");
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
        mlc_status st = m2c_f17514(x, k, &y);
        if (st != MLC_OK) {
            printf("f17514: %s\n", mlc_status_string(st));
        } else {
            printf("f17514:");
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
        mlc_status st = m2c_f17515(x, k, &y);
        if (st != MLC_OK) {
            printf("f17515: %s\n", mlc_status_string(st));
        } else {
            printf("f17515:");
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
        mlc_status st = m2c_f17516(x, k, &y);
        if (st != MLC_OK) {
            printf("f17516: %s\n", mlc_status_string(st));
        } else {
            printf("f17516:");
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
        mlc_status st = m2c_f17517(x, k, &y);
        if (st != MLC_OK) {
            printf("f17517: %s\n", mlc_status_string(st));
        } else {
            printf("f17517:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17518: skipped (no shape)\n");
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
        mlc_status st = m2c_f17519(x, k, &y);
        if (st != MLC_OK) {
            printf("f17519: %s\n", mlc_status_string(st));
        } else {
            printf("f17519:");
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
        mlc_status st = m2c_f17520(x, k, &y);
        if (st != MLC_OK) {
            printf("f17520: %s\n", mlc_status_string(st));
        } else {
            printf("f17520:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17521: skipped (no shape)\n");
    printf("f17522: skipped (no shape)\n");
    printf("f17523: skipped (no shape)\n");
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
        mlc_status st = m2c_f17524(x, k, &y);
        if (st != MLC_OK) {
            printf("f17524: %s\n", mlc_status_string(st));
        } else {
            printf("f17524:");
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
        mlc_status st = m2c_f17525(x, k, &y);
        if (st != MLC_OK) {
            printf("f17525: %s\n", mlc_status_string(st));
        } else {
            printf("f17525:");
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
        mlc_status st = m2c_f17526(x, k, &y);
        if (st != MLC_OK) {
            printf("f17526: %s\n", mlc_status_string(st));
        } else {
            printf("f17526:");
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
        mlc_status st = m2c_f17527(x, k, &y);
        if (st != MLC_OK) {
            printf("f17527: %s\n", mlc_status_string(st));
        } else {
            printf("f17527:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17528: skipped (no shape)\n");
    printf("f17529: skipped (no shape)\n");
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
        mlc_status st = m2c_f17530(x, k, &y);
        if (st != MLC_OK) {
            printf("f17530: %s\n", mlc_status_string(st));
        } else {
            printf("f17530:");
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
        mlc_status st = m2c_f17531(x, k, &y);
        if (st != MLC_OK) {
            printf("f17531: %s\n", mlc_status_string(st));
        } else {
            printf("f17531:");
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
        mlc_status st = m2c_f17532(x, k, &y);
        if (st != MLC_OK) {
            printf("f17532: %s\n", mlc_status_string(st));
        } else {
            printf("f17532:");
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
        mlc_status st = m2c_f17533(x, k, &y);
        if (st != MLC_OK) {
            printf("f17533: %s\n", mlc_status_string(st));
        } else {
            printf("f17533:");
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
        mlc_status st = m2c_f17536(x, k, &y);
        if (st != MLC_OK) {
            printf("f17536: %s\n", mlc_status_string(st));
        } else {
            printf("f17536:");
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
        mlc_status st = m2c_f17537(x, k, &y);
        if (st != MLC_OK) {
            printf("f17537: %s\n", mlc_status_string(st));
        } else {
            printf("f17537:");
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
        mlc_status st = m2c_f17538(x, k, &y);
        if (st != MLC_OK) {
            printf("f17538: %s\n", mlc_status_string(st));
        } else {
            printf("f17538:");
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
        mlc_status st = m2c_f17539(x, k, &y);
        if (st != MLC_OK) {
            printf("f17539: %s\n", mlc_status_string(st));
        } else {
            printf("f17539:");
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
        mlc_status st = m2c_f17540(x, k, &y);
        if (st != MLC_OK) {
            printf("f17540: %s\n", mlc_status_string(st));
        } else {
            printf("f17540:");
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
        mlc_status st = m2c_f17541(x, k, &y);
        if (st != MLC_OK) {
            printf("f17541: %s\n", mlc_status_string(st));
        } else {
            printf("f17541:");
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
        mlc_status st = m2c_f17542(x, k, &y);
        if (st != MLC_OK) {
            printf("f17542: %s\n", mlc_status_string(st));
        } else {
            printf("f17542:");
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
        mlc_status st = m2c_f17543(x, k, &y);
        if (st != MLC_OK) {
            printf("f17543: %s\n", mlc_status_string(st));
        } else {
            printf("f17543:");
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
        mlc_status st = m2c_f17544(x, k, &y);
        if (st != MLC_OK) {
            printf("f17544: %s\n", mlc_status_string(st));
        } else {
            printf("f17544:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17545: skipped (no shape)\n");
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
        mlc_status st = m2c_f17546(x, k, &y);
        if (st != MLC_OK) {
            printf("f17546: %s\n", mlc_status_string(st));
        } else {
            printf("f17546:");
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
        mlc_status st = m2c_f17547(x, k, &y);
        if (st != MLC_OK) {
            printf("f17547: %s\n", mlc_status_string(st));
        } else {
            printf("f17547:");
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
        mlc_status st = m2c_f17548(x, k, &y);
        if (st != MLC_OK) {
            printf("f17548: %s\n", mlc_status_string(st));
        } else {
            printf("f17548:");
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
        mlc_status st = m2c_f17549(x, k, &y);
        if (st != MLC_OK) {
            printf("f17549: %s\n", mlc_status_string(st));
        } else {
            printf("f17549:");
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
        mlc_status st = m2c_f17550(x, k, &y);
        if (st != MLC_OK) {
            printf("f17550: %s\n", mlc_status_string(st));
        } else {
            printf("f17550:");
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
        mlc_status st = m2c_f17551(x, k, &y);
        if (st != MLC_OK) {
            printf("f17551: %s\n", mlc_status_string(st));
        } else {
            printf("f17551:");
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
        mlc_status st = m2c_f17552(x, k, &y);
        if (st != MLC_OK) {
            printf("f17552: %s\n", mlc_status_string(st));
        } else {
            printf("f17552:");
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
        mlc_status st = m2c_f17553(x, k, &y);
        if (st != MLC_OK) {
            printf("f17553: %s\n", mlc_status_string(st));
        } else {
            printf("f17553:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17554: skipped (no shape)\n");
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
        mlc_status st = m2c_f17555(x, k, &y);
        if (st != MLC_OK) {
            printf("f17555: %s\n", mlc_status_string(st));
        } else {
            printf("f17555:");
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
        mlc_status st = m2c_f17556(x, k, &y);
        if (st != MLC_OK) {
            printf("f17556: %s\n", mlc_status_string(st));
        } else {
            printf("f17556:");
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
        mlc_status st = m2c_f17557(x, k, &y);
        if (st != MLC_OK) {
            printf("f17557: %s\n", mlc_status_string(st));
        } else {
            printf("f17557:");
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
        mlc_status st = m2c_f17558(x, k, &y);
        if (st != MLC_OK) {
            printf("f17558: %s\n", mlc_status_string(st));
        } else {
            printf("f17558:");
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
        mlc_status st = m2c_f17559(x, k, &y);
        if (st != MLC_OK) {
            printf("f17559: %s\n", mlc_status_string(st));
        } else {
            printf("f17559:");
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
        mlc_status st = m2c_f17560(x, k, &y);
        if (st != MLC_OK) {
            printf("f17560: %s\n", mlc_status_string(st));
        } else {
            printf("f17560:");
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
        mlc_status st = m2c_f17561(x, k, &y);
        if (st != MLC_OK) {
            printf("f17561: %s\n", mlc_status_string(st));
        } else {
            printf("f17561:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17562: skipped (no shape)\n");
    printf("f17563: skipped (no shape)\n");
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
        mlc_status st = m2c_f17564(x, k, &y);
        if (st != MLC_OK) {
            printf("f17564: %s\n", mlc_status_string(st));
        } else {
            printf("f17564:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17565: skipped (no shape)\n");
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
        mlc_status st = m2c_f17566(x, k, &y);
        if (st != MLC_OK) {
            printf("f17566: %s\n", mlc_status_string(st));
        } else {
            printf("f17566:");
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
        mlc_status st = m2c_f17567(x, k, &y);
        if (st != MLC_OK) {
            printf("f17567: %s\n", mlc_status_string(st));
        } else {
            printf("f17567:");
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
        mlc_status st = m2c_f17568(x, k, &y);
        if (st != MLC_OK) {
            printf("f17568: %s\n", mlc_status_string(st));
        } else {
            printf("f17568:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17569: skipped (no shape)\n");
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
        mlc_status st = m2c_f17570(x, k, &y);
        if (st != MLC_OK) {
            printf("f17570: %s\n", mlc_status_string(st));
        } else {
            printf("f17570:");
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
        mlc_status st = m2c_f17571(x, k, &y);
        if (st != MLC_OK) {
            printf("f17571: %s\n", mlc_status_string(st));
        } else {
            printf("f17571:");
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
        mlc_status st = m2c_f17572(x, k, &y);
        if (st != MLC_OK) {
            printf("f17572: %s\n", mlc_status_string(st));
        } else {
            printf("f17572:");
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
        mlc_status st = m2c_f17573(x, k, &y);
        if (st != MLC_OK) {
            printf("f17573: %s\n", mlc_status_string(st));
        } else {
            printf("f17573:");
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
        mlc_status st = m2c_f17574(x, k, &y);
        if (st != MLC_OK) {
            printf("f17574: %s\n", mlc_status_string(st));
        } else {
            printf("f17574:");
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
        mlc_status st = m2c_f17575(x, k, &y);
        if (st != MLC_OK) {
            printf("f17575: %s\n", mlc_status_string(st));
        } else {
            printf("f17575:");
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
        mlc_status st = m2c_f17576(x, k, &y);
        if (st != MLC_OK) {
            printf("f17576: %s\n", mlc_status_string(st));
        } else {
            printf("f17576:");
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
        mlc_status st = m2c_f17577(x, k, &y);
        if (st != MLC_OK) {
            printf("f17577: %s\n", mlc_status_string(st));
        } else {
            printf("f17577:");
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
        mlc_status st = m2c_f17578(x, k, &y);
        if (st != MLC_OK) {
            printf("f17578: %s\n", mlc_status_string(st));
        } else {
            printf("f17578:");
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
        mlc_status st = m2c_f17579(x, k, &y);
        if (st != MLC_OK) {
            printf("f17579: %s\n", mlc_status_string(st));
        } else {
            printf("f17579:");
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
        mlc_status st = m2c_f17580(x, k, &y);
        if (st != MLC_OK) {
            printf("f17580: %s\n", mlc_status_string(st));
        } else {
            printf("f17580:");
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
        mlc_status st = m2c_f17581(x, k, &y);
        if (st != MLC_OK) {
            printf("f17581: %s\n", mlc_status_string(st));
        } else {
            printf("f17581:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17582: skipped (no shape)\n");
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
        mlc_status st = m2c_f17583(x, k, &y);
        if (st != MLC_OK) {
            printf("f17583: %s\n", mlc_status_string(st));
        } else {
            printf("f17583:");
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
        mlc_status st = m2c_f17584(x, k, &y);
        if (st != MLC_OK) {
            printf("f17584: %s\n", mlc_status_string(st));
        } else {
            printf("f17584:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17585: skipped (no shape)\n");
    printf("f17586: skipped (no shape)\n");
    printf("f17587: skipped (no shape)\n");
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
        mlc_status st = m2c_f17588(x, k, &y);
        if (st != MLC_OK) {
            printf("f17588: %s\n", mlc_status_string(st));
        } else {
            printf("f17588:");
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
        mlc_status st = m2c_f17589(x, k, &y);
        if (st != MLC_OK) {
            printf("f17589: %s\n", mlc_status_string(st));
        } else {
            printf("f17589:");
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
        mlc_status st = m2c_f17590(x, k, &y);
        if (st != MLC_OK) {
            printf("f17590: %s\n", mlc_status_string(st));
        } else {
            printf("f17590:");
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
        mlc_status st = m2c_f17591(x, k, &y);
        if (st != MLC_OK) {
            printf("f17591: %s\n", mlc_status_string(st));
        } else {
            printf("f17591:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17592: skipped (no shape)\n");
    printf("f17593: skipped (no shape)\n");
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
        mlc_status st = m2c_f17594(x, k, &y);
        if (st != MLC_OK) {
            printf("f17594: %s\n", mlc_status_string(st));
        } else {
            printf("f17594:");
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
        mlc_status st = m2c_f17595(x, k, &y);
        if (st != MLC_OK) {
            printf("f17595: %s\n", mlc_status_string(st));
        } else {
            printf("f17595:");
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
        mlc_status st = m2c_f17596(x, k, &y);
        if (st != MLC_OK) {
            printf("f17596: %s\n", mlc_status_string(st));
        } else {
            printf("f17596:");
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
        mlc_status st = m2c_f17597(x, k, &y);
        if (st != MLC_OK) {
            printf("f17597: %s\n", mlc_status_string(st));
        } else {
            printf("f17597:");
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
        mlc_status st = m2c_f17600(x, k, &y);
        if (st != MLC_OK) {
            printf("f17600: %s\n", mlc_status_string(st));
        } else {
            printf("f17600:");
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
        mlc_status st = m2c_f17601(x, k, &y);
        if (st != MLC_OK) {
            printf("f17601: %s\n", mlc_status_string(st));
        } else {
            printf("f17601:");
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
        mlc_status st = m2c_f17602(x, k, &y);
        if (st != MLC_OK) {
            printf("f17602: %s\n", mlc_status_string(st));
        } else {
            printf("f17602:");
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
        mlc_status st = m2c_f17603(x, k, &y);
        if (st != MLC_OK) {
            printf("f17603: %s\n", mlc_status_string(st));
        } else {
            printf("f17603:");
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
        mlc_status st = m2c_f17604(x, k, &y);
        if (st != MLC_OK) {
            printf("f17604: %s\n", mlc_status_string(st));
        } else {
            printf("f17604:");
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
        mlc_status st = m2c_f17605(x, k, &y);
        if (st != MLC_OK) {
            printf("f17605: %s\n", mlc_status_string(st));
        } else {
            printf("f17605:");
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
        mlc_status st = m2c_f17606(x, k, &y);
        if (st != MLC_OK) {
            printf("f17606: %s\n", mlc_status_string(st));
        } else {
            printf("f17606:");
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
        mlc_status st = m2c_f17607(x, k, &y);
        if (st != MLC_OK) {
            printf("f17607: %s\n", mlc_status_string(st));
        } else {
            printf("f17607:");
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
        mlc_status st = m2c_f17608(x, k, &y);
        if (st != MLC_OK) {
            printf("f17608: %s\n", mlc_status_string(st));
        } else {
            printf("f17608:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17609: skipped (no shape)\n");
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
        mlc_status st = m2c_f17610(x, k, &y);
        if (st != MLC_OK) {
            printf("f17610: %s\n", mlc_status_string(st));
        } else {
            printf("f17610:");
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
        mlc_status st = m2c_f17611(x, k, &y);
        if (st != MLC_OK) {
            printf("f17611: %s\n", mlc_status_string(st));
        } else {
            printf("f17611:");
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
        mlc_status st = m2c_f17612(x, k, &y);
        if (st != MLC_OK) {
            printf("f17612: %s\n", mlc_status_string(st));
        } else {
            printf("f17612:");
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
        mlc_status st = m2c_f17613(x, k, &y);
        if (st != MLC_OK) {
            printf("f17613: %s\n", mlc_status_string(st));
        } else {
            printf("f17613:");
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
        mlc_status st = m2c_f17614(x, k, &y);
        if (st != MLC_OK) {
            printf("f17614: %s\n", mlc_status_string(st));
        } else {
            printf("f17614:");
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
        mlc_status st = m2c_f17615(x, k, &y);
        if (st != MLC_OK) {
            printf("f17615: %s\n", mlc_status_string(st));
        } else {
            printf("f17615:");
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
        mlc_status st = m2c_f17616(x, k, &y);
        if (st != MLC_OK) {
            printf("f17616: %s\n", mlc_status_string(st));
        } else {
            printf("f17616:");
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
        mlc_status st = m2c_f17617(x, k, &y);
        if (st != MLC_OK) {
            printf("f17617: %s\n", mlc_status_string(st));
        } else {
            printf("f17617:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17618: skipped (no shape)\n");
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
        mlc_status st = m2c_f17619(x, k, &y);
        if (st != MLC_OK) {
            printf("f17619: %s\n", mlc_status_string(st));
        } else {
            printf("f17619:");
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
        mlc_status st = m2c_f17620(x, k, &y);
        if (st != MLC_OK) {
            printf("f17620: %s\n", mlc_status_string(st));
        } else {
            printf("f17620:");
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
        mlc_status st = m2c_f17621(x, k, &y);
        if (st != MLC_OK) {
            printf("f17621: %s\n", mlc_status_string(st));
        } else {
            printf("f17621:");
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
        mlc_status st = m2c_f17622(x, k, &y);
        if (st != MLC_OK) {
            printf("f17622: %s\n", mlc_status_string(st));
        } else {
            printf("f17622:");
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
        mlc_status st = m2c_f17623(x, k, &y);
        if (st != MLC_OK) {
            printf("f17623: %s\n", mlc_status_string(st));
        } else {
            printf("f17623:");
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
        mlc_status st = m2c_f17624(x, k, &y);
        if (st != MLC_OK) {
            printf("f17624: %s\n", mlc_status_string(st));
        } else {
            printf("f17624:");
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
        mlc_status st = m2c_f17625(x, k, &y);
        if (st != MLC_OK) {
            printf("f17625: %s\n", mlc_status_string(st));
        } else {
            printf("f17625:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17626: skipped (no shape)\n");
    printf("f17627: skipped (no shape)\n");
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
        mlc_status st = m2c_f17628(x, k, &y);
        if (st != MLC_OK) {
            printf("f17628: %s\n", mlc_status_string(st));
        } else {
            printf("f17628:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17629: skipped (no shape)\n");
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
        mlc_status st = m2c_f17630(x, k, &y);
        if (st != MLC_OK) {
            printf("f17630: %s\n", mlc_status_string(st));
        } else {
            printf("f17630:");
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
        mlc_status st = m2c_f17631(x, k, &y);
        if (st != MLC_OK) {
            printf("f17631: %s\n", mlc_status_string(st));
        } else {
            printf("f17631:");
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
        mlc_status st = m2c_f17632(x, k, &y);
        if (st != MLC_OK) {
            printf("f17632: %s\n", mlc_status_string(st));
        } else {
            printf("f17632:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17633: skipped (no shape)\n");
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
        mlc_status st = m2c_f17634(x, k, &y);
        if (st != MLC_OK) {
            printf("f17634: %s\n", mlc_status_string(st));
        } else {
            printf("f17634:");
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
        mlc_status st = m2c_f17635(x, k, &y);
        if (st != MLC_OK) {
            printf("f17635: %s\n", mlc_status_string(st));
        } else {
            printf("f17635:");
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
        mlc_status st = m2c_f17636(x, k, &y);
        if (st != MLC_OK) {
            printf("f17636: %s\n", mlc_status_string(st));
        } else {
            printf("f17636:");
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
        mlc_status st = m2c_f17637(x, k, &y);
        if (st != MLC_OK) {
            printf("f17637: %s\n", mlc_status_string(st));
        } else {
            printf("f17637:");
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
        mlc_status st = m2c_f17638(x, k, &y);
        if (st != MLC_OK) {
            printf("f17638: %s\n", mlc_status_string(st));
        } else {
            printf("f17638:");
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
        mlc_status st = m2c_f17639(x, k, &y);
        if (st != MLC_OK) {
            printf("f17639: %s\n", mlc_status_string(st));
        } else {
            printf("f17639:");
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
        mlc_status st = m2c_f17640(x, k, &y);
        if (st != MLC_OK) {
            printf("f17640: %s\n", mlc_status_string(st));
        } else {
            printf("f17640:");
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
        mlc_status st = m2c_f17641(x, k, &y);
        if (st != MLC_OK) {
            printf("f17641: %s\n", mlc_status_string(st));
        } else {
            printf("f17641:");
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
        mlc_status st = m2c_f17642(x, k, &y);
        if (st != MLC_OK) {
            printf("f17642: %s\n", mlc_status_string(st));
        } else {
            printf("f17642:");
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
        mlc_status st = m2c_f17643(x, k, &y);
        if (st != MLC_OK) {
            printf("f17643: %s\n", mlc_status_string(st));
        } else {
            printf("f17643:");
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
        mlc_status st = m2c_f17644(x, k, &y);
        if (st != MLC_OK) {
            printf("f17644: %s\n", mlc_status_string(st));
        } else {
            printf("f17644:");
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
        mlc_status st = m2c_f17645(x, k, &y);
        if (st != MLC_OK) {
            printf("f17645: %s\n", mlc_status_string(st));
        } else {
            printf("f17645:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17646: skipped (no shape)\n");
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
        mlc_status st = m2c_f17647(x, k, &y);
        if (st != MLC_OK) {
            printf("f17647: %s\n", mlc_status_string(st));
        } else {
            printf("f17647:");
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
        mlc_status st = m2c_f17648(x, k, &y);
        if (st != MLC_OK) {
            printf("f17648: %s\n", mlc_status_string(st));
        } else {
            printf("f17648:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17649: skipped (no shape)\n");
    printf("f17650: skipped (no shape)\n");
    printf("f17651: skipped (no shape)\n");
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
        mlc_status st = m2c_f17652(x, k, &y);
        if (st != MLC_OK) {
            printf("f17652: %s\n", mlc_status_string(st));
        } else {
            printf("f17652:");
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
        mlc_status st = m2c_f17653(x, k, &y);
        if (st != MLC_OK) {
            printf("f17653: %s\n", mlc_status_string(st));
        } else {
            printf("f17653:");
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
        mlc_status st = m2c_f17654(x, k, &y);
        if (st != MLC_OK) {
            printf("f17654: %s\n", mlc_status_string(st));
        } else {
            printf("f17654:");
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
        mlc_status st = m2c_f17655(x, k, &y);
        if (st != MLC_OK) {
            printf("f17655: %s\n", mlc_status_string(st));
        } else {
            printf("f17655:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17656: skipped (no shape)\n");
    printf("f17657: skipped (no shape)\n");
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
        mlc_status st = m2c_f17658(x, k, &y);
        if (st != MLC_OK) {
            printf("f17658: %s\n", mlc_status_string(st));
        } else {
            printf("f17658:");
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
        mlc_status st = m2c_f17659(x, k, &y);
        if (st != MLC_OK) {
            printf("f17659: %s\n", mlc_status_string(st));
        } else {
            printf("f17659:");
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
        mlc_status st = m2c_f17660(x, k, &y);
        if (st != MLC_OK) {
            printf("f17660: %s\n", mlc_status_string(st));
        } else {
            printf("f17660:");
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
        mlc_status st = m2c_f17661(x, k, &y);
        if (st != MLC_OK) {
            printf("f17661: %s\n", mlc_status_string(st));
        } else {
            printf("f17661:");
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
        mlc_status st = m2c_f17664(x, k, &y);
        if (st != MLC_OK) {
            printf("f17664: %s\n", mlc_status_string(st));
        } else {
            printf("f17664:");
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
        mlc_status st = m2c_f17665(x, k, &y);
        if (st != MLC_OK) {
            printf("f17665: %s\n", mlc_status_string(st));
        } else {
            printf("f17665:");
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
        mlc_status st = m2c_f17666(x, k, &y);
        if (st != MLC_OK) {
            printf("f17666: %s\n", mlc_status_string(st));
        } else {
            printf("f17666:");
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
        mlc_status st = m2c_f17667(x, k, &y);
        if (st != MLC_OK) {
            printf("f17667: %s\n", mlc_status_string(st));
        } else {
            printf("f17667:");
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
        mlc_status st = m2c_f17668(x, k, &y);
        if (st != MLC_OK) {
            printf("f17668: %s\n", mlc_status_string(st));
        } else {
            printf("f17668:");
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
        mlc_status st = m2c_f17669(x, k, &y);
        if (st != MLC_OK) {
            printf("f17669: %s\n", mlc_status_string(st));
        } else {
            printf("f17669:");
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
        mlc_status st = m2c_f17670(x, k, &y);
        if (st != MLC_OK) {
            printf("f17670: %s\n", mlc_status_string(st));
        } else {
            printf("f17670:");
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
        mlc_status st = m2c_f17671(x, k, &y);
        if (st != MLC_OK) {
            printf("f17671: %s\n", mlc_status_string(st));
        } else {
            printf("f17671:");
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
        mlc_status st = m2c_f17672(x, k, &y);
        if (st != MLC_OK) {
            printf("f17672: %s\n", mlc_status_string(st));
        } else {
            printf("f17672:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17673: skipped (no shape)\n");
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
        mlc_status st = m2c_f17674(x, k, &y);
        if (st != MLC_OK) {
            printf("f17674: %s\n", mlc_status_string(st));
        } else {
            printf("f17674:");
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
        mlc_status st = m2c_f17675(x, k, &y);
        if (st != MLC_OK) {
            printf("f17675: %s\n", mlc_status_string(st));
        } else {
            printf("f17675:");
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
        mlc_status st = m2c_f17676(x, k, &y);
        if (st != MLC_OK) {
            printf("f17676: %s\n", mlc_status_string(st));
        } else {
            printf("f17676:");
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
        mlc_status st = m2c_f17677(x, k, &y);
        if (st != MLC_OK) {
            printf("f17677: %s\n", mlc_status_string(st));
        } else {
            printf("f17677:");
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
        mlc_status st = m2c_f17678(x, k, &y);
        if (st != MLC_OK) {
            printf("f17678: %s\n", mlc_status_string(st));
        } else {
            printf("f17678:");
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
        mlc_status st = m2c_f17679(x, k, &y);
        if (st != MLC_OK) {
            printf("f17679: %s\n", mlc_status_string(st));
        } else {
            printf("f17679:");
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
        mlc_status st = m2c_f17680(x, k, &y);
        if (st != MLC_OK) {
            printf("f17680: %s\n", mlc_status_string(st));
        } else {
            printf("f17680:");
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
        mlc_status st = m2c_f17681(x, k, &y);
        if (st != MLC_OK) {
            printf("f17681: %s\n", mlc_status_string(st));
        } else {
            printf("f17681:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17682: skipped (no shape)\n");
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
        mlc_status st = m2c_f17683(x, k, &y);
        if (st != MLC_OK) {
            printf("f17683: %s\n", mlc_status_string(st));
        } else {
            printf("f17683:");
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
        mlc_status st = m2c_f17684(x, k, &y);
        if (st != MLC_OK) {
            printf("f17684: %s\n", mlc_status_string(st));
        } else {
            printf("f17684:");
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
        mlc_status st = m2c_f17685(x, k, &y);
        if (st != MLC_OK) {
            printf("f17685: %s\n", mlc_status_string(st));
        } else {
            printf("f17685:");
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
        mlc_status st = m2c_f17686(x, k, &y);
        if (st != MLC_OK) {
            printf("f17686: %s\n", mlc_status_string(st));
        } else {
            printf("f17686:");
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
        mlc_status st = m2c_f17687(x, k, &y);
        if (st != MLC_OK) {
            printf("f17687: %s\n", mlc_status_string(st));
        } else {
            printf("f17687:");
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
        mlc_status st = m2c_f17688(x, k, &y);
        if (st != MLC_OK) {
            printf("f17688: %s\n", mlc_status_string(st));
        } else {
            printf("f17688:");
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
        mlc_status st = m2c_f17689(x, k, &y);
        if (st != MLC_OK) {
            printf("f17689: %s\n", mlc_status_string(st));
        } else {
            printf("f17689:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17690: skipped (no shape)\n");
    printf("f17691: skipped (no shape)\n");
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
        mlc_status st = m2c_f17692(x, k, &y);
        if (st != MLC_OK) {
            printf("f17692: %s\n", mlc_status_string(st));
        } else {
            printf("f17692:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17693: skipped (no shape)\n");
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
        mlc_status st = m2c_f17694(x, k, &y);
        if (st != MLC_OK) {
            printf("f17694: %s\n", mlc_status_string(st));
        } else {
            printf("f17694:");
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
        mlc_status st = m2c_f17695(x, k, &y);
        if (st != MLC_OK) {
            printf("f17695: %s\n", mlc_status_string(st));
        } else {
            printf("f17695:");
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
        mlc_status st = m2c_f17696(x, k, &y);
        if (st != MLC_OK) {
            printf("f17696: %s\n", mlc_status_string(st));
        } else {
            printf("f17696:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17697: skipped (no shape)\n");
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
        mlc_status st = m2c_f17698(x, k, &y);
        if (st != MLC_OK) {
            printf("f17698: %s\n", mlc_status_string(st));
        } else {
            printf("f17698:");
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
        mlc_status st = m2c_f17699(x, k, &y);
        if (st != MLC_OK) {
            printf("f17699: %s\n", mlc_status_string(st));
        } else {
            printf("f17699:");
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
        mlc_status st = m2c_f17700(x, k, &y);
        if (st != MLC_OK) {
            printf("f17700: %s\n", mlc_status_string(st));
        } else {
            printf("f17700:");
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
        mlc_status st = m2c_f17701(x, k, &y);
        if (st != MLC_OK) {
            printf("f17701: %s\n", mlc_status_string(st));
        } else {
            printf("f17701:");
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
        mlc_status st = m2c_f17702(x, k, &y);
        if (st != MLC_OK) {
            printf("f17702: %s\n", mlc_status_string(st));
        } else {
            printf("f17702:");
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
        mlc_status st = m2c_f17703(x, k, &y);
        if (st != MLC_OK) {
            printf("f17703: %s\n", mlc_status_string(st));
        } else {
            printf("f17703:");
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
        mlc_status st = m2c_f17704(x, k, &y);
        if (st != MLC_OK) {
            printf("f17704: %s\n", mlc_status_string(st));
        } else {
            printf("f17704:");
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
        mlc_status st = m2c_f17705(x, k, &y);
        if (st != MLC_OK) {
            printf("f17705: %s\n", mlc_status_string(st));
        } else {
            printf("f17705:");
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
        mlc_status st = m2c_f17706(x, k, &y);
        if (st != MLC_OK) {
            printf("f17706: %s\n", mlc_status_string(st));
        } else {
            printf("f17706:");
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
        mlc_status st = m2c_f17707(x, k, &y);
        if (st != MLC_OK) {
            printf("f17707: %s\n", mlc_status_string(st));
        } else {
            printf("f17707:");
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
        mlc_status st = m2c_f17708(x, k, &y);
        if (st != MLC_OK) {
            printf("f17708: %s\n", mlc_status_string(st));
        } else {
            printf("f17708:");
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
        mlc_status st = m2c_f17709(x, k, &y);
        if (st != MLC_OK) {
            printf("f17709: %s\n", mlc_status_string(st));
        } else {
            printf("f17709:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17710: skipped (no shape)\n");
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
        mlc_status st = m2c_f17711(x, k, &y);
        if (st != MLC_OK) {
            printf("f17711: %s\n", mlc_status_string(st));
        } else {
            printf("f17711:");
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
        mlc_status st = m2c_f17712(x, k, &y);
        if (st != MLC_OK) {
            printf("f17712: %s\n", mlc_status_string(st));
        } else {
            printf("f17712:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17713: skipped (no shape)\n");
    printf("f17714: skipped (no shape)\n");
    printf("f17715: skipped (no shape)\n");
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
        mlc_status st = m2c_f17716(x, k, &y);
        if (st != MLC_OK) {
            printf("f17716: %s\n", mlc_status_string(st));
        } else {
            printf("f17716:");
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
        mlc_status st = m2c_f17717(x, k, &y);
        if (st != MLC_OK) {
            printf("f17717: %s\n", mlc_status_string(st));
        } else {
            printf("f17717:");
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
        mlc_status st = m2c_f17718(x, k, &y);
        if (st != MLC_OK) {
            printf("f17718: %s\n", mlc_status_string(st));
        } else {
            printf("f17718:");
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
        mlc_status st = m2c_f17719(x, k, &y);
        if (st != MLC_OK) {
            printf("f17719: %s\n", mlc_status_string(st));
        } else {
            printf("f17719:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17720: skipped (no shape)\n");
    printf("f17721: skipped (no shape)\n");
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
        mlc_status st = m2c_f17722(x, k, &y);
        if (st != MLC_OK) {
            printf("f17722: %s\n", mlc_status_string(st));
        } else {
            printf("f17722:");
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
        mlc_status st = m2c_f17723(x, k, &y);
        if (st != MLC_OK) {
            printf("f17723: %s\n", mlc_status_string(st));
        } else {
            printf("f17723:");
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
        mlc_status st = m2c_f17724(x, k, &y);
        if (st != MLC_OK) {
            printf("f17724: %s\n", mlc_status_string(st));
        } else {
            printf("f17724:");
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
        mlc_status st = m2c_f17725(x, k, &y);
        if (st != MLC_OK) {
            printf("f17725: %s\n", mlc_status_string(st));
        } else {
            printf("f17725:");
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
        mlc_status st = m2c_f17728(x, k, &y);
        if (st != MLC_OK) {
            printf("f17728: %s\n", mlc_status_string(st));
        } else {
            printf("f17728:");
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
        mlc_status st = m2c_f17729(x, k, &y);
        if (st != MLC_OK) {
            printf("f17729: %s\n", mlc_status_string(st));
        } else {
            printf("f17729:");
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
        mlc_status st = m2c_f17730(x, k, &y);
        if (st != MLC_OK) {
            printf("f17730: %s\n", mlc_status_string(st));
        } else {
            printf("f17730:");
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
        mlc_status st = m2c_f17731(x, k, &y);
        if (st != MLC_OK) {
            printf("f17731: %s\n", mlc_status_string(st));
        } else {
            printf("f17731:");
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
        mlc_status st = m2c_f17732(x, k, &y);
        if (st != MLC_OK) {
            printf("f17732: %s\n", mlc_status_string(st));
        } else {
            printf("f17732:");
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
        mlc_status st = m2c_f17733(x, k, &y);
        if (st != MLC_OK) {
            printf("f17733: %s\n", mlc_status_string(st));
        } else {
            printf("f17733:");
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
        mlc_status st = m2c_f17734(x, k, &y);
        if (st != MLC_OK) {
            printf("f17734: %s\n", mlc_status_string(st));
        } else {
            printf("f17734:");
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
        mlc_status st = m2c_f17735(x, k, &y);
        if (st != MLC_OK) {
            printf("f17735: %s\n", mlc_status_string(st));
        } else {
            printf("f17735:");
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
        mlc_status st = m2c_f17736(x, k, &y);
        if (st != MLC_OK) {
            printf("f17736: %s\n", mlc_status_string(st));
        } else {
            printf("f17736:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17737: skipped (no shape)\n");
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
        mlc_status st = m2c_f17738(x, k, &y);
        if (st != MLC_OK) {
            printf("f17738: %s\n", mlc_status_string(st));
        } else {
            printf("f17738:");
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
        mlc_status st = m2c_f17739(x, k, &y);
        if (st != MLC_OK) {
            printf("f17739: %s\n", mlc_status_string(st));
        } else {
            printf("f17739:");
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
        mlc_status st = m2c_f17740(x, k, &y);
        if (st != MLC_OK) {
            printf("f17740: %s\n", mlc_status_string(st));
        } else {
            printf("f17740:");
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
        mlc_status st = m2c_f17741(x, k, &y);
        if (st != MLC_OK) {
            printf("f17741: %s\n", mlc_status_string(st));
        } else {
            printf("f17741:");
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
        mlc_status st = m2c_f17742(x, k, &y);
        if (st != MLC_OK) {
            printf("f17742: %s\n", mlc_status_string(st));
        } else {
            printf("f17742:");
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
        mlc_status st = m2c_f17743(x, k, &y);
        if (st != MLC_OK) {
            printf("f17743: %s\n", mlc_status_string(st));
        } else {
            printf("f17743:");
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
        mlc_status st = m2c_f17744(x, k, &y);
        if (st != MLC_OK) {
            printf("f17744: %s\n", mlc_status_string(st));
        } else {
            printf("f17744:");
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
        mlc_status st = m2c_f17745(x, k, &y);
        if (st != MLC_OK) {
            printf("f17745: %s\n", mlc_status_string(st));
        } else {
            printf("f17745:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f17746: skipped (no shape)\n");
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
        mlc_status st = m2c_f17747(x, k, &y);
        if (st != MLC_OK) {
            printf("f17747: %s\n", mlc_status_string(st));
        } else {
            printf("f17747:");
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
        mlc_status st = m2c_f17748(x, k, &y);
        if (st != MLC_OK) {
            printf("f17748: %s\n", mlc_status_string(st));
        } else {
            printf("f17748:");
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
        mlc_status st = m2c_f17749(x, k, &y);
        if (st != MLC_OK) {
            printf("f17749: %s\n", mlc_status_string(st));
        } else {
            printf("f17749:");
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
        mlc_status st = m2c_f17750(x, k, &y);
        if (st != MLC_OK) {
            printf("f17750: %s\n", mlc_status_string(st));
        } else {
            printf("f17750:");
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
        mlc_status st = m2c_f17751(x, k, &y);
        if (st != MLC_OK) {
            printf("f17751: %s\n", mlc_status_string(st));
        } else {
            printf("f17751:");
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
        mlc_status st = m2c_f17752(x, k, &y);
        if (st != MLC_OK) {
            printf("f17752: %s\n", mlc_status_string(st));
        } else {
            printf("f17752:");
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
        mlc_status st = m2c_f17753(x, k, &y);
        if (st != MLC_OK) {
            printf("f17753: %s\n", mlc_status_string(st));
        } else {
            printf("f17753:");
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

/* 由 m2c 生成的演示入口。
   输入优先级：夹具文件（按参数名）> 默认 a[i]=i+1 / 2。 */
#include "b00013.h"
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
        mlc_status st = m2c_f5366(x, k, &y);
        if (st != MLC_OK) {
            printf("f5366: %s\n", mlc_status_string(st));
        } else {
            printf("f5366:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5367(x, k, &y);
        if (st != MLC_OK) {
            printf("f5367: %s\n", mlc_status_string(st));
        } else {
            printf("f5367:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5368: skipped (no shape)\n");
    printf("f5369: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5370(x, k, &y);
        if (st != MLC_OK) {
            printf("f5370: %s\n", mlc_status_string(st));
        } else {
            printf("f5370:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5371(x, k, &y);
        if (st != MLC_OK) {
            printf("f5371: %s\n", mlc_status_string(st));
        } else {
            printf("f5371:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5372(x, k, &y);
        if (st != MLC_OK) {
            printf("f5372: %s\n", mlc_status_string(st));
        } else {
            printf("f5372:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5373(x, k, &y);
        if (st != MLC_OK) {
            printf("f5373: %s\n", mlc_status_string(st));
        } else {
            printf("f5373:");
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
        mlc_status st = m2c_f5376(x, k, &y);
        if (st != MLC_OK) {
            printf("f5376: %s\n", mlc_status_string(st));
        } else {
            printf("f5376:");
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
        mlc_status st = m2c_f5377(x, k, &y);
        if (st != MLC_OK) {
            printf("f5377: %s\n", mlc_status_string(st));
        } else {
            printf("f5377:");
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
        mlc_status st = m2c_f5378(x, k, &y);
        if (st != MLC_OK) {
            printf("f5378: %s\n", mlc_status_string(st));
        } else {
            printf("f5378:");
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
        mlc_status st = m2c_f5379(x, k, &y);
        if (st != MLC_OK) {
            printf("f5379: %s\n", mlc_status_string(st));
        } else {
            printf("f5379:");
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
        mlc_status st = m2c_f5380(x, k, &y);
        if (st != MLC_OK) {
            printf("f5380: %s\n", mlc_status_string(st));
        } else {
            printf("f5380:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5381(x, k, &y);
        if (st != MLC_OK) {
            printf("f5381: %s\n", mlc_status_string(st));
        } else {
            printf("f5381:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5382(x, k, &y);
        if (st != MLC_OK) {
            printf("f5382: %s\n", mlc_status_string(st));
        } else {
            printf("f5382:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5383(x, k, &y);
        if (st != MLC_OK) {
            printf("f5383: %s\n", mlc_status_string(st));
        } else {
            printf("f5383:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5384(x, k, &y);
        if (st != MLC_OK) {
            printf("f5384: %s\n", mlc_status_string(st));
        } else {
            printf("f5384:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5385: skipped (no shape)\n");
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
        mlc_status st = m2c_f5386(x, k, &y);
        if (st != MLC_OK) {
            printf("f5386: %s\n", mlc_status_string(st));
        } else {
            printf("f5386:");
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
        mlc_status st = m2c_f5387(x, k, &y);
        if (st != MLC_OK) {
            printf("f5387: %s\n", mlc_status_string(st));
        } else {
            printf("f5387:");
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
        mlc_status st = m2c_f5388(x, k, &y);
        if (st != MLC_OK) {
            printf("f5388: %s\n", mlc_status_string(st));
        } else {
            printf("f5388:");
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
        mlc_status st = m2c_f5389(x, k, &y);
        if (st != MLC_OK) {
            printf("f5389: %s\n", mlc_status_string(st));
        } else {
            printf("f5389:");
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
        mlc_status st = m2c_f5390(x, k, &y);
        if (st != MLC_OK) {
            printf("f5390: %s\n", mlc_status_string(st));
        } else {
            printf("f5390:");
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
        mlc_status st = m2c_f5391(x, k, &y);
        if (st != MLC_OK) {
            printf("f5391: %s\n", mlc_status_string(st));
        } else {
            printf("f5391:");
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
        mlc_status st = m2c_f5392(x, k, &y);
        if (st != MLC_OK) {
            printf("f5392: %s\n", mlc_status_string(st));
        } else {
            printf("f5392:");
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
        mlc_status st = m2c_f5393(x, k, &y);
        if (st != MLC_OK) {
            printf("f5393: %s\n", mlc_status_string(st));
        } else {
            printf("f5393:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5394: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5395(x, k, &y);
        if (st != MLC_OK) {
            printf("f5395: %s\n", mlc_status_string(st));
        } else {
            printf("f5395:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5396(x, k, &y);
        if (st != MLC_OK) {
            printf("f5396: %s\n", mlc_status_string(st));
        } else {
            printf("f5396:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5397(x, k, &y);
        if (st != MLC_OK) {
            printf("f5397: %s\n", mlc_status_string(st));
        } else {
            printf("f5397:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5398(x, k, &y);
        if (st != MLC_OK) {
            printf("f5398: %s\n", mlc_status_string(st));
        } else {
            printf("f5398:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5399(x, k, &y);
        if (st != MLC_OK) {
            printf("f5399: %s\n", mlc_status_string(st));
        } else {
            printf("f5399:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5400(x, k, &y);
        if (st != MLC_OK) {
            printf("f5400: %s\n", mlc_status_string(st));
        } else {
            printf("f5400:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5401(x, k, &y);
        if (st != MLC_OK) {
            printf("f5401: %s\n", mlc_status_string(st));
        } else {
            printf("f5401:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5402: skipped (no shape)\n");
    printf("f5403: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5404(x, k, &y);
        if (st != MLC_OK) {
            printf("f5404: %s\n", mlc_status_string(st));
        } else {
            printf("f5404:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5405: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5406(x, k, &y);
        if (st != MLC_OK) {
            printf("f5406: %s\n", mlc_status_string(st));
        } else {
            printf("f5406:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5407(x, k, &y);
        if (st != MLC_OK) {
            printf("f5407: %s\n", mlc_status_string(st));
        } else {
            printf("f5407:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5408(x, k, &y);
        if (st != MLC_OK) {
            printf("f5408: %s\n", mlc_status_string(st));
        } else {
            printf("f5408:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5409: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5410(x, k, &y);
        if (st != MLC_OK) {
            printf("f5410: %s\n", mlc_status_string(st));
        } else {
            printf("f5410:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5411(x, k, &y);
        if (st != MLC_OK) {
            printf("f5411: %s\n", mlc_status_string(st));
        } else {
            printf("f5411:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5412(x, k, &y);
        if (st != MLC_OK) {
            printf("f5412: %s\n", mlc_status_string(st));
        } else {
            printf("f5412:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5413(x, k, &y);
        if (st != MLC_OK) {
            printf("f5413: %s\n", mlc_status_string(st));
        } else {
            printf("f5413:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5414(x, k, &y);
        if (st != MLC_OK) {
            printf("f5414: %s\n", mlc_status_string(st));
        } else {
            printf("f5414:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5415(x, k, &y);
        if (st != MLC_OK) {
            printf("f5415: %s\n", mlc_status_string(st));
        } else {
            printf("f5415:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5416(x, k, &y);
        if (st != MLC_OK) {
            printf("f5416: %s\n", mlc_status_string(st));
        } else {
            printf("f5416:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5417(x, k, &y);
        if (st != MLC_OK) {
            printf("f5417: %s\n", mlc_status_string(st));
        } else {
            printf("f5417:");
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
        mlc_status st = m2c_f5418(x, k, &y);
        if (st != MLC_OK) {
            printf("f5418: %s\n", mlc_status_string(st));
        } else {
            printf("f5418:");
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
        mlc_status st = m2c_f5419(x, k, &y);
        if (st != MLC_OK) {
            printf("f5419: %s\n", mlc_status_string(st));
        } else {
            printf("f5419:");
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
        mlc_status st = m2c_f5420(x, k, &y);
        if (st != MLC_OK) {
            printf("f5420: %s\n", mlc_status_string(st));
        } else {
            printf("f5420:");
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
        mlc_status st = m2c_f5421(x, k, &y);
        if (st != MLC_OK) {
            printf("f5421: %s\n", mlc_status_string(st));
        } else {
            printf("f5421:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5422: skipped (no shape)\n");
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
        mlc_status st = m2c_f5423(x, k, &y);
        if (st != MLC_OK) {
            printf("f5423: %s\n", mlc_status_string(st));
        } else {
            printf("f5423:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5424(x, k, &y);
        if (st != MLC_OK) {
            printf("f5424: %s\n", mlc_status_string(st));
        } else {
            printf("f5424:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5425: skipped (no shape)\n");
    printf("f5426: skipped (no shape)\n");
    printf("f5427: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5428(x, k, &y);
        if (st != MLC_OK) {
            printf("f5428: %s\n", mlc_status_string(st));
        } else {
            printf("f5428:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5429(x, k, &y);
        if (st != MLC_OK) {
            printf("f5429: %s\n", mlc_status_string(st));
        } else {
            printf("f5429:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5430(x, k, &y);
        if (st != MLC_OK) {
            printf("f5430: %s\n", mlc_status_string(st));
        } else {
            printf("f5430:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5431(x, k, &y);
        if (st != MLC_OK) {
            printf("f5431: %s\n", mlc_status_string(st));
        } else {
            printf("f5431:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5432: skipped (no shape)\n");
    printf("f5433: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5434(x, k, &y);
        if (st != MLC_OK) {
            printf("f5434: %s\n", mlc_status_string(st));
        } else {
            printf("f5434:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5435(x, k, &y);
        if (st != MLC_OK) {
            printf("f5435: %s\n", mlc_status_string(st));
        } else {
            printf("f5435:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5436(x, k, &y);
        if (st != MLC_OK) {
            printf("f5436: %s\n", mlc_status_string(st));
        } else {
            printf("f5436:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5437(x, k, &y);
        if (st != MLC_OK) {
            printf("f5437: %s\n", mlc_status_string(st));
        } else {
            printf("f5437:");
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
        mlc_status st = m2c_f5440(x, k, &y);
        if (st != MLC_OK) {
            printf("f5440: %s\n", mlc_status_string(st));
        } else {
            printf("f5440:");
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
        mlc_status st = m2c_f5441(x, k, &y);
        if (st != MLC_OK) {
            printf("f5441: %s\n", mlc_status_string(st));
        } else {
            printf("f5441:");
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
        mlc_status st = m2c_f5442(x, k, &y);
        if (st != MLC_OK) {
            printf("f5442: %s\n", mlc_status_string(st));
        } else {
            printf("f5442:");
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
        mlc_status st = m2c_f5443(x, k, &y);
        if (st != MLC_OK) {
            printf("f5443: %s\n", mlc_status_string(st));
        } else {
            printf("f5443:");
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
        mlc_status st = m2c_f5444(x, k, &y);
        if (st != MLC_OK) {
            printf("f5444: %s\n", mlc_status_string(st));
        } else {
            printf("f5444:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5445(x, k, &y);
        if (st != MLC_OK) {
            printf("f5445: %s\n", mlc_status_string(st));
        } else {
            printf("f5445:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5446(x, k, &y);
        if (st != MLC_OK) {
            printf("f5446: %s\n", mlc_status_string(st));
        } else {
            printf("f5446:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5447(x, k, &y);
        if (st != MLC_OK) {
            printf("f5447: %s\n", mlc_status_string(st));
        } else {
            printf("f5447:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5448(x, k, &y);
        if (st != MLC_OK) {
            printf("f5448: %s\n", mlc_status_string(st));
        } else {
            printf("f5448:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5449: skipped (no shape)\n");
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
        mlc_status st = m2c_f5450(x, k, &y);
        if (st != MLC_OK) {
            printf("f5450: %s\n", mlc_status_string(st));
        } else {
            printf("f5450:");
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
        mlc_status st = m2c_f5451(x, k, &y);
        if (st != MLC_OK) {
            printf("f5451: %s\n", mlc_status_string(st));
        } else {
            printf("f5451:");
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
        mlc_status st = m2c_f5452(x, k, &y);
        if (st != MLC_OK) {
            printf("f5452: %s\n", mlc_status_string(st));
        } else {
            printf("f5452:");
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
        mlc_status st = m2c_f5453(x, k, &y);
        if (st != MLC_OK) {
            printf("f5453: %s\n", mlc_status_string(st));
        } else {
            printf("f5453:");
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
        mlc_status st = m2c_f5454(x, k, &y);
        if (st != MLC_OK) {
            printf("f5454: %s\n", mlc_status_string(st));
        } else {
            printf("f5454:");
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
        mlc_status st = m2c_f5455(x, k, &y);
        if (st != MLC_OK) {
            printf("f5455: %s\n", mlc_status_string(st));
        } else {
            printf("f5455:");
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
        mlc_status st = m2c_f5456(x, k, &y);
        if (st != MLC_OK) {
            printf("f5456: %s\n", mlc_status_string(st));
        } else {
            printf("f5456:");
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
        mlc_status st = m2c_f5457(x, k, &y);
        if (st != MLC_OK) {
            printf("f5457: %s\n", mlc_status_string(st));
        } else {
            printf("f5457:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5458: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5459(x, k, &y);
        if (st != MLC_OK) {
            printf("f5459: %s\n", mlc_status_string(st));
        } else {
            printf("f5459:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5460(x, k, &y);
        if (st != MLC_OK) {
            printf("f5460: %s\n", mlc_status_string(st));
        } else {
            printf("f5460:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5461(x, k, &y);
        if (st != MLC_OK) {
            printf("f5461: %s\n", mlc_status_string(st));
        } else {
            printf("f5461:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5462(x, k, &y);
        if (st != MLC_OK) {
            printf("f5462: %s\n", mlc_status_string(st));
        } else {
            printf("f5462:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5463(x, k, &y);
        if (st != MLC_OK) {
            printf("f5463: %s\n", mlc_status_string(st));
        } else {
            printf("f5463:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5464(x, k, &y);
        if (st != MLC_OK) {
            printf("f5464: %s\n", mlc_status_string(st));
        } else {
            printf("f5464:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5465(x, k, &y);
        if (st != MLC_OK) {
            printf("f5465: %s\n", mlc_status_string(st));
        } else {
            printf("f5465:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5466: skipped (no shape)\n");
    printf("f5467: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5468(x, k, &y);
        if (st != MLC_OK) {
            printf("f5468: %s\n", mlc_status_string(st));
        } else {
            printf("f5468:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5469: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5470(x, k, &y);
        if (st != MLC_OK) {
            printf("f5470: %s\n", mlc_status_string(st));
        } else {
            printf("f5470:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5471(x, k, &y);
        if (st != MLC_OK) {
            printf("f5471: %s\n", mlc_status_string(st));
        } else {
            printf("f5471:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5472(x, k, &y);
        if (st != MLC_OK) {
            printf("f5472: %s\n", mlc_status_string(st));
        } else {
            printf("f5472:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5473: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5474(x, k, &y);
        if (st != MLC_OK) {
            printf("f5474: %s\n", mlc_status_string(st));
        } else {
            printf("f5474:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5475(x, k, &y);
        if (st != MLC_OK) {
            printf("f5475: %s\n", mlc_status_string(st));
        } else {
            printf("f5475:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5476(x, k, &y);
        if (st != MLC_OK) {
            printf("f5476: %s\n", mlc_status_string(st));
        } else {
            printf("f5476:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5477(x, k, &y);
        if (st != MLC_OK) {
            printf("f5477: %s\n", mlc_status_string(st));
        } else {
            printf("f5477:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5478(x, k, &y);
        if (st != MLC_OK) {
            printf("f5478: %s\n", mlc_status_string(st));
        } else {
            printf("f5478:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5479(x, k, &y);
        if (st != MLC_OK) {
            printf("f5479: %s\n", mlc_status_string(st));
        } else {
            printf("f5479:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5480(x, k, &y);
        if (st != MLC_OK) {
            printf("f5480: %s\n", mlc_status_string(st));
        } else {
            printf("f5480:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5481(x, k, &y);
        if (st != MLC_OK) {
            printf("f5481: %s\n", mlc_status_string(st));
        } else {
            printf("f5481:");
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
        mlc_status st = m2c_f5482(x, k, &y);
        if (st != MLC_OK) {
            printf("f5482: %s\n", mlc_status_string(st));
        } else {
            printf("f5482:");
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
        mlc_status st = m2c_f5483(x, k, &y);
        if (st != MLC_OK) {
            printf("f5483: %s\n", mlc_status_string(st));
        } else {
            printf("f5483:");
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
        mlc_status st = m2c_f5484(x, k, &y);
        if (st != MLC_OK) {
            printf("f5484: %s\n", mlc_status_string(st));
        } else {
            printf("f5484:");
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
        mlc_status st = m2c_f5485(x, k, &y);
        if (st != MLC_OK) {
            printf("f5485: %s\n", mlc_status_string(st));
        } else {
            printf("f5485:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5486: skipped (no shape)\n");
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
        mlc_status st = m2c_f5487(x, k, &y);
        if (st != MLC_OK) {
            printf("f5487: %s\n", mlc_status_string(st));
        } else {
            printf("f5487:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5488(x, k, &y);
        if (st != MLC_OK) {
            printf("f5488: %s\n", mlc_status_string(st));
        } else {
            printf("f5488:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5489: skipped (no shape)\n");
    printf("f5490: skipped (no shape)\n");
    printf("f5491: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5492(x, k, &y);
        if (st != MLC_OK) {
            printf("f5492: %s\n", mlc_status_string(st));
        } else {
            printf("f5492:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5493(x, k, &y);
        if (st != MLC_OK) {
            printf("f5493: %s\n", mlc_status_string(st));
        } else {
            printf("f5493:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5494(x, k, &y);
        if (st != MLC_OK) {
            printf("f5494: %s\n", mlc_status_string(st));
        } else {
            printf("f5494:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5495(x, k, &y);
        if (st != MLC_OK) {
            printf("f5495: %s\n", mlc_status_string(st));
        } else {
            printf("f5495:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5496: skipped (no shape)\n");
    printf("f5497: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5498(x, k, &y);
        if (st != MLC_OK) {
            printf("f5498: %s\n", mlc_status_string(st));
        } else {
            printf("f5498:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5499(x, k, &y);
        if (st != MLC_OK) {
            printf("f5499: %s\n", mlc_status_string(st));
        } else {
            printf("f5499:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5500(x, k, &y);
        if (st != MLC_OK) {
            printf("f5500: %s\n", mlc_status_string(st));
        } else {
            printf("f5500:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5501(x, k, &y);
        if (st != MLC_OK) {
            printf("f5501: %s\n", mlc_status_string(st));
        } else {
            printf("f5501:");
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
        mlc_status st = m2c_f5504(x, k, &y);
        if (st != MLC_OK) {
            printf("f5504: %s\n", mlc_status_string(st));
        } else {
            printf("f5504:");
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
        mlc_status st = m2c_f5505(x, k, &y);
        if (st != MLC_OK) {
            printf("f5505: %s\n", mlc_status_string(st));
        } else {
            printf("f5505:");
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
        mlc_status st = m2c_f5506(x, k, &y);
        if (st != MLC_OK) {
            printf("f5506: %s\n", mlc_status_string(st));
        } else {
            printf("f5506:");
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
        mlc_status st = m2c_f5507(x, k, &y);
        if (st != MLC_OK) {
            printf("f5507: %s\n", mlc_status_string(st));
        } else {
            printf("f5507:");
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
        mlc_status st = m2c_f5508(x, k, &y);
        if (st != MLC_OK) {
            printf("f5508: %s\n", mlc_status_string(st));
        } else {
            printf("f5508:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5509(x, k, &y);
        if (st != MLC_OK) {
            printf("f5509: %s\n", mlc_status_string(st));
        } else {
            printf("f5509:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5510(x, k, &y);
        if (st != MLC_OK) {
            printf("f5510: %s\n", mlc_status_string(st));
        } else {
            printf("f5510:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5511(x, k, &y);
        if (st != MLC_OK) {
            printf("f5511: %s\n", mlc_status_string(st));
        } else {
            printf("f5511:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5512(x, k, &y);
        if (st != MLC_OK) {
            printf("f5512: %s\n", mlc_status_string(st));
        } else {
            printf("f5512:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5513: skipped (no shape)\n");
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
        mlc_status st = m2c_f5514(x, k, &y);
        if (st != MLC_OK) {
            printf("f5514: %s\n", mlc_status_string(st));
        } else {
            printf("f5514:");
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
        mlc_status st = m2c_f5515(x, k, &y);
        if (st != MLC_OK) {
            printf("f5515: %s\n", mlc_status_string(st));
        } else {
            printf("f5515:");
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
        mlc_status st = m2c_f5516(x, k, &y);
        if (st != MLC_OK) {
            printf("f5516: %s\n", mlc_status_string(st));
        } else {
            printf("f5516:");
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
        mlc_status st = m2c_f5517(x, k, &y);
        if (st != MLC_OK) {
            printf("f5517: %s\n", mlc_status_string(st));
        } else {
            printf("f5517:");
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
        mlc_status st = m2c_f5518(x, k, &y);
        if (st != MLC_OK) {
            printf("f5518: %s\n", mlc_status_string(st));
        } else {
            printf("f5518:");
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
        mlc_status st = m2c_f5519(x, k, &y);
        if (st != MLC_OK) {
            printf("f5519: %s\n", mlc_status_string(st));
        } else {
            printf("f5519:");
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
        mlc_status st = m2c_f5520(x, k, &y);
        if (st != MLC_OK) {
            printf("f5520: %s\n", mlc_status_string(st));
        } else {
            printf("f5520:");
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
        mlc_status st = m2c_f5521(x, k, &y);
        if (st != MLC_OK) {
            printf("f5521: %s\n", mlc_status_string(st));
        } else {
            printf("f5521:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5522: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5523(x, k, &y);
        if (st != MLC_OK) {
            printf("f5523: %s\n", mlc_status_string(st));
        } else {
            printf("f5523:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5524(x, k, &y);
        if (st != MLC_OK) {
            printf("f5524: %s\n", mlc_status_string(st));
        } else {
            printf("f5524:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5525(x, k, &y);
        if (st != MLC_OK) {
            printf("f5525: %s\n", mlc_status_string(st));
        } else {
            printf("f5525:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5526(x, k, &y);
        if (st != MLC_OK) {
            printf("f5526: %s\n", mlc_status_string(st));
        } else {
            printf("f5526:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5527(x, k, &y);
        if (st != MLC_OK) {
            printf("f5527: %s\n", mlc_status_string(st));
        } else {
            printf("f5527:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5528(x, k, &y);
        if (st != MLC_OK) {
            printf("f5528: %s\n", mlc_status_string(st));
        } else {
            printf("f5528:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5529(x, k, &y);
        if (st != MLC_OK) {
            printf("f5529: %s\n", mlc_status_string(st));
        } else {
            printf("f5529:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5530: skipped (no shape)\n");
    printf("f5531: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5532(x, k, &y);
        if (st != MLC_OK) {
            printf("f5532: %s\n", mlc_status_string(st));
        } else {
            printf("f5532:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5533: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5534(x, k, &y);
        if (st != MLC_OK) {
            printf("f5534: %s\n", mlc_status_string(st));
        } else {
            printf("f5534:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5535(x, k, &y);
        if (st != MLC_OK) {
            printf("f5535: %s\n", mlc_status_string(st));
        } else {
            printf("f5535:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5536(x, k, &y);
        if (st != MLC_OK) {
            printf("f5536: %s\n", mlc_status_string(st));
        } else {
            printf("f5536:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5537: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5538(x, k, &y);
        if (st != MLC_OK) {
            printf("f5538: %s\n", mlc_status_string(st));
        } else {
            printf("f5538:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5539(x, k, &y);
        if (st != MLC_OK) {
            printf("f5539: %s\n", mlc_status_string(st));
        } else {
            printf("f5539:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5540(x, k, &y);
        if (st != MLC_OK) {
            printf("f5540: %s\n", mlc_status_string(st));
        } else {
            printf("f5540:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5541(x, k, &y);
        if (st != MLC_OK) {
            printf("f5541: %s\n", mlc_status_string(st));
        } else {
            printf("f5541:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5542(x, k, &y);
        if (st != MLC_OK) {
            printf("f5542: %s\n", mlc_status_string(st));
        } else {
            printf("f5542:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5543(x, k, &y);
        if (st != MLC_OK) {
            printf("f5543: %s\n", mlc_status_string(st));
        } else {
            printf("f5543:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5544(x, k, &y);
        if (st != MLC_OK) {
            printf("f5544: %s\n", mlc_status_string(st));
        } else {
            printf("f5544:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5545(x, k, &y);
        if (st != MLC_OK) {
            printf("f5545: %s\n", mlc_status_string(st));
        } else {
            printf("f5545:");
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
        mlc_status st = m2c_f5546(x, k, &y);
        if (st != MLC_OK) {
            printf("f5546: %s\n", mlc_status_string(st));
        } else {
            printf("f5546:");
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
        mlc_status st = m2c_f5547(x, k, &y);
        if (st != MLC_OK) {
            printf("f5547: %s\n", mlc_status_string(st));
        } else {
            printf("f5547:");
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
        mlc_status st = m2c_f5548(x, k, &y);
        if (st != MLC_OK) {
            printf("f5548: %s\n", mlc_status_string(st));
        } else {
            printf("f5548:");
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
        mlc_status st = m2c_f5549(x, k, &y);
        if (st != MLC_OK) {
            printf("f5549: %s\n", mlc_status_string(st));
        } else {
            printf("f5549:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5550: skipped (no shape)\n");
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
        mlc_status st = m2c_f5551(x, k, &y);
        if (st != MLC_OK) {
            printf("f5551: %s\n", mlc_status_string(st));
        } else {
            printf("f5551:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5552(x, k, &y);
        if (st != MLC_OK) {
            printf("f5552: %s\n", mlc_status_string(st));
        } else {
            printf("f5552:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5553: skipped (no shape)\n");
    printf("f5554: skipped (no shape)\n");
    printf("f5555: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5556(x, k, &y);
        if (st != MLC_OK) {
            printf("f5556: %s\n", mlc_status_string(st));
        } else {
            printf("f5556:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5557(x, k, &y);
        if (st != MLC_OK) {
            printf("f5557: %s\n", mlc_status_string(st));
        } else {
            printf("f5557:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5558(x, k, &y);
        if (st != MLC_OK) {
            printf("f5558: %s\n", mlc_status_string(st));
        } else {
            printf("f5558:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5559(x, k, &y);
        if (st != MLC_OK) {
            printf("f5559: %s\n", mlc_status_string(st));
        } else {
            printf("f5559:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5560: skipped (no shape)\n");
    printf("f5561: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5562(x, k, &y);
        if (st != MLC_OK) {
            printf("f5562: %s\n", mlc_status_string(st));
        } else {
            printf("f5562:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5563(x, k, &y);
        if (st != MLC_OK) {
            printf("f5563: %s\n", mlc_status_string(st));
        } else {
            printf("f5563:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5564(x, k, &y);
        if (st != MLC_OK) {
            printf("f5564: %s\n", mlc_status_string(st));
        } else {
            printf("f5564:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5565(x, k, &y);
        if (st != MLC_OK) {
            printf("f5565: %s\n", mlc_status_string(st));
        } else {
            printf("f5565:");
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
        mlc_status st = m2c_f5568(x, k, &y);
        if (st != MLC_OK) {
            printf("f5568: %s\n", mlc_status_string(st));
        } else {
            printf("f5568:");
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
        mlc_status st = m2c_f5569(x, k, &y);
        if (st != MLC_OK) {
            printf("f5569: %s\n", mlc_status_string(st));
        } else {
            printf("f5569:");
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
        mlc_status st = m2c_f5570(x, k, &y);
        if (st != MLC_OK) {
            printf("f5570: %s\n", mlc_status_string(st));
        } else {
            printf("f5570:");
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
        mlc_status st = m2c_f5571(x, k, &y);
        if (st != MLC_OK) {
            printf("f5571: %s\n", mlc_status_string(st));
        } else {
            printf("f5571:");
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
        mlc_status st = m2c_f5572(x, k, &y);
        if (st != MLC_OK) {
            printf("f5572: %s\n", mlc_status_string(st));
        } else {
            printf("f5572:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5573(x, k, &y);
        if (st != MLC_OK) {
            printf("f5573: %s\n", mlc_status_string(st));
        } else {
            printf("f5573:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5574(x, k, &y);
        if (st != MLC_OK) {
            printf("f5574: %s\n", mlc_status_string(st));
        } else {
            printf("f5574:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5575(x, k, &y);
        if (st != MLC_OK) {
            printf("f5575: %s\n", mlc_status_string(st));
        } else {
            printf("f5575:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5576(x, k, &y);
        if (st != MLC_OK) {
            printf("f5576: %s\n", mlc_status_string(st));
        } else {
            printf("f5576:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5577: skipped (no shape)\n");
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
        mlc_status st = m2c_f5578(x, k, &y);
        if (st != MLC_OK) {
            printf("f5578: %s\n", mlc_status_string(st));
        } else {
            printf("f5578:");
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
        mlc_status st = m2c_f5579(x, k, &y);
        if (st != MLC_OK) {
            printf("f5579: %s\n", mlc_status_string(st));
        } else {
            printf("f5579:");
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
        mlc_status st = m2c_f5580(x, k, &y);
        if (st != MLC_OK) {
            printf("f5580: %s\n", mlc_status_string(st));
        } else {
            printf("f5580:");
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
        mlc_status st = m2c_f5581(x, k, &y);
        if (st != MLC_OK) {
            printf("f5581: %s\n", mlc_status_string(st));
        } else {
            printf("f5581:");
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
        mlc_status st = m2c_f5582(x, k, &y);
        if (st != MLC_OK) {
            printf("f5582: %s\n", mlc_status_string(st));
        } else {
            printf("f5582:");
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
        mlc_status st = m2c_f5583(x, k, &y);
        if (st != MLC_OK) {
            printf("f5583: %s\n", mlc_status_string(st));
        } else {
            printf("f5583:");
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
        mlc_status st = m2c_f5584(x, k, &y);
        if (st != MLC_OK) {
            printf("f5584: %s\n", mlc_status_string(st));
        } else {
            printf("f5584:");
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
        mlc_status st = m2c_f5585(x, k, &y);
        if (st != MLC_OK) {
            printf("f5585: %s\n", mlc_status_string(st));
        } else {
            printf("f5585:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5586: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5587(x, k, &y);
        if (st != MLC_OK) {
            printf("f5587: %s\n", mlc_status_string(st));
        } else {
            printf("f5587:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5588(x, k, &y);
        if (st != MLC_OK) {
            printf("f5588: %s\n", mlc_status_string(st));
        } else {
            printf("f5588:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5589(x, k, &y);
        if (st != MLC_OK) {
            printf("f5589: %s\n", mlc_status_string(st));
        } else {
            printf("f5589:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5590(x, k, &y);
        if (st != MLC_OK) {
            printf("f5590: %s\n", mlc_status_string(st));
        } else {
            printf("f5590:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5591(x, k, &y);
        if (st != MLC_OK) {
            printf("f5591: %s\n", mlc_status_string(st));
        } else {
            printf("f5591:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5592(x, k, &y);
        if (st != MLC_OK) {
            printf("f5592: %s\n", mlc_status_string(st));
        } else {
            printf("f5592:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5593(x, k, &y);
        if (st != MLC_OK) {
            printf("f5593: %s\n", mlc_status_string(st));
        } else {
            printf("f5593:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5594: skipped (no shape)\n");
    printf("f5595: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5596(x, k, &y);
        if (st != MLC_OK) {
            printf("f5596: %s\n", mlc_status_string(st));
        } else {
            printf("f5596:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5597: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5598(x, k, &y);
        if (st != MLC_OK) {
            printf("f5598: %s\n", mlc_status_string(st));
        } else {
            printf("f5598:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5599(x, k, &y);
        if (st != MLC_OK) {
            printf("f5599: %s\n", mlc_status_string(st));
        } else {
            printf("f5599:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5600(x, k, &y);
        if (st != MLC_OK) {
            printf("f5600: %s\n", mlc_status_string(st));
        } else {
            printf("f5600:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5601: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5602(x, k, &y);
        if (st != MLC_OK) {
            printf("f5602: %s\n", mlc_status_string(st));
        } else {
            printf("f5602:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5603(x, k, &y);
        if (st != MLC_OK) {
            printf("f5603: %s\n", mlc_status_string(st));
        } else {
            printf("f5603:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5604(x, k, &y);
        if (st != MLC_OK) {
            printf("f5604: %s\n", mlc_status_string(st));
        } else {
            printf("f5604:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5605(x, k, &y);
        if (st != MLC_OK) {
            printf("f5605: %s\n", mlc_status_string(st));
        } else {
            printf("f5605:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5606(x, k, &y);
        if (st != MLC_OK) {
            printf("f5606: %s\n", mlc_status_string(st));
        } else {
            printf("f5606:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5607(x, k, &y);
        if (st != MLC_OK) {
            printf("f5607: %s\n", mlc_status_string(st));
        } else {
            printf("f5607:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5608(x, k, &y);
        if (st != MLC_OK) {
            printf("f5608: %s\n", mlc_status_string(st));
        } else {
            printf("f5608:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5609(x, k, &y);
        if (st != MLC_OK) {
            printf("f5609: %s\n", mlc_status_string(st));
        } else {
            printf("f5609:");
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
        mlc_status st = m2c_f5610(x, k, &y);
        if (st != MLC_OK) {
            printf("f5610: %s\n", mlc_status_string(st));
        } else {
            printf("f5610:");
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
        mlc_status st = m2c_f5611(x, k, &y);
        if (st != MLC_OK) {
            printf("f5611: %s\n", mlc_status_string(st));
        } else {
            printf("f5611:");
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
        mlc_status st = m2c_f5612(x, k, &y);
        if (st != MLC_OK) {
            printf("f5612: %s\n", mlc_status_string(st));
        } else {
            printf("f5612:");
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
        mlc_status st = m2c_f5613(x, k, &y);
        if (st != MLC_OK) {
            printf("f5613: %s\n", mlc_status_string(st));
        } else {
            printf("f5613:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5614: skipped (no shape)\n");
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
        mlc_status st = m2c_f5615(x, k, &y);
        if (st != MLC_OK) {
            printf("f5615: %s\n", mlc_status_string(st));
        } else {
            printf("f5615:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5616(x, k, &y);
        if (st != MLC_OK) {
            printf("f5616: %s\n", mlc_status_string(st));
        } else {
            printf("f5616:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5617: skipped (no shape)\n");
    printf("f5618: skipped (no shape)\n");
    printf("f5619: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5620(x, k, &y);
        if (st != MLC_OK) {
            printf("f5620: %s\n", mlc_status_string(st));
        } else {
            printf("f5620:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5621(x, k, &y);
        if (st != MLC_OK) {
            printf("f5621: %s\n", mlc_status_string(st));
        } else {
            printf("f5621:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5622(x, k, &y);
        if (st != MLC_OK) {
            printf("f5622: %s\n", mlc_status_string(st));
        } else {
            printf("f5622:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5623(x, k, &y);
        if (st != MLC_OK) {
            printf("f5623: %s\n", mlc_status_string(st));
        } else {
            printf("f5623:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5624: skipped (no shape)\n");
    printf("f5625: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5626(x, k, &y);
        if (st != MLC_OK) {
            printf("f5626: %s\n", mlc_status_string(st));
        } else {
            printf("f5626:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5627(x, k, &y);
        if (st != MLC_OK) {
            printf("f5627: %s\n", mlc_status_string(st));
        } else {
            printf("f5627:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5628(x, k, &y);
        if (st != MLC_OK) {
            printf("f5628: %s\n", mlc_status_string(st));
        } else {
            printf("f5628:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5629(x, k, &y);
        if (st != MLC_OK) {
            printf("f5629: %s\n", mlc_status_string(st));
        } else {
            printf("f5629:");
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
        mlc_status st = m2c_f5632(x, k, &y);
        if (st != MLC_OK) {
            printf("f5632: %s\n", mlc_status_string(st));
        } else {
            printf("f5632:");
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
        mlc_status st = m2c_f5633(x, k, &y);
        if (st != MLC_OK) {
            printf("f5633: %s\n", mlc_status_string(st));
        } else {
            printf("f5633:");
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
        mlc_status st = m2c_f5634(x, k, &y);
        if (st != MLC_OK) {
            printf("f5634: %s\n", mlc_status_string(st));
        } else {
            printf("f5634:");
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
        mlc_status st = m2c_f5635(x, k, &y);
        if (st != MLC_OK) {
            printf("f5635: %s\n", mlc_status_string(st));
        } else {
            printf("f5635:");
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
        mlc_status st = m2c_f5636(x, k, &y);
        if (st != MLC_OK) {
            printf("f5636: %s\n", mlc_status_string(st));
        } else {
            printf("f5636:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5637(x, k, &y);
        if (st != MLC_OK) {
            printf("f5637: %s\n", mlc_status_string(st));
        } else {
            printf("f5637:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5638(x, k, &y);
        if (st != MLC_OK) {
            printf("f5638: %s\n", mlc_status_string(st));
        } else {
            printf("f5638:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5639(x, k, &y);
        if (st != MLC_OK) {
            printf("f5639: %s\n", mlc_status_string(st));
        } else {
            printf("f5639:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5640(x, k, &y);
        if (st != MLC_OK) {
            printf("f5640: %s\n", mlc_status_string(st));
        } else {
            printf("f5640:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5641: skipped (no shape)\n");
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
        mlc_status st = m2c_f5642(x, k, &y);
        if (st != MLC_OK) {
            printf("f5642: %s\n", mlc_status_string(st));
        } else {
            printf("f5642:");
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
        mlc_status st = m2c_f5643(x, k, &y);
        if (st != MLC_OK) {
            printf("f5643: %s\n", mlc_status_string(st));
        } else {
            printf("f5643:");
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
        mlc_status st = m2c_f5644(x, k, &y);
        if (st != MLC_OK) {
            printf("f5644: %s\n", mlc_status_string(st));
        } else {
            printf("f5644:");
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
        mlc_status st = m2c_f5645(x, k, &y);
        if (st != MLC_OK) {
            printf("f5645: %s\n", mlc_status_string(st));
        } else {
            printf("f5645:");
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
        mlc_status st = m2c_f5646(x, k, &y);
        if (st != MLC_OK) {
            printf("f5646: %s\n", mlc_status_string(st));
        } else {
            printf("f5646:");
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
        mlc_status st = m2c_f5647(x, k, &y);
        if (st != MLC_OK) {
            printf("f5647: %s\n", mlc_status_string(st));
        } else {
            printf("f5647:");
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
        mlc_status st = m2c_f5648(x, k, &y);
        if (st != MLC_OK) {
            printf("f5648: %s\n", mlc_status_string(st));
        } else {
            printf("f5648:");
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
        mlc_status st = m2c_f5649(x, k, &y);
        if (st != MLC_OK) {
            printf("f5649: %s\n", mlc_status_string(st));
        } else {
            printf("f5649:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5650: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5651(x, k, &y);
        if (st != MLC_OK) {
            printf("f5651: %s\n", mlc_status_string(st));
        } else {
            printf("f5651:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5652(x, k, &y);
        if (st != MLC_OK) {
            printf("f5652: %s\n", mlc_status_string(st));
        } else {
            printf("f5652:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5653(x, k, &y);
        if (st != MLC_OK) {
            printf("f5653: %s\n", mlc_status_string(st));
        } else {
            printf("f5653:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5654(x, k, &y);
        if (st != MLC_OK) {
            printf("f5654: %s\n", mlc_status_string(st));
        } else {
            printf("f5654:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5655(x, k, &y);
        if (st != MLC_OK) {
            printf("f5655: %s\n", mlc_status_string(st));
        } else {
            printf("f5655:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5656(x, k, &y);
        if (st != MLC_OK) {
            printf("f5656: %s\n", mlc_status_string(st));
        } else {
            printf("f5656:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5657(x, k, &y);
        if (st != MLC_OK) {
            printf("f5657: %s\n", mlc_status_string(st));
        } else {
            printf("f5657:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5658: skipped (no shape)\n");
    printf("f5659: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5660(x, k, &y);
        if (st != MLC_OK) {
            printf("f5660: %s\n", mlc_status_string(st));
        } else {
            printf("f5660:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5661: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5662(x, k, &y);
        if (st != MLC_OK) {
            printf("f5662: %s\n", mlc_status_string(st));
        } else {
            printf("f5662:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5663(x, k, &y);
        if (st != MLC_OK) {
            printf("f5663: %s\n", mlc_status_string(st));
        } else {
            printf("f5663:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5664(x, k, &y);
        if (st != MLC_OK) {
            printf("f5664: %s\n", mlc_status_string(st));
        } else {
            printf("f5664:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5665: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5666(x, k, &y);
        if (st != MLC_OK) {
            printf("f5666: %s\n", mlc_status_string(st));
        } else {
            printf("f5666:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5667(x, k, &y);
        if (st != MLC_OK) {
            printf("f5667: %s\n", mlc_status_string(st));
        } else {
            printf("f5667:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5668(x, k, &y);
        if (st != MLC_OK) {
            printf("f5668: %s\n", mlc_status_string(st));
        } else {
            printf("f5668:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5669(x, k, &y);
        if (st != MLC_OK) {
            printf("f5669: %s\n", mlc_status_string(st));
        } else {
            printf("f5669:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5670(x, k, &y);
        if (st != MLC_OK) {
            printf("f5670: %s\n", mlc_status_string(st));
        } else {
            printf("f5670:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5671(x, k, &y);
        if (st != MLC_OK) {
            printf("f5671: %s\n", mlc_status_string(st));
        } else {
            printf("f5671:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5672(x, k, &y);
        if (st != MLC_OK) {
            printf("f5672: %s\n", mlc_status_string(st));
        } else {
            printf("f5672:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5673(x, k, &y);
        if (st != MLC_OK) {
            printf("f5673: %s\n", mlc_status_string(st));
        } else {
            printf("f5673:");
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
        mlc_status st = m2c_f5674(x, k, &y);
        if (st != MLC_OK) {
            printf("f5674: %s\n", mlc_status_string(st));
        } else {
            printf("f5674:");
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
        mlc_status st = m2c_f5675(x, k, &y);
        if (st != MLC_OK) {
            printf("f5675: %s\n", mlc_status_string(st));
        } else {
            printf("f5675:");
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
        mlc_status st = m2c_f5676(x, k, &y);
        if (st != MLC_OK) {
            printf("f5676: %s\n", mlc_status_string(st));
        } else {
            printf("f5676:");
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
        mlc_status st = m2c_f5677(x, k, &y);
        if (st != MLC_OK) {
            printf("f5677: %s\n", mlc_status_string(st));
        } else {
            printf("f5677:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5678: skipped (no shape)\n");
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
        mlc_status st = m2c_f5679(x, k, &y);
        if (st != MLC_OK) {
            printf("f5679: %s\n", mlc_status_string(st));
        } else {
            printf("f5679:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5680(x, k, &y);
        if (st != MLC_OK) {
            printf("f5680: %s\n", mlc_status_string(st));
        } else {
            printf("f5680:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5681: skipped (no shape)\n");
    printf("f5682: skipped (no shape)\n");
    printf("f5683: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5684(x, k, &y);
        if (st != MLC_OK) {
            printf("f5684: %s\n", mlc_status_string(st));
        } else {
            printf("f5684:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5685(x, k, &y);
        if (st != MLC_OK) {
            printf("f5685: %s\n", mlc_status_string(st));
        } else {
            printf("f5685:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5686(x, k, &y);
        if (st != MLC_OK) {
            printf("f5686: %s\n", mlc_status_string(st));
        } else {
            printf("f5686:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5687(x, k, &y);
        if (st != MLC_OK) {
            printf("f5687: %s\n", mlc_status_string(st));
        } else {
            printf("f5687:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5688: skipped (no shape)\n");
    printf("f5689: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5690(x, k, &y);
        if (st != MLC_OK) {
            printf("f5690: %s\n", mlc_status_string(st));
        } else {
            printf("f5690:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5691(x, k, &y);
        if (st != MLC_OK) {
            printf("f5691: %s\n", mlc_status_string(st));
        } else {
            printf("f5691:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5692(x, k, &y);
        if (st != MLC_OK) {
            printf("f5692: %s\n", mlc_status_string(st));
        } else {
            printf("f5692:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5693(x, k, &y);
        if (st != MLC_OK) {
            printf("f5693: %s\n", mlc_status_string(st));
        } else {
            printf("f5693:");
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
        mlc_status st = m2c_f5696(x, k, &y);
        if (st != MLC_OK) {
            printf("f5696: %s\n", mlc_status_string(st));
        } else {
            printf("f5696:");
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
        mlc_status st = m2c_f5697(x, k, &y);
        if (st != MLC_OK) {
            printf("f5697: %s\n", mlc_status_string(st));
        } else {
            printf("f5697:");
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
        mlc_status st = m2c_f5698(x, k, &y);
        if (st != MLC_OK) {
            printf("f5698: %s\n", mlc_status_string(st));
        } else {
            printf("f5698:");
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
        mlc_status st = m2c_f5699(x, k, &y);
        if (st != MLC_OK) {
            printf("f5699: %s\n", mlc_status_string(st));
        } else {
            printf("f5699:");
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
        mlc_status st = m2c_f5700(x, k, &y);
        if (st != MLC_OK) {
            printf("f5700: %s\n", mlc_status_string(st));
        } else {
            printf("f5700:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5701(x, k, &y);
        if (st != MLC_OK) {
            printf("f5701: %s\n", mlc_status_string(st));
        } else {
            printf("f5701:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5702(x, k, &y);
        if (st != MLC_OK) {
            printf("f5702: %s\n", mlc_status_string(st));
        } else {
            printf("f5702:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5703(x, k, &y);
        if (st != MLC_OK) {
            printf("f5703: %s\n", mlc_status_string(st));
        } else {
            printf("f5703:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5704(x, k, &y);
        if (st != MLC_OK) {
            printf("f5704: %s\n", mlc_status_string(st));
        } else {
            printf("f5704:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5705: skipped (no shape)\n");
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
        mlc_status st = m2c_f5706(x, k, &y);
        if (st != MLC_OK) {
            printf("f5706: %s\n", mlc_status_string(st));
        } else {
            printf("f5706:");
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
        mlc_status st = m2c_f5707(x, k, &y);
        if (st != MLC_OK) {
            printf("f5707: %s\n", mlc_status_string(st));
        } else {
            printf("f5707:");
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
        mlc_status st = m2c_f5708(x, k, &y);
        if (st != MLC_OK) {
            printf("f5708: %s\n", mlc_status_string(st));
        } else {
            printf("f5708:");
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
        mlc_status st = m2c_f5709(x, k, &y);
        if (st != MLC_OK) {
            printf("f5709: %s\n", mlc_status_string(st));
        } else {
            printf("f5709:");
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
        mlc_status st = m2c_f5710(x, k, &y);
        if (st != MLC_OK) {
            printf("f5710: %s\n", mlc_status_string(st));
        } else {
            printf("f5710:");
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
        mlc_status st = m2c_f5711(x, k, &y);
        if (st != MLC_OK) {
            printf("f5711: %s\n", mlc_status_string(st));
        } else {
            printf("f5711:");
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
        mlc_status st = m2c_f5712(x, k, &y);
        if (st != MLC_OK) {
            printf("f5712: %s\n", mlc_status_string(st));
        } else {
            printf("f5712:");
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
        mlc_status st = m2c_f5713(x, k, &y);
        if (st != MLC_OK) {
            printf("f5713: %s\n", mlc_status_string(st));
        } else {
            printf("f5713:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5714: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5715(x, k, &y);
        if (st != MLC_OK) {
            printf("f5715: %s\n", mlc_status_string(st));
        } else {
            printf("f5715:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5716(x, k, &y);
        if (st != MLC_OK) {
            printf("f5716: %s\n", mlc_status_string(st));
        } else {
            printf("f5716:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5717(x, k, &y);
        if (st != MLC_OK) {
            printf("f5717: %s\n", mlc_status_string(st));
        } else {
            printf("f5717:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5718(x, k, &y);
        if (st != MLC_OK) {
            printf("f5718: %s\n", mlc_status_string(st));
        } else {
            printf("f5718:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5719(x, k, &y);
        if (st != MLC_OK) {
            printf("f5719: %s\n", mlc_status_string(st));
        } else {
            printf("f5719:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5720(x, k, &y);
        if (st != MLC_OK) {
            printf("f5720: %s\n", mlc_status_string(st));
        } else {
            printf("f5720:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5721(x, k, &y);
        if (st != MLC_OK) {
            printf("f5721: %s\n", mlc_status_string(st));
        } else {
            printf("f5721:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5722: skipped (no shape)\n");
    printf("f5723: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5724(x, k, &y);
        if (st != MLC_OK) {
            printf("f5724: %s\n", mlc_status_string(st));
        } else {
            printf("f5724:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5725: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5726(x, k, &y);
        if (st != MLC_OK) {
            printf("f5726: %s\n", mlc_status_string(st));
        } else {
            printf("f5726:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5727(x, k, &y);
        if (st != MLC_OK) {
            printf("f5727: %s\n", mlc_status_string(st));
        } else {
            printf("f5727:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5728(x, k, &y);
        if (st != MLC_OK) {
            printf("f5728: %s\n", mlc_status_string(st));
        } else {
            printf("f5728:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5729: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5730(x, k, &y);
        if (st != MLC_OK) {
            printf("f5730: %s\n", mlc_status_string(st));
        } else {
            printf("f5730:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5731(x, k, &y);
        if (st != MLC_OK) {
            printf("f5731: %s\n", mlc_status_string(st));
        } else {
            printf("f5731:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5732(x, k, &y);
        if (st != MLC_OK) {
            printf("f5732: %s\n", mlc_status_string(st));
        } else {
            printf("f5732:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5733(x, k, &y);
        if (st != MLC_OK) {
            printf("f5733: %s\n", mlc_status_string(st));
        } else {
            printf("f5733:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5734(x, k, &y);
        if (st != MLC_OK) {
            printf("f5734: %s\n", mlc_status_string(st));
        } else {
            printf("f5734:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5735(x, k, &y);
        if (st != MLC_OK) {
            printf("f5735: %s\n", mlc_status_string(st));
        } else {
            printf("f5735:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5736(x, k, &y);
        if (st != MLC_OK) {
            printf("f5736: %s\n", mlc_status_string(st));
        } else {
            printf("f5736:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5737(x, k, &y);
        if (st != MLC_OK) {
            printf("f5737: %s\n", mlc_status_string(st));
        } else {
            printf("f5737:");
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
        mlc_status st = m2c_f5738(x, k, &y);
        if (st != MLC_OK) {
            printf("f5738: %s\n", mlc_status_string(st));
        } else {
            printf("f5738:");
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
        mlc_status st = m2c_f5739(x, k, &y);
        if (st != MLC_OK) {
            printf("f5739: %s\n", mlc_status_string(st));
        } else {
            printf("f5739:");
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
        mlc_status st = m2c_f5740(x, k, &y);
        if (st != MLC_OK) {
            printf("f5740: %s\n", mlc_status_string(st));
        } else {
            printf("f5740:");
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
        mlc_status st = m2c_f5741(x, k, &y);
        if (st != MLC_OK) {
            printf("f5741: %s\n", mlc_status_string(st));
        } else {
            printf("f5741:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5742: skipped (no shape)\n");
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
        mlc_status st = m2c_f5743(x, k, &y);
        if (st != MLC_OK) {
            printf("f5743: %s\n", mlc_status_string(st));
        } else {
            printf("f5743:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5744(x, k, &y);
        if (st != MLC_OK) {
            printf("f5744: %s\n", mlc_status_string(st));
        } else {
            printf("f5744:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5745: skipped (no shape)\n");
    printf("f5746: skipped (no shape)\n");
    printf("f5747: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5748(x, k, &y);
        if (st != MLC_OK) {
            printf("f5748: %s\n", mlc_status_string(st));
        } else {
            printf("f5748:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5749(x, k, &y);
        if (st != MLC_OK) {
            printf("f5749: %s\n", mlc_status_string(st));
        } else {
            printf("f5749:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5750(x, k, &y);
        if (st != MLC_OK) {
            printf("f5750: %s\n", mlc_status_string(st));
        } else {
            printf("f5750:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5751(x, k, &y);
        if (st != MLC_OK) {
            printf("f5751: %s\n", mlc_status_string(st));
        } else {
            printf("f5751:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5752: skipped (no shape)\n");
    printf("f5753: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5754(x, k, &y);
        if (st != MLC_OK) {
            printf("f5754: %s\n", mlc_status_string(st));
        } else {
            printf("f5754:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5755(x, k, &y);
        if (st != MLC_OK) {
            printf("f5755: %s\n", mlc_status_string(st));
        } else {
            printf("f5755:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5756(x, k, &y);
        if (st != MLC_OK) {
            printf("f5756: %s\n", mlc_status_string(st));
        } else {
            printf("f5756:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5757(x, k, &y);
        if (st != MLC_OK) {
            printf("f5757: %s\n", mlc_status_string(st));
        } else {
            printf("f5757:");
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
        mlc_status st = m2c_f5760(x, k, &y);
        if (st != MLC_OK) {
            printf("f5760: %s\n", mlc_status_string(st));
        } else {
            printf("f5760:");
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
        mlc_status st = m2c_f5761(x, k, &y);
        if (st != MLC_OK) {
            printf("f5761: %s\n", mlc_status_string(st));
        } else {
            printf("f5761:");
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
        mlc_status st = m2c_f5762(x, k, &y);
        if (st != MLC_OK) {
            printf("f5762: %s\n", mlc_status_string(st));
        } else {
            printf("f5762:");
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
        mlc_status st = m2c_f5763(x, k, &y);
        if (st != MLC_OK) {
            printf("f5763: %s\n", mlc_status_string(st));
        } else {
            printf("f5763:");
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
        mlc_status st = m2c_f5764(x, k, &y);
        if (st != MLC_OK) {
            printf("f5764: %s\n", mlc_status_string(st));
        } else {
            printf("f5764:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5765(x, k, &y);
        if (st != MLC_OK) {
            printf("f5765: %s\n", mlc_status_string(st));
        } else {
            printf("f5765:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5766(x, k, &y);
        if (st != MLC_OK) {
            printf("f5766: %s\n", mlc_status_string(st));
        } else {
            printf("f5766:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5767(x, k, &y);
        if (st != MLC_OK) {
            printf("f5767: %s\n", mlc_status_string(st));
        } else {
            printf("f5767:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5768(x, k, &y);
        if (st != MLC_OK) {
            printf("f5768: %s\n", mlc_status_string(st));
        } else {
            printf("f5768:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5769: skipped (no shape)\n");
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
        mlc_status st = m2c_f5770(x, k, &y);
        if (st != MLC_OK) {
            printf("f5770: %s\n", mlc_status_string(st));
        } else {
            printf("f5770:");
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
        mlc_status st = m2c_f5771(x, k, &y);
        if (st != MLC_OK) {
            printf("f5771: %s\n", mlc_status_string(st));
        } else {
            printf("f5771:");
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
        mlc_status st = m2c_f5772(x, k, &y);
        if (st != MLC_OK) {
            printf("f5772: %s\n", mlc_status_string(st));
        } else {
            printf("f5772:");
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
        mlc_status st = m2c_f5773(x, k, &y);
        if (st != MLC_OK) {
            printf("f5773: %s\n", mlc_status_string(st));
        } else {
            printf("f5773:");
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
        mlc_status st = m2c_f5774(x, k, &y);
        if (st != MLC_OK) {
            printf("f5774: %s\n", mlc_status_string(st));
        } else {
            printf("f5774:");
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
        mlc_status st = m2c_f5775(x, k, &y);
        if (st != MLC_OK) {
            printf("f5775: %s\n", mlc_status_string(st));
        } else {
            printf("f5775:");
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
        mlc_status st = m2c_f5776(x, k, &y);
        if (st != MLC_OK) {
            printf("f5776: %s\n", mlc_status_string(st));
        } else {
            printf("f5776:");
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
        mlc_status st = m2c_f5777(x, k, &y);
        if (st != MLC_OK) {
            printf("f5777: %s\n", mlc_status_string(st));
        } else {
            printf("f5777:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f5778: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f5779(x, k, &y);
        if (st != MLC_OK) {
            printf("f5779: %s\n", mlc_status_string(st));
        } else {
            printf("f5779:");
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

/* 由 m2c 生成的演示入口。
   输入优先级：夹具文件（按参数名）> 默认 a[i]=i+1 / 2。 */
#include "b00003.h"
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
        mlc_status st = m2c_f1238(x, k, &y);
        if (st != MLC_OK) {
            printf("f1238: %s\n", mlc_status_string(st));
        } else {
            printf("f1238:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1239(x, k, &y);
        if (st != MLC_OK) {
            printf("f1239: %s\n", mlc_status_string(st));
        } else {
            printf("f1239:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1240(x, k, &y);
        if (st != MLC_OK) {
            printf("f1240: %s\n", mlc_status_string(st));
        } else {
            printf("f1240:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1241(x, k, &y);
        if (st != MLC_OK) {
            printf("f1241: %s\n", mlc_status_string(st));
        } else {
            printf("f1241:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1242: skipped (no shape)\n");
    printf("f1243: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1244(x, k, &y);
        if (st != MLC_OK) {
            printf("f1244: %s\n", mlc_status_string(st));
        } else {
            printf("f1244:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1245: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1246(x, k, &y);
        if (st != MLC_OK) {
            printf("f1246: %s\n", mlc_status_string(st));
        } else {
            printf("f1246:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1247(x, k, &y);
        if (st != MLC_OK) {
            printf("f1247: %s\n", mlc_status_string(st));
        } else {
            printf("f1247:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1248(x, k, &y);
        if (st != MLC_OK) {
            printf("f1248: %s\n", mlc_status_string(st));
        } else {
            printf("f1248:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1249: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1250(x, k, &y);
        if (st != MLC_OK) {
            printf("f1250: %s\n", mlc_status_string(st));
        } else {
            printf("f1250:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1251(x, k, &y);
        if (st != MLC_OK) {
            printf("f1251: %s\n", mlc_status_string(st));
        } else {
            printf("f1251:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1252(x, k, &y);
        if (st != MLC_OK) {
            printf("f1252: %s\n", mlc_status_string(st));
        } else {
            printf("f1252:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1253(x, k, &y);
        if (st != MLC_OK) {
            printf("f1253: %s\n", mlc_status_string(st));
        } else {
            printf("f1253:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1254(x, k, &y);
        if (st != MLC_OK) {
            printf("f1254: %s\n", mlc_status_string(st));
        } else {
            printf("f1254:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1255(x, k, &y);
        if (st != MLC_OK) {
            printf("f1255: %s\n", mlc_status_string(st));
        } else {
            printf("f1255:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1256(x, k, &y);
        if (st != MLC_OK) {
            printf("f1256: %s\n", mlc_status_string(st));
        } else {
            printf("f1256:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1257(x, k, &y);
        if (st != MLC_OK) {
            printf("f1257: %s\n", mlc_status_string(st));
        } else {
            printf("f1257:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1258(x, k, &y);
        if (st != MLC_OK) {
            printf("f1258: %s\n", mlc_status_string(st));
        } else {
            printf("f1258:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1259(x, k, &y);
        if (st != MLC_OK) {
            printf("f1259: %s\n", mlc_status_string(st));
        } else {
            printf("f1259:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1260(x, k, &y);
        if (st != MLC_OK) {
            printf("f1260: %s\n", mlc_status_string(st));
        } else {
            printf("f1260:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1261(x, k, &y);
        if (st != MLC_OK) {
            printf("f1261: %s\n", mlc_status_string(st));
        } else {
            printf("f1261:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1262: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1263(x, k, &y);
        if (st != MLC_OK) {
            printf("f1263: %s\n", mlc_status_string(st));
        } else {
            printf("f1263:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1264(x, k, &y);
        if (st != MLC_OK) {
            printf("f1264: %s\n", mlc_status_string(st));
        } else {
            printf("f1264:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1265: skipped (no shape)\n");
    printf("f1266: skipped (no shape)\n");
    printf("f1267: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1268(x, k, &y);
        if (st != MLC_OK) {
            printf("f1268: %s\n", mlc_status_string(st));
        } else {
            printf("f1268:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1269(x, k, &y);
        if (st != MLC_OK) {
            printf("f1269: %s\n", mlc_status_string(st));
        } else {
            printf("f1269:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1270(x, k, &y);
        if (st != MLC_OK) {
            printf("f1270: %s\n", mlc_status_string(st));
        } else {
            printf("f1270:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1271(x, k, &y);
        if (st != MLC_OK) {
            printf("f1271: %s\n", mlc_status_string(st));
        } else {
            printf("f1271:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1272: skipped (no shape)\n");
    printf("f1273: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1274(x, k, &y);
        if (st != MLC_OK) {
            printf("f1274: %s\n", mlc_status_string(st));
        } else {
            printf("f1274:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1275(x, k, &y);
        if (st != MLC_OK) {
            printf("f1275: %s\n", mlc_status_string(st));
        } else {
            printf("f1275:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1276(x, k, &y);
        if (st != MLC_OK) {
            printf("f1276: %s\n", mlc_status_string(st));
        } else {
            printf("f1276:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1277(x, k, &y);
        if (st != MLC_OK) {
            printf("f1277: %s\n", mlc_status_string(st));
        } else {
            printf("f1277:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1280(x, k, &y);
        if (st != MLC_OK) {
            printf("f1280: %s\n", mlc_status_string(st));
        } else {
            printf("f1280:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1281(x, k, &y);
        if (st != MLC_OK) {
            printf("f1281: %s\n", mlc_status_string(st));
        } else {
            printf("f1281:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1282(x, k, &y);
        if (st != MLC_OK) {
            printf("f1282: %s\n", mlc_status_string(st));
        } else {
            printf("f1282:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1283(x, k, &y);
        if (st != MLC_OK) {
            printf("f1283: %s\n", mlc_status_string(st));
        } else {
            printf("f1283:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1284(x, k, &y);
        if (st != MLC_OK) {
            printf("f1284: %s\n", mlc_status_string(st));
        } else {
            printf("f1284:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1285(x, k, &y);
        if (st != MLC_OK) {
            printf("f1285: %s\n", mlc_status_string(st));
        } else {
            printf("f1285:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1286(x, k, &y);
        if (st != MLC_OK) {
            printf("f1286: %s\n", mlc_status_string(st));
        } else {
            printf("f1286:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1287(x, k, &y);
        if (st != MLC_OK) {
            printf("f1287: %s\n", mlc_status_string(st));
        } else {
            printf("f1287:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1288(x, k, &y);
        if (st != MLC_OK) {
            printf("f1288: %s\n", mlc_status_string(st));
        } else {
            printf("f1288:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1289: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1290(x, k, &y);
        if (st != MLC_OK) {
            printf("f1290: %s\n", mlc_status_string(st));
        } else {
            printf("f1290:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1291(x, k, &y);
        if (st != MLC_OK) {
            printf("f1291: %s\n", mlc_status_string(st));
        } else {
            printf("f1291:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1292(x, k, &y);
        if (st != MLC_OK) {
            printf("f1292: %s\n", mlc_status_string(st));
        } else {
            printf("f1292:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1293(x, k, &y);
        if (st != MLC_OK) {
            printf("f1293: %s\n", mlc_status_string(st));
        } else {
            printf("f1293:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1294(x, k, &y);
        if (st != MLC_OK) {
            printf("f1294: %s\n", mlc_status_string(st));
        } else {
            printf("f1294:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1295(x, k, &y);
        if (st != MLC_OK) {
            printf("f1295: %s\n", mlc_status_string(st));
        } else {
            printf("f1295:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1296(x, k, &y);
        if (st != MLC_OK) {
            printf("f1296: %s\n", mlc_status_string(st));
        } else {
            printf("f1296:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1297(x, k, &y);
        if (st != MLC_OK) {
            printf("f1297: %s\n", mlc_status_string(st));
        } else {
            printf("f1297:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1298: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1299(x, k, &y);
        if (st != MLC_OK) {
            printf("f1299: %s\n", mlc_status_string(st));
        } else {
            printf("f1299:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1300(x, k, &y);
        if (st != MLC_OK) {
            printf("f1300: %s\n", mlc_status_string(st));
        } else {
            printf("f1300:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1301(x, k, &y);
        if (st != MLC_OK) {
            printf("f1301: %s\n", mlc_status_string(st));
        } else {
            printf("f1301:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1302(x, k, &y);
        if (st != MLC_OK) {
            printf("f1302: %s\n", mlc_status_string(st));
        } else {
            printf("f1302:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1303(x, k, &y);
        if (st != MLC_OK) {
            printf("f1303: %s\n", mlc_status_string(st));
        } else {
            printf("f1303:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1304(x, k, &y);
        if (st != MLC_OK) {
            printf("f1304: %s\n", mlc_status_string(st));
        } else {
            printf("f1304:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1305(x, k, &y);
        if (st != MLC_OK) {
            printf("f1305: %s\n", mlc_status_string(st));
        } else {
            printf("f1305:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1306: skipped (no shape)\n");
    printf("f1307: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1308(x, k, &y);
        if (st != MLC_OK) {
            printf("f1308: %s\n", mlc_status_string(st));
        } else {
            printf("f1308:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1309: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1310(x, k, &y);
        if (st != MLC_OK) {
            printf("f1310: %s\n", mlc_status_string(st));
        } else {
            printf("f1310:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1311(x, k, &y);
        if (st != MLC_OK) {
            printf("f1311: %s\n", mlc_status_string(st));
        } else {
            printf("f1311:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1312(x, k, &y);
        if (st != MLC_OK) {
            printf("f1312: %s\n", mlc_status_string(st));
        } else {
            printf("f1312:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1313: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1314(x, k, &y);
        if (st != MLC_OK) {
            printf("f1314: %s\n", mlc_status_string(st));
        } else {
            printf("f1314:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1315(x, k, &y);
        if (st != MLC_OK) {
            printf("f1315: %s\n", mlc_status_string(st));
        } else {
            printf("f1315:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1316(x, k, &y);
        if (st != MLC_OK) {
            printf("f1316: %s\n", mlc_status_string(st));
        } else {
            printf("f1316:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1317(x, k, &y);
        if (st != MLC_OK) {
            printf("f1317: %s\n", mlc_status_string(st));
        } else {
            printf("f1317:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1318(x, k, &y);
        if (st != MLC_OK) {
            printf("f1318: %s\n", mlc_status_string(st));
        } else {
            printf("f1318:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1319(x, k, &y);
        if (st != MLC_OK) {
            printf("f1319: %s\n", mlc_status_string(st));
        } else {
            printf("f1319:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1320(x, k, &y);
        if (st != MLC_OK) {
            printf("f1320: %s\n", mlc_status_string(st));
        } else {
            printf("f1320:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1321(x, k, &y);
        if (st != MLC_OK) {
            printf("f1321: %s\n", mlc_status_string(st));
        } else {
            printf("f1321:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1322(x, k, &y);
        if (st != MLC_OK) {
            printf("f1322: %s\n", mlc_status_string(st));
        } else {
            printf("f1322:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1323(x, k, &y);
        if (st != MLC_OK) {
            printf("f1323: %s\n", mlc_status_string(st));
        } else {
            printf("f1323:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1324(x, k, &y);
        if (st != MLC_OK) {
            printf("f1324: %s\n", mlc_status_string(st));
        } else {
            printf("f1324:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1325(x, k, &y);
        if (st != MLC_OK) {
            printf("f1325: %s\n", mlc_status_string(st));
        } else {
            printf("f1325:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1326: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1327(x, k, &y);
        if (st != MLC_OK) {
            printf("f1327: %s\n", mlc_status_string(st));
        } else {
            printf("f1327:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1328(x, k, &y);
        if (st != MLC_OK) {
            printf("f1328: %s\n", mlc_status_string(st));
        } else {
            printf("f1328:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1329: skipped (no shape)\n");
    printf("f1330: skipped (no shape)\n");
    printf("f1331: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1332(x, k, &y);
        if (st != MLC_OK) {
            printf("f1332: %s\n", mlc_status_string(st));
        } else {
            printf("f1332:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1333(x, k, &y);
        if (st != MLC_OK) {
            printf("f1333: %s\n", mlc_status_string(st));
        } else {
            printf("f1333:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1334(x, k, &y);
        if (st != MLC_OK) {
            printf("f1334: %s\n", mlc_status_string(st));
        } else {
            printf("f1334:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1335(x, k, &y);
        if (st != MLC_OK) {
            printf("f1335: %s\n", mlc_status_string(st));
        } else {
            printf("f1335:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1336: skipped (no shape)\n");
    printf("f1337: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1338(x, k, &y);
        if (st != MLC_OK) {
            printf("f1338: %s\n", mlc_status_string(st));
        } else {
            printf("f1338:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1339(x, k, &y);
        if (st != MLC_OK) {
            printf("f1339: %s\n", mlc_status_string(st));
        } else {
            printf("f1339:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1340(x, k, &y);
        if (st != MLC_OK) {
            printf("f1340: %s\n", mlc_status_string(st));
        } else {
            printf("f1340:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1341(x, k, &y);
        if (st != MLC_OK) {
            printf("f1341: %s\n", mlc_status_string(st));
        } else {
            printf("f1341:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1344(x, k, &y);
        if (st != MLC_OK) {
            printf("f1344: %s\n", mlc_status_string(st));
        } else {
            printf("f1344:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1345(x, k, &y);
        if (st != MLC_OK) {
            printf("f1345: %s\n", mlc_status_string(st));
        } else {
            printf("f1345:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1346(x, k, &y);
        if (st != MLC_OK) {
            printf("f1346: %s\n", mlc_status_string(st));
        } else {
            printf("f1346:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1347(x, k, &y);
        if (st != MLC_OK) {
            printf("f1347: %s\n", mlc_status_string(st));
        } else {
            printf("f1347:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1348(x, k, &y);
        if (st != MLC_OK) {
            printf("f1348: %s\n", mlc_status_string(st));
        } else {
            printf("f1348:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1349(x, k, &y);
        if (st != MLC_OK) {
            printf("f1349: %s\n", mlc_status_string(st));
        } else {
            printf("f1349:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1350(x, k, &y);
        if (st != MLC_OK) {
            printf("f1350: %s\n", mlc_status_string(st));
        } else {
            printf("f1350:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1351(x, k, &y);
        if (st != MLC_OK) {
            printf("f1351: %s\n", mlc_status_string(st));
        } else {
            printf("f1351:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1352(x, k, &y);
        if (st != MLC_OK) {
            printf("f1352: %s\n", mlc_status_string(st));
        } else {
            printf("f1352:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1353: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1354(x, k, &y);
        if (st != MLC_OK) {
            printf("f1354: %s\n", mlc_status_string(st));
        } else {
            printf("f1354:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1355(x, k, &y);
        if (st != MLC_OK) {
            printf("f1355: %s\n", mlc_status_string(st));
        } else {
            printf("f1355:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1356(x, k, &y);
        if (st != MLC_OK) {
            printf("f1356: %s\n", mlc_status_string(st));
        } else {
            printf("f1356:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1357(x, k, &y);
        if (st != MLC_OK) {
            printf("f1357: %s\n", mlc_status_string(st));
        } else {
            printf("f1357:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1358(x, k, &y);
        if (st != MLC_OK) {
            printf("f1358: %s\n", mlc_status_string(st));
        } else {
            printf("f1358:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1359(x, k, &y);
        if (st != MLC_OK) {
            printf("f1359: %s\n", mlc_status_string(st));
        } else {
            printf("f1359:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1360(x, k, &y);
        if (st != MLC_OK) {
            printf("f1360: %s\n", mlc_status_string(st));
        } else {
            printf("f1360:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1361(x, k, &y);
        if (st != MLC_OK) {
            printf("f1361: %s\n", mlc_status_string(st));
        } else {
            printf("f1361:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1362: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1363(x, k, &y);
        if (st != MLC_OK) {
            printf("f1363: %s\n", mlc_status_string(st));
        } else {
            printf("f1363:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1364(x, k, &y);
        if (st != MLC_OK) {
            printf("f1364: %s\n", mlc_status_string(st));
        } else {
            printf("f1364:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1365(x, k, &y);
        if (st != MLC_OK) {
            printf("f1365: %s\n", mlc_status_string(st));
        } else {
            printf("f1365:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1366(x, k, &y);
        if (st != MLC_OK) {
            printf("f1366: %s\n", mlc_status_string(st));
        } else {
            printf("f1366:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1367(x, k, &y);
        if (st != MLC_OK) {
            printf("f1367: %s\n", mlc_status_string(st));
        } else {
            printf("f1367:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1368(x, k, &y);
        if (st != MLC_OK) {
            printf("f1368: %s\n", mlc_status_string(st));
        } else {
            printf("f1368:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1369(x, k, &y);
        if (st != MLC_OK) {
            printf("f1369: %s\n", mlc_status_string(st));
        } else {
            printf("f1369:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1370: skipped (no shape)\n");
    printf("f1371: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1372(x, k, &y);
        if (st != MLC_OK) {
            printf("f1372: %s\n", mlc_status_string(st));
        } else {
            printf("f1372:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1373: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1374(x, k, &y);
        if (st != MLC_OK) {
            printf("f1374: %s\n", mlc_status_string(st));
        } else {
            printf("f1374:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1375(x, k, &y);
        if (st != MLC_OK) {
            printf("f1375: %s\n", mlc_status_string(st));
        } else {
            printf("f1375:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1376(x, k, &y);
        if (st != MLC_OK) {
            printf("f1376: %s\n", mlc_status_string(st));
        } else {
            printf("f1376:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1377: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1378(x, k, &y);
        if (st != MLC_OK) {
            printf("f1378: %s\n", mlc_status_string(st));
        } else {
            printf("f1378:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1379(x, k, &y);
        if (st != MLC_OK) {
            printf("f1379: %s\n", mlc_status_string(st));
        } else {
            printf("f1379:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1380(x, k, &y);
        if (st != MLC_OK) {
            printf("f1380: %s\n", mlc_status_string(st));
        } else {
            printf("f1380:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1381(x, k, &y);
        if (st != MLC_OK) {
            printf("f1381: %s\n", mlc_status_string(st));
        } else {
            printf("f1381:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1382(x, k, &y);
        if (st != MLC_OK) {
            printf("f1382: %s\n", mlc_status_string(st));
        } else {
            printf("f1382:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1383(x, k, &y);
        if (st != MLC_OK) {
            printf("f1383: %s\n", mlc_status_string(st));
        } else {
            printf("f1383:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1384(x, k, &y);
        if (st != MLC_OK) {
            printf("f1384: %s\n", mlc_status_string(st));
        } else {
            printf("f1384:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1385(x, k, &y);
        if (st != MLC_OK) {
            printf("f1385: %s\n", mlc_status_string(st));
        } else {
            printf("f1385:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1386(x, k, &y);
        if (st != MLC_OK) {
            printf("f1386: %s\n", mlc_status_string(st));
        } else {
            printf("f1386:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1387(x, k, &y);
        if (st != MLC_OK) {
            printf("f1387: %s\n", mlc_status_string(st));
        } else {
            printf("f1387:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1388(x, k, &y);
        if (st != MLC_OK) {
            printf("f1388: %s\n", mlc_status_string(st));
        } else {
            printf("f1388:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1389(x, k, &y);
        if (st != MLC_OK) {
            printf("f1389: %s\n", mlc_status_string(st));
        } else {
            printf("f1389:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1390: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1391(x, k, &y);
        if (st != MLC_OK) {
            printf("f1391: %s\n", mlc_status_string(st));
        } else {
            printf("f1391:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1392(x, k, &y);
        if (st != MLC_OK) {
            printf("f1392: %s\n", mlc_status_string(st));
        } else {
            printf("f1392:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1393: skipped (no shape)\n");
    printf("f1394: skipped (no shape)\n");
    printf("f1395: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1396(x, k, &y);
        if (st != MLC_OK) {
            printf("f1396: %s\n", mlc_status_string(st));
        } else {
            printf("f1396:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1397(x, k, &y);
        if (st != MLC_OK) {
            printf("f1397: %s\n", mlc_status_string(st));
        } else {
            printf("f1397:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1398(x, k, &y);
        if (st != MLC_OK) {
            printf("f1398: %s\n", mlc_status_string(st));
        } else {
            printf("f1398:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1399(x, k, &y);
        if (st != MLC_OK) {
            printf("f1399: %s\n", mlc_status_string(st));
        } else {
            printf("f1399:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1400: skipped (no shape)\n");
    printf("f1401: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1402(x, k, &y);
        if (st != MLC_OK) {
            printf("f1402: %s\n", mlc_status_string(st));
        } else {
            printf("f1402:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1403(x, k, &y);
        if (st != MLC_OK) {
            printf("f1403: %s\n", mlc_status_string(st));
        } else {
            printf("f1403:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1404(x, k, &y);
        if (st != MLC_OK) {
            printf("f1404: %s\n", mlc_status_string(st));
        } else {
            printf("f1404:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1405(x, k, &y);
        if (st != MLC_OK) {
            printf("f1405: %s\n", mlc_status_string(st));
        } else {
            printf("f1405:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1408(x, k, &y);
        if (st != MLC_OK) {
            printf("f1408: %s\n", mlc_status_string(st));
        } else {
            printf("f1408:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1409(x, k, &y);
        if (st != MLC_OK) {
            printf("f1409: %s\n", mlc_status_string(st));
        } else {
            printf("f1409:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1410(x, k, &y);
        if (st != MLC_OK) {
            printf("f1410: %s\n", mlc_status_string(st));
        } else {
            printf("f1410:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1411(x, k, &y);
        if (st != MLC_OK) {
            printf("f1411: %s\n", mlc_status_string(st));
        } else {
            printf("f1411:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1412(x, k, &y);
        if (st != MLC_OK) {
            printf("f1412: %s\n", mlc_status_string(st));
        } else {
            printf("f1412:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1413(x, k, &y);
        if (st != MLC_OK) {
            printf("f1413: %s\n", mlc_status_string(st));
        } else {
            printf("f1413:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1414(x, k, &y);
        if (st != MLC_OK) {
            printf("f1414: %s\n", mlc_status_string(st));
        } else {
            printf("f1414:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1415(x, k, &y);
        if (st != MLC_OK) {
            printf("f1415: %s\n", mlc_status_string(st));
        } else {
            printf("f1415:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1416(x, k, &y);
        if (st != MLC_OK) {
            printf("f1416: %s\n", mlc_status_string(st));
        } else {
            printf("f1416:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1417: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1418(x, k, &y);
        if (st != MLC_OK) {
            printf("f1418: %s\n", mlc_status_string(st));
        } else {
            printf("f1418:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1419(x, k, &y);
        if (st != MLC_OK) {
            printf("f1419: %s\n", mlc_status_string(st));
        } else {
            printf("f1419:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1420(x, k, &y);
        if (st != MLC_OK) {
            printf("f1420: %s\n", mlc_status_string(st));
        } else {
            printf("f1420:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1421(x, k, &y);
        if (st != MLC_OK) {
            printf("f1421: %s\n", mlc_status_string(st));
        } else {
            printf("f1421:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1422(x, k, &y);
        if (st != MLC_OK) {
            printf("f1422: %s\n", mlc_status_string(st));
        } else {
            printf("f1422:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1423(x, k, &y);
        if (st != MLC_OK) {
            printf("f1423: %s\n", mlc_status_string(st));
        } else {
            printf("f1423:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1424(x, k, &y);
        if (st != MLC_OK) {
            printf("f1424: %s\n", mlc_status_string(st));
        } else {
            printf("f1424:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1425(x, k, &y);
        if (st != MLC_OK) {
            printf("f1425: %s\n", mlc_status_string(st));
        } else {
            printf("f1425:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1426: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1427(x, k, &y);
        if (st != MLC_OK) {
            printf("f1427: %s\n", mlc_status_string(st));
        } else {
            printf("f1427:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1428(x, k, &y);
        if (st != MLC_OK) {
            printf("f1428: %s\n", mlc_status_string(st));
        } else {
            printf("f1428:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1429(x, k, &y);
        if (st != MLC_OK) {
            printf("f1429: %s\n", mlc_status_string(st));
        } else {
            printf("f1429:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1430(x, k, &y);
        if (st != MLC_OK) {
            printf("f1430: %s\n", mlc_status_string(st));
        } else {
            printf("f1430:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1431(x, k, &y);
        if (st != MLC_OK) {
            printf("f1431: %s\n", mlc_status_string(st));
        } else {
            printf("f1431:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1432(x, k, &y);
        if (st != MLC_OK) {
            printf("f1432: %s\n", mlc_status_string(st));
        } else {
            printf("f1432:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1433(x, k, &y);
        if (st != MLC_OK) {
            printf("f1433: %s\n", mlc_status_string(st));
        } else {
            printf("f1433:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1434: skipped (no shape)\n");
    printf("f1435: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1436(x, k, &y);
        if (st != MLC_OK) {
            printf("f1436: %s\n", mlc_status_string(st));
        } else {
            printf("f1436:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1437: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1438(x, k, &y);
        if (st != MLC_OK) {
            printf("f1438: %s\n", mlc_status_string(st));
        } else {
            printf("f1438:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1439(x, k, &y);
        if (st != MLC_OK) {
            printf("f1439: %s\n", mlc_status_string(st));
        } else {
            printf("f1439:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1440(x, k, &y);
        if (st != MLC_OK) {
            printf("f1440: %s\n", mlc_status_string(st));
        } else {
            printf("f1440:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1441: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1442(x, k, &y);
        if (st != MLC_OK) {
            printf("f1442: %s\n", mlc_status_string(st));
        } else {
            printf("f1442:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1443(x, k, &y);
        if (st != MLC_OK) {
            printf("f1443: %s\n", mlc_status_string(st));
        } else {
            printf("f1443:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1444(x, k, &y);
        if (st != MLC_OK) {
            printf("f1444: %s\n", mlc_status_string(st));
        } else {
            printf("f1444:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1445(x, k, &y);
        if (st != MLC_OK) {
            printf("f1445: %s\n", mlc_status_string(st));
        } else {
            printf("f1445:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1446(x, k, &y);
        if (st != MLC_OK) {
            printf("f1446: %s\n", mlc_status_string(st));
        } else {
            printf("f1446:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1447(x, k, &y);
        if (st != MLC_OK) {
            printf("f1447: %s\n", mlc_status_string(st));
        } else {
            printf("f1447:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1448(x, k, &y);
        if (st != MLC_OK) {
            printf("f1448: %s\n", mlc_status_string(st));
        } else {
            printf("f1448:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1449(x, k, &y);
        if (st != MLC_OK) {
            printf("f1449: %s\n", mlc_status_string(st));
        } else {
            printf("f1449:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1450(x, k, &y);
        if (st != MLC_OK) {
            printf("f1450: %s\n", mlc_status_string(st));
        } else {
            printf("f1450:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1451(x, k, &y);
        if (st != MLC_OK) {
            printf("f1451: %s\n", mlc_status_string(st));
        } else {
            printf("f1451:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1452(x, k, &y);
        if (st != MLC_OK) {
            printf("f1452: %s\n", mlc_status_string(st));
        } else {
            printf("f1452:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1453(x, k, &y);
        if (st != MLC_OK) {
            printf("f1453: %s\n", mlc_status_string(st));
        } else {
            printf("f1453:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1454: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1455(x, k, &y);
        if (st != MLC_OK) {
            printf("f1455: %s\n", mlc_status_string(st));
        } else {
            printf("f1455:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1456(x, k, &y);
        if (st != MLC_OK) {
            printf("f1456: %s\n", mlc_status_string(st));
        } else {
            printf("f1456:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1457: skipped (no shape)\n");
    printf("f1458: skipped (no shape)\n");
    printf("f1459: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1460(x, k, &y);
        if (st != MLC_OK) {
            printf("f1460: %s\n", mlc_status_string(st));
        } else {
            printf("f1460:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1461(x, k, &y);
        if (st != MLC_OK) {
            printf("f1461: %s\n", mlc_status_string(st));
        } else {
            printf("f1461:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1462(x, k, &y);
        if (st != MLC_OK) {
            printf("f1462: %s\n", mlc_status_string(st));
        } else {
            printf("f1462:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1463(x, k, &y);
        if (st != MLC_OK) {
            printf("f1463: %s\n", mlc_status_string(st));
        } else {
            printf("f1463:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1464: skipped (no shape)\n");
    printf("f1465: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1466(x, k, &y);
        if (st != MLC_OK) {
            printf("f1466: %s\n", mlc_status_string(st));
        } else {
            printf("f1466:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1467(x, k, &y);
        if (st != MLC_OK) {
            printf("f1467: %s\n", mlc_status_string(st));
        } else {
            printf("f1467:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1468(x, k, &y);
        if (st != MLC_OK) {
            printf("f1468: %s\n", mlc_status_string(st));
        } else {
            printf("f1468:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1469(x, k, &y);
        if (st != MLC_OK) {
            printf("f1469: %s\n", mlc_status_string(st));
        } else {
            printf("f1469:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1472(x, k, &y);
        if (st != MLC_OK) {
            printf("f1472: %s\n", mlc_status_string(st));
        } else {
            printf("f1472:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1473(x, k, &y);
        if (st != MLC_OK) {
            printf("f1473: %s\n", mlc_status_string(st));
        } else {
            printf("f1473:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1474(x, k, &y);
        if (st != MLC_OK) {
            printf("f1474: %s\n", mlc_status_string(st));
        } else {
            printf("f1474:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1475(x, k, &y);
        if (st != MLC_OK) {
            printf("f1475: %s\n", mlc_status_string(st));
        } else {
            printf("f1475:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1476(x, k, &y);
        if (st != MLC_OK) {
            printf("f1476: %s\n", mlc_status_string(st));
        } else {
            printf("f1476:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1477(x, k, &y);
        if (st != MLC_OK) {
            printf("f1477: %s\n", mlc_status_string(st));
        } else {
            printf("f1477:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1478(x, k, &y);
        if (st != MLC_OK) {
            printf("f1478: %s\n", mlc_status_string(st));
        } else {
            printf("f1478:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1479(x, k, &y);
        if (st != MLC_OK) {
            printf("f1479: %s\n", mlc_status_string(st));
        } else {
            printf("f1479:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1480(x, k, &y);
        if (st != MLC_OK) {
            printf("f1480: %s\n", mlc_status_string(st));
        } else {
            printf("f1480:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1481: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1482(x, k, &y);
        if (st != MLC_OK) {
            printf("f1482: %s\n", mlc_status_string(st));
        } else {
            printf("f1482:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1483(x, k, &y);
        if (st != MLC_OK) {
            printf("f1483: %s\n", mlc_status_string(st));
        } else {
            printf("f1483:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1484(x, k, &y);
        if (st != MLC_OK) {
            printf("f1484: %s\n", mlc_status_string(st));
        } else {
            printf("f1484:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1485(x, k, &y);
        if (st != MLC_OK) {
            printf("f1485: %s\n", mlc_status_string(st));
        } else {
            printf("f1485:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1486(x, k, &y);
        if (st != MLC_OK) {
            printf("f1486: %s\n", mlc_status_string(st));
        } else {
            printf("f1486:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1487(x, k, &y);
        if (st != MLC_OK) {
            printf("f1487: %s\n", mlc_status_string(st));
        } else {
            printf("f1487:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1488(x, k, &y);
        if (st != MLC_OK) {
            printf("f1488: %s\n", mlc_status_string(st));
        } else {
            printf("f1488:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1489(x, k, &y);
        if (st != MLC_OK) {
            printf("f1489: %s\n", mlc_status_string(st));
        } else {
            printf("f1489:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1490: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1491(x, k, &y);
        if (st != MLC_OK) {
            printf("f1491: %s\n", mlc_status_string(st));
        } else {
            printf("f1491:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1492(x, k, &y);
        if (st != MLC_OK) {
            printf("f1492: %s\n", mlc_status_string(st));
        } else {
            printf("f1492:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1493(x, k, &y);
        if (st != MLC_OK) {
            printf("f1493: %s\n", mlc_status_string(st));
        } else {
            printf("f1493:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1494(x, k, &y);
        if (st != MLC_OK) {
            printf("f1494: %s\n", mlc_status_string(st));
        } else {
            printf("f1494:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1495(x, k, &y);
        if (st != MLC_OK) {
            printf("f1495: %s\n", mlc_status_string(st));
        } else {
            printf("f1495:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1496(x, k, &y);
        if (st != MLC_OK) {
            printf("f1496: %s\n", mlc_status_string(st));
        } else {
            printf("f1496:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1497(x, k, &y);
        if (st != MLC_OK) {
            printf("f1497: %s\n", mlc_status_string(st));
        } else {
            printf("f1497:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1498: skipped (no shape)\n");
    printf("f1499: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1500(x, k, &y);
        if (st != MLC_OK) {
            printf("f1500: %s\n", mlc_status_string(st));
        } else {
            printf("f1500:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1501: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1502(x, k, &y);
        if (st != MLC_OK) {
            printf("f1502: %s\n", mlc_status_string(st));
        } else {
            printf("f1502:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1503(x, k, &y);
        if (st != MLC_OK) {
            printf("f1503: %s\n", mlc_status_string(st));
        } else {
            printf("f1503:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1504(x, k, &y);
        if (st != MLC_OK) {
            printf("f1504: %s\n", mlc_status_string(st));
        } else {
            printf("f1504:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1505: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1506(x, k, &y);
        if (st != MLC_OK) {
            printf("f1506: %s\n", mlc_status_string(st));
        } else {
            printf("f1506:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1507(x, k, &y);
        if (st != MLC_OK) {
            printf("f1507: %s\n", mlc_status_string(st));
        } else {
            printf("f1507:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1508(x, k, &y);
        if (st != MLC_OK) {
            printf("f1508: %s\n", mlc_status_string(st));
        } else {
            printf("f1508:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1509(x, k, &y);
        if (st != MLC_OK) {
            printf("f1509: %s\n", mlc_status_string(st));
        } else {
            printf("f1509:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1510(x, k, &y);
        if (st != MLC_OK) {
            printf("f1510: %s\n", mlc_status_string(st));
        } else {
            printf("f1510:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1511(x, k, &y);
        if (st != MLC_OK) {
            printf("f1511: %s\n", mlc_status_string(st));
        } else {
            printf("f1511:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1512(x, k, &y);
        if (st != MLC_OK) {
            printf("f1512: %s\n", mlc_status_string(st));
        } else {
            printf("f1512:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1513(x, k, &y);
        if (st != MLC_OK) {
            printf("f1513: %s\n", mlc_status_string(st));
        } else {
            printf("f1513:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1514(x, k, &y);
        if (st != MLC_OK) {
            printf("f1514: %s\n", mlc_status_string(st));
        } else {
            printf("f1514:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1515(x, k, &y);
        if (st != MLC_OK) {
            printf("f1515: %s\n", mlc_status_string(st));
        } else {
            printf("f1515:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1516(x, k, &y);
        if (st != MLC_OK) {
            printf("f1516: %s\n", mlc_status_string(st));
        } else {
            printf("f1516:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1517(x, k, &y);
        if (st != MLC_OK) {
            printf("f1517: %s\n", mlc_status_string(st));
        } else {
            printf("f1517:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1518: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1519(x, k, &y);
        if (st != MLC_OK) {
            printf("f1519: %s\n", mlc_status_string(st));
        } else {
            printf("f1519:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1520(x, k, &y);
        if (st != MLC_OK) {
            printf("f1520: %s\n", mlc_status_string(st));
        } else {
            printf("f1520:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1521: skipped (no shape)\n");
    printf("f1522: skipped (no shape)\n");
    printf("f1523: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1524(x, k, &y);
        if (st != MLC_OK) {
            printf("f1524: %s\n", mlc_status_string(st));
        } else {
            printf("f1524:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1525(x, k, &y);
        if (st != MLC_OK) {
            printf("f1525: %s\n", mlc_status_string(st));
        } else {
            printf("f1525:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1526(x, k, &y);
        if (st != MLC_OK) {
            printf("f1526: %s\n", mlc_status_string(st));
        } else {
            printf("f1526:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1527(x, k, &y);
        if (st != MLC_OK) {
            printf("f1527: %s\n", mlc_status_string(st));
        } else {
            printf("f1527:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1528: skipped (no shape)\n");
    printf("f1529: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1530(x, k, &y);
        if (st != MLC_OK) {
            printf("f1530: %s\n", mlc_status_string(st));
        } else {
            printf("f1530:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1531(x, k, &y);
        if (st != MLC_OK) {
            printf("f1531: %s\n", mlc_status_string(st));
        } else {
            printf("f1531:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1532(x, k, &y);
        if (st != MLC_OK) {
            printf("f1532: %s\n", mlc_status_string(st));
        } else {
            printf("f1532:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1533(x, k, &y);
        if (st != MLC_OK) {
            printf("f1533: %s\n", mlc_status_string(st));
        } else {
            printf("f1533:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1536(x, k, &y);
        if (st != MLC_OK) {
            printf("f1536: %s\n", mlc_status_string(st));
        } else {
            printf("f1536:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1537(x, k, &y);
        if (st != MLC_OK) {
            printf("f1537: %s\n", mlc_status_string(st));
        } else {
            printf("f1537:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1538(x, k, &y);
        if (st != MLC_OK) {
            printf("f1538: %s\n", mlc_status_string(st));
        } else {
            printf("f1538:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1539(x, k, &y);
        if (st != MLC_OK) {
            printf("f1539: %s\n", mlc_status_string(st));
        } else {
            printf("f1539:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1540(x, k, &y);
        if (st != MLC_OK) {
            printf("f1540: %s\n", mlc_status_string(st));
        } else {
            printf("f1540:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1541(x, k, &y);
        if (st != MLC_OK) {
            printf("f1541: %s\n", mlc_status_string(st));
        } else {
            printf("f1541:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1542(x, k, &y);
        if (st != MLC_OK) {
            printf("f1542: %s\n", mlc_status_string(st));
        } else {
            printf("f1542:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1543(x, k, &y);
        if (st != MLC_OK) {
            printf("f1543: %s\n", mlc_status_string(st));
        } else {
            printf("f1543:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1544(x, k, &y);
        if (st != MLC_OK) {
            printf("f1544: %s\n", mlc_status_string(st));
        } else {
            printf("f1544:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1545: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1546(x, k, &y);
        if (st != MLC_OK) {
            printf("f1546: %s\n", mlc_status_string(st));
        } else {
            printf("f1546:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1547(x, k, &y);
        if (st != MLC_OK) {
            printf("f1547: %s\n", mlc_status_string(st));
        } else {
            printf("f1547:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1548(x, k, &y);
        if (st != MLC_OK) {
            printf("f1548: %s\n", mlc_status_string(st));
        } else {
            printf("f1548:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1549(x, k, &y);
        if (st != MLC_OK) {
            printf("f1549: %s\n", mlc_status_string(st));
        } else {
            printf("f1549:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1550(x, k, &y);
        if (st != MLC_OK) {
            printf("f1550: %s\n", mlc_status_string(st));
        } else {
            printf("f1550:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1551(x, k, &y);
        if (st != MLC_OK) {
            printf("f1551: %s\n", mlc_status_string(st));
        } else {
            printf("f1551:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1552(x, k, &y);
        if (st != MLC_OK) {
            printf("f1552: %s\n", mlc_status_string(st));
        } else {
            printf("f1552:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1553(x, k, &y);
        if (st != MLC_OK) {
            printf("f1553: %s\n", mlc_status_string(st));
        } else {
            printf("f1553:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1554: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1555(x, k, &y);
        if (st != MLC_OK) {
            printf("f1555: %s\n", mlc_status_string(st));
        } else {
            printf("f1555:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1556(x, k, &y);
        if (st != MLC_OK) {
            printf("f1556: %s\n", mlc_status_string(st));
        } else {
            printf("f1556:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1557(x, k, &y);
        if (st != MLC_OK) {
            printf("f1557: %s\n", mlc_status_string(st));
        } else {
            printf("f1557:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1558(x, k, &y);
        if (st != MLC_OK) {
            printf("f1558: %s\n", mlc_status_string(st));
        } else {
            printf("f1558:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1559(x, k, &y);
        if (st != MLC_OK) {
            printf("f1559: %s\n", mlc_status_string(st));
        } else {
            printf("f1559:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1560(x, k, &y);
        if (st != MLC_OK) {
            printf("f1560: %s\n", mlc_status_string(st));
        } else {
            printf("f1560:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1561(x, k, &y);
        if (st != MLC_OK) {
            printf("f1561: %s\n", mlc_status_string(st));
        } else {
            printf("f1561:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1562: skipped (no shape)\n");
    printf("f1563: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1564(x, k, &y);
        if (st != MLC_OK) {
            printf("f1564: %s\n", mlc_status_string(st));
        } else {
            printf("f1564:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1565: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1566(x, k, &y);
        if (st != MLC_OK) {
            printf("f1566: %s\n", mlc_status_string(st));
        } else {
            printf("f1566:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1567(x, k, &y);
        if (st != MLC_OK) {
            printf("f1567: %s\n", mlc_status_string(st));
        } else {
            printf("f1567:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1568(x, k, &y);
        if (st != MLC_OK) {
            printf("f1568: %s\n", mlc_status_string(st));
        } else {
            printf("f1568:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1569: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1570(x, k, &y);
        if (st != MLC_OK) {
            printf("f1570: %s\n", mlc_status_string(st));
        } else {
            printf("f1570:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1571(x, k, &y);
        if (st != MLC_OK) {
            printf("f1571: %s\n", mlc_status_string(st));
        } else {
            printf("f1571:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1572(x, k, &y);
        if (st != MLC_OK) {
            printf("f1572: %s\n", mlc_status_string(st));
        } else {
            printf("f1572:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1573(x, k, &y);
        if (st != MLC_OK) {
            printf("f1573: %s\n", mlc_status_string(st));
        } else {
            printf("f1573:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1574(x, k, &y);
        if (st != MLC_OK) {
            printf("f1574: %s\n", mlc_status_string(st));
        } else {
            printf("f1574:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1575(x, k, &y);
        if (st != MLC_OK) {
            printf("f1575: %s\n", mlc_status_string(st));
        } else {
            printf("f1575:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1576(x, k, &y);
        if (st != MLC_OK) {
            printf("f1576: %s\n", mlc_status_string(st));
        } else {
            printf("f1576:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1577(x, k, &y);
        if (st != MLC_OK) {
            printf("f1577: %s\n", mlc_status_string(st));
        } else {
            printf("f1577:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1578(x, k, &y);
        if (st != MLC_OK) {
            printf("f1578: %s\n", mlc_status_string(st));
        } else {
            printf("f1578:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1579(x, k, &y);
        if (st != MLC_OK) {
            printf("f1579: %s\n", mlc_status_string(st));
        } else {
            printf("f1579:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1580(x, k, &y);
        if (st != MLC_OK) {
            printf("f1580: %s\n", mlc_status_string(st));
        } else {
            printf("f1580:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1581(x, k, &y);
        if (st != MLC_OK) {
            printf("f1581: %s\n", mlc_status_string(st));
        } else {
            printf("f1581:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1582: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1583(x, k, &y);
        if (st != MLC_OK) {
            printf("f1583: %s\n", mlc_status_string(st));
        } else {
            printf("f1583:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1584(x, k, &y);
        if (st != MLC_OK) {
            printf("f1584: %s\n", mlc_status_string(st));
        } else {
            printf("f1584:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1585: skipped (no shape)\n");
    printf("f1586: skipped (no shape)\n");
    printf("f1587: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1588(x, k, &y);
        if (st != MLC_OK) {
            printf("f1588: %s\n", mlc_status_string(st));
        } else {
            printf("f1588:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1589(x, k, &y);
        if (st != MLC_OK) {
            printf("f1589: %s\n", mlc_status_string(st));
        } else {
            printf("f1589:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1590(x, k, &y);
        if (st != MLC_OK) {
            printf("f1590: %s\n", mlc_status_string(st));
        } else {
            printf("f1590:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1591(x, k, &y);
        if (st != MLC_OK) {
            printf("f1591: %s\n", mlc_status_string(st));
        } else {
            printf("f1591:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1592: skipped (no shape)\n");
    printf("f1593: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1594(x, k, &y);
        if (st != MLC_OK) {
            printf("f1594: %s\n", mlc_status_string(st));
        } else {
            printf("f1594:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1595(x, k, &y);
        if (st != MLC_OK) {
            printf("f1595: %s\n", mlc_status_string(st));
        } else {
            printf("f1595:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1596(x, k, &y);
        if (st != MLC_OK) {
            printf("f1596: %s\n", mlc_status_string(st));
        } else {
            printf("f1596:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1597(x, k, &y);
        if (st != MLC_OK) {
            printf("f1597: %s\n", mlc_status_string(st));
        } else {
            printf("f1597:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1600(x, k, &y);
        if (st != MLC_OK) {
            printf("f1600: %s\n", mlc_status_string(st));
        } else {
            printf("f1600:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1601(x, k, &y);
        if (st != MLC_OK) {
            printf("f1601: %s\n", mlc_status_string(st));
        } else {
            printf("f1601:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1602(x, k, &y);
        if (st != MLC_OK) {
            printf("f1602: %s\n", mlc_status_string(st));
        } else {
            printf("f1602:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1603(x, k, &y);
        if (st != MLC_OK) {
            printf("f1603: %s\n", mlc_status_string(st));
        } else {
            printf("f1603:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1604(x, k, &y);
        if (st != MLC_OK) {
            printf("f1604: %s\n", mlc_status_string(st));
        } else {
            printf("f1604:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1605(x, k, &y);
        if (st != MLC_OK) {
            printf("f1605: %s\n", mlc_status_string(st));
        } else {
            printf("f1605:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1606(x, k, &y);
        if (st != MLC_OK) {
            printf("f1606: %s\n", mlc_status_string(st));
        } else {
            printf("f1606:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1607(x, k, &y);
        if (st != MLC_OK) {
            printf("f1607: %s\n", mlc_status_string(st));
        } else {
            printf("f1607:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1608(x, k, &y);
        if (st != MLC_OK) {
            printf("f1608: %s\n", mlc_status_string(st));
        } else {
            printf("f1608:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1609: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1610(x, k, &y);
        if (st != MLC_OK) {
            printf("f1610: %s\n", mlc_status_string(st));
        } else {
            printf("f1610:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1611(x, k, &y);
        if (st != MLC_OK) {
            printf("f1611: %s\n", mlc_status_string(st));
        } else {
            printf("f1611:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1612(x, k, &y);
        if (st != MLC_OK) {
            printf("f1612: %s\n", mlc_status_string(st));
        } else {
            printf("f1612:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1613(x, k, &y);
        if (st != MLC_OK) {
            printf("f1613: %s\n", mlc_status_string(st));
        } else {
            printf("f1613:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1614(x, k, &y);
        if (st != MLC_OK) {
            printf("f1614: %s\n", mlc_status_string(st));
        } else {
            printf("f1614:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1615(x, k, &y);
        if (st != MLC_OK) {
            printf("f1615: %s\n", mlc_status_string(st));
        } else {
            printf("f1615:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1616(x, k, &y);
        if (st != MLC_OK) {
            printf("f1616: %s\n", mlc_status_string(st));
        } else {
            printf("f1616:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1617(x, k, &y);
        if (st != MLC_OK) {
            printf("f1617: %s\n", mlc_status_string(st));
        } else {
            printf("f1617:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1618: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1619(x, k, &y);
        if (st != MLC_OK) {
            printf("f1619: %s\n", mlc_status_string(st));
        } else {
            printf("f1619:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1620(x, k, &y);
        if (st != MLC_OK) {
            printf("f1620: %s\n", mlc_status_string(st));
        } else {
            printf("f1620:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1621(x, k, &y);
        if (st != MLC_OK) {
            printf("f1621: %s\n", mlc_status_string(st));
        } else {
            printf("f1621:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1622(x, k, &y);
        if (st != MLC_OK) {
            printf("f1622: %s\n", mlc_status_string(st));
        } else {
            printf("f1622:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1623(x, k, &y);
        if (st != MLC_OK) {
            printf("f1623: %s\n", mlc_status_string(st));
        } else {
            printf("f1623:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1624(x, k, &y);
        if (st != MLC_OK) {
            printf("f1624: %s\n", mlc_status_string(st));
        } else {
            printf("f1624:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1625(x, k, &y);
        if (st != MLC_OK) {
            printf("f1625: %s\n", mlc_status_string(st));
        } else {
            printf("f1625:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1626: skipped (no shape)\n");
    printf("f1627: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1628(x, k, &y);
        if (st != MLC_OK) {
            printf("f1628: %s\n", mlc_status_string(st));
        } else {
            printf("f1628:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1629: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1630(x, k, &y);
        if (st != MLC_OK) {
            printf("f1630: %s\n", mlc_status_string(st));
        } else {
            printf("f1630:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1631(x, k, &y);
        if (st != MLC_OK) {
            printf("f1631: %s\n", mlc_status_string(st));
        } else {
            printf("f1631:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1632(x, k, &y);
        if (st != MLC_OK) {
            printf("f1632: %s\n", mlc_status_string(st));
        } else {
            printf("f1632:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1633: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1634(x, k, &y);
        if (st != MLC_OK) {
            printf("f1634: %s\n", mlc_status_string(st));
        } else {
            printf("f1634:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1635(x, k, &y);
        if (st != MLC_OK) {
            printf("f1635: %s\n", mlc_status_string(st));
        } else {
            printf("f1635:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1636(x, k, &y);
        if (st != MLC_OK) {
            printf("f1636: %s\n", mlc_status_string(st));
        } else {
            printf("f1636:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1637(x, k, &y);
        if (st != MLC_OK) {
            printf("f1637: %s\n", mlc_status_string(st));
        } else {
            printf("f1637:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1638(x, k, &y);
        if (st != MLC_OK) {
            printf("f1638: %s\n", mlc_status_string(st));
        } else {
            printf("f1638:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1639(x, k, &y);
        if (st != MLC_OK) {
            printf("f1639: %s\n", mlc_status_string(st));
        } else {
            printf("f1639:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1640(x, k, &y);
        if (st != MLC_OK) {
            printf("f1640: %s\n", mlc_status_string(st));
        } else {
            printf("f1640:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1641(x, k, &y);
        if (st != MLC_OK) {
            printf("f1641: %s\n", mlc_status_string(st));
        } else {
            printf("f1641:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1642(x, k, &y);
        if (st != MLC_OK) {
            printf("f1642: %s\n", mlc_status_string(st));
        } else {
            printf("f1642:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1643(x, k, &y);
        if (st != MLC_OK) {
            printf("f1643: %s\n", mlc_status_string(st));
        } else {
            printf("f1643:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1644(x, k, &y);
        if (st != MLC_OK) {
            printf("f1644: %s\n", mlc_status_string(st));
        } else {
            printf("f1644:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1645(x, k, &y);
        if (st != MLC_OK) {
            printf("f1645: %s\n", mlc_status_string(st));
        } else {
            printf("f1645:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1646: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1647(x, k, &y);
        if (st != MLC_OK) {
            printf("f1647: %s\n", mlc_status_string(st));
        } else {
            printf("f1647:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f1648(x, k, &y);
        if (st != MLC_OK) {
            printf("f1648: %s\n", mlc_status_string(st));
        } else {
            printf("f1648:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f1649: skipped (no shape)\n");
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

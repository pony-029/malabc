/* 由 m2c 生成的演示入口。
   输入优先级：夹具文件（按参数名）> 默认 a[i]=i+1 / 2。 */
#include "b00045.h"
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
        mlc_status st = m2c_f18580(x, k, &y);
        if (st != MLC_OK) {
            printf("f18580: %s\n", mlc_status_string(st));
        } else {
            printf("f18580:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18581(x, k, &y);
        if (st != MLC_OK) {
            printf("f18581: %s\n", mlc_status_string(st));
        } else {
            printf("f18581:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18582(x, k, &y);
        if (st != MLC_OK) {
            printf("f18582: %s\n", mlc_status_string(st));
        } else {
            printf("f18582:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18583(x, k, &y);
        if (st != MLC_OK) {
            printf("f18583: %s\n", mlc_status_string(st));
        } else {
            printf("f18583:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18584(x, k, &y);
        if (st != MLC_OK) {
            printf("f18584: %s\n", mlc_status_string(st));
        } else {
            printf("f18584:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18585(x, k, &y);
        if (st != MLC_OK) {
            printf("f18585: %s\n", mlc_status_string(st));
        } else {
            printf("f18585:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18586: skipped (no shape)\n");
    printf("f18587: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18588(x, k, &y);
        if (st != MLC_OK) {
            printf("f18588: %s\n", mlc_status_string(st));
        } else {
            printf("f18588:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18589: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18590(x, k, &y);
        if (st != MLC_OK) {
            printf("f18590: %s\n", mlc_status_string(st));
        } else {
            printf("f18590:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18591(x, k, &y);
        if (st != MLC_OK) {
            printf("f18591: %s\n", mlc_status_string(st));
        } else {
            printf("f18591:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18592(x, k, &y);
        if (st != MLC_OK) {
            printf("f18592: %s\n", mlc_status_string(st));
        } else {
            printf("f18592:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18593: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18594(x, k, &y);
        if (st != MLC_OK) {
            printf("f18594: %s\n", mlc_status_string(st));
        } else {
            printf("f18594:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18595(x, k, &y);
        if (st != MLC_OK) {
            printf("f18595: %s\n", mlc_status_string(st));
        } else {
            printf("f18595:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18596(x, k, &y);
        if (st != MLC_OK) {
            printf("f18596: %s\n", mlc_status_string(st));
        } else {
            printf("f18596:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18597(x, k, &y);
        if (st != MLC_OK) {
            printf("f18597: %s\n", mlc_status_string(st));
        } else {
            printf("f18597:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18598(x, k, &y);
        if (st != MLC_OK) {
            printf("f18598: %s\n", mlc_status_string(st));
        } else {
            printf("f18598:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18599(x, k, &y);
        if (st != MLC_OK) {
            printf("f18599: %s\n", mlc_status_string(st));
        } else {
            printf("f18599:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18600(x, k, &y);
        if (st != MLC_OK) {
            printf("f18600: %s\n", mlc_status_string(st));
        } else {
            printf("f18600:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18601(x, k, &y);
        if (st != MLC_OK) {
            printf("f18601: %s\n", mlc_status_string(st));
        } else {
            printf("f18601:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18602(x, k, &y);
        if (st != MLC_OK) {
            printf("f18602: %s\n", mlc_status_string(st));
        } else {
            printf("f18602:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18603(x, k, &y);
        if (st != MLC_OK) {
            printf("f18603: %s\n", mlc_status_string(st));
        } else {
            printf("f18603:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18604(x, k, &y);
        if (st != MLC_OK) {
            printf("f18604: %s\n", mlc_status_string(st));
        } else {
            printf("f18604:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18605(x, k, &y);
        if (st != MLC_OK) {
            printf("f18605: %s\n", mlc_status_string(st));
        } else {
            printf("f18605:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18606: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18607(x, k, &y);
        if (st != MLC_OK) {
            printf("f18607: %s\n", mlc_status_string(st));
        } else {
            printf("f18607:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18608(x, k, &y);
        if (st != MLC_OK) {
            printf("f18608: %s\n", mlc_status_string(st));
        } else {
            printf("f18608:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18609: skipped (no shape)\n");
    printf("f18610: skipped (no shape)\n");
    printf("f18611: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18612(x, k, &y);
        if (st != MLC_OK) {
            printf("f18612: %s\n", mlc_status_string(st));
        } else {
            printf("f18612:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18613(x, k, &y);
        if (st != MLC_OK) {
            printf("f18613: %s\n", mlc_status_string(st));
        } else {
            printf("f18613:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18614(x, k, &y);
        if (st != MLC_OK) {
            printf("f18614: %s\n", mlc_status_string(st));
        } else {
            printf("f18614:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18615(x, k, &y);
        if (st != MLC_OK) {
            printf("f18615: %s\n", mlc_status_string(st));
        } else {
            printf("f18615:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18616: skipped (no shape)\n");
    printf("f18617: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18618(x, k, &y);
        if (st != MLC_OK) {
            printf("f18618: %s\n", mlc_status_string(st));
        } else {
            printf("f18618:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18619(x, k, &y);
        if (st != MLC_OK) {
            printf("f18619: %s\n", mlc_status_string(st));
        } else {
            printf("f18619:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18620(x, k, &y);
        if (st != MLC_OK) {
            printf("f18620: %s\n", mlc_status_string(st));
        } else {
            printf("f18620:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18621(x, k, &y);
        if (st != MLC_OK) {
            printf("f18621: %s\n", mlc_status_string(st));
        } else {
            printf("f18621:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18624(x, k, &y);
        if (st != MLC_OK) {
            printf("f18624: %s\n", mlc_status_string(st));
        } else {
            printf("f18624:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18625(x, k, &y);
        if (st != MLC_OK) {
            printf("f18625: %s\n", mlc_status_string(st));
        } else {
            printf("f18625:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18626(x, k, &y);
        if (st != MLC_OK) {
            printf("f18626: %s\n", mlc_status_string(st));
        } else {
            printf("f18626:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18627(x, k, &y);
        if (st != MLC_OK) {
            printf("f18627: %s\n", mlc_status_string(st));
        } else {
            printf("f18627:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18628(x, k, &y);
        if (st != MLC_OK) {
            printf("f18628: %s\n", mlc_status_string(st));
        } else {
            printf("f18628:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18629(x, k, &y);
        if (st != MLC_OK) {
            printf("f18629: %s\n", mlc_status_string(st));
        } else {
            printf("f18629:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18630(x, k, &y);
        if (st != MLC_OK) {
            printf("f18630: %s\n", mlc_status_string(st));
        } else {
            printf("f18630:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18631(x, k, &y);
        if (st != MLC_OK) {
            printf("f18631: %s\n", mlc_status_string(st));
        } else {
            printf("f18631:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18632(x, k, &y);
        if (st != MLC_OK) {
            printf("f18632: %s\n", mlc_status_string(st));
        } else {
            printf("f18632:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18633: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18634(x, k, &y);
        if (st != MLC_OK) {
            printf("f18634: %s\n", mlc_status_string(st));
        } else {
            printf("f18634:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18635(x, k, &y);
        if (st != MLC_OK) {
            printf("f18635: %s\n", mlc_status_string(st));
        } else {
            printf("f18635:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18636(x, k, &y);
        if (st != MLC_OK) {
            printf("f18636: %s\n", mlc_status_string(st));
        } else {
            printf("f18636:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18637(x, k, &y);
        if (st != MLC_OK) {
            printf("f18637: %s\n", mlc_status_string(st));
        } else {
            printf("f18637:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18638(x, k, &y);
        if (st != MLC_OK) {
            printf("f18638: %s\n", mlc_status_string(st));
        } else {
            printf("f18638:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18639(x, k, &y);
        if (st != MLC_OK) {
            printf("f18639: %s\n", mlc_status_string(st));
        } else {
            printf("f18639:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18640(x, k, &y);
        if (st != MLC_OK) {
            printf("f18640: %s\n", mlc_status_string(st));
        } else {
            printf("f18640:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18641(x, k, &y);
        if (st != MLC_OK) {
            printf("f18641: %s\n", mlc_status_string(st));
        } else {
            printf("f18641:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18642: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18643(x, k, &y);
        if (st != MLC_OK) {
            printf("f18643: %s\n", mlc_status_string(st));
        } else {
            printf("f18643:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18644(x, k, &y);
        if (st != MLC_OK) {
            printf("f18644: %s\n", mlc_status_string(st));
        } else {
            printf("f18644:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18645(x, k, &y);
        if (st != MLC_OK) {
            printf("f18645: %s\n", mlc_status_string(st));
        } else {
            printf("f18645:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18646(x, k, &y);
        if (st != MLC_OK) {
            printf("f18646: %s\n", mlc_status_string(st));
        } else {
            printf("f18646:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18647(x, k, &y);
        if (st != MLC_OK) {
            printf("f18647: %s\n", mlc_status_string(st));
        } else {
            printf("f18647:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18648(x, k, &y);
        if (st != MLC_OK) {
            printf("f18648: %s\n", mlc_status_string(st));
        } else {
            printf("f18648:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18649(x, k, &y);
        if (st != MLC_OK) {
            printf("f18649: %s\n", mlc_status_string(st));
        } else {
            printf("f18649:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18650: skipped (no shape)\n");
    printf("f18651: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18652(x, k, &y);
        if (st != MLC_OK) {
            printf("f18652: %s\n", mlc_status_string(st));
        } else {
            printf("f18652:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18653: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18654(x, k, &y);
        if (st != MLC_OK) {
            printf("f18654: %s\n", mlc_status_string(st));
        } else {
            printf("f18654:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18655(x, k, &y);
        if (st != MLC_OK) {
            printf("f18655: %s\n", mlc_status_string(st));
        } else {
            printf("f18655:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18656(x, k, &y);
        if (st != MLC_OK) {
            printf("f18656: %s\n", mlc_status_string(st));
        } else {
            printf("f18656:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18657: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18658(x, k, &y);
        if (st != MLC_OK) {
            printf("f18658: %s\n", mlc_status_string(st));
        } else {
            printf("f18658:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18659(x, k, &y);
        if (st != MLC_OK) {
            printf("f18659: %s\n", mlc_status_string(st));
        } else {
            printf("f18659:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18660(x, k, &y);
        if (st != MLC_OK) {
            printf("f18660: %s\n", mlc_status_string(st));
        } else {
            printf("f18660:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18661(x, k, &y);
        if (st != MLC_OK) {
            printf("f18661: %s\n", mlc_status_string(st));
        } else {
            printf("f18661:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18662(x, k, &y);
        if (st != MLC_OK) {
            printf("f18662: %s\n", mlc_status_string(st));
        } else {
            printf("f18662:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18663(x, k, &y);
        if (st != MLC_OK) {
            printf("f18663: %s\n", mlc_status_string(st));
        } else {
            printf("f18663:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18664(x, k, &y);
        if (st != MLC_OK) {
            printf("f18664: %s\n", mlc_status_string(st));
        } else {
            printf("f18664:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18665(x, k, &y);
        if (st != MLC_OK) {
            printf("f18665: %s\n", mlc_status_string(st));
        } else {
            printf("f18665:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18666(x, k, &y);
        if (st != MLC_OK) {
            printf("f18666: %s\n", mlc_status_string(st));
        } else {
            printf("f18666:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18667(x, k, &y);
        if (st != MLC_OK) {
            printf("f18667: %s\n", mlc_status_string(st));
        } else {
            printf("f18667:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18668(x, k, &y);
        if (st != MLC_OK) {
            printf("f18668: %s\n", mlc_status_string(st));
        } else {
            printf("f18668:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18669(x, k, &y);
        if (st != MLC_OK) {
            printf("f18669: %s\n", mlc_status_string(st));
        } else {
            printf("f18669:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18670: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18671(x, k, &y);
        if (st != MLC_OK) {
            printf("f18671: %s\n", mlc_status_string(st));
        } else {
            printf("f18671:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18672(x, k, &y);
        if (st != MLC_OK) {
            printf("f18672: %s\n", mlc_status_string(st));
        } else {
            printf("f18672:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18673: skipped (no shape)\n");
    printf("f18674: skipped (no shape)\n");
    printf("f18675: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18676(x, k, &y);
        if (st != MLC_OK) {
            printf("f18676: %s\n", mlc_status_string(st));
        } else {
            printf("f18676:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18677(x, k, &y);
        if (st != MLC_OK) {
            printf("f18677: %s\n", mlc_status_string(st));
        } else {
            printf("f18677:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18678(x, k, &y);
        if (st != MLC_OK) {
            printf("f18678: %s\n", mlc_status_string(st));
        } else {
            printf("f18678:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18679(x, k, &y);
        if (st != MLC_OK) {
            printf("f18679: %s\n", mlc_status_string(st));
        } else {
            printf("f18679:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18680: skipped (no shape)\n");
    printf("f18681: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18682(x, k, &y);
        if (st != MLC_OK) {
            printf("f18682: %s\n", mlc_status_string(st));
        } else {
            printf("f18682:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18683(x, k, &y);
        if (st != MLC_OK) {
            printf("f18683: %s\n", mlc_status_string(st));
        } else {
            printf("f18683:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18684(x, k, &y);
        if (st != MLC_OK) {
            printf("f18684: %s\n", mlc_status_string(st));
        } else {
            printf("f18684:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18685(x, k, &y);
        if (st != MLC_OK) {
            printf("f18685: %s\n", mlc_status_string(st));
        } else {
            printf("f18685:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18688(x, k, &y);
        if (st != MLC_OK) {
            printf("f18688: %s\n", mlc_status_string(st));
        } else {
            printf("f18688:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18689(x, k, &y);
        if (st != MLC_OK) {
            printf("f18689: %s\n", mlc_status_string(st));
        } else {
            printf("f18689:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18690(x, k, &y);
        if (st != MLC_OK) {
            printf("f18690: %s\n", mlc_status_string(st));
        } else {
            printf("f18690:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18691(x, k, &y);
        if (st != MLC_OK) {
            printf("f18691: %s\n", mlc_status_string(st));
        } else {
            printf("f18691:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18692(x, k, &y);
        if (st != MLC_OK) {
            printf("f18692: %s\n", mlc_status_string(st));
        } else {
            printf("f18692:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18693(x, k, &y);
        if (st != MLC_OK) {
            printf("f18693: %s\n", mlc_status_string(st));
        } else {
            printf("f18693:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18694(x, k, &y);
        if (st != MLC_OK) {
            printf("f18694: %s\n", mlc_status_string(st));
        } else {
            printf("f18694:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18695(x, k, &y);
        if (st != MLC_OK) {
            printf("f18695: %s\n", mlc_status_string(st));
        } else {
            printf("f18695:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18696(x, k, &y);
        if (st != MLC_OK) {
            printf("f18696: %s\n", mlc_status_string(st));
        } else {
            printf("f18696:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18697: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18698(x, k, &y);
        if (st != MLC_OK) {
            printf("f18698: %s\n", mlc_status_string(st));
        } else {
            printf("f18698:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18699(x, k, &y);
        if (st != MLC_OK) {
            printf("f18699: %s\n", mlc_status_string(st));
        } else {
            printf("f18699:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18700(x, k, &y);
        if (st != MLC_OK) {
            printf("f18700: %s\n", mlc_status_string(st));
        } else {
            printf("f18700:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18701(x, k, &y);
        if (st != MLC_OK) {
            printf("f18701: %s\n", mlc_status_string(st));
        } else {
            printf("f18701:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18702(x, k, &y);
        if (st != MLC_OK) {
            printf("f18702: %s\n", mlc_status_string(st));
        } else {
            printf("f18702:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18703(x, k, &y);
        if (st != MLC_OK) {
            printf("f18703: %s\n", mlc_status_string(st));
        } else {
            printf("f18703:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18704(x, k, &y);
        if (st != MLC_OK) {
            printf("f18704: %s\n", mlc_status_string(st));
        } else {
            printf("f18704:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18705(x, k, &y);
        if (st != MLC_OK) {
            printf("f18705: %s\n", mlc_status_string(st));
        } else {
            printf("f18705:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18706: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18707(x, k, &y);
        if (st != MLC_OK) {
            printf("f18707: %s\n", mlc_status_string(st));
        } else {
            printf("f18707:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18708(x, k, &y);
        if (st != MLC_OK) {
            printf("f18708: %s\n", mlc_status_string(st));
        } else {
            printf("f18708:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18709(x, k, &y);
        if (st != MLC_OK) {
            printf("f18709: %s\n", mlc_status_string(st));
        } else {
            printf("f18709:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18710(x, k, &y);
        if (st != MLC_OK) {
            printf("f18710: %s\n", mlc_status_string(st));
        } else {
            printf("f18710:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18711(x, k, &y);
        if (st != MLC_OK) {
            printf("f18711: %s\n", mlc_status_string(st));
        } else {
            printf("f18711:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18712(x, k, &y);
        if (st != MLC_OK) {
            printf("f18712: %s\n", mlc_status_string(st));
        } else {
            printf("f18712:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18713(x, k, &y);
        if (st != MLC_OK) {
            printf("f18713: %s\n", mlc_status_string(st));
        } else {
            printf("f18713:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18714: skipped (no shape)\n");
    printf("f18715: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18716(x, k, &y);
        if (st != MLC_OK) {
            printf("f18716: %s\n", mlc_status_string(st));
        } else {
            printf("f18716:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18717: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18718(x, k, &y);
        if (st != MLC_OK) {
            printf("f18718: %s\n", mlc_status_string(st));
        } else {
            printf("f18718:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18719(x, k, &y);
        if (st != MLC_OK) {
            printf("f18719: %s\n", mlc_status_string(st));
        } else {
            printf("f18719:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18720(x, k, &y);
        if (st != MLC_OK) {
            printf("f18720: %s\n", mlc_status_string(st));
        } else {
            printf("f18720:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18721: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18722(x, k, &y);
        if (st != MLC_OK) {
            printf("f18722: %s\n", mlc_status_string(st));
        } else {
            printf("f18722:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18723(x, k, &y);
        if (st != MLC_OK) {
            printf("f18723: %s\n", mlc_status_string(st));
        } else {
            printf("f18723:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18724(x, k, &y);
        if (st != MLC_OK) {
            printf("f18724: %s\n", mlc_status_string(st));
        } else {
            printf("f18724:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18725(x, k, &y);
        if (st != MLC_OK) {
            printf("f18725: %s\n", mlc_status_string(st));
        } else {
            printf("f18725:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18726(x, k, &y);
        if (st != MLC_OK) {
            printf("f18726: %s\n", mlc_status_string(st));
        } else {
            printf("f18726:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18727(x, k, &y);
        if (st != MLC_OK) {
            printf("f18727: %s\n", mlc_status_string(st));
        } else {
            printf("f18727:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18728(x, k, &y);
        if (st != MLC_OK) {
            printf("f18728: %s\n", mlc_status_string(st));
        } else {
            printf("f18728:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18729(x, k, &y);
        if (st != MLC_OK) {
            printf("f18729: %s\n", mlc_status_string(st));
        } else {
            printf("f18729:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18730(x, k, &y);
        if (st != MLC_OK) {
            printf("f18730: %s\n", mlc_status_string(st));
        } else {
            printf("f18730:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18731(x, k, &y);
        if (st != MLC_OK) {
            printf("f18731: %s\n", mlc_status_string(st));
        } else {
            printf("f18731:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18732(x, k, &y);
        if (st != MLC_OK) {
            printf("f18732: %s\n", mlc_status_string(st));
        } else {
            printf("f18732:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18733(x, k, &y);
        if (st != MLC_OK) {
            printf("f18733: %s\n", mlc_status_string(st));
        } else {
            printf("f18733:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18734: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18735(x, k, &y);
        if (st != MLC_OK) {
            printf("f18735: %s\n", mlc_status_string(st));
        } else {
            printf("f18735:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18736(x, k, &y);
        if (st != MLC_OK) {
            printf("f18736: %s\n", mlc_status_string(st));
        } else {
            printf("f18736:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18737: skipped (no shape)\n");
    printf("f18738: skipped (no shape)\n");
    printf("f18739: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18740(x, k, &y);
        if (st != MLC_OK) {
            printf("f18740: %s\n", mlc_status_string(st));
        } else {
            printf("f18740:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18741(x, k, &y);
        if (st != MLC_OK) {
            printf("f18741: %s\n", mlc_status_string(st));
        } else {
            printf("f18741:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18742(x, k, &y);
        if (st != MLC_OK) {
            printf("f18742: %s\n", mlc_status_string(st));
        } else {
            printf("f18742:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18743(x, k, &y);
        if (st != MLC_OK) {
            printf("f18743: %s\n", mlc_status_string(st));
        } else {
            printf("f18743:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18744: skipped (no shape)\n");
    printf("f18745: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18746(x, k, &y);
        if (st != MLC_OK) {
            printf("f18746: %s\n", mlc_status_string(st));
        } else {
            printf("f18746:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18747(x, k, &y);
        if (st != MLC_OK) {
            printf("f18747: %s\n", mlc_status_string(st));
        } else {
            printf("f18747:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18748(x, k, &y);
        if (st != MLC_OK) {
            printf("f18748: %s\n", mlc_status_string(st));
        } else {
            printf("f18748:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18749(x, k, &y);
        if (st != MLC_OK) {
            printf("f18749: %s\n", mlc_status_string(st));
        } else {
            printf("f18749:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18752(x, k, &y);
        if (st != MLC_OK) {
            printf("f18752: %s\n", mlc_status_string(st));
        } else {
            printf("f18752:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18753(x, k, &y);
        if (st != MLC_OK) {
            printf("f18753: %s\n", mlc_status_string(st));
        } else {
            printf("f18753:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18754(x, k, &y);
        if (st != MLC_OK) {
            printf("f18754: %s\n", mlc_status_string(st));
        } else {
            printf("f18754:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18755(x, k, &y);
        if (st != MLC_OK) {
            printf("f18755: %s\n", mlc_status_string(st));
        } else {
            printf("f18755:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18756(x, k, &y);
        if (st != MLC_OK) {
            printf("f18756: %s\n", mlc_status_string(st));
        } else {
            printf("f18756:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18757(x, k, &y);
        if (st != MLC_OK) {
            printf("f18757: %s\n", mlc_status_string(st));
        } else {
            printf("f18757:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18758(x, k, &y);
        if (st != MLC_OK) {
            printf("f18758: %s\n", mlc_status_string(st));
        } else {
            printf("f18758:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18759(x, k, &y);
        if (st != MLC_OK) {
            printf("f18759: %s\n", mlc_status_string(st));
        } else {
            printf("f18759:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18760(x, k, &y);
        if (st != MLC_OK) {
            printf("f18760: %s\n", mlc_status_string(st));
        } else {
            printf("f18760:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18761: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18762(x, k, &y);
        if (st != MLC_OK) {
            printf("f18762: %s\n", mlc_status_string(st));
        } else {
            printf("f18762:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18763(x, k, &y);
        if (st != MLC_OK) {
            printf("f18763: %s\n", mlc_status_string(st));
        } else {
            printf("f18763:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18764(x, k, &y);
        if (st != MLC_OK) {
            printf("f18764: %s\n", mlc_status_string(st));
        } else {
            printf("f18764:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18765(x, k, &y);
        if (st != MLC_OK) {
            printf("f18765: %s\n", mlc_status_string(st));
        } else {
            printf("f18765:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18766(x, k, &y);
        if (st != MLC_OK) {
            printf("f18766: %s\n", mlc_status_string(st));
        } else {
            printf("f18766:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18767(x, k, &y);
        if (st != MLC_OK) {
            printf("f18767: %s\n", mlc_status_string(st));
        } else {
            printf("f18767:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18768(x, k, &y);
        if (st != MLC_OK) {
            printf("f18768: %s\n", mlc_status_string(st));
        } else {
            printf("f18768:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18769(x, k, &y);
        if (st != MLC_OK) {
            printf("f18769: %s\n", mlc_status_string(st));
        } else {
            printf("f18769:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18770: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18771(x, k, &y);
        if (st != MLC_OK) {
            printf("f18771: %s\n", mlc_status_string(st));
        } else {
            printf("f18771:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18772(x, k, &y);
        if (st != MLC_OK) {
            printf("f18772: %s\n", mlc_status_string(st));
        } else {
            printf("f18772:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18773(x, k, &y);
        if (st != MLC_OK) {
            printf("f18773: %s\n", mlc_status_string(st));
        } else {
            printf("f18773:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18774(x, k, &y);
        if (st != MLC_OK) {
            printf("f18774: %s\n", mlc_status_string(st));
        } else {
            printf("f18774:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18775(x, k, &y);
        if (st != MLC_OK) {
            printf("f18775: %s\n", mlc_status_string(st));
        } else {
            printf("f18775:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18776(x, k, &y);
        if (st != MLC_OK) {
            printf("f18776: %s\n", mlc_status_string(st));
        } else {
            printf("f18776:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18777(x, k, &y);
        if (st != MLC_OK) {
            printf("f18777: %s\n", mlc_status_string(st));
        } else {
            printf("f18777:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18778: skipped (no shape)\n");
    printf("f18779: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18780(x, k, &y);
        if (st != MLC_OK) {
            printf("f18780: %s\n", mlc_status_string(st));
        } else {
            printf("f18780:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18781: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18782(x, k, &y);
        if (st != MLC_OK) {
            printf("f18782: %s\n", mlc_status_string(st));
        } else {
            printf("f18782:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18783(x, k, &y);
        if (st != MLC_OK) {
            printf("f18783: %s\n", mlc_status_string(st));
        } else {
            printf("f18783:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18784(x, k, &y);
        if (st != MLC_OK) {
            printf("f18784: %s\n", mlc_status_string(st));
        } else {
            printf("f18784:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18785: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18786(x, k, &y);
        if (st != MLC_OK) {
            printf("f18786: %s\n", mlc_status_string(st));
        } else {
            printf("f18786:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18787(x, k, &y);
        if (st != MLC_OK) {
            printf("f18787: %s\n", mlc_status_string(st));
        } else {
            printf("f18787:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18788(x, k, &y);
        if (st != MLC_OK) {
            printf("f18788: %s\n", mlc_status_string(st));
        } else {
            printf("f18788:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18789(x, k, &y);
        if (st != MLC_OK) {
            printf("f18789: %s\n", mlc_status_string(st));
        } else {
            printf("f18789:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18790(x, k, &y);
        if (st != MLC_OK) {
            printf("f18790: %s\n", mlc_status_string(st));
        } else {
            printf("f18790:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18791(x, k, &y);
        if (st != MLC_OK) {
            printf("f18791: %s\n", mlc_status_string(st));
        } else {
            printf("f18791:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18792(x, k, &y);
        if (st != MLC_OK) {
            printf("f18792: %s\n", mlc_status_string(st));
        } else {
            printf("f18792:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18793(x, k, &y);
        if (st != MLC_OK) {
            printf("f18793: %s\n", mlc_status_string(st));
        } else {
            printf("f18793:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18794(x, k, &y);
        if (st != MLC_OK) {
            printf("f18794: %s\n", mlc_status_string(st));
        } else {
            printf("f18794:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18795(x, k, &y);
        if (st != MLC_OK) {
            printf("f18795: %s\n", mlc_status_string(st));
        } else {
            printf("f18795:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18796(x, k, &y);
        if (st != MLC_OK) {
            printf("f18796: %s\n", mlc_status_string(st));
        } else {
            printf("f18796:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18797(x, k, &y);
        if (st != MLC_OK) {
            printf("f18797: %s\n", mlc_status_string(st));
        } else {
            printf("f18797:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18798: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18799(x, k, &y);
        if (st != MLC_OK) {
            printf("f18799: %s\n", mlc_status_string(st));
        } else {
            printf("f18799:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18800(x, k, &y);
        if (st != MLC_OK) {
            printf("f18800: %s\n", mlc_status_string(st));
        } else {
            printf("f18800:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18801: skipped (no shape)\n");
    printf("f18802: skipped (no shape)\n");
    printf("f18803: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18804(x, k, &y);
        if (st != MLC_OK) {
            printf("f18804: %s\n", mlc_status_string(st));
        } else {
            printf("f18804:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18805(x, k, &y);
        if (st != MLC_OK) {
            printf("f18805: %s\n", mlc_status_string(st));
        } else {
            printf("f18805:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18806(x, k, &y);
        if (st != MLC_OK) {
            printf("f18806: %s\n", mlc_status_string(st));
        } else {
            printf("f18806:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18807(x, k, &y);
        if (st != MLC_OK) {
            printf("f18807: %s\n", mlc_status_string(st));
        } else {
            printf("f18807:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18808: skipped (no shape)\n");
    printf("f18809: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18810(x, k, &y);
        if (st != MLC_OK) {
            printf("f18810: %s\n", mlc_status_string(st));
        } else {
            printf("f18810:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18811(x, k, &y);
        if (st != MLC_OK) {
            printf("f18811: %s\n", mlc_status_string(st));
        } else {
            printf("f18811:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18812(x, k, &y);
        if (st != MLC_OK) {
            printf("f18812: %s\n", mlc_status_string(st));
        } else {
            printf("f18812:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18813(x, k, &y);
        if (st != MLC_OK) {
            printf("f18813: %s\n", mlc_status_string(st));
        } else {
            printf("f18813:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18816(x, k, &y);
        if (st != MLC_OK) {
            printf("f18816: %s\n", mlc_status_string(st));
        } else {
            printf("f18816:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18817(x, k, &y);
        if (st != MLC_OK) {
            printf("f18817: %s\n", mlc_status_string(st));
        } else {
            printf("f18817:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18818(x, k, &y);
        if (st != MLC_OK) {
            printf("f18818: %s\n", mlc_status_string(st));
        } else {
            printf("f18818:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18819(x, k, &y);
        if (st != MLC_OK) {
            printf("f18819: %s\n", mlc_status_string(st));
        } else {
            printf("f18819:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18820(x, k, &y);
        if (st != MLC_OK) {
            printf("f18820: %s\n", mlc_status_string(st));
        } else {
            printf("f18820:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18821(x, k, &y);
        if (st != MLC_OK) {
            printf("f18821: %s\n", mlc_status_string(st));
        } else {
            printf("f18821:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18822(x, k, &y);
        if (st != MLC_OK) {
            printf("f18822: %s\n", mlc_status_string(st));
        } else {
            printf("f18822:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18823(x, k, &y);
        if (st != MLC_OK) {
            printf("f18823: %s\n", mlc_status_string(st));
        } else {
            printf("f18823:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18824(x, k, &y);
        if (st != MLC_OK) {
            printf("f18824: %s\n", mlc_status_string(st));
        } else {
            printf("f18824:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18825: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18826(x, k, &y);
        if (st != MLC_OK) {
            printf("f18826: %s\n", mlc_status_string(st));
        } else {
            printf("f18826:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18827(x, k, &y);
        if (st != MLC_OK) {
            printf("f18827: %s\n", mlc_status_string(st));
        } else {
            printf("f18827:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18828(x, k, &y);
        if (st != MLC_OK) {
            printf("f18828: %s\n", mlc_status_string(st));
        } else {
            printf("f18828:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18829(x, k, &y);
        if (st != MLC_OK) {
            printf("f18829: %s\n", mlc_status_string(st));
        } else {
            printf("f18829:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18830(x, k, &y);
        if (st != MLC_OK) {
            printf("f18830: %s\n", mlc_status_string(st));
        } else {
            printf("f18830:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18831(x, k, &y);
        if (st != MLC_OK) {
            printf("f18831: %s\n", mlc_status_string(st));
        } else {
            printf("f18831:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18832(x, k, &y);
        if (st != MLC_OK) {
            printf("f18832: %s\n", mlc_status_string(st));
        } else {
            printf("f18832:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18833(x, k, &y);
        if (st != MLC_OK) {
            printf("f18833: %s\n", mlc_status_string(st));
        } else {
            printf("f18833:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18834: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18835(x, k, &y);
        if (st != MLC_OK) {
            printf("f18835: %s\n", mlc_status_string(st));
        } else {
            printf("f18835:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18836(x, k, &y);
        if (st != MLC_OK) {
            printf("f18836: %s\n", mlc_status_string(st));
        } else {
            printf("f18836:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18837(x, k, &y);
        if (st != MLC_OK) {
            printf("f18837: %s\n", mlc_status_string(st));
        } else {
            printf("f18837:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18838(x, k, &y);
        if (st != MLC_OK) {
            printf("f18838: %s\n", mlc_status_string(st));
        } else {
            printf("f18838:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18839(x, k, &y);
        if (st != MLC_OK) {
            printf("f18839: %s\n", mlc_status_string(st));
        } else {
            printf("f18839:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18840(x, k, &y);
        if (st != MLC_OK) {
            printf("f18840: %s\n", mlc_status_string(st));
        } else {
            printf("f18840:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18841(x, k, &y);
        if (st != MLC_OK) {
            printf("f18841: %s\n", mlc_status_string(st));
        } else {
            printf("f18841:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18842: skipped (no shape)\n");
    printf("f18843: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18844(x, k, &y);
        if (st != MLC_OK) {
            printf("f18844: %s\n", mlc_status_string(st));
        } else {
            printf("f18844:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18845: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18846(x, k, &y);
        if (st != MLC_OK) {
            printf("f18846: %s\n", mlc_status_string(st));
        } else {
            printf("f18846:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18847(x, k, &y);
        if (st != MLC_OK) {
            printf("f18847: %s\n", mlc_status_string(st));
        } else {
            printf("f18847:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18848(x, k, &y);
        if (st != MLC_OK) {
            printf("f18848: %s\n", mlc_status_string(st));
        } else {
            printf("f18848:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18849: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18850(x, k, &y);
        if (st != MLC_OK) {
            printf("f18850: %s\n", mlc_status_string(st));
        } else {
            printf("f18850:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18851(x, k, &y);
        if (st != MLC_OK) {
            printf("f18851: %s\n", mlc_status_string(st));
        } else {
            printf("f18851:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18852(x, k, &y);
        if (st != MLC_OK) {
            printf("f18852: %s\n", mlc_status_string(st));
        } else {
            printf("f18852:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18853(x, k, &y);
        if (st != MLC_OK) {
            printf("f18853: %s\n", mlc_status_string(st));
        } else {
            printf("f18853:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18854(x, k, &y);
        if (st != MLC_OK) {
            printf("f18854: %s\n", mlc_status_string(st));
        } else {
            printf("f18854:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18855(x, k, &y);
        if (st != MLC_OK) {
            printf("f18855: %s\n", mlc_status_string(st));
        } else {
            printf("f18855:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18856(x, k, &y);
        if (st != MLC_OK) {
            printf("f18856: %s\n", mlc_status_string(st));
        } else {
            printf("f18856:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18857(x, k, &y);
        if (st != MLC_OK) {
            printf("f18857: %s\n", mlc_status_string(st));
        } else {
            printf("f18857:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18858(x, k, &y);
        if (st != MLC_OK) {
            printf("f18858: %s\n", mlc_status_string(st));
        } else {
            printf("f18858:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18859(x, k, &y);
        if (st != MLC_OK) {
            printf("f18859: %s\n", mlc_status_string(st));
        } else {
            printf("f18859:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18860(x, k, &y);
        if (st != MLC_OK) {
            printf("f18860: %s\n", mlc_status_string(st));
        } else {
            printf("f18860:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18861(x, k, &y);
        if (st != MLC_OK) {
            printf("f18861: %s\n", mlc_status_string(st));
        } else {
            printf("f18861:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18862: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18863(x, k, &y);
        if (st != MLC_OK) {
            printf("f18863: %s\n", mlc_status_string(st));
        } else {
            printf("f18863:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18864(x, k, &y);
        if (st != MLC_OK) {
            printf("f18864: %s\n", mlc_status_string(st));
        } else {
            printf("f18864:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18865: skipped (no shape)\n");
    printf("f18866: skipped (no shape)\n");
    printf("f18867: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18868(x, k, &y);
        if (st != MLC_OK) {
            printf("f18868: %s\n", mlc_status_string(st));
        } else {
            printf("f18868:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18869(x, k, &y);
        if (st != MLC_OK) {
            printf("f18869: %s\n", mlc_status_string(st));
        } else {
            printf("f18869:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18870(x, k, &y);
        if (st != MLC_OK) {
            printf("f18870: %s\n", mlc_status_string(st));
        } else {
            printf("f18870:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18871(x, k, &y);
        if (st != MLC_OK) {
            printf("f18871: %s\n", mlc_status_string(st));
        } else {
            printf("f18871:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18872: skipped (no shape)\n");
    printf("f18873: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18874(x, k, &y);
        if (st != MLC_OK) {
            printf("f18874: %s\n", mlc_status_string(st));
        } else {
            printf("f18874:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18875(x, k, &y);
        if (st != MLC_OK) {
            printf("f18875: %s\n", mlc_status_string(st));
        } else {
            printf("f18875:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18876(x, k, &y);
        if (st != MLC_OK) {
            printf("f18876: %s\n", mlc_status_string(st));
        } else {
            printf("f18876:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18877(x, k, &y);
        if (st != MLC_OK) {
            printf("f18877: %s\n", mlc_status_string(st));
        } else {
            printf("f18877:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18880(x, k, &y);
        if (st != MLC_OK) {
            printf("f18880: %s\n", mlc_status_string(st));
        } else {
            printf("f18880:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18881(x, k, &y);
        if (st != MLC_OK) {
            printf("f18881: %s\n", mlc_status_string(st));
        } else {
            printf("f18881:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18882(x, k, &y);
        if (st != MLC_OK) {
            printf("f18882: %s\n", mlc_status_string(st));
        } else {
            printf("f18882:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18883(x, k, &y);
        if (st != MLC_OK) {
            printf("f18883: %s\n", mlc_status_string(st));
        } else {
            printf("f18883:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18884(x, k, &y);
        if (st != MLC_OK) {
            printf("f18884: %s\n", mlc_status_string(st));
        } else {
            printf("f18884:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18885(x, k, &y);
        if (st != MLC_OK) {
            printf("f18885: %s\n", mlc_status_string(st));
        } else {
            printf("f18885:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18886(x, k, &y);
        if (st != MLC_OK) {
            printf("f18886: %s\n", mlc_status_string(st));
        } else {
            printf("f18886:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18887(x, k, &y);
        if (st != MLC_OK) {
            printf("f18887: %s\n", mlc_status_string(st));
        } else {
            printf("f18887:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18888(x, k, &y);
        if (st != MLC_OK) {
            printf("f18888: %s\n", mlc_status_string(st));
        } else {
            printf("f18888:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18889: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18890(x, k, &y);
        if (st != MLC_OK) {
            printf("f18890: %s\n", mlc_status_string(st));
        } else {
            printf("f18890:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18891(x, k, &y);
        if (st != MLC_OK) {
            printf("f18891: %s\n", mlc_status_string(st));
        } else {
            printf("f18891:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18892(x, k, &y);
        if (st != MLC_OK) {
            printf("f18892: %s\n", mlc_status_string(st));
        } else {
            printf("f18892:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18893(x, k, &y);
        if (st != MLC_OK) {
            printf("f18893: %s\n", mlc_status_string(st));
        } else {
            printf("f18893:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18894(x, k, &y);
        if (st != MLC_OK) {
            printf("f18894: %s\n", mlc_status_string(st));
        } else {
            printf("f18894:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18895(x, k, &y);
        if (st != MLC_OK) {
            printf("f18895: %s\n", mlc_status_string(st));
        } else {
            printf("f18895:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18896(x, k, &y);
        if (st != MLC_OK) {
            printf("f18896: %s\n", mlc_status_string(st));
        } else {
            printf("f18896:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18897(x, k, &y);
        if (st != MLC_OK) {
            printf("f18897: %s\n", mlc_status_string(st));
        } else {
            printf("f18897:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18898: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18899(x, k, &y);
        if (st != MLC_OK) {
            printf("f18899: %s\n", mlc_status_string(st));
        } else {
            printf("f18899:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18900(x, k, &y);
        if (st != MLC_OK) {
            printf("f18900: %s\n", mlc_status_string(st));
        } else {
            printf("f18900:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18901(x, k, &y);
        if (st != MLC_OK) {
            printf("f18901: %s\n", mlc_status_string(st));
        } else {
            printf("f18901:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18902(x, k, &y);
        if (st != MLC_OK) {
            printf("f18902: %s\n", mlc_status_string(st));
        } else {
            printf("f18902:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18903(x, k, &y);
        if (st != MLC_OK) {
            printf("f18903: %s\n", mlc_status_string(st));
        } else {
            printf("f18903:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18904(x, k, &y);
        if (st != MLC_OK) {
            printf("f18904: %s\n", mlc_status_string(st));
        } else {
            printf("f18904:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18905(x, k, &y);
        if (st != MLC_OK) {
            printf("f18905: %s\n", mlc_status_string(st));
        } else {
            printf("f18905:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18906: skipped (no shape)\n");
    printf("f18907: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18908(x, k, &y);
        if (st != MLC_OK) {
            printf("f18908: %s\n", mlc_status_string(st));
        } else {
            printf("f18908:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18909: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18910(x, k, &y);
        if (st != MLC_OK) {
            printf("f18910: %s\n", mlc_status_string(st));
        } else {
            printf("f18910:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18911(x, k, &y);
        if (st != MLC_OK) {
            printf("f18911: %s\n", mlc_status_string(st));
        } else {
            printf("f18911:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18912(x, k, &y);
        if (st != MLC_OK) {
            printf("f18912: %s\n", mlc_status_string(st));
        } else {
            printf("f18912:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18913: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18914(x, k, &y);
        if (st != MLC_OK) {
            printf("f18914: %s\n", mlc_status_string(st));
        } else {
            printf("f18914:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18915(x, k, &y);
        if (st != MLC_OK) {
            printf("f18915: %s\n", mlc_status_string(st));
        } else {
            printf("f18915:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18916(x, k, &y);
        if (st != MLC_OK) {
            printf("f18916: %s\n", mlc_status_string(st));
        } else {
            printf("f18916:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18917(x, k, &y);
        if (st != MLC_OK) {
            printf("f18917: %s\n", mlc_status_string(st));
        } else {
            printf("f18917:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18918(x, k, &y);
        if (st != MLC_OK) {
            printf("f18918: %s\n", mlc_status_string(st));
        } else {
            printf("f18918:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18919(x, k, &y);
        if (st != MLC_OK) {
            printf("f18919: %s\n", mlc_status_string(st));
        } else {
            printf("f18919:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18920(x, k, &y);
        if (st != MLC_OK) {
            printf("f18920: %s\n", mlc_status_string(st));
        } else {
            printf("f18920:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18921(x, k, &y);
        if (st != MLC_OK) {
            printf("f18921: %s\n", mlc_status_string(st));
        } else {
            printf("f18921:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18922(x, k, &y);
        if (st != MLC_OK) {
            printf("f18922: %s\n", mlc_status_string(st));
        } else {
            printf("f18922:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18923(x, k, &y);
        if (st != MLC_OK) {
            printf("f18923: %s\n", mlc_status_string(st));
        } else {
            printf("f18923:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18924(x, k, &y);
        if (st != MLC_OK) {
            printf("f18924: %s\n", mlc_status_string(st));
        } else {
            printf("f18924:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18925(x, k, &y);
        if (st != MLC_OK) {
            printf("f18925: %s\n", mlc_status_string(st));
        } else {
            printf("f18925:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18926: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18927(x, k, &y);
        if (st != MLC_OK) {
            printf("f18927: %s\n", mlc_status_string(st));
        } else {
            printf("f18927:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18928(x, k, &y);
        if (st != MLC_OK) {
            printf("f18928: %s\n", mlc_status_string(st));
        } else {
            printf("f18928:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18929: skipped (no shape)\n");
    printf("f18930: skipped (no shape)\n");
    printf("f18931: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18932(x, k, &y);
        if (st != MLC_OK) {
            printf("f18932: %s\n", mlc_status_string(st));
        } else {
            printf("f18932:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18933(x, k, &y);
        if (st != MLC_OK) {
            printf("f18933: %s\n", mlc_status_string(st));
        } else {
            printf("f18933:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18934(x, k, &y);
        if (st != MLC_OK) {
            printf("f18934: %s\n", mlc_status_string(st));
        } else {
            printf("f18934:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18935(x, k, &y);
        if (st != MLC_OK) {
            printf("f18935: %s\n", mlc_status_string(st));
        } else {
            printf("f18935:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18936: skipped (no shape)\n");
    printf("f18937: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18938(x, k, &y);
        if (st != MLC_OK) {
            printf("f18938: %s\n", mlc_status_string(st));
        } else {
            printf("f18938:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18939(x, k, &y);
        if (st != MLC_OK) {
            printf("f18939: %s\n", mlc_status_string(st));
        } else {
            printf("f18939:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18940(x, k, &y);
        if (st != MLC_OK) {
            printf("f18940: %s\n", mlc_status_string(st));
        } else {
            printf("f18940:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18941(x, k, &y);
        if (st != MLC_OK) {
            printf("f18941: %s\n", mlc_status_string(st));
        } else {
            printf("f18941:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18944(x, k, &y);
        if (st != MLC_OK) {
            printf("f18944: %s\n", mlc_status_string(st));
        } else {
            printf("f18944:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18945(x, k, &y);
        if (st != MLC_OK) {
            printf("f18945: %s\n", mlc_status_string(st));
        } else {
            printf("f18945:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18946(x, k, &y);
        if (st != MLC_OK) {
            printf("f18946: %s\n", mlc_status_string(st));
        } else {
            printf("f18946:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18947(x, k, &y);
        if (st != MLC_OK) {
            printf("f18947: %s\n", mlc_status_string(st));
        } else {
            printf("f18947:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18948(x, k, &y);
        if (st != MLC_OK) {
            printf("f18948: %s\n", mlc_status_string(st));
        } else {
            printf("f18948:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18949(x, k, &y);
        if (st != MLC_OK) {
            printf("f18949: %s\n", mlc_status_string(st));
        } else {
            printf("f18949:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18950(x, k, &y);
        if (st != MLC_OK) {
            printf("f18950: %s\n", mlc_status_string(st));
        } else {
            printf("f18950:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18951(x, k, &y);
        if (st != MLC_OK) {
            printf("f18951: %s\n", mlc_status_string(st));
        } else {
            printf("f18951:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18952(x, k, &y);
        if (st != MLC_OK) {
            printf("f18952: %s\n", mlc_status_string(st));
        } else {
            printf("f18952:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18953: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18954(x, k, &y);
        if (st != MLC_OK) {
            printf("f18954: %s\n", mlc_status_string(st));
        } else {
            printf("f18954:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18955(x, k, &y);
        if (st != MLC_OK) {
            printf("f18955: %s\n", mlc_status_string(st));
        } else {
            printf("f18955:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18956(x, k, &y);
        if (st != MLC_OK) {
            printf("f18956: %s\n", mlc_status_string(st));
        } else {
            printf("f18956:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18957(x, k, &y);
        if (st != MLC_OK) {
            printf("f18957: %s\n", mlc_status_string(st));
        } else {
            printf("f18957:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18958(x, k, &y);
        if (st != MLC_OK) {
            printf("f18958: %s\n", mlc_status_string(st));
        } else {
            printf("f18958:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18959(x, k, &y);
        if (st != MLC_OK) {
            printf("f18959: %s\n", mlc_status_string(st));
        } else {
            printf("f18959:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18960(x, k, &y);
        if (st != MLC_OK) {
            printf("f18960: %s\n", mlc_status_string(st));
        } else {
            printf("f18960:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18961(x, k, &y);
        if (st != MLC_OK) {
            printf("f18961: %s\n", mlc_status_string(st));
        } else {
            printf("f18961:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18962: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18963(x, k, &y);
        if (st != MLC_OK) {
            printf("f18963: %s\n", mlc_status_string(st));
        } else {
            printf("f18963:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18964(x, k, &y);
        if (st != MLC_OK) {
            printf("f18964: %s\n", mlc_status_string(st));
        } else {
            printf("f18964:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18965(x, k, &y);
        if (st != MLC_OK) {
            printf("f18965: %s\n", mlc_status_string(st));
        } else {
            printf("f18965:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18966(x, k, &y);
        if (st != MLC_OK) {
            printf("f18966: %s\n", mlc_status_string(st));
        } else {
            printf("f18966:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18967(x, k, &y);
        if (st != MLC_OK) {
            printf("f18967: %s\n", mlc_status_string(st));
        } else {
            printf("f18967:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18968(x, k, &y);
        if (st != MLC_OK) {
            printf("f18968: %s\n", mlc_status_string(st));
        } else {
            printf("f18968:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18969(x, k, &y);
        if (st != MLC_OK) {
            printf("f18969: %s\n", mlc_status_string(st));
        } else {
            printf("f18969:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18970: skipped (no shape)\n");
    printf("f18971: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18972(x, k, &y);
        if (st != MLC_OK) {
            printf("f18972: %s\n", mlc_status_string(st));
        } else {
            printf("f18972:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18973: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18974(x, k, &y);
        if (st != MLC_OK) {
            printf("f18974: %s\n", mlc_status_string(st));
        } else {
            printf("f18974:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18975(x, k, &y);
        if (st != MLC_OK) {
            printf("f18975: %s\n", mlc_status_string(st));
        } else {
            printf("f18975:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18976(x, k, &y);
        if (st != MLC_OK) {
            printf("f18976: %s\n", mlc_status_string(st));
        } else {
            printf("f18976:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18977: skipped (no shape)\n");
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18978(x, k, &y);
        if (st != MLC_OK) {
            printf("f18978: %s\n", mlc_status_string(st));
        } else {
            printf("f18978:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18979(x, k, &y);
        if (st != MLC_OK) {
            printf("f18979: %s\n", mlc_status_string(st));
        } else {
            printf("f18979:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18980(x, k, &y);
        if (st != MLC_OK) {
            printf("f18980: %s\n", mlc_status_string(st));
        } else {
            printf("f18980:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18981(x, k, &y);
        if (st != MLC_OK) {
            printf("f18981: %s\n", mlc_status_string(st));
        } else {
            printf("f18981:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18982(x, k, &y);
        if (st != MLC_OK) {
            printf("f18982: %s\n", mlc_status_string(st));
        } else {
            printf("f18982:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18983(x, k, &y);
        if (st != MLC_OK) {
            printf("f18983: %s\n", mlc_status_string(st));
        } else {
            printf("f18983:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18984(x, k, &y);
        if (st != MLC_OK) {
            printf("f18984: %s\n", mlc_status_string(st));
        } else {
            printf("f18984:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        printf("x: assumed shape [4]\n");
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        printf("k: assumed shape [4]\n");
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18985(x, k, &y);
        if (st != MLC_OK) {
            printf("f18985: %s\n", mlc_status_string(st));
        } else {
            printf("f18985:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18986(x, k, &y);
        if (st != MLC_OK) {
            printf("f18986: %s\n", mlc_status_string(st));
        } else {
            printf("f18986:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18987(x, k, &y);
        if (st != MLC_OK) {
            printf("f18987: %s\n", mlc_status_string(st));
        } else {
            printf("f18987:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18988(x, k, &y);
        if (st != MLC_OK) {
            printf("f18988: %s\n", mlc_status_string(st));
        } else {
            printf("f18988:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18989(x, k, &y);
        if (st != MLC_OK) {
            printf("f18989: %s\n", mlc_status_string(st));
        } else {
            printf("f18989:");
            m2c_rt_print(&y);
            printf("\n");
        }
        mlc_array_free(&x);
        mlc_array_free(&k);
        mlc_array_free(&y);
    }
    printf("f18990: skipped (no shape)\n");
    {
        mlc_array x;
        if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_x = m2c_rt_get("x", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&x); ++m2c_ii) {
            ((double *)x.data)[m2c_ii] = (m2c_ii < got_x) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array k;
        if (mlc_array_init(&k, MLC_F64, 1, (int64_t[]){4}) != MLC_OK) { return 1; }
        int got_k = m2c_rt_get("k", vals, M2C_MAX_VALS);
        for (int64_t m2c_ii = 0; m2c_ii < mlc_array_numel(&k); ++m2c_ii) {
            ((double *)k.data)[m2c_ii] = (m2c_ii < got_k) ? vals[m2c_ii] : (double)(m2c_ii + 1);
        }
        mlc_array y = {0};
        mlc_status st = m2c_f18991(x, k, &y);
        if (st != MLC_OK) {
            printf("f18991: %s\n", mlc_status_string(st));
        } else {
            printf("f18991:");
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

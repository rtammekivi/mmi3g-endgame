#include "scp.h"

typedef struct GCFRouterCfg {
    int a;
    int b;
    int c;
    int d;
} GCFRouterCfg;

int sGCFRouter_Init(void *a, int b, int c, int d, int e) __asm__("FUN_00009034");

int GCFRouter_Init(void *a, int b, int c)
{
    return sGCFRouter_Init(a, b, c, 1024, 1024);
}

int GCFRouter_InitEx(void *a, GCFRouterCfg *cfg)
{
    int ret = 0;

    if (cfg == NULL) {
        ret = 2;
    } else {
        ret = sGCFRouter_Init(a, cfg->a, cfg->b, cfg->c, cfg->d);
    }
    return ret;
}

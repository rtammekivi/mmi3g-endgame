/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GdmGrammar {
    int f0;
    int f4;
};

struct GdmConfig {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    struct GdmGrammar *grammar;
    int f36;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
int GCFParse_Init(void **parser);
int dynstring_init(dynstring_t **ds);
int GdmDb_Open(void **db, int a, int b, int c, int d) __asm__("FUN_08053134");
int GdmDb_Check(void *db) __asm__("FUN_0805367e");
int GdmDb_Load(void *db, int a, int b) __asm__("FUN_08053400");
int GdmRes_CreateDynamic(struct Gdm *g, int n) __asm__("FUN_080a5070");
int GdmRes_CreateStatic(struct Gdm *g, int n) __asm__("FUN_080a83e4");
void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
int GDM_Free(struct Gdm **pg) __asm__("FUN_08050070");

extern const char str_error[] __asm__("s_0811c1d8");

int GDM_Create(struct Gdm **out, struct GdmConfig *cfg, int mode) __asm__("FUN_08050104");

int GDM_Create(struct Gdm **out, struct GdmConfig *cfg, int mode)
{
    int ret = 0;
    struct Gdm *g = 0;
    struct Gdm *res;
    int r;

    if (out == 0 || *out != 0 || cfg == 0) {
        ret = 7;
    } else {
        g = internStarRec_PAL_calloc(1, 28);
        if (g == 0) {
            ret = 1;
        } else {
            g->f0 = 0;
            g->f8 = 0;
            g->parser = 0;
            g->f20 = (void *)-1;
            g->f12 = 2;
            g->f16 = 0;
            r = GCFParse_Init(&g->parser);
            if (r != 0) {
                GDM_SetLastError(g, r, 4);
                ret = 3;
            } else {
                r = GdmDb_Open(&g->f8, cfg->f16, cfg->f20, cfg->f24, cfg->f28);
                if (r != 0) {
                    if (r == 5 || r == 6)
                        ret = 8;
                    else if (r == 4)
                        ret = 9;
                    else
                        ret = 2;
                } else if (GdmDb_Check(g->f8) < 0 && mode == 1) {
                    ret = 10;
                } else if (GdmDb_Load(g->f8, cfg->grammar->f4, cfg->f36) != 0) {
                    ret = 6;
                } else if ((mode == 1 ? GdmRes_CreateDynamic(g, cfg->f16) : GdmRes_CreateStatic(g, cfg->f16)) != 0) {
                    g->f0 = 0;
                    ret = 4;
                } else if (dynstring_init(&g->err) != 0) {
                    ret = 5;
                } else if (dynstring_append(g->err, str_error) != 0) {
                    ret = 23;
                }
            }
            res = g;
            if (ret != 0) {
                GDM_Free(&g);
                res = 0;
            }
            *out = res;
        }
    }
    return ret;
}

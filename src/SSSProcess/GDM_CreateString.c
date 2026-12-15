/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

int StarRecUniConv_Init(void **conv, const char *charset, int a, int b, int c);
int StarRecUniConv_UTF8ToX(void *conv, const char *in, void *out, unsigned int *len);
int StarRecUniConv_Deinit(void **conv);
void *GdmRes_Alloc(void *res, unsigned int n) __asm__("FUN_080a8014");
void GDM_AppendError(struct Gdm *g, const char *s) __asm__("FUN_0804f424");

extern const char str_ucs2[] __asm__("s_0811c10c");
extern const char str_errCreateString[] __asm__("s_0811c11c");
extern const char str_errUtf8ToX[] __asm__("s_0811c138");

int GDM_CreateString(struct Gdm *g, void **out, const char *s) __asm__("FUN_0804f464");

int GDM_CreateString(struct Gdm *g, void **out, const char *s)
{
    int ret = 0;
    void *conv = 0;
    unsigned int len = 0;
    void *p;

    if (g == 0 || out == 0 || s == 0) {
        ret = 7;
    } else if (StarRecUniConv_Init(&conv, str_ucs2, 0, 0, 0) != 0) {
        ret = 27;
    } else {
        if (StarRecUniConv_UTF8ToX(conv, s, 0, &len) != 0) {
            GDM_AppendError(g, str_errUtf8ToX);
            ret = 27;
        } else {
            p = GdmRes_Alloc(g->f0, len - 1);
            *out = p;
            if (p == 0) {
                GDM_AppendError(g, str_errCreateString);
                ret = 1;
            } else if (StarRecUniConv_UTF8ToX(conv, s, p, &len) != 0) {
                GDM_AppendError(g, str_errUtf8ToX);
                ret = 27;
            }
        }
        if (StarRecUniConv_Deinit(&conv) != 0)
            ret = 27;
    }
    return ret;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

struct BssHspgwCodec {
    const char *name;
    int f4;
    int f8;
};

extern const struct BssHspgwCodec bsshspgw_codecs[] __asm__("d_083b5b7c");
extern const char key_codec[] __asm__("s_0836ed2c");

static int codecIndex(const char *id)
{
    int ret = -1;
    int i = 0;

    while (id != 0) {
        const char *n = bsshspgw_codecs[i].name;

        if (n == 0)
            break;
        if (StarRec_PAL_strncmp(id, n, StarRec_PAL_strlen(n)) == 0) {
            ret = i;
            break;
        }
        i++;
    }
    return ret;
}

static const char *codecName(const char *id)
{
    const char *ret = 0;
    int i = 0;

    while (id != 0) {
        const char *n = bsshspgw_codecs[i].name;

        if (n == 0)
            break;
        if (StarRec_PAL_strncmp(id, n, StarRec_PAL_strlen(n)) == 0) {
            ret = n;
            break;
        }
        i++;
    }
    return ret;
}

int BssHspgw_GetCodec(struct BssHspgwInst *inst, void *gcf, const char **out) __asm__("FUN_081b7da0");

int BssHspgw_GetCodec(struct BssHspgwInst *inst, void *gcf, const char **out)
{
    int r = 0;
    const char *id = 0;

    r = GCFStruct_GetIdentifier(gcf, key_codec, &id);
    if (r != 0)
        return 1;
    if (codecIndex(id) < 0)
        return 1;
    *out = codecName(id);
    return 0;
}

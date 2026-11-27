/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int obsrv_utf8To16(const char *s, void *buf, int size) __asm__("FUN_082129f8");

int obsrv_init(void *ctx) __asm__("FUN_0820ec8c");
int obsrv_deinit(void) __asm__("FUN_0820ecd4");

void *obsrv_wideName(const char *s)
{
    void *buf;
    int size;

    if (s == 0)
        return 0;
    size = StarRec_PAL_strlen(s) * 4 + 2;
    buf = internStarRec_PAL_calloc(1, size);
    if (buf != 0 && obsrv_utf8To16(s, buf, size) != 0) {
        internStarRec_PAL_free(buf);
        buf = 0;
    }
    return buf;
}

int obsrv_init(void *ctx)
{
    if (ctx == 0)
        return 3;
    obsrv_ctx = ctx;
    obsrv_ops.f0 = 0;
    obsrv_ops.put = obsrv_put;
    obsrv_ops.none = obsrv_none;
    obsrv_ops.get = obsrv_get;
    obsrv_sdpRegister();
    return 0;
}

int obsrv_deinit(void)
{
    obsrv_sdpUnregister();
    return 0;
}

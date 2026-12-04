/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-strength-reduce */
#include "obsrv.h"

struct obsrv_pathReq {
    void *name;
    const char *type;
    struct obsrv *p;
    int fc;
};

extern const char s_08390464[] __asm__("s_08390464");

int obex_srvAddHeader(struct obsrv *p, unsigned char id, void *data, unsigned short len) __asm__("FUN_08223d24");
int obex_srvSetPath(struct obsrv *p, struct obsrv_pathReq *r, int flags) __asm__("FUN_08224c74");
int obsrv_pullVcard(struct obsrv *p, const char *name, unsigned char *info) __asm__("FUN_0820fbb4");

int obsrv_pullVcard(struct obsrv *p, const char *name, unsigned char *info)
{
    int ret = 0;
    void *w;
    struct obsrv_pathReq req;
    unsigned char hdr[13];
    unsigned char *d;
    unsigned int i;

    if (p == 0)
        return 3;
    if (name == 0)
        return 3;
    if (info == 0)
        return 3;
    hdr[0] = 6;
    hdr[1] = 8;
    d = &hdr[2];
    for (i = 0; i < 8; i++)
        *d++ = info[16 - i];
    hdr[10] = 7;
    hdr[11] = 1;
    hdr[12] = info[17];
    obex_srvAddHeader(p, 0x4c, hdr, 13);
    w = obsrv_wideName(name);
    if (w != 0) {
        req.name = w;
        req.type = s_08390464;
        req.p = p;
        req.fc = 0;
        p->st = 2;
        if (obex_srvSetPath(p, &req, 0) != 2)
            ret = 5;
    } else
        ret = 5;
    internStarRec_PAL_free(w);
    return ret;
}

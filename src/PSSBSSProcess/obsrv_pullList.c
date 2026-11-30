/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

struct obsrv_pathReq {
    void *name;
    const char *type;
    struct obsrv *p;
    int fc;
};

struct obsrv_listInfo {
    unsigned char order;
    char pad1[3];
    char *search;
    unsigned char attr;
    char pad9[0x12 - 9];
    unsigned short max;
    unsigned short offset;
};

extern const char s_vcardListing[] __asm__("s_08390450");

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int obex_srvAddHeader(struct obsrv *p, unsigned char id, void *data, unsigned short len) __asm__("FUN_08223d24");
int obex_srvSetPath(struct obsrv *p, struct obsrv_pathReq *r, int flags) __asm__("FUN_08224c74");

int obsrv_pullList(struct obsrv *p, const char *name, struct obsrv_listInfo *info) __asm__("FUN_0820fa40");

int obsrv_pullList(struct obsrv *p, const char *name, struct obsrv_listInfo *info)
{
    int ret = 0;
    unsigned int len = 0;
    unsigned int size;
    unsigned char *buf;
    void *w;
    struct obsrv_pathReq req;

    if (p == 0)
        return 3;
    if (name == 0)
        return 3;
    if (info == 0)
        return 3;
    size = 11;
    if (info->search != 0) {
        len = StarRec_PAL_strlen(info->search);
        if (len > 255)
            len = 255;
        if (len != 0)
            size = len + 16;
    }
    buf = internStarRec_PAL_calloc(size, 1);
    buf[0] = 1;
    buf[1] = 1;
    buf[2] = info->order;
    buf[3] = 4;
    buf[4] = 2;
    bt_putBE16(&buf[5], info->max);
    buf[7] = 5;
    buf[8] = 2;
    bt_putBE16(&buf[9], info->offset);
    if (len != 0) {
        buf[11] = 3;
        buf[12] = 1;
        buf[13] = info->attr;
        buf[14] = 2;
        buf[15] = len;
        StarRec_PAL_strncpy((char *)&buf[16], info->search, len);
    }
    obex_srvAddHeader(p, 0x4c, buf, size);
    w = obsrv_wideName(name);
    if (w != 0) {
        req.name = w;
        req.type = s_vcardListing;
        req.p = p;
        req.fc = 0;
        p->st = 2;
        if (obex_srvSetPath(p, &req, 0) != 2)
            ret = 5;
    } else
        ret = 5;
    internStarRec_PAL_free(buf);
    internStarRec_PAL_free(w);
    return ret;
}

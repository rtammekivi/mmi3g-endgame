/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int AT_ParamInt(void *args, int idx, int *out) __asm__("FUN_0815852c");
unsigned int GRemoteCtrl_NameToId(const char *name) __asm__("FUN_0810762c");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
void AT_HexDecode(char *s) __asm__("FUN_08114c74");
unsigned long AT_strtoul(const char *nptr, char **endptr, unsigned int base) __asm__("FUN_08117080");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CPBW2(struct ATCtx *at, void *args) __asm__("FUN_08117324");

int ATCmd_CPBW2(struct ATCtx *at, void *args)
{
    char name[4];
    char buf[52];
    unsigned int len;
    char *end;
    struct GRemoteCtrl_Elem *e;
    struct GRemoteCtrl_Pb *pb;
    unsigned long id;
    int rc;

    rc = AT_ParamString(args, 0, name, 3, &len);
    end = 0;
    if (rc != 0)
        goto out;
    rc = AT_ParamString(args, 1, buf, 51, &len);
    if (rc != 0)
        goto out;
    AT_HexDecode(buf);
    rc = 3;
    id = AT_strtoul(buf, &end, 16);
    if (*end != 0)
        goto out;
    rc = 0;
    e = GRemoteCtrl_Elem(at->grc, GRemoteCtrl_NameToId(name));
    rc = 3;
    if (e == 0)
        goto out;
    e->mode = 2;
    pb = &e->pb;
    if (id != e->ident)
        goto out;
    rc = AT_ParamInt(args, 2, &pb->entry[0].index);
    if (rc != 0)
        goto out;
    rc = AT_ParamString(args, 3, pb->entry[0].number, 41, &len);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 4, &pb->entry[0].numType);
    if (rc != 0)
        goto out;
    rc = AT_ParamString(args, 5, pb->entry[0].name, 401, &len);
    if (rc != 0)
        goto out;
    AT_HexDecode(pb->entry[0].name);
    rc = AT_ParamInt(args, 6, &pb->entry[0].category);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 7, &pb->entry[0].entryId);
    if (rc != 0)
        goto out;
    if (pb->entry[0].index == 0)
        rc = 3;
    else {
        pb->entry[0].index--;
        if (GRemoteCtrl_SendCmd(at->grc, 69, e, 4) == 0)
            rc = 2;
    }
out:
    return AT_Result(at, rc);
}

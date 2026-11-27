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
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_UTF8_strlen(const char *s) __asm__("StarRec_UTF8_strlen");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CPBW0(struct ATCtx *at, void *args) __asm__("FUN_0811765c");

int ATCmd_CPBW0(struct ATCtx *at, void *args)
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
    id = AT_strtoul(buf, &end, 16);
    if (*end != 0) {
        rc = 3;
        goto out;
    }
    e = GRemoteCtrl_Elem(at->grc, GRemoteCtrl_NameToId(name));
    if (e == 0) {
        rc = 3;
        goto out;
    }
    e->mode = 0;
    pb = &e->pb;
    if (id != e->ident) {
        rc = 3;
        goto out;
    }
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
    pb->entry[0].name[len] = 0;
    AT_HexDecode(pb->entry[0].name);
    rc = AT_ParamInt(args, 6, &pb->entry[0].category);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 7, &pb->entry[0].entryId);
    if (rc != 0)
        goto out;
    if (pb->entry[0].index == 0) {
        rc = 3;
        goto out;
    }
    pb->entry[0].index--;
    GRemoteCtrl_SendCmd(at->grc, 67, e, 4);
    rc = AT_ParamString(args, 8, pb->entry[1].number, 41, &len);
    if (rc != 0)
        goto out;
    rc = 3;
    if (StarRec_PAL_strlen(pb->entry[1].number) > 80)
        goto out;
    rc = AT_ParamString(args, 9, pb->entry[1].name, 401, &len);
    if (rc != 0)
        goto out;
    pb->entry[1].name[len] = 0;
    AT_HexDecode(pb->entry[1].name);
    if (StarRec_UTF8_strlen(pb->entry[1].name) > 80) {
        AT_Error(at, 24);
        return 1;
    }
    rc = AT_ParamInt(args, 10, &pb->entry[1].motherId);
    if (rc != 0)
        goto out;
    pb->entry[1].index = pb->entry[0].index;
    pb->entry[1].category = pb->entry[0].category;
    if (pb->entry[1].number[0] == '+')
        pb->entry[1].numType = 145;
    else
        pb->entry[1].numType = 129;
out:
    return AT_Result(at, rc);
}

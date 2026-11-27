/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
unsigned int GRemoteCtrl_NameToId(const char *name) __asm__("FUN_0810762c");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
void AT_HexDecode(char *s) __asm__("FUN_08114c74");
unsigned long AT_strtoul(const char *nptr, char **endptr, unsigned int base) __asm__("FUN_08117080");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CPBW3(struct ATCtx *at, void *args) __asm__("FUN_08117240");

int ATCmd_CPBW3(struct ATCtx *at, void *args)
{
    char name[4];
    char buf[52];
    unsigned int len;
    char *end;
    struct GRemoteCtrl_Elem *e;
    unsigned long id;
    int rc;

    rc = AT_ParamString(args, 0, name, 3, &len);
    end = 0;
    if (rc != 0)
        goto out;
    e = GRemoteCtrl_Elem(at->grc, GRemoteCtrl_NameToId(name));
    rc = 3;
    if (e == 0)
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
    e->mode = 3;
    if (id != e->ident) {
        rc = 3;
        goto out;
    }
    e->pb.prevIdent = id;
    if (GRemoteCtrl_SendCmd(at->grc, 70, e, sizeof(*e)) == 0)
        rc = 2;
out:
    return AT_Result(at, rc);
}

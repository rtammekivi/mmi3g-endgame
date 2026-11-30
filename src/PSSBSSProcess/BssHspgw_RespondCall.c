/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

extern const char key_handle[] __asm__("s_0836ed24");
extern const char key_data[] __asm__("s_0836ee8c");
extern const char s_empty[] __asm__("d_0836eebc");

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");

int BssHspgw_RespondCall(struct BssHspgwConn *c, unsigned int idx, const char *ident, const char *value)
{
    struct BssHspgwEntry *e;
    int *handle;
    const char *data;

    if (c == 0)
        return 1;
    e = c->entry[idx];
    if (e == 0)
        return 1;
    handle = 0;
    data = 0;
    switch (idx) {
    case 0:
        if (GCFStruct_GetInteger(e, key_handle, &handle) != 0)
            GCFStruct_AppendIntFV(e, key_handle, 0);
        break;
    case 6:
        if (GCFStruct_GetString(e, key_data, &data) != 0)
            GCFStruct_AppendStringFV(e, key_data, s_empty);
        break;
    case 7:
        internStarRec_PAL_free(c->f3c);
        c->f3c = 0;
        c->f44 = 0;
        break;
    }
    BssHspgw_SendGCFResp(c->module, c->entry[idx], ident, value);
    c->entry[idx] = 0;
    switch (idx) {
    case 6:
        c->f40 = 0;
        break;
    case 7:
        c->f3c = 0;
        c->f44 = 0;
        break;
    }
    return 0;
}

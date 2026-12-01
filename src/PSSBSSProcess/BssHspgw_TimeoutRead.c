/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

extern const char key_data[] __asm__("s_0836ee8c");
extern const char s_empty[] __asm__("d_0836eebc");
extern const char key_error[] __asm__("s_0836ee3c");
extern const char READ_ERROR_NONE[] __asm__("s_0836ee94");

int BssHspgw_TimeoutRead(struct BssHspgwInst *inst, void *gcf) __asm__("FUN_081b91b4");

int BssHspgw_TimeoutRead(struct BssHspgwInst *inst, void *gcf)
{
    int ret = 0;
    struct BssHspgwConn *c = 0;

    BSS_Lock();
    if (BssHspgw_CheckParams(inst, gcf) != 0)
        ret = 1;
    else if (BssHspgw_CheckInst(inst, gcf, 3) != 0)
        ret = 1;
    else if (BssHspgw_FindConn(inst, gcf, 6, &c) == 0) {
        GCFStruct_AppendStringFV(c->entry[6], key_data, s_empty);
        {
            register int rv __asm__("r0") = BssHspgw_RespondCall(c, 6, key_error, READ_ERROR_NONE);
            register void *z __asm__("r2") = 0;
            register int r __asm__("r8");
            __asm__ ("" : "+r"(rv) : "r"(z));
            r = rv;
            __asm__ ("" : "+r"(z) : "r"(r));
            ret = r;
            c->entry[6] = z;
        }
    } else
        ret = 1;
    BSS_Unlock();
    return ret;
}

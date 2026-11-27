/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    unsigned int f0 : 2;
    unsigned int atWait : 1;
    unsigned int : 29;
    char pad4[0xc38 - 0x4];
    char atReq[4];
};

int GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");

int GsmSia_AtReqTimeout(struct GsmSia *d, int status) __asm__("FUN_0817dd8c");

int GsmSia_AtReqTimeout(struct GsmSia *d, int status)
{
    if (status != 0) {
        d->atWait = 0;
        GPhoneAtReq_Cancel(d->atReq);
    }
    return 5000;
}

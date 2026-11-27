/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneClcc {
    char pad00[0x0c];
    char at[0x48 - 0x0c];
};

unsigned char GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
unsigned char GPhoneAtReq_Send(void *r, int a) __asm__("FUN_08167cd8");
unsigned char GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");
unsigned char GPhoneAtReq_Abort(void *r) __asm__("FUN_08167d94");

int GPhoneClcc_AtStart(struct GPhoneClcc *c) __asm__("FUN_081a240c");
int GPhoneClcc_AtSend(struct GPhoneClcc *c, int a) __asm__("FUN_081a2424");
int GPhoneClcc_AtCancel(struct GPhoneClcc *c) __asm__("FUN_081a243c");
int GPhoneClcc_AtAbort(struct GPhoneClcc *c) __asm__("FUN_081a2454");

int GPhoneClcc_AtStart(struct GPhoneClcc *c)
{
    return GPhoneAtReq_Start(c->at);
}

int GPhoneClcc_AtSend(struct GPhoneClcc *c, int a)
{
    return GPhoneAtReq_Send(c->at, a);
}

int GPhoneClcc_AtCancel(struct GPhoneClcc *c)
{
    return GPhoneAtReq_Cancel(c->at);
}

int GPhoneClcc_AtAbort(struct GPhoneClcc *c)
{
    return GPhoneAtReq_Abort(c->at);
}

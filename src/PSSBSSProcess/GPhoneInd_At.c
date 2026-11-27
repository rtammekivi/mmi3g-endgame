/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    char pad00[0x10];
    char at[0x50 - 0x10];
};

unsigned char GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
unsigned char GPhoneAtReq_Send(void *r, int a) __asm__("FUN_08167cd8");
unsigned char GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");

int GPhoneInd_AtStart(struct GPhoneInd *ind) __asm__("FUN_08167850");
int GPhoneInd_AtSend(struct GPhoneInd *ind, int a) __asm__("FUN_08167868");
int GPhoneInd_AtCancel(struct GPhoneInd *ind) __asm__("FUN_08167880");

int GPhoneInd_AtStart(struct GPhoneInd *ind)
{
    return GPhoneAtReq_Start(ind->at);
}

int GPhoneInd_AtSend(struct GPhoneInd *ind, int a)
{
    return GPhoneAtReq_Send(ind->at, a);
}

int GPhoneInd_AtCancel(struct GPhoneInd *ind)
{
    return GPhoneAtReq_Cancel(ind->at);
}

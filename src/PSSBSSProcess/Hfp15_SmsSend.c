/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneReq;

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xa68 - 0x8];
    char sms[4];
};

int Hfp15_HasSms(struct Hfp15 *d) __asm__("FUN_0818ca58");
int FUN_081a8720(void *s, struct GPhoneReq *req, void *cb, void *arg) __asm__("FUN_081a8720");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Hfp15_SmsSend(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818cc24");

void Hfp15_SmsSend(struct Hfp15 *d, struct GPhoneReq *req)
{
    if (Hfp15_HasSms(d))
        FUN_081a8720(d->sms, req, 0, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}

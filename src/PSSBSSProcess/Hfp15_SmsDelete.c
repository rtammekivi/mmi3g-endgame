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
void FUN_081a7910(void *s, struct GPhoneReq *req) __asm__("FUN_081a7910");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Hfp15_SmsDelete(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818ca94");

void Hfp15_SmsDelete(struct Hfp15 *d, struct GPhoneReq *req)
{
    if (Hfp15_HasSms(d))
        FUN_081a7910(d->sms, req);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}

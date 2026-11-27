/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x118c - 0x1c];
    char pb[0x11d0 - 0x118c];
    int f11d0;
};

extern char s_0835587c[] __asm__("s_0835587c");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
char *GPhonePb_StorageName(int storage) __asm__("FUN_081a3cdc");
void GPhonePb_SetStorage(void *pb, struct GPhoneReq *req, void (*cb)(struct AC75 *d), struct AC75 *d, char *cmd) __asm__("FUN_081a4c38");
void FUN_08169128(struct AC75 *d) __asm__("FUN_08169128");

void AC75_PbSetStorage(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_08169d8c");

void AC75_PbSetStorage(struct AC75 *d, struct GPhoneReq *req)
{
    int storage = req->arg;

    if (*GPhonePb_StorageName(storage) == 0) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (d->f11d0 == 0) {
        if (storage == 2)
            GPhonePb_SetStorage(d->pb, req, FUN_08169128, d, s_0835587c);
        else
            GPhonePb_SetStorage(d->pb, req, 0, 0, 0);
    }
}

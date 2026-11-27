/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneBuf {
    char *buf;
    unsigned int len;
};

struct GPhoneInfoReq {
    int id;
    unsigned int code;
    struct GPhoneBuf out;
};

struct GPhoneInfo {
    unsigned int open : 1;
    unsigned int : 31;
    void *srv;
    void *job;
    struct GPhoneInfoReq *req;
    struct GPhoneBuf resp;
    char pad18[0x4c - 0x18];
    int len;
};

extern const char s_empty[] __asm__("d_0835aaf9+3");

int GPhoneSrv_SetImsi(void *s, const char *str) __asm__("FUN_0815bab0");
int GPhoneSrv_SetStrB(void *s, const char *str) __asm__("FUN_0815ba78");
int GPhoneSrv_SetStrC(void *s, const char *str) __asm__("FUN_0815ba40");
int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneSrv_Dispatch(void *d, struct GPhoneInfoReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(void *d, struct GPhoneInfoReq *req, void *p) __asm__("FUN_0815b8ec");

void GPhoneInfo_Done(struct GPhoneInfo *i, unsigned int res) __asm__("FUN_081a5f24");

void GPhoneInfo_Done(struct GPhoneInfo *i, unsigned int res)
{
    struct GPhoneInfoReq *req = i->req;
    if (req == 0)
        return;
    switch (res) {
    case 0:
        switch (req->code) {
        case 46:
            GPhoneSrv_SetImsi(i->srv, req->out.buf);
            break;
        case 45:
            GPhoneSrv_SetStrB(i->srv, req->out.buf);
            break;
        case 50:
            GPhoneSrv_SetStrC(i->srv, req->out.buf);
            break;
        }
        i->resp = i->req->out;
        i->resp.len = 0;
        GPhoneSrv_Complete(i->srv, i->req, &i->resp);
        break;
    case 1:
        GPhoneSrv_Dispatch(i->srv, req, 3, 0);
        switch (i->req->code) {
        case 46:
            if (GPhoneSrv_GetSignal(i->srv) == 3 || GPhoneSrv_GetSignal(i->srv) == 5)
                GPhoneSrv_SetImsi(i->srv, s_empty);
            break;
        case 45:
            if (GPhoneSrv_GetSignal(i->srv) == 3 || GPhoneSrv_GetSignal(i->srv) == 5)
                GPhoneSrv_SetStrB(i->srv, s_empty);
            break;
        case 50:
            if (GPhoneSrv_GetSignal(i->srv) == 3 || GPhoneSrv_GetSignal(i->srv) == 5)
                GPhoneSrv_SetStrC(i->srv, s_empty);
            break;
        }
    default:
    dflt:
        GPhoneSrv_Dispatch(i->srv, i->req, 5, 0);
        break;
    case 2:
        goto dflt;
    }
    i->req = 0;
}

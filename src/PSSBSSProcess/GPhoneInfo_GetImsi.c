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

int GPhoneSrv_GetState(void *s) __asm__("FUN_0815b32c");
int GPhoneSrv_IsImsiValid(void *s) __asm__("FUN_0815b3f8");
char *GPhoneSrv_GetImsi(void *s) __asm__("FUN_0815b434");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_Dispatch(void *d, struct GPhoneInfoReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(void *d, struct GPhoneInfoReq *req, void *p) __asm__("FUN_0815b8ec");
void GPhoneInfo_Query(struct GPhoneInfo *i, struct GPhoneInfoReq *req, void *job, unsigned int delay, unsigned int timeout, char *cmd) __asm__("FUN_081a59d4");

void GPhoneInfo_GetImsi(struct GPhoneInfo *i, struct GPhoneInfoReq *req, void *job, unsigned int delay, unsigned int timeout, char *cmd) __asm__("FUN_081a5b2c");

void GPhoneInfo_GetImsi(struct GPhoneInfo *i, struct GPhoneInfoReq *req, void *job, unsigned int delay, unsigned int timeout, char *cmd)
{
    struct GPhoneBuf *b = &req->out;
    char *imsi;
    if (b->buf == 0 || b->len == 0)
        GPhoneSrv_Dispatch(i->srv, req, 4, 0);
    else if (GPhoneSrv_GetState(i->srv) == 0 || GPhoneSrv_GetState(i->srv) == 9)
        GPhoneSrv_Dispatch(i->srv, req, 3, 0);
    else if (GPhoneSrv_IsImsiValid(i->srv) != 0) {
        imsi = GPhoneSrv_GetImsi(i->srv);
        StarRec_PAL_strncpy(req->out.buf, imsi, b->len);
        i->resp = req->out;
        i->resp.len = 0;
        if (StarRec_PAL_strcmp(imsi, s_empty) == 0)
            GPhoneSrv_Dispatch(i->srv, req, 3, 0);
        else
            GPhoneSrv_Complete(i->srv, req, &i->resp);
    } else
        GPhoneInfo_Query(i, req, job, delay, timeout, cmd);
}

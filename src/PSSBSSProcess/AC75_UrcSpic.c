/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad[64];
};

struct GPhoneParam {
    short val;
    char pad[58];
};

struct AC75 {
    char pad0[0x28];
    struct GPhoneReq req[2];
    struct GPhoneParam param[2];
    char pad138[0x66c - 0x138];
    char job[2][32];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");

void AC75_UrcSpic(struct AC75 *d, char **p, int *status, int ch) __asm__("FUN_0816dccc");

void AC75_UrcSpic(struct AC75 *d, char **p, int *status, int ch)
{
    struct GPhoneReq *req = &d->req[ch];
    struct GPhoneParam *param = &d->param[ch];
    int n = 0;

    if (GPhoneJob_GetState(d->job[ch]) != 3 || req->code != 21) {
        *status = 2;
        return;
    }
    if ((unsigned char)(**p - '0') > 9)
        return;
    GPhoneParse_UInt(p, status, &n, 0);
    if (*status == 1)
        param->val = n;
    else
        param->val = 0;
}

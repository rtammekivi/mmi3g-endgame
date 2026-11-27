/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad[64];
};

struct GPhoneParam {
    int valid;
    int from;
    int lo;
    int hi;
    char pad[44];
};

struct AC75 {
    char pad0[0x28];
    struct GPhoneReq req[2];
    struct GPhoneParam param[2];
    char pad138[0x66c - 0x138];
    char job[2][32];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");

void AC75_UrcSrtc(struct AC75 *d, char **p, int *status, int ch) __asm__("FUN_0816df08");

void AC75_UrcSrtc(struct AC75 *d, char **p, int *status, int ch)
{
    struct GPhoneReq *req = &d->req[ch];
    struct GPhoneParam *param = &d->param[ch];
    int n = 0;

    if (GPhoneJob_GetState(d->job[ch]) == 3 && req->code == 71) {
        StarRec_PAL_memset(param, 0, 16);
        if (GPhoneParse_Char(p, status, '(') == 0)
            return;
        if (GPhoneParse_UInt(p, status, &n, '-') != 0) {
            param->valid = 1;
            GPhoneParse_UInt(p, status, &param->from, ')');
        } else
            GPhoneParse_SkipTo(p, status, ')', 1);
        if (GPhoneParse_Char(p, status, ',') == 0)
            return;
        if (GPhoneParse_Char(p, status, '(') == 0)
            return;
        if (GPhoneParse_UInt(p, status, &param->lo, '-') != 0)
            GPhoneParse_UInt(p, status, &param->hi, ')');
        else
            GPhoneParse_SkipTo(p, status, ')', 1);
    } else if (GPhoneJob_GetState(d->job[ch]) != 3 || req->code != 72)
        *status = 2;
}

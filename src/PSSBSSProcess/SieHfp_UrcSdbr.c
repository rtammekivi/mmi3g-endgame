/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=5 */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct GPhoneParam {
    unsigned int type;
    unsigned int val;
    unsigned int count;
    unsigned int first;
    unsigned int last;
    unsigned int f14;
    unsigned int f18;
};

struct SieHfpPbEntry {
    unsigned int index;
    char number[161];
    char name[0xd0 - 0xa5];
    unsigned int f_d0;
    unsigned int type;
    unsigned int valid;
};

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req0;
    char pad18[0x58 - 0x18];
    struct GPhoneParam par0;
    char pad74[0x94 - 0x74];
    struct GPhoneReq req;
    char padA0[0xe0 - 0xa0];
    struct GPhoneParam param;
    char padfc[0x2d0 - 0xfc];
    char job2[0x354 - 0x2d0];
    char job[4];
};

extern const char s_empty[] __asm__("s_083581a8");

void *memset(void *d, int c, unsigned int n);
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int FUN_08046bc4(char *in, int len, char *out, int max) __asm__("FUN_08046bc4");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");
int GPhoneJob_Restart(void *j) __asm__("FUN_081673c4");

void SieHfp_UrcSdbr(struct SieHfp *h, char **line, int *status) __asm__("FUN_08189d14");

void SieHfp_UrcSdbr(struct SieHfp *h, char **line, int *status)
{
    struct GPhoneReq *req = &h->req0;
    struct GPhoneParam *par = &h->par0;
    struct SieHfpPbEntry e;
    unsigned int type = 0;
    char buf[161];
    void *ptr;
    int r;

    {
        char *b = buf;

        *b = *s_empty;
        memset(b + 1, 0, 160);
    }
    if (GPhoneJob_GetState(h->job) == 3) {
        req = &h->req;
        par = &h->param;
    }
    r = GPhoneParse_Char(line, status, '(');
    if (r != 0) {
        if ((GPhoneJob_GetState(h->job) == 3 && req->code == 85) ||
            (GPhoneJob_GetState(h->job2) == 3 && req->code == 42)) {
            par->f14 = 0;
            par->f18 = 0;
            par->val = 0;
            par->count = 0;
            GPhoneParse_UInt(line, status, &par->first, '-');
            if (GPhoneParse_Char(line, status, ')') != 0)
                par->last = par->first;
            else
                GPhoneParse_UInt(line, status, &par->last, ')');
            if (*status != 1)
                par->type = 12;
            return;
        }
        *status = 2;
        return;
    }
    r = GPhoneJob_GetState(h->job);
    if (r != 3 || req->code != 85) {
        *status = 2;
        return;
    } else {
        e.index = par->val;
        e.valid = 1;
        GPhoneParse_UInt(line, status, &type, ',');
        switch (type) {
        case 0:
            e.type = 0x81;
            break;
        case 1:
            e.type = 0x82;
            break;
        case 2:
            e.type = 0x84;
            break;
        case 3:
            e.type = 0xa0;
            break;
        case 4:
        case 5:
            e.type = 0xe3;
            break;
        default:
            e.type = 0;
            break;
        }
        GPhoneParse_QuotedString(line, status, e.name, 41, ',');
        GPhoneParse_UInt(line, status, &e.f_d0, ',');
        GPhoneParse_QuotedString(line, status, buf, 161, 0);
        if (FUN_08046bc4(buf, -1, e.number, 161) != 0)
            *status = 2;
        if (*status == 1) {
            par->count++;
            ptr = &e;
            GPhoneSrv_SendData(h->srv, 11, &ptr, sizeof e);
        }
        GPhoneJob_Restart(h->job);
    }
}

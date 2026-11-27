/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char (*num)[7];
    unsigned int max;
};

struct GPhoneParam {
    unsigned short count;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0xfc - 0x1c];
    struct GPhoneParam param;
    char padfe[0x1640 - 0xfe];
    int eccCount;
    char pad1644[0x164c - 0x1644];
    char ecc[1][6];
};

extern char *s_08355c1c[7] __asm__("d_08355c03+25");
extern char *s_08355c40[9] __asm__("d_08355c03+61");
extern char s_08355c10[] __asm__("d_08355c03+13");
extern char s_08355c14[] __asm__("d_08355c03+17");

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_GetSignal(struct GPhoneSrv *d) __asm__("FUN_0815b3de");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

void AC75_GetEccNumbers(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816b3e0");

void AC75_GetEccNumbers(struct AC75 *d, struct GPhoneReq *req)
{
    char *sim[7];
    char *nosim[9];
    unsigned short n = 0;
    int has112 = 0;
    int has911 = 0;
    struct GPhoneParam *param = &d->param;
    char *p;

    StarRec_PAL_memcpy(sim, s_08355c1c, sizeof(sim));
    StarRec_PAL_memcpy(nosim, s_08355c40, sizeof(nosim));
    if (d->eccCount != 0) {
        p = d->ecc[0];
        while (*p != 0 && n < req->max) {
            if (StarRec_PAL_strcmp(p, s_08355c10) == 0)
                has112 = 1;
            else if (StarRec_PAL_strcmp(p, s_08355c14) == 0)
                has911 = 1;
            StarRec_PAL_strncpy(req->num[n], p, 6);
            p = d->ecc[++n];
        }
        if (has112 == 0 && n < req->max) {
            StarRec_PAL_strncpy(req->num[n], s_08355c10, 6);
            n++;
        }
        if (has911 == 0 && n < req->max) {
            StarRec_PAL_strncpy(req->num[n], s_08355c14, 6);
            n++;
        }
    } else if (GPhoneSrv_GetSignal(d->srv) - 2U <= 1) {
        p = sim[0];
        while (p != 0 && n < req->max) {
            StarRec_PAL_strncpy(req->num[n], p, 6);
            n++;
            p = sim[n];
        }
    } else {
        p = nosim[0];
        while (p != 0 && n < req->max) {
            StarRec_PAL_strncpy(req->num[n], p, 6);
            n++;
            p = nosim[n];
        }
    }
    param->count = n;
    GPhoneSrv_Complete(d->srv, req, &d->param);
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad[64];
};

struct GPhoneParam {
    int val;
    char pad[56];
};

struct AC75 {
    char pad0[0x28];
    struct GPhoneReq req[2];
    struct GPhoneParam param[2];
    char pad138[0x254 - 0x138];
    unsigned int f0 : 8;
    unsigned int f1 : 2;
    unsigned int f2 : 1;
    unsigned int f3 : 5;
    unsigned int : 16;
    char pad258[0x66c - 0x258];
    char job[2][32];
    char pad6ac[0xd98 - 0x6ac];
    char ind[0x10a0 - 0xd98];
    char f10a0[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
void AC75_SendParam(struct AC75 *d, unsigned int type) __asm__("FUN_081681f0");
int FUN_081a3070(void *p) __asm__("FUN_081a3070");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void AC75_UrcSrsa(struct AC75 *d, char **p, int *status, int ch) __asm__("FUN_0816dd64");

void AC75_UrcSrsa(struct AC75 *d, char **p, int *status, int ch)
{
    struct GPhoneReq *req = &d->req[ch];
    struct GPhoneParam *param = &d->param[ch];
    int v[4];

    if (GPhoneParse_UInt(p, status, &v[0], ',') != 0) {
        GPhoneParse_UInt(p, status, &v[1], ',');
        GPhoneParse_UInt(p, status, &v[2], ',');
        GPhoneParse_UInt(p, status, &v[3], 0);
        if (*status == 1) {
            d->f0 = v[0];
            d->f1 = v[1];
            d->f2 = v[2];
            d->f3 = v[3];
            AC75_SendParam(d, 16);
        }
    } else {
        if (GPhoneJob_GetState(d->job[ch]) != 3 || (unsigned int)(req->code - 22) > 1) {
            *status = 2;
            return;
        }
        if (*status == 1) {
            switch (v[0]) {
            case 0: param->val = 0; break;
            case 1: param->val = 1; break;
            case 2: param->val = 2; break;
            case 3: param->val = 3; break;
            case 4: param->val = 4; break;
            case 5: param->val = 5; break;
            case 6: param->val = 6; break;
            case 7: param->val = 7; break;
            default: param->val = 8; break;
            }
        }
    }
    FUN_081a3070(d->f10a0);
    GPhoneInd_AtStart(d->ind);
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad[76 - 12];
};

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct AC75 {
    char pad0[0x28];
    struct GPhoneReq chan[2];
    struct GPhoneParam resp[2];
    char pad138[0x66c - 0x138];
    char job[2][32];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");

void AC75_UrcSAD(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d2ec");

void AC75_UrcSAD(struct AC75 *d, char **line, int *status, int idx)
{
    struct GPhoneReq *r = &d->chan[idx];
    struct GPhoneParam *p = &d->resp[idx];
    unsigned int v = 0;

    if (GPhoneJob_GetState(d->job[idx]) != 3 || r->code != 25) {
        *status = 2;
    } else {
        GPhoneParse_UInt(line, status, &v, 0);
        if (*status == 1) {
            switch (v) {
            case 0:
                p->type = 0;
                break;
            case 1:
                p->type = 1;
                break;
            case 2:
                p->type = 2;
                break;
            case 3:
                p->type = 3;
                break;
            }
        }
    }
}

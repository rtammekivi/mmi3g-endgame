/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad[76 - 12];
};

struct GPhoneParam {
    short temp;
    char pad2[58];
};

struct AC75 {
    char pad0[0x28];
    struct GPhoneReq chan[2];
    struct GPhoneParam resp[2];
    char pad138[0x66c - 0x138];
    char job[2][32];
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_Int(char **p, int *status, int *out, char c) __asm__("FUN_08163af8");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void AC75_SetParam22(struct AC75 *d, int v) __asm__("FUN_08168228");

void AC75_UrcSCTM(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d838");

void AC75_UrcSCTM(struct AC75 *d, char **line, int *status, int idx)
{
    struct GPhoneReq *r = &d->chan[idx];
    struct GPhoneParam *p = &d->resp[idx];
    int mode = 0;
    int state = 0;
    int temp = 0;

    GPhoneParse_UInt(line, status, &mode, ',');
    if (GPhoneParse_Int(line, status, &state, ',') == 0)
        temp = -273;
    else
        GPhoneParse_Int(line, status, &temp, 0);
    if (*status == 1) {
        if (GPhoneJob_GetState(d->job[idx]) == 3 && r->code == 20)
            p->temp = temp;
        AC75_SetParam22(d, state);
    }
}

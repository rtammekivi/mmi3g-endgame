/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct GPhoneUssd {
    int mode;
    char text[0x2dc];
    int dcs;
};

struct AC75 {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int ussd : 1;
    unsigned int : 29;
    char pad4[0x18 - 4];
    struct GPhoneSrv *srv;
    char pad1c[0x274 - 0x1c];
    int err[2];
    unsigned int cms;
    char pad280[0x284 - 0x280];
    char task[2][28];
    char pad2bc[0x66c - 0x2bc];
    char job[2][32];
    char pad6ac[0xb9c - 0x6ac];
    char job2[2][32];
    int retries[2];
    char padbe4[0x10a0 - 0xbe4];
    char pin[4];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3070(void *r) __asm__("FUN_081a3070");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
void AC75_UrcError(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816cb74");

void AC75_UrcCMSError(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816cf54");

void AC75_UrcCMSError(struct AC75 *d, char **line, int *status, int idx)
{
    unsigned int code = -1;
    unsigned int c;

    GPhoneParse_UInt(line, status, &code, 0);
    __asm__ ("" : "+r" (d));
    c = 0;
    if (*status == 1)
        c = code;
    d->cms = c;
    AC75_UrcError(d, line, status, idx);
}

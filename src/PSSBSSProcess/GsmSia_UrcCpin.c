/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x52c - 0x94];
    char ind[0x8c8 - 0x52c];
    char pin[0xbcc - 0x8c8];
    char infoSeq[4];
};

extern char *gsmsia_info_cmds[] __asm__("d_083b2c05+3179");

int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int FUN_081a31b0(void *pin, char **line, int *status, int *out) __asm__("FUN_081a31b0");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3088(void *t) __asm__("FUN_081a3088");
void GsmSia_InfoSeqDone(struct GsmSia *h) __asm__("FUN_0817d6a0");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct GsmSia *h), struct GsmSia *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a243c(void *t) __asm__("FUN_081a243c");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam27(struct GPhoneSrv *s, int v) __asm__("FUN_0815b0d0");

void GsmSia_UrcCpin(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817f2d8");

void GsmSia_UrcCpin(struct GsmSia *h, char **line, int *status)
{
    int pin;
    int st;

    if (GPhoneParse_Char(line, status, '0') == 0 && GPhoneParse_Char(line, status, '1') == 0
        && GPhoneParse_Char(line, status, '(') == 0) {
        if (FUN_081a31b0(h->pin, line, status, &pin) == 0) {
            st = GPhoneSrv_GetState(h->srv);
            if (pin == 2) {
                FUN_081a3088(h->pin);
                if (pin != st)
                    FUN_081a588c(h->infoSeq, gsmsia_info_cmds, GsmSia_InfoSeqDone, h, 1000, 3000);
            } else if (GPhoneFlags_TestBit(h->flags, 19) != 0) {
                GPhoneFlags_SetBit(h->flags, 19, 0);
                FUN_081a243c(h->ind);
            }
            GPhoneSrv_SetParam7(h->srv, pin);
            GPhoneSrv_SetParam27(h->srv, 1);
        } else {
            GPhoneSrv_SetParam7(h->srv, 0);
            *status = 2;
        }
    }
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct GsmSia {
    char pad0[0x9c];
    char task[0xc38 - 0x9c];
    char atReq[0xc8c - 0xc38];
    int mute;
};

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
void GsmSia_SendParam(struct GsmSia *h, unsigned int type) __asm__("FUN_0817d324");
int GPhoneAtReq_Abort(void *r) __asm__("FUN_08167d94");

void GsmSia_UrcHmut(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817fbfc");

void GsmSia_UrcHmut(struct GsmSia *h, char **line, int *status)
{
    struct GPhoneJob *cur;
    int v = 0;
    int old = h->mute;

    GPhoneTask_GetCurrent(h->task, &cur);
    if (GPhoneParse_Char(line, status, '(') == 0) {
        GPhoneParse_UInt(line, status, &v, 0);
        if (v == 1)
            h->mute = 0;
        else
            h->mute = 1;
        if (old != h->mute)
            GsmSia_SendParam(h, 29);
    }
    GPhoneAtReq_Abort(h->atReq);
}

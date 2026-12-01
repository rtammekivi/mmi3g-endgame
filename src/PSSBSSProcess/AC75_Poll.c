/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x15c - 0x4];
    int held;
    char pad160[0x16c - 0x160];
};

struct AC75 {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int : 30;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0x66c - 0x1c];
    char job[0xc50 - 0x66c];
    int slot[7];
    char padc6c[0xcc0 - 0xc6c];
    char actJob[0xd98 - 0xcc0];
    char ind[0xf08 - 0xd98];
    char clccList[0x1064 - 0xf08];
    char at[0x1b08 - 0x1064];
    char at2[4];
};

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int GPhoneSrv_SetActivity(struct GPhoneSrv *s, unsigned int activity) __asm__("FUN_0815caa8");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_SyncActivity(struct AC75 *d) __asm__("FUN_08168ad4");
int GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
void GPhoneClccList_Clear(void *c) __asm__("FUN_081a2554");

int AC75_Poll(struct AC75 *h, int force) __asm__("FUN_08168d8c");

int AC75_Poll(struct AC75 *h, int force)
{
    int n = 0;
    unsigned int held = 0;
    int ret = 30000;
    int service;
    int call = -1;
    struct GPhoneSrvLine *calls = 0;
    struct GPhoneSrvLine *lines = 0;
    int flag = 0;
    int i;
    int dummy;

    GPhoneSrv_GetLines(h->srv, &lines);
    GPhoneSrv_GetCalls(h->srv, &calls);
    service = GPhoneInd_GetValue(h->ind, 0);
    if (GPhoneInd_IsKnown(h->ind, 1) != 0)
        call = GPhoneInd_GetValue(h->ind, 1);
    if (force == 0) {
        for (i = 0; i < 7; i++) {
            if (h->slot[i] == 0 && calls[i].state != 0) {
                GPhoneSrv_SetActivity(h->srv, 1);
                GPhoneJob_Start(h->actJob, 0, 350, 450, 1000, AC75_SyncActivity, h);
                break;
            }
        }
        for (i = 0; i < 7; i++) {
            if (h->slot[i] == 0)
                GPhoneSrv_SetLineState(h->srv, i + 1, 0);
            else {
                n++;
                switch (lines[i].state) {
                case 1:
                    dummy = 1;
                    break;
                case 2:
                    dummy = 2;
                    break;
                case 3:
                    dummy = 3;
                    break;
                case 4:
                    dummy = 4;
                    break;
                case 5:
                    held += lines[i].held == 0;
                    break;
                case 6:
                    dummy = 6;
                    break;
                case 7:
                    dummy = 7;
                    break;
                }
            }
        }
        if (held > 1)
            flag = 1;
        if (!flag) {
            GPhoneSrv_SyncLines(h->srv);
            if (GPhoneJob_GetState(h->job) == 1 && h->indPending) {
                GPhoneJob_Trigger(h->job);
                h->indPending = 0;
            }
            GPhoneAtReq_Cancel(h->at);
        }
    } else
        GPhoneAtReq_Start(h->at);
    GPhoneAtReq_Start(h->at2);
    for (i = 0; i < 7; i++)
        h->slot[i] = 0;
    GPhoneClccList_Clear(h->clccList);
    if (flag)
        ret = 100;
    else if (n != 0 || service > 0 || call > 0)
        ret = 1000;
    return ret;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char *arg;
};

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x24c - 0x8];
    char job[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct MotHfp15 *, unsigned int), struct MotHfp15 *d) __asm__("FUN_081672e4");
void MotHfp15_AtReqDone(struct MotHfp15 *d, unsigned int status) __asm__("FUN_081933bc");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void MotHfp15_SendAt(struct MotHfp15 *d, struct GPhoneReq *r) __asm__("FUN_08193dd4");

void MotHfp15_SendAt(struct MotHfp15 *d, struct GPhoneReq *r)
{
    char *cmd = r->arg;

    if (cmd == 0)
        GPhoneSrv_Dispatch(d->srv, r, 4, 0);
    else if (GPhoneJob_GetState(d->job) == 0
        && FUN_081672e4(d->job, cmd, 1000, 0, 90000, MotHfp15_AtReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
}

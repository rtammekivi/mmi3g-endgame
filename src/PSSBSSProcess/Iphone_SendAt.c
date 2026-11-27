/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char *arg;
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x248 - 0x8];
    char job[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct Iphone *, unsigned int), struct Iphone *d) __asm__("FUN_081672e4");
void Iphone_AtDone(struct Iphone *d, unsigned int status) __asm__("FUN_08199f90");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Iphone_SendAt(struct Iphone *d, struct GPhoneReq *r) __asm__("FUN_0819a460");

void Iphone_SendAt(struct Iphone *d, struct GPhoneReq *r)
{
    char *cmd = r->arg;

    if (cmd == 0)
        GPhoneSrv_Dispatch(d->srv, r, 4, 0);
    else if (GPhoneJob_GetState(d->job) == 0
        && FUN_081672e4(d->job, cmd, 1000, 0, 90000, Iphone_AtDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
}

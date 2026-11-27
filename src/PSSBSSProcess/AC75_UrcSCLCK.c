/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad[76 - 12];
};

struct AC75 {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int : 29;
    char pad4[0x28 - 4];
    struct GPhoneReq chan[2];
    char padc0[0x66c - 0xc0];
    char job[2][32];
    char pad6ac[0x1324 - 0x6ac];
    char lock[4];
};

int FUN_081a65c8(void *l, char **line, struct GPhoneReq *r, void *job, int *status) __asm__("FUN_081a65c8");

void AC75_UrcSCLCK(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d7f0");

void AC75_UrcSCLCK(struct AC75 *d, char **line, int *status, int idx)
{
    FUN_081a65c8(d->lock, line, &d->chan[idx], d->job[idx], status);
    d->b2 = 0;
}

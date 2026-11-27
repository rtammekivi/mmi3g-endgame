/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSiaNum {
    char data[52];
};

struct GsmSiaReq {
    int id;
    int code;
    struct GsmSiaNum *arg;
    unsigned int max;
};

struct GsmSia {
    void *phone;
    void *srv;
    char pad8[0xc - 0x8];
    struct GsmSiaReq req;
    char pad1c[0x58 - 0x1c];
    unsigned short count;
    char pad5a[0x248 - 0x5a];
    char job[0x830 - 0x248];
    char cnum[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void FUN_081a6158(void *c, char **line, int *status, struct GsmSiaNum **out, int a) __asm__("FUN_081a6158");

void GsmSia_UrcCnum(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817efec");

void GsmSia_UrcCnum(struct GsmSia *h, char **line, int *status)
{
    struct GsmSiaReq *req = &h->req;
    unsigned short *count = &h->count;
    struct GsmSiaNum *num = 0;

    if (GPhoneJob_GetState(h->job) != 3 || req->code != 47)
        goto fail;
    if (*count < req->max) {
        num = &req->arg[*count];
        FUN_081a6158(h->cnum, line, status, &num, 0);
    }
    if (num == 0) {
fail:
        *status = 2;
        return;
    }
    (*count)++;
}

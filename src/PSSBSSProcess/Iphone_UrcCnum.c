/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct IphoneNum {
    char data[52];
};

struct IphoneReq {
    int id;
    int code;
    struct IphoneNum *arg;
    unsigned int max;
};

struct Iphone {
    void *phone;
    void *srv;
    char pad8[0xc - 0x8];
    struct IphoneReq req;
    char pad1c[0x58 - 0x1c];
    unsigned short count;
    char pad5a[0x248 - 0x5a];
    char job[0x9b0 - 0x248];
    char cnum[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void FUN_081a6158(void *c, char **line, int *status, struct IphoneNum **out, int a) __asm__("FUN_081a6158");

void Iphone_UrcCnum(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b7e4");

void Iphone_UrcCnum(struct Iphone *h, char **line, int *status)
{
    struct IphoneReq *req = &h->req;
    unsigned short *count = &h->count;
    struct IphoneNum *num = 0;

    if (GPhoneJob_GetState(h->job) != 3 || req->code != 47)
        goto fail;
    if (*count < req->max) {
        num = &req->arg[*count];
        FUN_081a6158(h->cnum, line, status, &num, 0);
    }
    (*count)++;
    if (num == 0) {
fail:
        *status = 2;
    }
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15Num {
    char data[52];
};

struct MotHfp15Req {
    int id;
    int code;
    struct MotHfp15Num *arg;
    unsigned int max;
};

struct MotHfp15 {
    void *phone;
    void *srv;
    char pad8[0xc - 0x8];
    struct MotHfp15Req req;
    char pad1c[0x58 - 0x1c];
    unsigned short count;
    char pad5a[0x24c - 0x5a];
    char job[0x878 - 0x24c];
    char cnum[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void FUN_081a6158(void *c, char **line, int *status, struct MotHfp15Num **out, int a) __asm__("FUN_081a6158");

void MotHfp15_UrcCnum(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_08194e10");

void MotHfp15_UrcCnum(struct MotHfp15 *h, char **line, int *status)
{
    struct MotHfp15Req *req = &h->req;
    unsigned short *count = &h->count;
    struct MotHfp15Num *num = 0;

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

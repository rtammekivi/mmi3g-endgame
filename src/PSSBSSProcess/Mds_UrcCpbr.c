/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MdsPb {
    char pad0[0x1c];
    unsigned int count;
};

struct Mds {
    char pad0[0x14];
    unsigned int state;
    char pad18[0xbb8 - 0x18];
    char pb[0xcbc - 0xbb8];
    struct MdsPb pbinfo;
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08179590() __asm__("FUN_08179590");

void Mds_UrcCpbr(struct Mds *h, char **line, int *status) __asm__("FUN_0817b538");

void Mds_UrcCpbr(struct Mds *h, char **line, int *status)
{
    FUN_081a39f8(h->pb, line, status, FUN_08179590, 0, 0);
    if (h->state == 42) {
        struct MdsPb *p = &h->pbinfo;
        if (p->count > 3)
            p->count = (p->count - 3) >> 1;
        else
            p->count = 0;
    }
}

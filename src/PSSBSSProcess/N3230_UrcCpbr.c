/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x954];
    char pb[4];
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");

void N3230_UrcCpbr(struct N3230 *h, char **line, int *status) __asm__("FUN_08175614");

void N3230_UrcCpbr(struct N3230 *h, char **line, int *status)
{
    FUN_081a39f8(h->pb, line, status, FUN_08046bc4, 0, 0);
}

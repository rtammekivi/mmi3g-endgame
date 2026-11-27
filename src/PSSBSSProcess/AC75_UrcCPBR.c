/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x118c];
    char pb[4];
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");

void AC75_UrcCPBR(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c6c4");

void AC75_UrcCPBR(struct AC75 *d, char **line, int *status)
{
    FUN_081a39f8(d->pb, line, status, FUN_08046bc4, 0, 0);
}

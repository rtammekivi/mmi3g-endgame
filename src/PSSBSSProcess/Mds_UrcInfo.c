/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xb68];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Mds_UrcInfo(struct Mds *h, char **line, int *status) __asm__("FUN_0817c314");

void Mds_UrcInfo(struct Mds *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}

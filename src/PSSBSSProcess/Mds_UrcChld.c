/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0x1b4];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void Mds_UrcChld(struct Mds *h, char **line, int *status) __asm__("FUN_0817aa3c");

void Mds_UrcChld(struct Mds *h, char **line, int *status)
{
    GPhoneFlags_ParseCHLD(h->flags, line, status);
}

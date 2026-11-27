/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xbb8];
    char fbb8[4];
};

void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void Mds_CnmiSeqDone(struct Mds *h) __asm__("FUN_08178a34");

void Mds_CnmiSeqDone(struct Mds *h)
{
    FUN_081a414c(h->fbb8);
}

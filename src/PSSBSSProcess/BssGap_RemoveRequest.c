/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapRequest {
    char *name;
    char pad[52 - 4];
};

struct BssGap {
    char pad00[0x24];
    struct BssGapRequest *reqs;
    int count;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memmove(void *d, const void *s, unsigned int n) __asm__("FUN_08049340");

int BssGap_RemoveRequest(const char *name) __asm__("FUN_081b1ee4");

int BssGap_RemoveRequest(const char *name)
{
    int i;

    for (i = 0; i < bssgap.count; i++) {
        if (StarRec_PAL_strcmp(name, bssgap.reqs[i].name) == 0) {
            internStarRec_PAL_free(bssgap.reqs[i].name);
            if (i < bssgap.count - 1)
                StarRec_PAL_memmove(&bssgap.reqs[i], &bssgap.reqs[i + 1], (bssgap.count - i - 1) * sizeof(struct BssGapRequest));
            bssgap.count--;
            return 1;
        }
    }
    return 0;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapRequest {
    char *name;
    int busy[12];
};

struct BssGap {
    char pad00[0x24];
    struct BssGapRequest *reqs;
    int count;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *internStarRec_PAL_realloc(void *p, unsigned int n) __asm__("FUN_080488f8");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int BssGap_FindName(const char *s) __asm__("FUN_081b1b78");

int BssGap_AddRequest(const char *service, const char *name) __asm__("FUN_081b1c2c");

int BssGap_AddRequest(const char *service, const char *name)
{
    int idx;
    int i;
    struct BssGapRequest *reqs;

    idx = BssGap_FindName(service);
    if (idx < 0)
        return 0;
    for (i = 0; i < bssgap.count; i++)
        if (StarRec_PAL_strcmp(name, bssgap.reqs[i].name) == 0)
            break;
    if (i == bssgap.count) {
        reqs = internStarRec_PAL_realloc(bssgap.reqs, (i + 1) * sizeof(struct BssGapRequest));
        if (reqs == 0)
            return 0;
        bssgap.reqs = reqs;
        reqs[i].name = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1);
        if (bssgap.reqs[i].name == 0)
            return 0;
        StarRec_PAL_strcpy(bssgap.reqs[i].name, name);
        StarRec_PAL_memset(bssgap.reqs[i].busy, 0, sizeof bssgap.reqs[i].busy);
        bssgap.count++;
    }
    bssgap.reqs[i].busy[idx] = 1;
    return 1;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    void *cfg;
    void **dispatcher;
    char *devListFile;
    int bdmRefs;
    void *bdm;
    void *sdap;
};

struct IoConfig {
    void (*cb)(void);
    void *ctx;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

extern const char s_close_bdm_inval[] __asm__("s_0835d0c0");
extern const char s_close_bdm_fail[] __asm__("s_0835d0f4");
extern const char s_dev_bdm[] __asm__("s_0835d11c");
extern const char s_open_bdm_fail[] __asm__("s_0835d130");
extern const char s_close_sdap_inval[] __asm__("s_0835d150");
extern const char s_close_sdap_fail[] __asm__("s_0835d184");

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int io_close(void *io) __asm__("FUN_081d8098");
void *io_open(const char *path, void *config) __asm__("FUN_081d8018");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int BssGap_StrDup(const char *s, char **out) __asm__("FUN_081a97d4");
int BssGap_CloseBDM(void) __asm__("FUN_081a9828");
int BssGap_OpenBDM(void) __asm__("FUN_081a9898");
int BssGap_CloseSDAP(void) __asm__("FUN_081a9900");
int BssGap_CompareName(void *a, const char *b) __asm__("FUN_081a9958");

int BssGap_StrDup(const char *s, char **out)
{
    int ret = 0;
    char *p = internStarRec_PAL_calloc(StarRec_PAL_strlen(s) + 1, 1);
    if (p != 0) {
        StarRec_PAL_strcpy(p, s);
        ret = 1;
        *out = p;
    }
    return ret;
}

int BssGap_CloseBDM(void)
{
    int ret = 0;
    if (bssgap.bdmRefs > 1) {
        bssgap.bdmRefs--;
        ret = 1;
    } else if (bssgap.bdm == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_close_bdm_inval);
    else if (io_close(bssgap.bdm) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_close_bdm_fail);
    else {
        bssgap.bdm = 0;
        bssgap.bdmRefs--;
        ret = 1;
    }
    return ret;
}

int BssGap_OpenBDM(void)
{
    struct BssGap *g = &bssgap;
    int ret = 0;
    struct IoConfig c;
    if (g->bdmRefs <= 0) {
        c.cb = BssGap_BdmCallback;
        c.ctx = g;
        g->bdm = io_open(s_dev_bdm, &c);
        if (g->bdm == 0)
            CDispatcher_SendError2Router(g->owner, s_open_bdm_fail);
        else {
            g->bdmRefs++;
            ret = 1;
        }
    } else {
        g->bdmRefs++;
        ret = 1;
    }
    return ret;
}

int BssGap_CloseSDAP(void)
{
    int ret = 0;
    if (bssgap.sdap == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_close_sdap_inval);
    else if (io_close(bssgap.sdap) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_close_sdap_fail);
    else {
        bssgap.sdap = 0;
        ret = 1;
    }
    return ret;
}

struct NameEntry {
    int pad;
    char name[4];
};

int BssGap_CompareName(void *a, const char *b)
{
    struct NameEntry *e = a;
    int ret = 1;
    if (e != 0 && e->name != 0 && b != 0)
        ret = StarRec_PAL_strcmp(e->name, b);
    return ret;
}

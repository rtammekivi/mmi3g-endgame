/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0x4c - 0x04];
    int f4c;
    char pad50[0x54 - 0x50];
    int f54;
    int f58;
    int f5c;
    void *f60;
    char f64[0xdc - 0x64];
    int type;
    char pade0[0xe8 - 0xe0];
    int fe8;
    int fec;
    char padf0[0x164 - 0xf0];
    char addr[1];
};

struct VCardParserData {
    char pad0000[0x363c - 0x2014];
    int f363c;
    char pad3640[0x40d0 - 0x3640];
};

struct VCardParser {
    int type;
    char buf4[0x801];
    char buf805[0x1001];
    char pad1806[0x2008 - 0x1806];
    int f2008;
    int f200c;
    int f2010;
    struct VCardParserData data;
    int f40d0;
    void *f40d4;
    int f40d8;
    void *f40dc;
    char *f40e0;
    char buf[100];
    int f4148;
    int f414c;
    int f4150;
    int f4154;
    int f4158;
    int f415c;
    int f4160;
};

extern const char msg_invalid[] __asm__("s_08266c90");
extern const char msg_initFailed[] __asm__("s_08266ccc");
extern const char str_addr[] __asm__("s_08266d0c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int VCard_init(void) __asm__("FUN_080aebc8");

int DataAccess_VCardParserInit(struct DataAccess *da, struct VCardParser *p) __asm__("FUN_08063740");

int DataAccess_VCardParserInit(struct DataAccess *da, struct VCardParser *p)
{
    int ret = 0;

    if (da == 0 || da->owner == 0)
        ret = 1;
    else if (p == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_invalid);
    }
    p->type = da->type;
    StarRec_PAL_memset(p->buf4, 0, sizeof(p->buf4));
    p->f2008 = 0;
    StarRec_PAL_memset(p->buf805, 0, sizeof(p->buf805));
    p->f200c = 0;
    p->f2010 = 0;
    StarRec_PAL_memset(&p->data, 0, sizeof(p->data));
    p->f40dc = da->f60;
    p->f40d4 = 0;
    p->f40e0 = da->f64;
    if (da->type == 3) {
        p->f40d8 = da->f54;
        p->f40d0 = da->f5c;
    } else if (da->type == 4) {
        p->f40d8 = da->f58;
        p->f40d0 = da->f5c;
    } else if (da->type == 0) {
        p->f40d8 = da->f4c;
        p->f40d0 = 1;
    } else if (da->type == 5) {
        p->f40d8 = 1;
        p->f40d0 = da->f5c;
    } else if (da->type == 6) {
        p->f40d8 = da->f4c;
        p->f40d0 = 1;
    }
    if (VCard_init() < 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_initFailed);
    }
    da->fe8 = 0;
    da->fec = 0;
    p->f414c = 59;
    p->f4148 = 0;
    p->f4150 = 71;
    p->f4154 = 0;
    p->f4158 = 0;
    p->f415c = 40;
    p->f4160 = 0;
    if (StarRec_PAL_strstr(da->addr, str_addr) != 0)
        p->data.f363c = 3;
    else
        p->data.f363c = 0;
    return ret;
}

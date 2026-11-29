/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

struct VCardParser {
    char pad0000[0x363c];
    int f363c;
    char pad3640[0x40e4 - 0x3640];
    char buf[100];
    int f4148;
    int f414c;
    int f4150;
    int f4154;
    int f4158;
    int f415c;
    int f4160;
};

extern const char msg_invalid[] __asm__("s_08266d18");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int DataAccess_VCardParserDeInit(struct DataAccess *da, struct VCardParser *p) __asm__("FUN_0806388c");

int DataAccess_VCardParserDeInit(struct DataAccess *da, struct VCardParser *p)
{
    int ret = 0;

    if (da == 0 || da->owner == 0)
        ret = 1;
    else if (p == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_invalid);
    }
    StarRec_PAL_memset(p->buf, 0, sizeof(p->buf));
    p->f363c = 0;
    p->f4148 = 71;
    p->f414c = 71;
    p->f4150 = 71;
    p->f4154 = 0;
    p->f4158 = 0;
    p->f415c = 40;
    p->f4160 = 0;
    return ret;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0xe8 - 0x04];
    int entryCount;
};

struct VCProp {
    char pad0[8];
    int key;
};

struct VCParseResult {
    void *first;
    struct VCProp *pCurrentProp;
    void *last;
    void *pState;
    char name[40];
    char fn[40];
    char tel[0x720];
    char email[0x720];
    int cls;
    char note[16];
    char padeb4[0xf2c - 0xeb4];
    char bday[6];
    char adr[0x307];
    char org[0x305];
};

struct VCParser {
    int x0;
    char line[0x801];
    char buf[0x1001];
    char pad1806[0x2008 - 0x1806];
    unsigned int readLen;
    unsigned int dataLen;
    char *remain;
    struct VCParseResult result;
    char pad3554[0x408c - 0x3554];
    int complete;
    char pad4090[0x40d4 - 0x4090];
    int buffered;
    int codec;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int dproto_FreeList(void *head) __asm__("FUN_080aec34");
int DataAccess_AllocateParseBuffer(struct DataAccess *da, int codec, const char *data, unsigned int len,
                                   char **ppParseBuf, unsigned int *pParseLen) __asm__("FUN_080635d0");
int VCard_parseVCard(struct DataAccess *da, int mode, char *buf, unsigned int len, void *state,
                     struct VCParseResult *result, char **next, unsigned int *nextLen) __asm__("FUN_080b01cc");
int DataAccess_DeviceData_VCEntryEvent(struct DataAccess *da, int data, int type, int key, int complete, int count,
                                       struct VCParser *parser) __asm__("FUN_08068744");

extern const char msg_badParser[] __asm__("s_0826d8c8");
extern const char msg_allocFailed[] __asm__("s_0826d90c");
extern const char msg_parseFailed[] __asm__("s_0826d968");
extern const char msg_badProp[] __asm__("s_0826d9b8");
extern const char msg_entryFailed[] __asm__("s_0826da08");
extern const char msg_copyFailed[] __asm__("s_0826da68");

int DataAccess_VCardParser_DeviceData(struct DataAccess *da, struct VCParser *parser, int mode) __asm__("FUN_08068cf4");

#define EV(type, prop, count) \
    r = DataAccess_DeviceData_VCEntryEvent(da, parser->result.pCurrentProp->key, type, prop, parser->complete, count, \
                                           parser); \
    if (r != 0) { \
        ret = 1; \
        CDispatcher_SendError2Router(da->owner, msg_entryFailed); \
    }

int DataAccess_VCardParser_DeviceData(struct DataAccess *da, struct VCParser *parser, int mode)
{
    int ret = 0;
    char *parseBuf = 0;
    unsigned int parseLen = 0;
    char *next = 0;
    unsigned int nextLen = 0;
    int ctx = 0;
    void *state = &ctx;
    int done = 0;
    int incomplete = 0;
    char *cur;
    unsigned int curLen;
    char *rest;
    unsigned int total;
    unsigned int restLen;
    int r;

    if (da == 0)
        ret = 1;
    else if (da->owner == 0)
        ret = 1;
    else if (parser == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badParser);
    }

    if (mode == 0) {
        if (DataAccess_AllocateParseBuffer(da, parser->codec, parser->buf, parser->dataLen, &parseBuf, &parseLen)
            != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_allocFailed);
        }
    } else {
        if (DataAccess_AllocateParseBuffer(da, parser->codec, parser->buf, parser->dataLen, &parseBuf, &parseLen)
            != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_allocFailed);
        }
        parser->buffered = 0;
    }

    r = 0;
    cur = parseBuf;
    curLen = parseLen;
    StarRec_PAL_memset(parser->result.name, 0, sizeof parser->result.name);
    StarRec_PAL_memset(parser->result.fn, 0, sizeof parser->result.fn);
    StarRec_PAL_memset(parser->result.tel, 0, sizeof parser->result.tel);
    StarRec_PAL_memset(parser->result.email, 0, sizeof parser->result.email);
    parser->result.cls = 0;
    StarRec_PAL_memset(parser->result.note, 0, sizeof parser->result.note);
    StarRec_PAL_memset(parser->result.bday, 0, sizeof parser->result.bday);
    StarRec_PAL_memset(parser->result.adr, 0, sizeof parser->result.adr);
    StarRec_PAL_memset(parser->result.org, 0, sizeof parser->result.org);
    rest = parser->buf;
    restLen = 0;
    total = 0;

    while (done == 0) {
        r = VCard_parseVCard(da, mode, cur, curLen, state, &parser->result, &next, &nextLen);
        if (r != 0) {
            if (r == -1) {
                if (parser->codec == 0) {
                    rest = parser->buf + (parseLen - nextLen) * 2;
                    restLen = parseLen * 2;
                } else if (parser->codec == 1) {
                    rest = parser->buf + (parseLen - nextLen);
                    restLen = parseLen * 2;
                }
                incomplete = 1;
                done = 1;
            } else {
                done = 1;
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_parseFailed);
            }
        } else {
            if (parser->result.pCurrentProp == 0) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_badProp);
            }
            switch (parser->result.pCurrentProp->key) {
            case 0: EV(0, 0, da->entryCount); break;
            case 1:
                da->entryCount++;
                EV(0, 1, da->entryCount);
                break;
            case 2: EV(1, 2, da->entryCount); break;
            case 3: EV(1, 3, da->entryCount); break;
            case 4: EV(1, 4, da->entryCount); break;
            case 5: EV(1, 5, da->entryCount); break;
            case 6: EV(1, 6, da->entryCount); break;
            case 7: case 35: EV(1, 7, da->entryCount); break;
            case 8: EV(1, 9, da->entryCount); break;
            case 9: EV(1, 25, da->entryCount); break;
            case 10: EV(1, 10, da->entryCount); break;
            case 11: EV(1, 11, da->entryCount); break;
            case 12: EV(1, 12, da->entryCount); break;
            case 13: EV(1, 20, da->entryCount); break;
            case 14: EV(1, 21, da->entryCount); break;
            case 15: EV(1, 22, da->entryCount); break;
            case 16: EV(1, 16, da->entryCount); break;
            case 17: EV(1, 17, da->entryCount); break;
            case 18: EV(1, 24, da->entryCount); break;
            case 19: EV(1, 13, da->entryCount); break;
            case 20: EV(1, 26, da->entryCount); break;
            case 21: case 36: EV(1, 14, da->entryCount); break;
            case 22: EV(1, 15, da->entryCount); break;
            case 23: EV(1, 19, da->entryCount); break;
            case 24: EV(1, 27, da->entryCount); break;
            case 25: EV(1, 18, da->entryCount); break;
            case 26: EV(1, 28, da->entryCount); break;
            case 27: EV(1, 29, da->entryCount); break;
            case 28: EV(1, 30, da->entryCount); break;
            case 29: EV(1, 31, da->entryCount); break;
            case 30: EV(1, 32, da->entryCount); break;
            case 31: EV(1, 33, da->entryCount); break;
            case 32: EV(1, 34, da->entryCount); break;
            case 33: EV(1, 35, da->entryCount); break;
            case 34: EV(1, 23, da->entryCount); break;
            case 37: EV(1, 36, da->entryCount); break;
            case 38: break;
            default: EV(1, 40, da->entryCount); break;
            }
            if (parser->codec == 0)
                restLen = (parseLen - nextLen) * 2;
            else if (parser->codec == 1)
                restLen = parseLen - nextLen;
            rest = parser->buf + restLen;
            total += parser->readLen;
            if (total == parser->dataLen)
                done = 1;
            cur = next;
            curLen = nextLen;
            state = parser->result.pState;
            if (nextLen == 0)
                done = 1;
        }

        if (mode == 1 && incomplete == 1) {
            if (rest != 0 && parser->buf != 0 && restLen <= 0x1001) {
                unsigned int len = StarRec_PAL_strlen(rest);

                if (len <= 0x800) {
                    StarRec_PAL_memset(parser->line, 0, sizeof parser->line);
                    StarRec_PAL_strncpy(parser->line, rest, len);
                    StarRec_PAL_memset(parser->buf, 0, sizeof parser->buf);
                    StarRec_PAL_strncpy(parser->buf, parser->line, len);
                    parser->dataLen = StarRec_PAL_strlen(parser->buf);
                } else {
                    char *dst = parser->line + len + 1;

                    StarRec_PAL_memset(parser->line, 0, sizeof parser->line);
                    StarRec_PAL_strncpy(parser->line, parser->remain, len);
                    StarRec_PAL_memset(parser->buf, 0, sizeof parser->buf);
                    StarRec_PAL_strncpy(dst, parser->line, 0x800);
                    parser->dataLen = StarRec_PAL_strlen(parser->buf);
                }
                parser->buffered = 1;
            } else {
                parser->readLen = 0;
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_copyFailed);
            }
        }
    }

    StarRec_PAL_memset(parser->line, 0, sizeof parser->line);
    parser->readLen = 0;
    if (incomplete != 1 || mode == 0) {
        StarRec_PAL_memset(parser->buf, 0, sizeof parser->buf);
        parser->dataLen = 0;
    }
    if (parser->result.first != 0) {
        state = &parser->result;
        if (state != 0) {
            dproto_FreeList(state);
            parser->result.first = 0;
            parser->result.pCurrentProp = 0;
            parser->result.last = 0;
            parser->result.pState = 0;
        }
    }
    if (parseBuf != 0) {
        internStarRec_PAL_free(parseBuf);
        parseBuf = 0;
    }
    return ret;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PBSession {
    char pad00[0x24];
    char luid[1];
};

struct DataAccess {
    void *owner;
    char pad004[0xe8 - 0x004];
    unsigned int entryCount;
    int numberCount;
    char padf0[0x154 - 0x0f0];
    void *oppObject;
    char pad158[0x15c - 0x158];
    struct PBSession *session;
};

struct VCProp {
    char pad0[8];
    int key;
};

struct VCNumber {
    char number[0x44];
    int type;
};

struct VCPBEntry {
    char name[0x104];
    struct VCNumber numbers[10];
};

struct VCParseResult {
    void *first;
    struct VCProp *pCurrentProp;
    void *last;
    void *pState;
    char name[40];
    char fn[40];
    union {
        char tel[0x720];
        struct VCPBEntry pb;
    } u;
    char email[0x720];
    int cls;
    char luid[16];
};

struct VCParser {
    int type;
    char line[0x801];
    char buf[0x1001];
    char pad1806[0x2008 - 0x1806];
    unsigned int readLen;
    unsigned int dataLen;
    char *remain;
    struct VCParseResult result;
    char pad2ec8[0x40d4 - 0x2ec8];
    int buffered;
    int codec;
};

struct PBEntry {
    char name[0x101];
    char number[65];
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int dproto_FreeList(void *head) __asm__("FUN_080aec34");
int DataAccess_AllocateParseBuffer(struct DataAccess *da, int codec, const char *data, unsigned int len,
                                   char **ppParseBuf, unsigned int *pParseLen) __asm__("FUN_080635d0");
int VCard_parseVCard(struct DataAccess *da, int mode, char *buf, unsigned int len, void *state,
                     struct VCParseResult *result, char **next, unsigned int *nextLen) __asm__("FUN_080b0fac");
int DataAccess_SendEvnt_OppData(struct DataAccess *da, int status, void *pOppObject, const char *pData,
                                unsigned int dataLen) __asm__("FUN_080bbbb4");
int DataAccess_Handle_PBEntryEvent(struct DataAccess *da, int type, struct PBEntry *entry, unsigned int index,
                                   struct VCParseResult *result) __asm__("FUN_08069a7c");

extern const char msg_badParser[] __asm__("s_08266d58");
extern const char msg_allocFailed[] __asm__("s_08266d9c");
extern const char msg_parseFailed[] __asm__("s_08266df8");
extern const char msg_badProp[] __asm__("s_08266e48");
extern const char msg_memcpyFailed[] __asm__("s_08266e94");
extern const char msg_oppDataFailed[] __asm__("s_08266ee4");
extern const char msg_nameFailed[] __asm__("s_08266f3c");
extern const char msg_numberNFailed[] __asm__("s_08266f88");
extern const char msg_numberFailed[] __asm__("s_08266fd8");
extern const char msg_luidFailed[] __asm__("s_08267028");
extern const char msg_entryFailed[] __asm__("s_08267070");
extern const char msg_streamBroken[] __asm__("s_082670cc");
extern const char msg_copyFailed[] __asm__("s_08267108");

int DataAccess_VCardParser_Phonebook(struct DataAccess *da, struct VCParser *parser, int mode) __asm__("FUN_08063900");

int DataAccess_VCardParser_Phonebook(struct DataAccess *da, struct VCParser *parser, int mode)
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
    int isEntry = 1;
    char *cur;
    unsigned int curLen;
    char *rest;
    unsigned int total;
    unsigned int restLen;
    struct PBEntry entry;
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
    parser->result.first = 0;
    parser->result.pCurrentProp = 0;
    parser->result.pState = 0;
    StarRec_PAL_memset(parser->result.name, 0, sizeof parser->result.name);
    StarRec_PAL_memset(parser->result.fn, 0, sizeof parser->result.fn);
    StarRec_PAL_memset(parser->result.u.tel, 0, sizeof parser->result.u.tel);
    StarRec_PAL_memset(parser->result.email, 0, sizeof parser->result.email);
    parser->result.cls = 0;
    StarRec_PAL_memset(parser->result.luid, 0, sizeof parser->result.luid);
    rest = parser->buf;
    restLen = 0;
    total = 0;

    while (done == 0) {
        r = VCard_parseVCard(da, mode, cur, curLen, state, &parser->result, &next, &nextLen);
        if (r != 0) {
            if (r == -1) {
                if (parser->codec == 0)
                    restLen = parseLen * 2;
                else if (parser->codec == 1)
                    restLen = parseLen;
                incomplete = 1;
                done = 1;
                isEntry = 1;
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
            case 0:
                isEntry = 0;
                StarRec_PAL_memset(parser->result.name, 0, sizeof parser->result.name);
                StarRec_PAL_memset(parser->result.u.tel, 0, 0x26c);
                StarRec_PAL_memset(parser->result.fn, 0, sizeof parser->result.fn);
                StarRec_PAL_memset(parser->result.email, 0, 0x26c);
                break;
            case 1:
                if (parser->codec == 0) {
                    restLen = parseLen;
                    restLen = (restLen - nextLen) * 2;
                } else if (parser->codec == 1) {
                    restLen = parseLen;
                    restLen = restLen - nextLen;
                }
                isEntry = 1;
                break;
            case 2: case 3: case 4: isEntry = 0; break;
            case 5: case 12: isEntry = 0; break;
            case 6: case 19: isEntry = 0; break;
            case 7: case 21: case 35: case 36: isEntry = 0; break;
            case 8: case 22: isEntry = 0; break;
            default: isEntry = 0; break;
            }
            cur = next;
            curLen = nextLen;
            state = parser->result.pState;
            if (curLen == 0)
                done = 1;
        }

        if (incomplete == 0) {
            if (mode == 0) {
                if (isEntry == 1) {
                    da->entryCount++;
                    if (parser->dataLen != 0) {
                        if (rest != 0 && parser->buf != 0 && restLen <= 0x7ff) {
                            parser->readLen = parser->buf + restLen - rest;
                            StarRec_PAL_memset(parser->line, 0, sizeof parser->line);
                            StarRec_PAL_memcpy(parser->line, rest, parser->readLen);
                        } else {
                            parser->readLen = 0;
                            ret = 1;
                            CDispatcher_SendError2Router(da->owner, msg_memcpyFailed);
                        }
                        if (parser->type == 3) {
                            if (DataAccess_SendEvnt_OppData(da, 0, da->oppObject, parser->line, parser->readLen)
                                != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(da->owner, msg_oppDataFailed);
                            }
                        }
                        rest = (char *)parser + restLen;
                        rest += 0x805;
                        total += parser->readLen;
                        if (total == parser->dataLen)
                            done = 1;
                    }
                }
            } else if (isEntry == 1) {
                struct VCPBEntry *pe;
                unsigned int i;
                int kind;

                da->entryCount++;
                pe = &parser->result.u.pb;
                StarRec_PAL_memset(&entry, 0, sizeof entry);
                if (pe->name[0] != 0 && StarRec_PAL_strcpy(entry.name, pe->name) == 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(da->owner, msg_nameFailed);
                }
                for (i = 0; i < 10; i++) {
                    if (pe->numbers[i].number[0] != 0) {
                        da->numberCount++;
                        if (da->entryCount == 1 && da->numberCount == 1)
                            kind = 0;
                        else
                            kind = 1;
                        entry.type = pe->numbers[i].type;
                        StarRec_PAL_memset(entry.number, 0, sizeof entry.number);
                        if (StarRec_PAL_strlen(pe->numbers[i].number) > 63) {
                            if (StarRec_PAL_strncpy(entry.number, pe->numbers[i].number, 64) == 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(da->owner, msg_numberNFailed);
                            }
                        } else if (StarRec_PAL_strcpy(entry.number, pe->numbers[i].number) == 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(da->owner, msg_numberFailed);
                        }
                        if (ret == 1)
                            continue;
                        if (parser->type == 5) {
                            char *luid = da->session->luid;

                            if (StarRec_PAL_strncpy(parser->result.luid, luid, StarRec_PAL_strlen(luid)) == 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(da->owner, msg_luidFailed);
                            }
                        }
                        if (parser->type == 3 || parser->type == 4 || parser->type == 0 || parser->type == 5) {
                            if (DataAccess_Handle_PBEntryEvent(da, kind, &entry, da->entryCount, &parser->result)
                                != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(da->owner, msg_entryFailed);
                            }
                        }
                    }
                }
                rest = parser->buf + restLen;
                total += parser->readLen;
            }
        } else {
            CDispatcher_SendInfo2Router(da->owner, msg_streamBroken);
            if (mode == 0) {
                if (isEntry == 1 && parser->dataLen != 0) {
                    if (rest != 0 && parser->buf != 0 && restLen <= 0x7ff) {
                        parser->readLen = parser->buf + restLen - rest;
                        StarRec_PAL_memset(parser->line, 0, sizeof parser->line);
                        StarRec_PAL_memcpy(parser->line, rest, parser->readLen);
                    } else {
                        parser->readLen = 0;
                        ret = 1;
                        CDispatcher_SendError2Router(da->owner, msg_memcpyFailed);
                    }
                    if (parser->type == 3) {
                        if (DataAccess_SendEvnt_OppData(da, 0, da->oppObject, parser->line, parser->readLen) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(da->owner, msg_oppDataFailed);
                        }
                    }
                }
            } else {
                if (rest != 0 && parser->buf != 0 && restLen <= 0x1000) {
                    unsigned int len = parser->buf + restLen - rest;

                    if (len <= 0x7ff) {
                        StarRec_PAL_memset(parser->line, 0, sizeof parser->line);
                        StarRec_PAL_strncpy(parser->line, rest, len);
                        StarRec_PAL_memset(parser->buf, 0, sizeof parser->buf);
                        StarRec_PAL_strncpy(parser->buf, parser->line, len);
                        parser->dataLen = StarRec_PAL_strlen(parser->buf);
                    } else {
                        len = StarRec_PAL_strlen(parser->remain);
                        StarRec_PAL_memset(parser->line, 0, sizeof parser->line);
                        StarRec_PAL_strncpy(parser->line, parser->remain, len);
                        StarRec_PAL_memset(parser->buf, 0, sizeof parser->buf);
                        StarRec_PAL_strncpy(parser->buf, parser->line, len);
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
    }

    StarRec_PAL_memset(parser->line, 0, sizeof parser->line);
    parser->readLen = 0;
    if (incomplete != 1 || mode == 0) {
        StarRec_PAL_memset(parser->buf, 0, sizeof parser->buf);
        parser->dataLen = 0;
    }
    state = &parser->result;
    if (state != 0)
        dproto_FreeList(state);
    if (parseBuf != 0) {
        internStarRec_PAL_free(parseBuf);
        parseBuf = 0;
    }
    return ret;
}

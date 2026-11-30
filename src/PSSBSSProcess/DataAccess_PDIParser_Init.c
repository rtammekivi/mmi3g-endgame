/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    int (*Create)(void *user, void *callback, void *buf, unsigned int charset, unsigned int encoding, void **out);
    int (*Destroy)(void **obj);
    int (*Reset)(void *obj);
    void *fn[7];
} PDIInterface;

struct DataAccess {
    void *owner;
    char pad004[0x164 - 0x004];
    char addr[0x18c - 0x164];
    PDIInterface iface;
    void *pdiParser;
    void *callback;
    char f1bc[0xbc];
    unsigned int charset;
    unsigned int encoding;
    char f280[28];
};

extern const char msg_badCallback[] __asm__("s_0826e3b0");
extern const char msg_badEncoding[] __asm__("s_0826e3f4");
extern const char msg_badCharset[] __asm__("s_0826e438");
extern const char addr_00A0B0[] __asm__("s_0826e478");
extern const char pdi_version[] __asm__("s_0826e484");
extern const char msg_getIfFailed[] __asm__("s_0826e48c");
extern const char msg_initFailed[] __asm__("s_0826e4d8");
extern const char msg_resetFailed[] __asm__("s_0826e51c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
PDIInterface PDIParser_GetInterface(const char *version, int *ok) __asm__("FUN_08047cb8");

int DataAccess_PDIParser_Init(struct DataAccess *m, void *callback, unsigned int encoding, unsigned int charset) __asm__("FUN_08069e48");

int DataAccess_PDIParser_Init(struct DataAccess *m, void *callback, unsigned int encoding, unsigned int charset)
{
    int ret = 0;
    int ok = 0;

    if (m == 0)
        ret = 1;
    else if (m->owner == 0)
        ret = 1;
    else if (callback == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badCallback);
    } else if (encoding > 4) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badEncoding);
    } else if (charset > 8) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badCharset);
    } else {
        if (StarRec_PAL_strstr(m->addr, addr_00A0B0) != 0)
            charset = 8;
        if (m->pdiParser == 0) {
            m->iface = PDIParser_GetInterface(pdi_version, &ok);
            if (ok == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_getIfFailed);
            } else {
                StarRec_PAL_memset(m->f1bc, 0, sizeof(m->f1bc));
                m->callback = callback;
                m->charset = charset;
                m->encoding = encoding;
                StarRec_PAL_memset(m->f280, 0, sizeof(m->f280));
                if (m->iface.Create(m, m->callback, m->f1bc, m->charset, m->encoding, &m->pdiParser) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_initFailed);
                }
            }
        } else {
            StarRec_PAL_memset(m->f1bc, 0, sizeof(m->f1bc));
            m->charset = charset;
            m->encoding = encoding;
            m->callback = callback;
            StarRec_PAL_memset(m->f280, 0, sizeof(m->f280));
            if (m->iface.Reset(m->pdiParser) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_resetFailed);
            }
        }
    }
    return ret;
}

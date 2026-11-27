/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscSmsEntry {
    unsigned int index;
    unsigned int stat;
    char addr[44];
    char pdu[0x124 - 0x34];
    unsigned int len;
};

struct PscSmsReq {
    unsigned int index;
    int cls;
    struct PscSmsEntry *list;
};

struct PscSlot {
    int id;
    int code;
    struct PscSmsReq req;
};

struct Psc {
    unsigned int flags;
    char pad4[0xc - 0x4];
    struct PscSlot slot;
    char pad20[0x39c - 0x20];
    int jobState;
};

struct PscCmgrText {
    char stat[15];
    char oa[40];
    char scts[30];
    char data[400];
};

struct PscSmsAddr {
    unsigned char len;
    unsigned char type;
    unsigned char digits[10];
};

struct PscScts {
    int f[7];
};

struct PscUserData {
    unsigned int len;
    int part;
    int udhi;
    char data[160];
    unsigned int bytes;
};

extern const char empty[] __asm__("d_08357c2a+2");
extern const char s_ucs2[] __asm__("s_08357c48");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int SmsPdu_EncodeAddress(const char *number, unsigned char noType, struct PscSmsAddr *out) __asm__("FUN_0815a6ec");
int Psc_ParseScts(const char *s, struct PscScts *ts) __asm__("FUN_081809b8");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int FUN_08046bc4(const char *src, int len, char *dst, int max) __asm__("FUN_08046bc4");
int FUN_080485cc(const char *src, int len, char *dst, int max) __asm__("FUN_080485cc");
int FUN_080484ec(const char *src, char *dst, int max, int repl) __asm__("FUN_080484ec");
int FUN_0815a908(const char *src, unsigned int len, char *dst, int max) __asm__("FUN_0815a908");
int Sms_HasPartPrefix(const char *s) __asm__("FUN_0815a998");
int FUN_08159848(char *pdu, int a, int b, int c, int d, struct PscSmsAddr *addr, int e, struct PscScts *ts, struct PscUserData *ud) __asm__("FUN_08159848");
int Psc_SmsStatusFromName(const char *name, unsigned int *status) __asm__("FUN_0818093c");

void Psc_UrcPmgr(struct Psc *d, char **p, int *status) __asm__("FUN_0818449c");

void Psc_UrcPmgr(struct Psc *d, char **p, int *status)
{
    struct PscCmgrText rec;
    struct PscSmsAddr addr;
    struct PscScts ts;
    struct PscUserData ud;
    char cs[10];
    char utf[0x2c1];
    char gsm[0xb0];
    struct PscSlot *slot = &d->slot;
    struct PscSmsReq *req = &slot->req;
    char *pcs;

    pcs = cs;
    pcs[0] = empty[0];
    memset(pcs + 1, 0, sizeof cs - 1);
    if (d->jobState != 3 || slot->code != 54)
        return;
    if (req->list != 0) {
        if (**p == '"') {
            GPhoneParse_QuotedString(p, status, rec.stat, sizeof rec.stat, ',');
            GPhoneParse_QuotedString(p, status, rec.oa, sizeof rec.oa, ',');
            (*p)++;
            GPhoneParse_QuotedString(p, status, rec.scts, sizeof rec.scts, ',');
            GPhoneParse_QuotedString(p, status, cs, sizeof cs, ',');
            *p += 2;
            GPhoneParse_String(p, status, rec.data, sizeof rec.data, '\r');
        } else
            *status = 2;
    } else
        *status = 2;
    if (*status != 1)
        return;
    StarRec_PAL_memset(utf, 0, sizeof utf);
    StarRec_PAL_memset(gsm, 0, sizeof gsm);
    rec.oa[20] = 0;
    SmsPdu_EncodeAddress(rec.oa, 0, &addr);
    Psc_ParseScts(rec.scts, &ts);
    ud.udhi = 0;
    if (StarRec_PAL_strcmp(cs, s_ucs2) == 0)
        FUN_08046bc4(rec.data, -1, utf, sizeof utf);
    else
        FUN_080485cc(rec.data, -1, utf, sizeof utf);
    FUN_080484ec(utf, gsm, sizeof gsm, '_');
    FUN_0815a908(gsm, StarRec_PAL_strlen(gsm), ud.data, 0x9f);
    ud.len = StarRec_PAL_strlen(gsm);
    ud.part = Sms_HasPartPrefix(rec.data);
    ud.bytes = (ud.len * 7 + 7) >> 3;
    FUN_08159848(req->list->pdu, 0, -1, -1, -1, &addr, -1, &ts, &ud);
    req->list->index = req->index;
    Psc_SmsStatusFromName(rec.stat, &req->list->stat);
    req->list->len = ud.bytes;
}

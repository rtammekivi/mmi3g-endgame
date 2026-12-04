/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbEntry {
    unsigned int index;
    char name[0xa1];
    char number[41];
    unsigned int type;
    void *fd4;
    void *arg;
};

struct PbArray {
    void *arg;
    char pad4[0xc - 0x4];
    struct PbEntry *entries;
    unsigned int max;
};

struct GPhoneReq {
    int id;
    int code;
    struct PbArray pb;
};

struct GPhonePb {
    unsigned int open : 1;
    unsigned int noJob : 1;
    unsigned int error : 1;
    unsigned int done : 1;
    unsigned int : 28;
    char pad04[0x14 - 0x04];
    char job[0x34 - 0x14];
    char pad34[0x108 - 0x34];
    int storage;
    char pad10c[0x114 - 0x10c];
    unsigned int first;
    unsigned int last;
    unsigned int numLen;
    unsigned int textLen;
    struct GPhoneReq *req;
    unsigned short count;
};

extern const char s_empty[] __asm__("d_0835a79c");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
unsigned char GPhoneJob_Done(void *j) __asm__("FUN_081673c4");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int GPhoneParse_QuotedText(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163c4c");
int StarRec_UTF8_check(const char *s) __asm__("StarRec_UTF8_check");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

struct PbEntry *GPhonePb_UrcCpbr(struct GPhonePb *p, char **line, int *status,
                                 int (*conv)(const char *in, int len, char *out, int max), int a, int b)
    __asm__("FUN_081a39f8");

struct PbEntry *GPhonePb_UrcCpbr(struct GPhonePb *p, char **line, int *status,
                                 int (*conv)(const char *in, int len, char *out, int max), int a, int b)
{
    struct PbEntry *e = 0;
    char text[0xa1];

    text[0] = s_empty[0];
    memset(text + 1, 0, sizeof text - 1);
    if (GPhoneJob_GetState(p->job) != 3)
        goto fail;
    if (GPhoneParse_Char(line, status, '(') != 0) {
        p->numLen = 0;
        p->textLen = 0;
        if (GPhoneParse_UInt(line, status, &p->first, '-') != 0)
            GPhoneParse_UInt(line, status, &p->last, ')');
        else {
            p->last = p->first;
            GPhoneParse_SkipTo(line, status, ')', 1);
        }
        if (GPhoneParse_Char(line, status, ',') != 0) {
            if ((unsigned char)(**line - '0') <= 9)
                GPhoneParse_UInt(line, status, &p->numLen, 0);
            if (GPhoneParse_Char(line, status, ',') != 0 && (unsigned char)(**line - '0') <= 9)
                GPhoneParse_UInt(line, status, &p->textLen, 0);
        }
        if (*status == 1)
            p->done = 1;
        else {
            p->error = 1;
            p->storage = 12;
        }
    } else if (p->req != 0 && p->req->code == 41) {
        struct PbArray *pb = &p->req->pb;
        unsigned short *count = &p->count;

        if (*count >= pb->max)
            ++*count;
        else {
            e = &pb->entries[*count];
            GPhoneParse_UInt(line, status, &e->index, ',');
            if (**line == '"')
                GPhoneParse_QuotedString(line, status, e->number, sizeof e->number, ',');
            else
                GPhoneParse_String(line, status, e->number, sizeof e->number, ',');
            GPhoneParse_Char(line, status, ',');
            GPhoneParse_UInt(line, status, &e->type, ',');
            if (**line == '"')
                GPhoneParse_QuotedText(line, status, text, sizeof text, ',');
            else
                GPhoneParse_String(line, status, text, sizeof text, 0);
            if (conv != 0) {
                if (conv(text, -1, e->name, sizeof e->name) != 0)
                    e->name[0] = 0;
            } else if (StarRec_UTF8_check(text) != 0)
                StarRec_PAL_strncpy(e->name, text, sizeof e->name);
            e->fd4 = 0;
            e->arg = pb->arg;
            if (*status == 1) {
                if (e->number[0] == 0)
                    e->type = 0x80;
                else if (e->type == 0x91 && e->number[0] != '+') {
                    int i;

                    for (i = sizeof e->number - 2; i > 0; i--)
                        e->number[i] = e->number[i - 1];
                    e->number[0] = '+';
                    e->number[sizeof e->number - 1] = 0;
                }
                ++*count;
            } else {
                p->error = 1;
                StarRec_PAL_memset(e, 0, sizeof *e);
            }
        }
    } else {
fail:
        p->noJob = 1;
        p->storage = 12;
    }
    GPhoneJob_Done(p->job);
    return e;
}

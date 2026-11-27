/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    void *arg;
};

struct GPhoneCnum {
    void *srv;
    void *job;
    unsigned int open : 1;
    unsigned int valid : 1;
    unsigned int : 30;
    int f0c;
    unsigned int delay;
    unsigned int timeout;
    void *ctx;
    void (*cb)(void *ctx);
};

struct GPhoneCnumEntry {
    char number[44];
    unsigned int type;
    unsigned int service;
};

int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");

void GPhoneCnum_Parse(struct GPhoneCnum *n, char **line, int *status, struct GPhoneCnumEntry **out, int *count) __asm__("FUN_081a6158");

void GPhoneCnum_Parse(struct GPhoneCnum *n, char **line, int *status, struct GPhoneCnumEntry **out, int *count)
{
    unsigned int service;
    if (out == 0) {
        *status = 2;
        return;
    }
    if (count != 0)
        *count = 0;
    if (GPhoneParse_Char(line, status, '(') != 0)
        *status = 2;
    else if (GPhoneParse_SkipTo(line, status, 0, ',') != 0
             && GPhoneParse_QuotedString(line, status, (*out)->number, 41, ',') != 0
             && GPhoneParse_UInt(line, status, &(*out)->type, ',') != 0
             && GPhoneParse_SkipTo(line, status, 0, ',') != 0) {
        GPhoneParse_UInt(line, status, &service, ',');
        if (service > 6)
            service = 6;
        (*out)->service = service;
    }
    if (*status == 1)
        n->valid = 1;
    else {
        n->valid = 0;
        *out = 0;
    }
}

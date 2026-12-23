typedef struct ErrModule {
    unsigned short id;
    unsigned short first;
    unsigned short last;
    unsigned short pad;
    const char *name;
    const char **text;
} ErrModule;

extern ErrModule err_modules[] __asm__("d_00081b64") __attribute__((visibility("hidden")));
extern const char *err_end __asm__("d_00081b50") __attribute__((visibility("hidden")));
extern const char *err_text __asm__("d_00081b54") __attribute__((visibility("hidden")));
extern const char *err_in __asm__("d_00081b58") __attribute__((visibility("hidden")));
extern const char *err_sep __asm__("d_00081b5c") __attribute__((visibility("hidden")));
extern const char *err_fatal __asm__("d_00081b60") __attribute__((visibility("hidden")));
extern int StarRec_PAL_strlen(const char *s);
extern char *StarRec_PAL_strcat(char *d, const char *s);
extern int StarRec_PAL_sprintf(char *d, const char *fmt, ...);
extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);

char *err_message(unsigned int code) __asm__("FUN_0002480c");
char *err_message(unsigned int code)
{
    char num[8];
    int found = 1;
    int fatal;
    const char *text = 0;
    int sub;
    ErrModule *m = err_modules;
    unsigned int len = 1;
    unsigned int no;
    ErrModule *q = err_modules;
    unsigned int mod;
    char *buf;

    fatal = code >> 31 & 1;
    sub = code >> 15 & 1;
    mod = code >> 16 & 0x7fff;
    no = code & 0x7fff;

    if (fatal == 1)
        len += StarRec_PAL_strlen(err_fatal);
    else
        buf = 0;
    len += StarRec_PAL_strlen(err_sep);
    if (mod <= 4) {
        if (!sub && mod != 0)
            q = &m[mod];
        else {
            found = 0;
            m += mod;
            q += mod;
        }
        len += StarRec_PAL_strlen(m->name);
        if (m->first > no || m->last < no)
            len += 8;
        if (found == 1) {
            len += StarRec_PAL_strlen(err_in);
            len += StarRec_PAL_strlen(q->name);
        }
        if (m->first <= no && m->last >= no) {
            text = m->text[no];
            len += StarRec_PAL_strlen(err_text);
            len += StarRec_PAL_strlen(text);
        }
    } else {
        len += 8;
        len += StarRec_PAL_strlen(err_in);
        len += 8;
    }
    buf = internStarRec_PAL_calloc(len + StarRec_PAL_strlen(err_end), 1);
    if (fatal == 1)
        StarRec_PAL_strcat(buf, err_fatal);
    if (mod <= 4) {
        StarRec_PAL_strcat(buf, m->name);
        StarRec_PAL_strcat(buf, err_sep);
        if (m->first > no || m->last < no) {
            StarRec_PAL_sprintf(num, " %u  ", no);
            StarRec_PAL_strcat(buf, num);
        }
        if (found == 1) {
            StarRec_PAL_strcat(buf, err_in);
            StarRec_PAL_strcat(buf, q->name);
        }
        if (m->first <= no && m->last >= no) {
            StarRec_PAL_strcat(buf, err_text);
            StarRec_PAL_strcat(buf, text);
        }
    } else {
        StarRec_PAL_strcat(buf, err_sep);
        StarRec_PAL_sprintf(num, " %u  ", no);
        StarRec_PAL_strcat(buf, num);
        StarRec_PAL_strcat(buf, err_in);
        StarRec_PAL_sprintf(num, " %u ", mod);
        StarRec_PAL_strcat(buf, num);
    }
    StarRec_PAL_strcat(buf, err_end);
    return buf;
}

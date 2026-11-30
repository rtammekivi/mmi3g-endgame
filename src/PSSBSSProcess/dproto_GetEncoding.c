/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_param {
    int type;
    int f4;
    int f8;
    const char *value;
    int len;
    struct dproto_param *next;
};

int strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08047db4");

extern const char s_7bit[] __asm__("s_082d2c0c");
extern const char s_8bit[] __asm__("s_082d2c14");
extern const char s_qp[] __asm__("s_082d2c1c");
extern const char s_base64[] __asm__("s_082d2c30");

int dproto_GetEncoding(struct dproto_param *p) __asm__("FUN_080aef84");

int dproto_GetEncoding(struct dproto_param *p)
{
    const char *v;
    int n;

    if (p == 0)
        return 0;
    for (p = p->next; p != 0; p = p->next) {
        if (p->type == 1) {
            n = p->len;
            v = p->value;
            if (strncmp(v, s_7bit, n) == 0)
                return 1;
            if (strncmp(v, s_8bit, n) == 0)
                return 2;
            if (strncmp(v, s_qp, n) == 0)
                return 3;
            if (strncmp(v, s_base64, n) == 0)
                return 4;
            return 5;
        }
    }
    return 0;
}

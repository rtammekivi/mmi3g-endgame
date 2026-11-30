/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusTextEntry {
    char name[64];
    char x40;
    unsigned char kind;
};

struct fbusTextData {
    char data[0x104];
    int len;
    struct fbusTextEntry e[5];
};

struct fbusTextOut {
    char name[0x44];
    int kind;
};

struct fbusText {
    char text[0x104];
    struct fbusTextOut e[5];
};

struct fbusEvent {
    unsigned char type;
    union {
        unsigned char sub;
        struct fbusTextData *text;
        char str[4];
    } u;
    int w8;
    int w12;
};

enum fbusMsgType { FBUS_MSG_ERROR = 12 };

struct fbusInfo {
    int status;
    int code;
    int x8;
};

struct fbusMsg {
    enum fbusMsgType type;
    int mode;
    struct fbusInfo info;
};

struct fbusTransport {
    void (*cb)(struct fbusMsg *msg, void *ctx);
    char name[0x14];
    void *ctx;
    int x1c;
    unsigned int x20;
    int x24;
    int x28;
    int x2c;
    int x30;
    char pad034[0x3c - 0x34];
    struct fbusText *texts;
    char pad040[0x44 - 0x40];
    int textIndex;
    char pad048[0x4c - 0x48];
    struct fbusInfo info;
    unsigned int state;
    char pad05c[0x370 - 0x5c];
    int x370;
};

struct fbusCode {
    const char *name;
    int value;
};

int UTF16_To_UTF8(const char *src, int len, char *dst, int max) __asm__("UTF16_To_UTF8");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *Sms_StrToUpper(char *s) __asm__("FUN_0815aa8c");

extern struct fbusCode fbus_codes[] __asm__("d_083a0808");

void fbusTransport_Notify(struct fbusEvent *ev, struct fbusTransport *t) __asm__("FUN_080c2a58");

void fbusTransport_Notify(struct fbusEvent *ev, struct fbusTransport *t)
{
    struct fbusMsg msg;
    struct fbusText *buf;
    int i, j;

    if (ev == 0 || t == 0)
        return;
    switch (t->state) {
    case 5:
        if (ev->type != 1 || ev->u.sub != 3) {
            t->state = 8;
            msg.type = 12;
        } else {
            t->state = 6;
            msg.type = 1;
        }
        break;
    case 6:
        switch (ev->type) {
        case 1:
            msg.mode = t->x1c;
            switch (ev->u.sub) {
            case 1:
                msg.type = 5;
                break;
            case 2:
                msg.type = 6;
                break;
            default:
                return;
            }
            if (t->x1c == 4) {
                switch (t->x20) {
                case 1:
                    return;
                case 2:
                    t->x20 = 3;
                    return;
                case 4:
                    t->x20 = 5;
                    return;
                }
            } else if (t->x1c == 2 && msg.type == 5) {
                t->x20 = 1;
                msg.info = t->info;
            }
            t->cb(&msg, t->ctx);
            return;
        case 2:
            t->x24 = ev->w12;
            t->x28 = ev->w8;
            t->x2c = 1;
            t->x30 = 0;
            return;
        case 3:
            t->x30 = 1;
            buf = &t->texts[t->textIndex];
            if (UTF16_To_UTF8(ev->u.text->data, ev->u.text->len, buf->text, 0x101) != 0) {
                buf->text[0] = 0;
                j = 0;
                for (i = 0; i < ev->u.text->len; i++) {
                    if (i % 2 > 0) {
                        buf->text[j] = ev->u.text->data[i];
                        j++;
                    }
                    if (j > 64)
                        break;
                }
                buf->text[j] = 0;
            }
            for (i = 0; i < 5; i++) {
                if (ev->u.text->e[i].name[0] != 0) {
                    StarRec_PAL_strcpy(buf->e[i].name, ev->u.text->e[i].name);
                    switch (ev->u.text->e[i].kind) {
                    case 0:
                        buf->e[i].kind = 0;
                        break;
                    case 1:
                        buf->e[i].kind = 1;
                        break;
                    case 2:
                        buf->e[i].kind = 2;
                        break;
                    case 3:
                        buf->e[i].kind = 3;
                        break;
                    case 4:
                        buf->e[i].kind = 4;
                        break;
                    case 5:
                        buf->e[i].kind = 5;
                        break;
                    case 6:
                    case 7:
                        buf->e[i].kind = 7;
                        break;
                    case 8:
                        buf->e[i].kind = 8;
                        break;
                    case 9:
                        buf->e[i].kind = 9;
                        break;
                    default:
                        buf->e[i].kind = 7;
                        break;
                    }
                } else
                    buf->e[i].name[0] = 0;
            }
            msg.type = 3;
            msg.info.status = t->textIndex;
            msg.info.code = t->x370;
            break;
        case 4:
            t->info.status = 2;
            t->info.code = 0;
            for (i = 0; fbus_codes[i].value != 0; i++)
                if (StarRec_PAL_strncmp(Sms_StrToUpper(ev->u.str), fbus_codes[i].name,
                        StarRec_PAL_strlen(ev->u.str)) == 0) {
                    t->info.code = fbus_codes[i].value;
                    break;
                }
            t->info.x8 = 0;
            return;
        default:
            msg.type = 12;
            break;
        }
        break;
    default:
        return;
    }
    msg.mode = t->x1c;
    t->cb(&msg, t->ctx);
}

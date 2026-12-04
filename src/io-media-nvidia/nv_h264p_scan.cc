/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct fy_buf {
    int x0;
    int done;
    char pad8[16];
    unsigned int zeros;
    int epb;
    unsigned char *data;
    int x36;
    int len;
};

struct fy_ctx {
    char pad0[0x4eec];
    int x4eec;
    char pad1[0x7d3c - 0x4eec - 4];
    fy_buf out;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

void fy_emit(fy_parser *p, int len, unsigned char *data) __asm__("FUN_081d4cc0");

void fy_scan(fy_parser *p, unsigned int len, unsigned char *data) __asm__("FUN_081cecc0");

void fy_scan(fy_parser *p, unsigned int len, unsigned char *data)
{
    if (len == 0 || data == 0)
        return;
    fy_ctx *c = &p->ctx;
    if (c->x4eec)
        return;
    unsigned int start = 0;
    unsigned int pos = 0;
    if (c->out.zeros) {
        if (c->out.zeros == 1 && len > 1) {
            if (data[0] == 0) {
                if (data[1] == 1) {
                    if (c->out.done)
                        c->out.done = 0;
                    else {
                        fy_emit(p, c->out.len - 1, c->out.data);
                        c->out.len = 0;
                    }
                    start = 2;
                    pos = 2;
                    c->out.zeros = 0;
                } else if (data[1] == 3) {
                    c->out.zeros = 0;
                    c->out.epb = 1;
                    pos = 2;
                }
            }
        } else if (c->out.zeros > 1) {
            if (data[0] == 1) {
                if (c->out.done)
                    c->out.done = 0;
                else
                    fy_emit(p, c->out.len - 2, c->out.data);
                start = 1;
                pos = 1;
                c->out.zeros = 0;
                c->out.len = 0;
            } else if (data[0] == 3) {
                pos = 1;
                c->out.epb = 1;
                c->out.zeros = 0;
            }
        }
    }
    for (unsigned int i = pos; i < len; i++) {
        unsigned char v = data[i];
        if (v != 0 || c->out.epb != 0) {
            if (c->out.zeros > 1) {
                if (v == 1) {
                    if (c->out.done)
                        c->out.done = 0;
                    else if (c->out.len) {
                        memcpy(c->out.data + c->out.len, data, i);
                        c->out.len += i;
                        fy_emit(p, c->out.len - 2, c->out.data);
                        c->out.len = 0;
                    } else
                        fy_emit(p, i - start - 2, data + start);
                    start = i + 1;
                } else if (v == 3) {
                    len--;
                    if (i < len)
                        memcpy(data + i, data + i + 1, len - i);
                    i--;
                }
            }
            c->out.zeros = 0;
        } else {
            if (c->out.zeros > 1 && c->out.done == 0) {
                if (c->out.len) {
                    memcpy(c->out.data + c->out.len, data, i);
                    c->out.len += i;
                    fy_emit(p, c->out.len - 2, c->out.data);
                    c->out.len = 0;
                } else
                    fy_emit(p, i - start - 2, data + start);
                c->out.done = 1;
            }
            c->out.zeros++;
        }
        c->out.epb = 0;
    }
    unsigned int n = len - start;
    if (n) {
        memcpy(c->out.data + c->out.len, data + start, n);
        c->out.len += n;
    }
}

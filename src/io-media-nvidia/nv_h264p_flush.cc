/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_buf {
    char pad0[32];
    unsigned char *data;
    int x36;
    int len;
};

struct fy_parser {
    char pad0[0x7d80];
    fy_buf out;
};

void fy_emit(fy_parser *p, int len, unsigned char *data) __asm__("FUN_081d4cc0");
void fy_finish(fy_parser *p) __asm__("FUN_081d3300");

void fy_flush(fy_parser *p) __asm__("FUN_081cefe0");

void fy_flush(fy_parser *p)
{
    fy_buf *b = &p->out;
    if (b->len) {
        fy_emit(p, b->len, b->data);
        b->len = 0;
    }
    fy_finish(p);
}

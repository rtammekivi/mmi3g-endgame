/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct List0892440c {
    int count;
    int *at(int i) __asm__("FUN_08924048");
};

struct Out0892440c {
    void add(int *p) __asm__("FUN_09079160");
    void text(const char *s) __asm__("FUN_090790dc");
    void done() __asm__("FUN_09078e58");
};

extern const char s0[] __asm__("s_096d0db0");
extern const char s1[] __asm__("s_096d0dc0");
extern const char s2[] __asm__("s_096d0dd0");
extern const char s3[] __asm__("s_096d0de4");
extern const char s4[] __asm__("s_096d0e00");
extern const char s5[] __asm__("s_096d0e10");

void f0892440c(int, List0892440c *list, Out0892440c *out) __asm__("FUN_0892440c");
void f0892440c(int, List0892440c *list, Out0892440c *out)
{
    for (int i = 0; i < list->count; i++) {
        out->add(list->at(i) + 1);
        switch (*list->at(i)) {
        case 441:
            out->text(s0);
            break;
        case 442:
            out->text(s1);
            break;
        case 443:
            out->text(s2);
            break;
        case 444:
            out->text(s3);
            break;
        case 445:
            out->text(s4);
            break;
        default:
            out->text(s5);
            break;
        }
    }
    out->done();
}

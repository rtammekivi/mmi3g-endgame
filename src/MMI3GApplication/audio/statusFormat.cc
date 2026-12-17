/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */

extern int sprintf08429718(char *, const char *, ...) __asm__("FUN_0804bf58");
extern char buf08429718[] __asm__("s_09a37798");
extern const char fmt08429718[] __asm__("s_095116d8");
struct S08429718 {
    unsigned char a;
    int b;
    short c;
    short d;
};
char *f08429718(const S08429718 *s) __asm__("FUN_08429718");
char *f08429718(const S08429718 *s)
{
    int c = s->c;
    sprintf08429718(buf08429718, fmt08429718, s->a, s->b, c, s->d);
    return buf08429718;
}

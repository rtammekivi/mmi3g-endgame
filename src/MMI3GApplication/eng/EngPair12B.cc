/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void a0892ab6c(char *, unsigned, char *) __asm__("FUN_0871b868");
void b0892ab6c(char *, unsigned, char *) __asm__("FUN_091a360c");

void f0892ab6c(char *self) __asm__("FUN_0892ab6c");
void f0892ab6c(char *self)
{
    char *s = self + 124;
    if (*(char **)(s + 8)) {
        char *sub = self + 100;
        a0892ab6c(*(char **)(s + 8), 0xc0000000, sub);
        a0892ab6c(*(char **)(s + 8), 0xc0000001, sub);
        a0892ab6c(*(char **)(s + 8), 0xc000000b, sub);
        a0892ab6c(*(char **)(s + 8), 0xc000000a, sub);
        a0892ab6c(*(char **)(s + 8), 0xc0000008, sub);
        a0892ab6c(*(char **)(s + 8), 0xc0000003, sub);
        a0892ab6c(*(char **)(s + 8), 0xc0000004, sub);
        a0892ab6c(*(char **)(s + 8), 0xc0000005, sub);
        a0892ab6c(*(char **)(s + 8), 0xc0000006, sub);
        a0892ab6c(*(char **)(s + 8), 0xc0000007, sub);
    }
    if (*(char **)(s + 12))
        b0892ab6c(*(char **)(s + 12), 0xc0000003, self + 116);
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
extern const char sf264[] __asm__("s_099ef264");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int indexOf(void *self, int id) __asm__("FUN_080a19b0");
struct Span {
    char pad[8];
    unsigned short first;
    unsigned short len;
};
bool f0923ba48(void *self, int id, int x, Span *s) __asm__("FUN_0923ba48");
bool f0923ba48(void *self, int id, int x, Span *s)
{
    bool r = false;
    if (!s) {
        hbAssertFailed(0x705, sf264);
    } else {
        int i = indexOf(self, s->first);
        int j = indexOf(self, id);
        if (((i != -1) & (j != -1)) != 0) if (j >= i) {
            int d = j - i;
            if (d <= s->len) {
                if (x == -1)
                    r = true;
                else
                    r = x == d;
            }
        }
    }
    return r;
}

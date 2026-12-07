/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

int conv083aebc8(int a) __asm__("FUN_083aebc8");
int conv083aec00(void *p) __asm__("FUN_083aec00");
int step8c7c230(void *self, int a) __asm__("FUN_08c7c230");
int step8c7c1bc(void *self, int a, int b) __asm__("FUN_08c7c1bc");
int step8c7c438(void *self, int a) __asm__("FUN_08c7c438");

void f083aec10(char *self, int a) __asm__("FUN_083aec10");

void f083aec10(char *self, int a)
{
    int (*conv)(int) = conv083aebc8;
    int r = step8c7c230(self, conv(a));
    if (!r) {
        int y = conv083aec00(self + 44);
        r = step8c7c1bc(self, conv(a), y);
    }
    step8c7c438(self, r);
}

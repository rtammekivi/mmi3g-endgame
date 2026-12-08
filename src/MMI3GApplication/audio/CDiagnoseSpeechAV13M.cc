/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Ev0860af70 {
    char m_pad[24];
    int m_18;
};
void a0862f5ac(char *s, int v) __asm__("FUN_0862f5ac");
void f0860af70(char *self, Ev0860af70 *ev) __asm__("FUN_0860af70");

void f0860af70(char *self, Ev0860af70 *ev)
{
    int x = ev->m_18;
    if (self[0x608] != 4) {
        if (x == 1)
            a0862f5ac(self + 40, 1);
        else if (x == 2)
            a0862f5ac(self + 40, 0);
    } else {
        if (x == 1)
            a0862f5ac(self + 40, 1);
        else if (x == 2)
            a0862f5ac(self + 40, *(int *)(self + 0x790));
    }
}

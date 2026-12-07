/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void h807c07c(const char *a, const char *b, int *v) __asm__("FUN_0807c07c");
void *h9188c70(const char *s) __asm__("FUN_09188c70");
void h9188db8(void *o, int v) __asm__("FUN_09188db8");
void h9188cb4(void *o) __asm__("FUN_09188cb4");
extern const char g09cf8158[] __asm__("d_09cf8158");
extern const char g09cf8148[] __asm__("d_09cf8148");
extern const char s095ede6c[] __asm__("s_095ede6c");

int f0877f720() __asm__("FUN_0877f720");
int f0877f720()
{
    int v = 0;
    h807c07c(g09cf8158, g09cf8148, &v);
    void *o = h9188c70(s095ede6c);
    if (o) {
        h9188db8(o, v != 0);
        h9188cb4(o);
    }
    return 0;
}

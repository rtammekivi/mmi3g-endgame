/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void h807c07c(const char *a, const char *b, int *v) __asm__("FUN_0807c07c");
void *h9188c70(const char *s) __asm__("FUN_09188c70");
void h9188d78(void *o, unsigned char a, int b) __asm__("FUN_09188d78");
void h9188cb4(void *o) __asm__("FUN_09188cb4");
extern const char g09cf81cc[] __asm__("d_09cf81cc");
extern const char g09cf81bc[] __asm__("d_09cf81bc");
extern const char g09cf81ac[] __asm__("d_09cf81ac");
extern const char s095ede6c[] __asm__("s_095ede6c");

int f0877f650() __asm__("FUN_0877f650");
int f0877f650()
{
    int v[2];
    v[0] = 0;
    v[1] = 0;
    h807c07c(g09cf81cc, g09cf81bc, &v[0]);
    h807c07c(g09cf81cc, g09cf81ac, &v[1]);
    void *o = h9188c70(s095ede6c);
    if (o) {
        h9188d78(o, v[0], v[1] != 0);
        h9188cb4(o);
    }
    return 0;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern char usbVt_09d08c24[] __asm__("d_09d08c24");
extern char usbVt_0971cad0[] __asm__("d_0971cad0");
extern char usbVt_0971cd5c[] __asm__("d_0971cd5c");
extern char usbVt_09d08b1c[] __asm__("d_09d08b1c");
extern char usbVt_0971bfa0[] __asm__("d_0971bfa0");
extern char usbVt_09a31390[] __asm__("d_09a31390");

void usbCallG(char *a, int b) __asm__("FUN_08076648");
int usbClose(int fd) __asm__("FUN_0804d12c");
void usbBase(int *p) __asm__("FUN_08c78280");
void usbDelete(int *p) __asm__("FUN_0807e414");
void usbInitA(int *p) __asm__("FUN_089bdef4");
void usbInitB(int *p) __asm__("FUN_089be07c");
int usbEqCall(int a, int b) __asm__("FUN_089c2360");
void usbFill(int *p, int a, int b, int c) __asm__("FUN_089c0cc4");
int usbGet(char *a) __asm__("FUN_089bdbdc");
int usbPut(int a, char *b) __asm__("FUN_089bddf4");
void usbDone(int a) __asm__("FUN_089bdc50");

extern "C" {
void FUN_089bf960(int a) { usbCallG(usbVt_09d08c24, a); }


void FUN_089c33c8(int *a, const int *b)
{
    a[0] = b[0];
    a[1] = b[1];
    a[2] = b[2];
    a[3] = b[3];
    a[4] = b[4];
    a[5] = b[5];
}

void FUN_089c3544(int *p)
{
    *p = (int)usbVt_0971cad0;
    usbClose(p[11]);
    usbBase(p);
    usbDelete(p);
}

void FUN_089c4a38(int *p)
{
    *p = (int)usbVt_0971cd5c;
    usbClose(p[11]);
    usbBase(p);
    usbDelete(p);
}

int FUN_089c03f8()
{
    int *p = (int *)usbGet(usbVt_0971bfa0);
    usbPut((int)p, usbVt_09d08b1c);
    usbDone((int)p);
    return 0;
}

void FUN_089becc8(char *p)
{
    usbInitA((int *)p);
    usbInitB((int *)(p + 24));
    p += 116;
    *(char **)p = usbVt_09a31390;
}
}

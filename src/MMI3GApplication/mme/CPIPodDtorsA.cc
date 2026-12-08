/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void opDelete(void *p) __asm__("FUN_0807e414");
void baseDtor(void *p) __asm__("FUN_08f5b1f4");
void memberDtor(void *p) __asm__("FUN_08077774");

extern char vt087c14424[] __asm__("d_09614424");
void sub087c2d00(void *p) __asm__("FUN_087c2d00");
void f087c30dc(char **self) __asm__("FUN_087c30dc");

void f087c30dc(char **self)
{
    *self = vt087c14424;
    sub087c2d00(self);
    baseDtor(self);
    opDelete(self);
}

extern char vt087c2ea0[] __asm__("d_09613a0c");
extern char vt087c2ea0b[] __asm__("d_09613aa8");
extern char vt087c2ea0c[] __asm__("d_09613ae8");
extern char vt087c2ea0d[] __asm__("d_09613afc");
void sub087c2e4c(char *p) __asm__("FUN_087c2e4c");
void sub08776d68(char *p) __asm__("FUN_08776d68");
void sub087c1028(char *p) __asm__("FUN_087c1028");
void f087c2ea0(char *self) __asm__("FUN_087c2ea0");

void f087c2ea0(char *self)
{
    *(char **)self = vt087c2ea0;
    *(char **)(self + 4) = vt087c2ea0b;
    *(char **)(self + 8) = vt087c2ea0c;
    *(char **)(self + 24) = vt087c2ea0d;
    sub087c2e4c(self + 0x6f4);
    sub087c2e4c(self + 0x6e0);
    memberDtor(self + 0x6cc);
    sub08776d68(self + 0x6a4);
    sub087c1028(self);
    opDelete(self);
}

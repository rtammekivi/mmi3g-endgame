/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

extern char v095f04a0[] __asm__("d_095f04a0");
extern char v095f0560[] __asm__("d_095f0560");
extern char v095f0574[] __asm__("d_095f0574");
extern char v095f0580[] __asm__("d_095f0580");
void *g08784190(void *p) __asm__("FUN_08784190");
void g08787952(void *p) __asm__("FUN_08787952");
void g087b6510(void *p) __asm__("FUN_087b6510");
void g08776d68(void *p) __asm__("FUN_08776d68");
void g08784d08(void *p) __asm__("FUN_08784d08");
void g0878ac0c(void *p) __asm__("FUN_0878ac0c");
void g08463194(void *p) __asm__("FUN_08463194");
void g087ad590(void *p) __asm__("FUN_087ad590");

void f08784e08(char *self) __asm__("FUN_08784e08");
void f08784e08(char *self)
{
    char *a = self + 56;
    char *b = self + 32;
    *(char **)self = v095f04a0;
    *(char **)(self + 32) = v095f0560;
    *(char **)(self + 48) = v095f0574;
    *(char **)(self + 52) = v095f0580;
    g08787952(g08784190(a));
    g087b6510(self + 0x4f0);
    g08776d68(self + 0x4bc);
    g08784d08(self + 0x468);
    g0878ac0c(a);
    g08463194(b);
    g087ad590(self);
}

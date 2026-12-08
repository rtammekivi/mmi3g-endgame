/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
struct S0836fda0 {
    char pad0[80];
    short w80;
    char pad1[90];
    short w172, w174, w176, w178, w180, w182, w184, w186, w188;
    int m192, m196, m200, m204, m208, m212, m216;
    char c220, c221;
    short w222, w224;
    char pad2[34];
    int m260;
};
void tail0836f4d4(S0836fda0 *t) __asm__("FUN_0836f4d4");
void init0836fda0(S0836fda0 *t) __asm__("FUN_0836fda0");
void init0836fda0(S0836fda0 *t)
{
    t->w172 = 1;
    t->w174 = 0;
    t->w176 = 0;
    t->w178 = 0;
    t->w180 = 0;
    t->w182 = 0;
    t->w184 = 0;
    t->w186 = 0;
    t->w188 = 0;
    t->m192 = 0;
    t->m196 = 0;
    t->m200 = 0;
    t->m204 = 0;
    t->m208 = 0;
    t->m212 = 0;
    t->m216 = 0;
    t->c220 = 1;
    t->w224 = 255;
    t->w222 = 0;
    t->w80 = 0;
    t->c221 = 0;
    t->m260 = 0;
    tail0836f4d4(t);
}

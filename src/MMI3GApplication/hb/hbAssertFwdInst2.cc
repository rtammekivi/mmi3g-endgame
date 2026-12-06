/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char f080d2f8c[] __asm__("s_093e242c");
void g080d2f8c(char *p) __asm__("FUN_080f2c14");
void fwd080d2f8c(char *self) __asm__("FUN_080d2f8c");

void fwd080d2f8c(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(408, f080d2f8c);
    else
        g080d2f8c(p);
}

extern const char f080d2fc0[] __asm__("s_093e242c");
int g080d2fc0(char *p, char *self, int a0) __asm__("FUN_080f2f28");
int fwd080d2fc0(char *self, int a0) __asm__("FUN_080d2fc0");

int fwd080d2fc0(char *self, int a0)
{
    char *p = *(char **)(self + 20);
    if (p == 0) {
        hbAssertFailed(430, f080d2fc0);
        return 0;
    }
    return g080d2fc0(p, self, a0);
}

extern const char f080d42ec[] __asm__("s_093e2eb4");
void g080d42ec(char *p) __asm__("FUN_080f2c8c");
void fwd080d42ec(char *self) __asm__("FUN_080d42ec");

void fwd080d42ec(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(446, f080d42ec);
    else
        g080d42ec(p);
}

extern const char f080dfed4[] __asm__("s_093e403c");
int g080dfed4(char *p, char *self, int a0) __asm__("FUN_080eba94");
int fwd080dfed4(char *self, int a0) __asm__("FUN_080dfed4");

int fwd080dfed4(char *self, int a0)
{
    char *p = *(char **)(self + 20);
    if (p == 0) {
        hbAssertFailed(229, f080dfed4);
        return 0;
    }
    return g080dfed4(p, self, a0);
}

extern const char f080dff60[] __asm__("s_093e403c");
void g080dff60(char *p) __asm__("FUN_080ebae4");
void fwd080dff60(char *self) __asm__("FUN_080dff60");

void fwd080dff60(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(266, f080dff60);
    else
        g080dff60(p);
}

extern const char f080dff94[] __asm__("s_093e403c");
void g080dff94(char *p) __asm__("FUN_080ebb0c");
void fwd080dff94(char *self) __asm__("FUN_080dff94");

void fwd080dff94(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(277, f080dff94);
    else
        g080dff94(p);
}

extern const char f080dffc8[] __asm__("s_093e403c");
void g080dffc8(char *p) __asm__("FUN_080ec034");
void fwd080dffc8(char *self) __asm__("FUN_080dffc8");

void fwd080dffc8(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(288, f080dffc8);
    else
        g080dffc8(p);
}

extern const char f080e1bac[] __asm__("s_093e4234");
void g080e1bac(char *p) __asm__("FUN_080f2c48");
void fwd080e1bac(char *self) __asm__("FUN_080e1bac");

void fwd080e1bac(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(419, f080e1bac);
    else
        g080e1bac(p);
}

extern const char f080e2cc8[] __asm__("s_093e4630");
void g080e2cc8(char *p) __asm__("FUN_080f06b8");
void fwd080e2cc8(char *self) __asm__("FUN_080e2cc8");

void fwd080e2cc8(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(266, f080e2cc8);
    else
        g080e2cc8(p);
}

extern const char f080e2d38[] __asm__("s_093e4630");
void g080e2d38(char *p) __asm__("FUN_080f0674");
void fwd080e2d38(char *self) __asm__("FUN_080e2d38");

void fwd080e2d38(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(293, f080e2d38);
    else
        g080e2d38(p);
}

extern const char f080e342c[] __asm__("s_093e480c");
void g080e342c(char *p) __asm__("FUN_080f002c");
void fwd080e342c(char *self) __asm__("FUN_080e342c");

void fwd080e342c(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(250, f080e342c);
    else
        g080e342c(p);
}

extern const char f083cc3f0[] __asm__("s_094f6694");
void g083cc3f0(char *p) __asm__("FUN_0844a32c");
void fwd083cc3f0(char *self) __asm__("FUN_083cc3f0");

void fwd083cc3f0(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(415, f083cc3f0);
    else
        g083cc3f0(p);
}

extern const char f083cc424[] __asm__("s_094f6694");
void g083cc424(char *p) __asm__("FUN_0844a354");
void fwd083cc424(char *self) __asm__("FUN_083cc424");

void fwd083cc424(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(431, f083cc424);
    else
        g083cc424(p);
}

extern const char f08589018[] __asm__("s_0956e7ec");
void g08589018(char *p) __asm__("FUN_087196d0");
void fwd08589018(char *self) __asm__("FUN_08589018");

void fwd08589018(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(538, f08589018);
    else
        g08589018(p);
}

extern const char f0858904c[] __asm__("s_0956e7ec");
void g0858904c(char *p) __asm__("FUN_08719718");
void fwd0858904c(char *self) __asm__("FUN_0858904c");

void fwd0858904c(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(570, f0858904c);
    else
        g0858904c(p);
}

extern const char f08589080[] __asm__("s_0956e7ec");
void g08589080(char *p) __asm__("FUN_0902a538");
void fwd08589080(char *self) __asm__("FUN_08589080");

void fwd08589080(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(216, f08589080);
    else
        g08589080(p);
}

extern const char f08655088[] __asm__("s_095b25dc");
void g08655088(char *p) __asm__("FUN_086bfc48");
void fwd08655088(char *self) __asm__("FUN_08655088");

void fwd08655088(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(144, f08655088);
    else
        g08655088(p);
}

extern const char f0865519c[] __asm__("s_095b27e0");
int g0865519c(char *p, char *self, int a0) __asm__("FUN_0872bd48");
int fwd0865519c(char *self, int a0) __asm__("FUN_0865519c");

int fwd0865519c(char *self, int a0)
{
    char *p = *(char **)(self + 20);
    if (p == 0) {
        hbAssertFailed(1153, f0865519c);
        return 0;
    }
    return g0865519c(p, self, a0);
}

extern const char f088d76d8[] __asm__("s_096a6d8c");
int g088d76d8(char *p, char *self, int a0) __asm__("FUN_080886a8");
int fwd088d76d8(char *self, int a0) __asm__("FUN_088d76d8");

int fwd088d76d8(char *self, int a0)
{
    char *p = *(char **)(self + 20);
    if (p == 0) {
        hbAssertFailed(251, f088d76d8);
        return 0;
    }
    return g088d76d8(p, self, a0);
}

extern const char f089842f4[] __asm__("d_096f8d7c");
void g089842f4(char *p) __asm__("FUN_087320e0");
void fwd089842f4(char *self) __asm__("FUN_089842f4");

void fwd089842f4(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(1569, f089842f4);
    else
        g089842f4(p);
}

extern const char f08984328[] __asm__("d_096f8d7c");
void g08984328(char *p) __asm__("FUN_0919a714");
void fwd08984328(char *self) __asm__("FUN_08984328");

void fwd08984328(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(295, f08984328);
    else
        g08984328(p);
}

extern const char f0898435c[] __asm__("d_096f8d7c");
void g0898435c(char *p) __asm__("FUN_0919a73c");
void fwd0898435c(char *self) __asm__("FUN_0898435c");

void fwd0898435c(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(306, f0898435c);
    else
        g0898435c(p);
}

extern const char f089843c4[] __asm__("d_096f8d7c");
void g089843c4(char *p) __asm__("FUN_0919a798");
void fwd089843c4(char *self) __asm__("FUN_089843c4");

void fwd089843c4(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(328, f089843c4);
    else
        g089843c4(p);
}

extern const char f08993468[] __asm__("s_097038f8");
void g08993468(char *p) __asm__("FUN_0846fa14");
void fwd08993468(char *self) __asm__("FUN_08993468");

void fwd08993468(char *self)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(1572, f08993468);
    else
        g08993468(p);
}

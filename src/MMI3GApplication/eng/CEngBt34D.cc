/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
typedef void (*Send4)(char *, int *, long long *, int *);

void f0892c5a0(char *self, char *ev) __asm__("FUN_0892c5a0");
void f0892c5a0(char *self, char *ev)
{
    int *s = (int *)self;
    unsigned id = *(unsigned *)(ev + 28);
    switch (id) {
    case 0x80000002u: {
        int *c = (int *)(self + 124);
        if (c[4] == 1) {
            register char *o __asm__("r2") = (char *)c[2];
            register int k __asm__("r0") = 0x244;
            s[15] = *(int *)(o + k);
            k += 16;
            int v = *(int *)(o + k);
            if (v == 3)
                s[16] = 0;
            else if (v == 4)
                s[16] = 5;
            else if (v == 1)
                return;
            else
                s[16] = 4;
            c[4] = 0;
            char *p = *(char **)(self + 4);
            char *vt = *(char **)p + 64;
            int a1 = 1;
            long long k1 = 0x110001;
            ((Send4)(*(char **)(vt + 24)))(p, &a1, &k1, s + 16);
            p = *(char **)(self + 4);
            vt = *(char **)p + 64;
            int a2 = 1;
            long long k2 = 0x110000;
            ((Send4)(*(char **)(vt + 24)))(p, &a2, &k2, s + 16);
        }
        break;
    }
    case 0x80000000u: {
        int *c = (int *)(self + 124);
        if (c[5] == 1) {
            register char *o __asm__("r2") = (char *)c[2];
            register int k __asm__("r0") = 0x23c;
            s[15] = *(int *)(o + k);
            k += 16;
            int v = *(int *)(o + k);
            if (v == 3)
                s[16] = 0;
            else if (v == 7)
                s[16] = 5;
            else if (v == 1)
                return;
            else
                s[16] = 4;
            c[5] = 0;
            char *p = *(char **)(self + 4);
            char *vt = *(char **)p + 64;
            int a3 = 1;
            long long k3 = 0x110003;
            ((Send4)(*(char **)(vt + 24)))(p, &a3, &k3, s + 16);
        }
        break;
    }
    }
}

/* asmtree-cflags: -gcc=3.4 -O0 */
struct o16_l { char p[16]; int f; };
struct o18_b { char p[18]; char f; };
struct o20_l { char p[20]; int f; };
struct o216_l { char p[216]; int f; };
struct o32_l { char p[32]; int f; };
struct o708_l { char p[708]; int f; };
struct o712_l { char p[712]; int f; };
struct o716_l { char p[716]; int f; };
struct o824_b { char p[824]; char f; };
struct o8_l { char p[8]; int f; };
int FUN_080b2478();
int FUN_080b35a4();
int FUN_080b7b50();

int Srec_032(int v0, int v4) __asm__("FUN_080b7a50");

int Srec_032(int v0, int v4)
{
    int v8;
    int v12;
    v8 = ((struct o216_l *)v0)->f;
    ((struct o824_b *)v0)->f = 0;
    v12 = FUN_080b35a4(v0, ((struct o708_l *)v0)->f);
    if (v12 == 0) {
        v12 = FUN_080b35a4(v0, ((struct o712_l *)v0)->f);
    }
    if (v12 == 0) {
        v12 = FUN_080b35a4(v0, ((struct o716_l *)v0)->f);
    }
    if (v12 != 0) {
        return v12;
    }
    if (v4 != 0) {
        return 0;
    }
L80b7ad6:
    if ((v12 == 0) && (((struct o16_l *)v8)->f != ((struct o20_l *)v8)->f)) {
        ((struct o8_l *)((struct o16_l *)v8)->f)->f = ((struct o32_l *)v8)->f;
        v12 = FUN_080b7b50(v0, 0, 255, ((struct o18_b *)((struct o16_l *)v8)->f)->f);
        ((struct o16_l *)v8)->f = FUN_080b2478(((struct o16_l *)v8)->f, v8, 1);
        goto L80b7ad6;
    }
    return v12;
}

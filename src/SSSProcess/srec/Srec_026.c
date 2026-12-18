/* asmtree-cflags: -gcc=3.4 -O0 */
struct o12_b { char p[12]; char f; };
struct o12_l { char p[12]; int f; };
struct o16_l { char p[16]; int f; };
struct o28_l { char p[28]; int f; };
struct o44_l { char p[44]; int f; };
struct o636_l { char p[636]; int f; };
struct o640_l { char p[640]; int f; };
struct o644_l { char p[644]; int f; };
struct o648_l { char p[648]; int f; };
struct s40 { char b[40]; };
int FUN_0804a6ec();
int FUN_080b2478();
int FUN_080b24b0();
int FUN_0810ced0();
int FUN_0810cf58();
int FUN_0810cf84();

int Srec_026(int v0, int v4, int v8) __asm__("FUN_080b6b00");

int Srec_026(int v0, int v4, int v8)
{
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    if (((struct o28_l *)v8)->f == 0) goto L80b6d24;
    v20 = FUN_080b24b0((int)((struct s40 *)((struct o12_l *)v8)->f + ((struct o44_l *)v8)->f), v8, 1);
    if (((struct o636_l *)v0)->f == 0) {
        ((struct o636_l *)v0)->f = ((struct o16_l *)v8)->f;
    }
    v12 = 0;
L80b6b58:
    if (((struct o636_l *)v0)->f != v20) {
        ((struct o636_l *)v0)->f = FUN_080b2478(((struct o636_l *)v0)->f, v8, 1);
        v12 = (((struct o12_l *)v0)->f + v12);
        goto L80b6b58;
    }
    v16 = FUN_0810cf84(v4);
    if (v12 > v16) {
        v12 = v16;
    }
    if ((v16 - v12) > 0) {
        FUN_0810cf58(v4, (v16 - v12));
    }
    v24 = 0;
    v28 = ((struct o648_l *)v0)->f;
L80b6bd8:
    if ((((struct o644_l *)v0)->f + v12) > v28) {
        v28 = (v28 + 4000);
        v24 = 1;
        goto L80b6bd8;
    }
    if (v24 == 1) {
        v32 = FUN_0804a6ec(((struct o640_l *)v0)->f, (v28 * 2));
        if (v32 != 0) {
            ((struct o640_l *)v0)->f = v32;
            ((struct o648_l *)v0)->f = v28;
            goto L80b6c58;
        }
        return 9;
    }
L80b6c58:
    if ((v12 > 0) && (((struct o640_l *)v0)->f != 0)) {
        if (FUN_0810ced0(v4, (int)((short *)((struct o640_l *)v0)->f + ((struct o644_l *)v0)->f), v12) != 0) {
            return 21;
        }
        ((struct o644_l *)v0)->f = (((struct o644_l *)v0)->f + v12);
        if (FUN_0810cf58(v4, v12) != 0) {
            return 21;
        }
    }
    if (((struct o28_l *)v8)->f == 2) {
L80b6cd6:
        if (((struct o12_b *)((struct o636_l *)v0)->f)->f == 0) {
            ((struct o636_l *)v0)->f = FUN_080b24b0(((struct o636_l *)v0)->f, v8, 1);
            ((struct o644_l *)v0)->f = (((struct o644_l *)v0)->f - ((struct o12_l *)v0)->f);
            goto L80b6cd6;
        }
    }
L80b6d24:
    return 0;
}

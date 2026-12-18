/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1176_l { char p[1176]; int f; };
struct o624_l { char p[624]; int f; };
struct o660_l { char p[660]; int f; };
int FUN_080b7b50();

int Srec_031(int v0, int v4) __asm__("FUN_080b7958");

int Srec_031(int v0, int v4)
{
    int v8;
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    v8 = -1;
    v12 = 0;
    v16 = 0;
    v28 = ((struct o624_l *)v0)->f;
    switch (v4) {
    case 3:
        return 2;
    case 4:
        if ((v28 & 64) != 0) {
            if ((((struct o660_l *)v0)->f != 0) && (*(int *)((struct o660_l *)v0)->f > 0)) {
                v12 = *(int *)((struct o660_l *)v0)->f;
            }
            if (v12 == 0) {
                return 1;
            }
            if (((struct o1176_l *)v0)->f < v12) {
                return 3;
            }
        }
        v24 = 6;
        break;
    default:
        return 2;
    }
    v20 = 0;
L80b7a02:
    if (v20 < v12) {
        if ((v12 + -1) == v20) {
            v16 = (v16 | 8);
        }
        FUN_080b7b50(v0, v24, v16, v8);
        v20 = (v20 + 1);
        goto L80b7a02;
    }
    return 0;
}

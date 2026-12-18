/* asmtree-cflags: -gcc=3.4 -O0 */
struct o12_l { char p[12]; int f; };
struct o16_l { char p[16]; int f; };
struct o40_l { char p[40]; int f; };
struct o4592_l { char p[4592]; int f; };
struct o4632_l { char p[4632]; int f; };
struct o4636_l { char p[4636]; int f; };
struct o4644_l { char p[4644]; int f; };
struct o4660_l { char p[4660]; int f; };
struct o4_l { char p[4]; int f; };
struct o76_l { char p[76]; int f; };
struct o8_l { char p[8]; int f; };

int Srec_137(int v0, int v4, int v8, int v12, int v72, int v76) __asm__("FUN_080c3cb8");

int Srec_137(int v0, int v4, int v8, int v12, int v72, int v76)
{
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    int v36;
    int v40;
    int v44;
    int v48;
    int v52;
    int v56;
    v16 = ((struct o40_l *)v0)->f;
    v20 = ((struct o4_l *)v16)->f;
    v24 = ((struct o4_l *)v20)->f;
    v28 = ((struct o12_l *)v20)->f;
    v40 = ((struct o76_l *)v0)->f;
    v44 = 0;
    v48 = 0;
    v52 = (((struct o12_l *)v24)->f + v12);
    v56 = *(int *)(int)((int *)v40 + v44);
    if (v56 == 0) {
        *(int *)(int)((int *)v40 + v44) = v4;
        *(int *)v4 = v44;
        ((struct o8_l *)v4)->f = v52;
        ((struct o4_l *)v4)->f = v8;
        v4 = (v4 + 12);
        if (v12 > 65535) {
            ((struct o4660_l *)v0)->f = 1;
            return v4;
        }
        if (((struct o4632_l *)v0)->f == v72) {
            v48 = 1;
        }
    } else {
        if (((struct o8_l *)v56)->f > v52) {
            ((struct o8_l *)v56)->f = v52;
            ((struct o4_l *)v56)->f = v8;
            v48 = 1;
        }
    }
    if (v48 != 0) {
        v32 = 0;
L80c3d8c:
        if ((*(int *)(v24 + 20) + 1) > v32) {
            *(char *)(((struct o4636_l *)v0)->f + v32) = *(char *)(v72 + v32);
            *(int *)(int)((int *)((struct o4644_l *)v0)->f + v32) = *(int *)(int)((int *)v76 + v32);
            v32 = (v32 + 1);
            goto L80c3d8c;
        }
    }
    v44 = 1;
    v12 = (v12 - *(int *)(int)((int *)((struct o4592_l *)v0)->f + v8));
    v8 = *(int *)v76;
    v52 = ((*(int *)(int)((int *)((struct o4592_l *)v0)->f + v8) + v12) + ((struct o16_l *)v24)->f);
    v56 = *(int *)(int)((int *)v40 + v44);
    if (v56 == 0) {
        if (*(unsigned char *)v72 != 0) {
            *(int *)(int)((int *)v40 + v44) = v4;
            *(int *)v4 = v44;
            ((struct o8_l *)v4)->f = v52;
            ((struct o4_l *)v4)->f = v8;
            v4 = (v4 + 12);
        }
    } else {
        if (((struct o8_l *)v56)->f > v52) {
            if (*(unsigned char *)v72 != 0) {
                ((struct o8_l *)v56)->f = v52;
                ((struct o4_l *)v56)->f = v8;
                goto L80c3eae;
            }
            ((struct o8_l *)v56)->f = 65536;
        }
    }
L80c3eae:
    v36 = (*(int *)(v24 + 20) + 1);
    v32 = 1;
L80c3ebc:
    if (v32 < v36) {
        v44 = *(int *)v28;
        v8 = *(int *)(int)((int *)v76 + v32);
        v52 = ((*(int *)(int)((int *)((struct o4592_l *)v0)->f + v8) + v12) + ((struct o4_l *)v28)->f);
        v56 = *(int *)(int)((int *)v40 + v44);
        if (v56 == 0) {
            if (*(unsigned char *)(v72 + v32) != 0) {
                *(int *)(int)((int *)v40 + v44) = v4;
                *(int *)v4 = v44;
                ((struct o8_l *)v4)->f = v52;
                ((struct o4_l *)v4)->f = v8;
                v4 = (v4 + 12);
            }
        } else {
            if (((struct o8_l *)v56)->f > v52) {
                if (*(unsigned char *)(v72 + v32) != 0) {
                    ((struct o8_l *)v56)->f = v52;
                    ((struct o4_l *)v56)->f = v8;
                    goto L80c3f80;
                }
                ((struct o8_l *)v56)->f = 65536;
            }
        }
L80c3f80:
        v32 = (v32 + 1);
        v28 = (v28 + 8);
        goto L80c3ebc;
    }
    return v4;
}

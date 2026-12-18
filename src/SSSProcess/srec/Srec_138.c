/* asmtree-cflags: -gcc=3.4 -O0 */
struct o252_l { char p[252]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o4572_l { char p[4572]; int f; };
struct o4632_l { char p[4632]; int f; };
struct o4640_l { char p[4640]; int f; };
struct o48_l { char p[48]; int f; };
struct o4_l { char p[4]; int f; };
struct o76_l { char p[76]; int f; };
struct o8_l { char p[8]; int f; };
struct s12 { char b[12]; };
int FUN_080487dc();
int FUN_080496d8();
int FUN_080c1610();
int FUN_080c3b7c();
int FUN_080c3cb8();

int Srec_138(int v0, int v4, int v8) __asm__("FUN_080c3fa8");

int Srec_138(int v0, int v4, int v8)
{
    int v12;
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
    int v60;
    int v64;
    int v68;
    int v72;
    int v76;
    int v80;
    int v84;
    int v88;
    int v92;
    int v96;
    int v100;
    int v104;
    int v108;
    int v112;
    v12 = (v0 + 4592);
    v16 = (v0 + 4604);
    v20 = ((struct o40_l *)v0)->f;
    v24 = ((struct o40_l *)v20)->f;
    v28 = ((struct o4_l *)v20)->f;
    v32 = ((struct o4_l *)v28)->f;
    v48 = ((struct o4632_l *)v0)->f;
    v84 = ((struct o76_l *)(*(int *)v20))->f;
    v92 = -1;
    v96 = -1;
    v36 = ((struct o252_l *)((struct o44_l *)v0)->f)->f;
    v44 = (*(int *)(v32 + 20) + 1);
    FUN_080487dc(v48, 0, v44);
    v56 = (((struct o4572_l *)v0)->f * v8);
    v40 = 0;
L80c4040:
    if (((struct o4572_l *)v0)->f <= v40) goto L80c4420;
    v76 = *(int *)(int)((int *)((struct o4_l *)v16)->f + v40);
    if (v76 == 0) goto L80c440a;
    v80 = v76;
    if (v76 < 0) {
        v68 = FUN_080c1610(v76, v0);
        v80 = *(int *)(int)((struct s12 *)v84 + v68);
    } else {
        if (v80 > 1) {
            v80 = *(int *)((char *)(int)((struct s12 *)v84 + v80) - 24);
        }
    }
    v60 = *(int *)((v80 * 8) + v36);
    v64 = *(unsigned char *)(v24 + v60);
    v52 = *(int *)(int)((int *)((struct o8_l *)v16)->f + v40);
L80c412e:
    if (v64 != 1) goto L80c4228;
    v76 = *(int *)(int)((int *)((struct o4_l *)v12)->f + v52);
    v80 = v76;
    if (v76 < 0) {
        v68 = FUN_080c1610(v76, v0);
        v80 = *(int *)(int)((struct s12 *)v84 + v68);
    } else {
        if (v80 > 1) {
            v80 = *(int *)((char *)(int)((struct s12 *)v84 + v80) - 24);
        }
    }
    v60 = *(int *)((v80 * 8) + v36);
    *(int *)((int)&v64) = v60 >= 0 ? (int)(unsigned char)*(char *)(v24 + v60) : 4;
    v52 = *(int *)(int)((int *)((struct o8_l *)v12)->f + v52);
    goto L80c412e;
L80c4228:
    if (v76 >= 0) goto L80c4366;
    v100 = ((*(int *)((struct o48_l *)v0)->f + (v76 * -8)) + -8);
    v104 = ((struct o4_l *)v100)->f;
    v108 = *(int *)v100;
    v112 = 0;
L80c4276:
    if ((unsigned)((struct o4_l *)v104)->f > (unsigned)v112) {
        if (v108 == -1) goto L80c440a;
        if (FUN_080496d8(v104, v112) != 0) {
            v88 = ((struct o4_l *)((*(int *)(int)((struct s12 *)v84 + v108) * 8) + v36))->f;
            v96 = ((struct o4_l *)(int)((struct s12 *)v84 + v108))->f;
            if (v92 != v88) {
                FUN_080c3b7c(v0, v48, v88, (v56 + v40), v96);
                v92 = v88;
            }
        }
        v112 = (v112 + 1);
        v108 = ((struct o8_l *)(int)((struct s12 *)v84 + v108))->f;
        goto L80c4276;
L80c4366:
        if (v76 > 1) {
            v96 = ((struct o4_l *)((int)((struct s12 *)v84 + v76) - 24))->f;
            v76 = *(int *)((char *)(int)((struct s12 *)v84 + v76) - 24);
        }
        v88 = ((struct o4_l *)((v76 * 8) + v36))->f;
        if (v92 != v88) {
            FUN_080c3b7c(v0, v48, v88, (v56 + v40), v96);
            v92 = v88;
        }
    }
L80c440a:
    v40 = (v40 + 1);
    goto L80c4040;
L80c4420:
    v72 = (*(int *)(*(int *)v16) + ((struct o8_l *)v0)->f);
    v52 = (((struct o4572_l *)v0)->f * v8);
    if (v8 > 0) {
        v40 = 0;
L80c444c:
        if (((struct o4572_l *)v0)->f > v40) {
            *(int *)(int)((int *)(*(int *)v12) + v52) = *(int *)(int)((int *)(*(int *)v16) + v40);
            *(int *)(int)((int *)((struct o8_l *)v12)->f + v52) = *(int *)(int)((int *)((struct o8_l *)v16)->f + v40);
            *(int *)(int)((int *)((struct o4_l *)v12)->f + v52) = *(int *)(int)((int *)((struct o4_l *)v16)->f + v40);
            *(int *)(int)((int *)(*(int *)v16) + v40) = 65536;
            *(int *)(int)((int *)((struct o8_l *)v16)->f + v40) = 0;
            *(int *)(int)((int *)((struct o4_l *)v16)->f + v40) = 0;
            v40 = (v40 + 1);
            v52 = (v52 + 1);
            goto L80c444c;
        }
    }
    v52 = (((struct o4572_l *)v0)->f * v8);
    v4 = FUN_080c3cb8(v0, v4, v52, v72, v48, ((struct o4640_l *)v0)->f);
    return v4;
}

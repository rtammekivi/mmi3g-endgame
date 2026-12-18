/* asmtree-cflags: -gcc=3.4 -O0 */
struct o20_l { char p[20]; int f; };
struct o36_l { char p[36]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o4632_l { char p[4632]; int f; };
struct o4636_l { char p[4636]; int f; };
struct o4640_l { char p[4640]; int f; };
struct o4644_l { char p[4644]; int f; };
struct o4656_l { char p[4656]; int f; };
struct o48_l { char p[48]; int f; };
struct o4_l { char p[4]; int f; };
struct o64_l { char p[64]; int f; };
struct o68_l { char p[68]; int f; };
struct o72_l { char p[72]; int f; };
struct o76_l { char p[76]; int f; };
struct o80_l { char p[80]; int f; };
int FUN_08048168();
int FUN_080c61a0();
int FUN_081036d0();
int FUN_081041ec();
int FUN_0810df30();

int Srec_143(int v0, int v4) __asm__("FUN_080c6284");

int Srec_143(int v0, int v4)
{
    int v8;
    int v12;
    int v16;
    int v20;
    v8 = ((struct o40_l *)v4)->f;
    ((struct o80_l *)(*(int *)v8))->f = 50;
    FUN_081036d0(v8);
    v12 = FUN_0810df30(v0, v8, ((struct o44_l *)v4)->f, ((struct o36_l *)v4)->f);
    if (v12 != 0) goto L80c6430;
    ((struct o20_l *)((struct o48_l *)v4)->f)->f = ((struct o80_l *)(*(int *)v8))->f;
    FUN_080c61a0(v4);
    v16 = *(int *)((struct o4_l *)v8)->f;
    ((struct o64_l *)v4)->f = FUN_08048168(v16, 12);
    ((struct o68_l *)v4)->f = FUN_08048168(v16, 12);
    ((struct o72_l *)v4)->f = FUN_08048168(v16, 4);
    ((struct o76_l *)v4)->f = FUN_08048168(v16, 4);
    v20 = (*(int *)(((struct o4_l *)((struct o4_l *)v8)->f)->f + 20) + 1);
    ((struct o4632_l *)v4)->f = FUN_08048168(v20, 1);
    ((struct o4636_l *)v4)->f = FUN_08048168(v20, 1);
    ((struct o4640_l *)v4)->f = FUN_08048168(v20, 4);
    ((struct o4644_l *)v4)->f = FUN_08048168(v20, 4);
    if ((((((((((struct o4632_l *)v4)->f == 0) || (((struct o68_l *)v4)->f == 0)) || (((struct o72_l *)v4)->f == 0)) || (((struct o76_l *)v4)->f == 0)) || (((struct o4636_l *)v4)->f == 0)) || (((struct o4640_l *)v4)->f == 0)) || (((struct o4644_l *)v4)->f == 0)) || (((struct o64_l *)v4)->f == 0)) {
        v12 = 50448;
    } else {
        if (FUN_081041ec(v8, 10) != 0) {
            ((struct o4656_l *)v4)->f = 1;
            goto L80c6430;
        }
        ((struct o4656_l *)v4)->f = 0;
    }
L80c6430:
    return v12;
}

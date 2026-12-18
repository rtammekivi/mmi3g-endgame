/* asmtree-cflags: -gcc=3.4 -O0 */
struct o12_l { char p[12]; int f; };
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o64_l { char p[64]; int f; };
struct o80_l { char p[80]; int f; };
struct o8_l { char p[8]; int f; };
int FUN_080c118c();
int FUN_08103eb8();

int Srec_097(int v0, int v4) __asm__("FUN_080bfd88");

int Srec_097(int v0, int v4)
{
    int v8;
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    int v36;
    int v40;
    v32 = -1;
    v36 = 0;
    v40 = ((struct o44_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    v20 = ((struct o80_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    v16 = ((struct o64_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    FUN_08103eb8(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4, (int)&v12, (int)&v8);
    if (v12 < 0) {
        return -1;
    }
    v24 = ((struct o12_l *)((v12 * 16) + v20))->f;
    v28 = (*(int *)((v12 * 16) + v20) + v24);
    v32 = ((struct o8_l *)((v12 * 16) + v16))->f;
L80bfe2c:
    if (v24 < v28) {
        if (FUN_080c118c(*(unsigned char *)(v40 + v24)) == 0) {
            v36 = 1;
            goto L80bfe62;
        }
        v24 = (v24 + 1);
        v32 = (v32 + 1);
        goto L80bfe2c;
    }
L80bfe62:
    return v36 == 1 ? v32 : -2;
}

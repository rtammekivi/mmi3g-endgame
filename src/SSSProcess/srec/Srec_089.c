/* asmtree-cflags: -gcc=3.4 -O0 */
struct o64_l { char p[64]; int f; };
struct o68_l { char p[68]; int f; };
extern char s_08161708[];
int FUN_08049ca4();

int Srec_089(int v0, int v4, int v8) __asm__("FUN_080bf914");

int Srec_089(int v0, int v4, int v8)
{
    int v12;
    int v16;
    v12 = 0;
    v16 = v4;
L80bf92a:
    if (v16 < v8) {
        if (FUN_08049ca4((((struct o68_l *)v0)->f + *(int *)(((struct o64_l *)v0)->f + (v16 * 16))), (int)s_08161708) != 0) {
            v12 = (v12 + 1);
        }
        v16 = (v16 + 1);
        goto L80bf92a;
    }
    return v12;
}

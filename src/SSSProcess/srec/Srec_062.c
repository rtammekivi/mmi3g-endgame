/* asmtree-cflags: -gcc=3.4 -O0 */
struct o4_l { char p[4]; int f; };
struct o8_l { char p[8]; int f; };
struct s11 { char b[11]; };
extern char s_0816159c[];
int FUN_08047c7c();
int FUN_08047cb4();
int FUN_08048f30();
int FUN_08049454();
int FUN_0804948c();
int FUN_0804a628();

void Srec_062(int v0, int v4, int v8, int v12) __asm__("FUN_080bb49c");

void Srec_062(int v0, int v4, int v8, int v12)
{
    int v16;
    v16 = (v0 + 160);
    if (((struct o8_l *)v16)->f == 0) return;
    {
        char v20[7] = "Pho: <";
        char v28[9] = "> Mod: <";
        char v40[2] = ">";
        int v44;
        int v48;
        int v52;
        int v56;
        v44 = ((int)((struct s11 *)(FUN_08047cb4(v4)) + v12) + 16);
        v48 = FUN_0804948c(v44);
        v52 = (int)s_0816159c;
        if (v48 != 0) {
            v52 = FUN_08047c7c(FUN_08047c7c(FUN_0804a628(v48, (int)&v20), v4), (int)&v28);
            v56 = 0;
L80bb56c:
            if (v56 < v12) {
                if (v56 != 0) {
                    FUN_08047c7c(v48, 135663928);
                }
                FUN_08048f30(*(int *)(int)((int *)v8 + v56), (FUN_08047cb4(v48) + v48));
                v56 = (v56 + 1);
                goto L80bb56c;
            }
            FUN_08047c7c(v48, (int)&v40);
        }
        ((int (*)())((struct o8_l *)v16)->f)(*(int *)v16, ((struct o4_l *)v16)->f, v52, (FUN_08047cb4(v52) + 1), 12);
        FUN_08049454(v48);
        v48 = 0;
    }
}

/* asmtree-cflags: -gcc=3.4 -O0 */
struct o12_l { char p[12]; int f; };
struct o16_l { char p[16]; int f; };
struct o4_l { char p[4]; int f; };
struct o8_l { char p[8]; int f; };
int FUN_08049454();

void Srec_083(int v0) __asm__("FUN_080bf570");

void Srec_083(int v0)
{
    int v4;
    int v8;
    int v12;
    if (v0 != 0) {
        if (*(int *)v0 != 0) {
            v4 = ((struct o4_l *)(*(int *)v0))->f;
            v8 = ((struct o8_l *)(*(int *)v0))->f;
            v12 = ((struct o12_l *)(*(int *)v0))->f;
            FUN_08049454(v4);
            v4 = 0;
            FUN_08049454(v8);
            v8 = 0;
            FUN_08049454(v12);
            v12 = 0;
            FUN_08049454(((struct o16_l *)(*(int *)v0))->f);
            ((struct o16_l *)(*(int *)v0))->f = 0;
        }
        FUN_08049454(*(int *)v0);
        *(int *)v0 = 0;
    }
}

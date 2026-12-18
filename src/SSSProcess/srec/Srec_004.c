/* asmtree-cflags: -gcc=3.4 -O0 */
struct o4_l { char p[4]; int f; };
struct o8_l { char p[8]; int f; };
int FUN_0810ce2e();

void Srec_004(int v0, int v4, int v8) __asm__("FUN_080b3560");

void Srec_004(int v0, int v4, int v8)
{
    if ((v0 != 0) && (FUN_0810ce2e(((struct o4_l *)v0)->f, v4, v8) != 0)) {
        ((struct o8_l *)v0)->f = 1;
    }
}

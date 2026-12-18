/* asmtree-cflags: -gcc=3.4 -O0 */
struct o4632_l { char p[4632]; int f; };
struct o4636_l { char p[4636]; int f; };
struct o4640_l { char p[4640]; int f; };
struct o4644_l { char p[4644]; int f; };
struct o64_l { char p[64]; int f; };
struct o68_l { char p[68]; int f; };
struct o72_l { char p[72]; int f; };
struct o76_l { char p[76]; int f; };
int FUN_08049454();

void Srec_142(int v0) __asm__("FUN_080c61a0");

void Srec_142(int v0)
{
    FUN_08049454(((struct o64_l *)v0)->f);
    ((struct o64_l *)v0)->f = 0;
    FUN_08049454(((struct o68_l *)v0)->f);
    ((struct o68_l *)v0)->f = 0;
    FUN_08049454(((struct o72_l *)v0)->f);
    ((struct o72_l *)v0)->f = 0;
    FUN_08049454(((struct o76_l *)v0)->f);
    ((struct o76_l *)v0)->f = 0;
    FUN_08049454(((struct o4632_l *)v0)->f);
    ((struct o4632_l *)v0)->f = 0;
    FUN_08049454(((struct o4640_l *)v0)->f);
    ((struct o4640_l *)v0)->f = 0;
    FUN_08049454(((struct o4636_l *)v0)->f);
    ((struct o4636_l *)v0)->f = 0;
    FUN_08049454(((struct o4644_l *)v0)->f);
    ((struct o4644_l *)v0)->f = 0;
}

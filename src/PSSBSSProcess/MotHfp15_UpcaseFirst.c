/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void MotHfp15_UpcaseFirst(char *s) __asm__("FUN_08194eac");

void MotHfp15_UpcaseFirst(char *s)
{
    if ((unsigned char)(*s - 'a') <= 25)
        *s = *s - 32;
}

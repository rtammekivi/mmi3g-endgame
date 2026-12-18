/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int h08045264(char *) __asm__("FUN_08044944");
void g08045264(char *, int, int) __asm__("FUN_080451ec");
int f08045264(char *self) __asm__("FUN_08045264");
int f08045264(char *self)
{
    int r = h08045264(self);
    int ok = r != -1;
    if (ok)
        g08045264(self, r, r);
    return ok;
}

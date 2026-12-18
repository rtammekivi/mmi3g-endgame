/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void append080476e8(void *list, const int &v) __asm__("FUN_080476e8");
void addEntry0804cfc8(char *self, int v) __asm__("FUN_0804cfc8");
void addEntry0804cfc8(char *self, int v)
{
    append080476e8(self + 172, v);
}

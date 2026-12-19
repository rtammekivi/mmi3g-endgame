/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
extern char vt09267b1c[] __asm__("s_099fa734");
extern const int limit09267b1c __asm__("d_098336f0");
void f09267b1c(int *self) __asm__("FUN_09267b1c");
void f09267b1c(int *self)
{
    *(char **)self = vt09267b1c;
    self[1] = limit09267b1c;
    self[2] = limit09267b1c;
    self[3] = -limit09267b1c;
    self[4] = -limit09267b1c;
}

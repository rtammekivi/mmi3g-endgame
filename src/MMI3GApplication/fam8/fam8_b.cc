/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
extern char vt0851401c[] __asm__("d_09a31390");
void f0851401c(int *s) __asm__("FUN_0851401c");
void f0851401c(int *s) { s[2] = (int)vt0851401c; }
void f08518eb0(char *s, short *a) __asm__("FUN_08518eb0");
void f08518eb0(char *s, short *a) { *(short *)(s + 0x450) = *a; }
int f08516628(char *s) __asm__("FUN_08516628");
int f08516628(char *s) { return *(int *)(s + 56) || *(int *)(s + 60); }
int f0856f6d8(char *s) __asm__("FUN_0856f6d8");
int f0856f6d8(char *s) { return *(int *)(s + 0x18c); }

int f08551490(char *s) __asm__("FUN_08551490");
int f08551490(char *s) { char *p = *(char **)(s + 8); return *(int *)(p + 0x138); }

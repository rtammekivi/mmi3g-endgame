/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */

void *first08047b1c() __asm__("FUN_0804e788");
void *second08047b1c(void *p, char *q) __asm__("FUN_0804787e");
void third08047b1c(void *p, char *q) __asm__("FUN_08048068");
void call08047b1c(char *p) __asm__("FUN_08047b1c");

void call08047b1c(char *p)
{
    third08047b1c(second08047b1c(first08047b1c(), p + 20), p + 24);
}

void *first08047b54() __asm__("FUN_0804e768");
void *second08047b54(void *p, char *q) __asm__("FUN_08047860");
void third08047b54(void *p, char *q) __asm__("FUN_08047fd4");
void call08047b54(char *p) __asm__("FUN_08047b54");

void call08047b54(char *p)
{
    third08047b54(second08047b54(first08047b54(), p + 20), p + 24);
}

void *first0805ba0c() __asm__("FUN_0804e768");
void *second0805ba0c(void *p, char *q) __asm__("FUN_08047860");
void third0805ba0c(void *p, char *q) __asm__("FUN_0805b778");
void call0805ba0c(char *p) __asm__("FUN_0805ba0c");

void call0805ba0c(char *p)
{
    third0805ba0c(second0805ba0c(first0805ba0c(), p + 20), p + 24);
}

void *first0805ba44() __asm__("FUN_0804e788");
void *second0805ba44(void *p, char *q) __asm__("FUN_0804787e");
void third0805ba44(void *p, char *q) __asm__("FUN_0805b796");
void call0805ba44(char *p) __asm__("FUN_0805ba44");

void call0805ba44(char *p)
{
    third0805ba44(second0805ba44(first0805ba44(), p + 20), p + 24);
}

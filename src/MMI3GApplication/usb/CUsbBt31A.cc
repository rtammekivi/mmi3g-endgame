/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

char *itoa31A(int v, char *buf, int radix) __asm__("FUN_08049e18");
unsigned strlen31A(const char *s) __asm__("FUN_0804cc08");
int write31A(int fd, const char *p, unsigned n) __asm__("FUN_0804a72c");

void f089c48d0(char *self) __asm__("FUN_089c48d0");
void f089c48d0(char *self)
{
    char buf[20];
    if (*(int *)(self + 44) == -1)
        return;
    write31A(*(int *)(self + 44), itoa31A(8, buf, 10), strlen31A(buf) + 1);
    write31A(*(int *)(self + 44), itoa31A(23, buf, 10), strlen31A(buf) + 1);
    write31A(*(int *)(self + 44), itoa31A(24, buf, 10), strlen31A(buf) + 1);
    write31A(*(int *)(self + 44), itoa31A(9, buf, 10), strlen31A(buf) + 1);
    write31A(*(int *)(self + 44), itoa31A(21, buf, 10), strlen31A(buf) + 1);
    write31A(*(int *)(self + 44), itoa31A(666, buf, 10), strlen31A(buf) + 1);
    write31A(*(int *)(self + 44), itoa31A(441, buf, 10), strlen31A(buf) + 1);
    write31A(*(int *)(self + 44), itoa31A(6664, buf, 10), strlen31A(buf) + 1);
    write31A(*(int *)(self + 44), itoa31A(70, buf, 10), strlen31A(buf) + 1);
}

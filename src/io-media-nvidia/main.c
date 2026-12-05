/* asmtree-cflags: -O0 -fomit-frame-pointer */
int mm_main(int argc, char **argv) __asm__("FUN_0807c0e0");

int main(int argc, char **argv)
{
    return mm_main(argc, argv);
}

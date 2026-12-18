/* asmtree-cflags: -gcc=3.4 -O0 */
int FUN_08048168();

int init_string_lists(int v0) __asm__("FUN_080bf508");

int init_string_lists(int v0)
{
    char v4[18] = "init_string_lists";
    int v24;
    v24 = FUN_08048168(1, 20);
    if (v24 != 0) {
        *(int *)v0 = v24;
        return 0;
    }
    return 1;
}

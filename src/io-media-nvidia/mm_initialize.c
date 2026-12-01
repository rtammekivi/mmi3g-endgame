/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: strcmp=0x08045a50 AoAddDirectory=0x08045504 */
extern const char s_noaddonpath[] __asm__("s_082a2140");
extern const char s_dll_dir[] __asm__("s_082a214c");

int strcmp(const char *a, const char *b);
int AoAddDirectory(const char *path, void *x);

int MmInitialize(const char *path)
{
    if (path && strcmp(path, s_noaddonpath) == 0)
        return 0;
    if (path)
        AoAddDirectory(path, 0);
    else
        AoAddDirectory(s_dll_dir, 0);
    return 0;
}

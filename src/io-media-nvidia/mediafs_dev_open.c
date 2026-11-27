/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strlen=0x08045d20 strcpy=0x08044fb8 strcat=0x080455a0 open64=0x0804599c fstat64=0x080454a4 close=0x08045e10 */
struct stat64 {
    char p0[0x2c];
    unsigned mode;
    char p30[0x48 - 0x30];
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char str_control[] __asm__("s_082a155c");
extern const char msg_opening[] __asm__("s_082a1584");

unsigned strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
int open64(const char *path, int flags, ...);
int fstat64(int fd, struct stat64 *st);
int close(int fd);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

int mdev_open_path(int *fd, const char *dir, const char *name) __asm__("FUN_0807dce0");

int mdev_open_path(int *fd, const char *dir, const char *name)
{
    char path[0x100];

    if (strlen(dir) + strlen(name) > sizeof(path))
        return 78;
    strcpy(path, dir);
    strcat(path, name);
    io_log(str_mediafs, 7, msg_opening, path);
    *fd = open64(path, 0);
    if (*fd < 0)
        return 2;
    if (name == str_control) {
        struct stat64 st;

        if (fstat64(*fd, &st) == 0 && (*(volatile unsigned *)&st.mode & 0xf000) == 0x5000)
            return 0;
        close(*fd);
        return 2;
    }
    return 0;
}

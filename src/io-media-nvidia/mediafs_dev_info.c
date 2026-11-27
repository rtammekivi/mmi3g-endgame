/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: open64=0x0804599c close=0x08045e10 */
struct mdev {
    int fd;
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char msg_cant_open[] __asm__("s_082a14f4");

int open64(const char *path, int flags, ...);
int close(int fd);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int mdev_read_info(int fd, char **bufs) __asm__("FUN_0807d8e0");

int mdev_path_info(char **bufs, const char *path) __asm__("FUN_0807da80");
int mdev_info(struct mdev *d, char **bufs) __asm__("FUN_0807db00");

int mdev_path_info(char **bufs, const char *path)
{
    int fd = open64(path, 0);

    if (fd < 0) {
        io_log(str_mediafs, 2, msg_cant_open, path);
        return -1;
    }
    mdev_read_info(fd, bufs);
    close(fd);
    return 0;
}

int mdev_info(struct mdev *d, char **bufs)
{
    return mdev_read_info(d->fd, bufs);
}

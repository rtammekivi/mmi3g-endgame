/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 strlen=0x08045d20 strncat=0x0804587c open64=0x0804599c close=0x08045e10 __get_errno_ptr=0x08045684 */
struct mdev {
    int fd;
    char p4[36 - 4];
    int track;
    char p28[80 - 40];
    unsigned short changed;
};

extern const char str_playback[] __asm__("s_082a1774");

int devctl(int fd, int cmd, void *data, int n, int *info);
unsigned strlen(const char *s);
char *strncat(char *d, const char *s, unsigned n);
int open64(const char *path, int flags, ...);
int close(int fd);
int *__get_errno_ptr(void);

int mdev_set_track(struct mdev *d, int track) __asm__("FUN_0807ed20");

int mdev_set_track(struct mdev *d, int track)
{
    char path[256];
    int idx;
    int fd;
    int r = devctl(d->fd, 0x41000211, path, sizeof path, 0);

    if (r == 0) {
        strncat(path, str_playback, sizeof path - strlen(path));
        fd = open64(path, 0);
        if (fd >= 0) {
            idx = 0;
            idx = track - 1;
            d->track = track;
            r = devctl(fd, 0x80040e0b, &idx, sizeof idx, 0);
            close(fd);
            d->changed |= 1;
        } else {
            r = *__get_errno_ptr();
        }
    }
    return r;
}

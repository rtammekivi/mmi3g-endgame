/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: devctl=0x08045690 memset=0x08045954 atoi=0x08045ca8 */
struct mdev_info {
    char *album;
    char *artist;
    char *title;
    char *genre;
    char *composer;
    char *comment;
    char pad[40];
    short year;
    char month;
    char day;
    short track;
    short tracks;
};

struct mdev_date {
    short year;
    char pad[3];
    char day;
    char month;
    char rest[41];
};

int devctl(int fd, int cmd, void *data, int n, int *info);
void *memset(void *s, int c, unsigned n);
int atoi(const char *s);

int mdev_read_info(int fd, struct mdev_info *p) __asm__("FUN_0807d8e0");

int mdev_read_info(int fd, struct mdev_info *p)
{
    int r = 0;
    int info;
    struct mdev_date date;
    char buf[25];

    p->year = 0;
    p->month = 0;
    p->day = 0;
    p->track = 0;
    p->tracks = 0;
    memset(p->album, 0, 0x600);
    devctl(fd, 0x40010e64, p->album, 0x100, &info);
    devctl(fd, 0x40010e66, p->artist, 0x100, &info);
    devctl(fd, 0x40010e67, p->composer, 0x100, &info);
    devctl(fd, 0x40010e68, p->title, 0x100, &info);
    devctl(fd, 0x40010e65, p->genre, 0x100, &info);
    devctl(fd, 0x40010e6d, p->comment, 0x100, &info);
    info = 0;
    devctl(fd, 0x40010e6a, buf, 25, &info);
    if (info)
        p->track = atoi(buf);
    info = 0;
    devctl(fd, 0x40300e69, &date, 48, &info);
    if (info) {
        p->year = date.year;
        p->month = date.month;
        p->day = date.day;
    }
    if (p->album[0] || p->artist[0] || p->composer[0] || p->title[0] || p->genre[0])
        r = 1;
    return r;
}

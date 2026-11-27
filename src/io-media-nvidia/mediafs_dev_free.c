/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: free=0x08045e64 */
struct mdev {
    int fd;
    char p4[0x18 - 4];
    unsigned flags;
};

void free(void *p);
void mdev_close_c(struct mdev *d) __asm__("FUN_0807eca0");
void mdev_close_b(struct mdev *d) __asm__("FUN_0807e240");
void mdev_close_a(struct mdev *d) __asm__("FUN_0807e080");

void mdev_free(struct mdev *d) __asm__("FUN_0807dc80");

void mdev_free(struct mdev *d)
{
    if (d->flags & 4)
        mdev_close_c(d);
    if (d->flags & 2)
        mdev_close_b(d);
    if (d->flags & 1)
        mdev_close_a(d);
    free(d);
}

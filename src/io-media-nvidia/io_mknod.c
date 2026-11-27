/* asmtree-cflags: -gcc=2.95 -O1 */
extern const char msg_mknod[] __asm__("s_082a1444");

void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

int io_mknod(void) __asm__("FUN_0807d3e0");

int io_mknod(void)
{
    io_log(0, 7, msg_mknod);
    return 48;
}

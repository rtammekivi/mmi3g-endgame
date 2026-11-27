/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
extern const char msg_bluetooth_device[] __asm__("s_08202768");
int sprintf(char *s, const char *fmt, ...);

int mss_bluetooth_getname(void *mss, char *name)
{
    sprintf(name, msg_bluetooth_device);
    return 1;
}

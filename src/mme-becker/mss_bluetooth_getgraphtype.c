/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
extern const char str_a2dp_player[] __asm__("s_08202924");

const char *mss_bluetooth_getgraphtype(void)
{
    return str_a2dp_player;
}

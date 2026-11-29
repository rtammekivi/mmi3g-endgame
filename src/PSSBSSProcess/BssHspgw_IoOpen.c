/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHspgwIoConfig {
    void (*callback)(void *);
    void *ctx;
};

extern const char s_devPath[] __asm__("s_0836ed34");

void *io_open(const char *path, void *config) __asm__("FUN_081d8018");
void BssHspgw_Callback(void *ctx) __asm__("FUN_081b8e08");

void *BssHspgw_IoOpen(void *ctx) __asm__("FUN_081b7e98");

void *BssHspgw_IoOpen(void *ctx)
{
    struct BssHspgwIoConfig cfg;

    cfg.callback = BssHspgw_Callback;
    cfg.ctx = ctx;
    return io_open(s_devPath, &cfg);
}

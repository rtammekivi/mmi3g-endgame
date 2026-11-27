/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct irmc_cfg {
    void *fn;
    unsigned mode;
    void *ctx;
};

void *irmc_open(const char *name, struct irmc_cfg *cfg) __asm__("FUN_081de30c");

void *irmc_open3(const char *name, struct irmc_cfg *cfg) __asm__("FUN_081de3f0");

void *irmc_open3(const char *name, struct irmc_cfg *cfg)
{
    if (cfg)
        cfg->mode = 3;
    return irmc_open(name, cfg);
}

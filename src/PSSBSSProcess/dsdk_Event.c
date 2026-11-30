/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk {
    char pad[84];
    void *sml;
    char pad88[292];
    void *thread;
};

int sml_IsIdle(void *s) __asm__("FUN_080b32b4");
int sml_IsActive(void *s) __asm__("FUN_080b3794");
void sml_Process(void *s) __asm__("FUN_080b31e4");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");

void dsdk_Event(struct dsdk *d, const char *ev) __asm__("FUN_08090824");
void dsdk_Poll(struct dsdk *d) __asm__("FUN_08090874");

void dsdk_Event(struct dsdk *d, const char *ev)
{
    if (*ev == 14) {
        if (StarRec_PAL_SemaSignal(d->thread) != 0)
            ;
    } else if (sml_IsIdle(d->sml))
        sml_Process(d->sml);
}

void dsdk_Poll(struct dsdk *d)
{
    if (sml_IsActive(d->sml))
        sml_Process(d->sml);
}

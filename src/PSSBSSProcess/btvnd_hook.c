/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern void (*btvnd_prevCb)(void *p) __asm__("d_083b7478");

int btvnd_evtPre(void *p) __asm__("FUN_081e256c");
int bt_coreSetCbs(void (**cbs)(void *p)) __asm__("FUN_081ea6b0");
void btvnd_evt(void *p) __asm__("FUN_082139f0");
int btvnd_hook(void (**cbs)(void *p)) __asm__("FUN_08213a1c");

void btvnd_evt(void *p)
{
    btvnd_evtPre(p);
    if (btvnd_prevCb != 0)
        btvnd_prevCb(p);
}

int btvnd_hook(void (**cbs)(void *p))
{
    btvnd_prevCb = cbs[0];
    cbs[0] = btvnd_evt;
    return bt_coreSetCbs(cbs);
}

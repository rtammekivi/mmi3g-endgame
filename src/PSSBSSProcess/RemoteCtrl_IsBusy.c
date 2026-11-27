/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GRemoteCtrl_GetState(void *grc) __asm__("FUN_081083b4");
int RemoteCtrl_IsBusy(void *grc) __asm__("FUN_080fe5a4");

int RemoteCtrl_IsBusy(void *grc)
{
    int busy = 0;

    if (GRemoteCtrl_GetState(grc) != 3)
        busy = 1;
    return busy;
}

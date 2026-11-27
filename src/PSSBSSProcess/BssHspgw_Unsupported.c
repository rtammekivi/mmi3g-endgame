/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int BssHspgw_CallAcceptCB(void *self, void *call) __asm__("FUN_081b7a4c");
int BssHspgw_CallConnectScoCB(void *self, void *call) __asm__("FUN_081b7a5c");
int BssHspgw_CallDisconnectCB(void *self, void *call) __asm__("FUN_081b7a6c");
int BssHspgw_CallDisconnectScoCB(void *self, void *call) __asm__("FUN_081b7a7c");
int BssHspgw_CallRejectCB(void *self, void *call) __asm__("FUN_081b7a8c");
int BssHspgw_CallWriteCB(void *self, void *call) __asm__("FUN_081b7a9c");

int BssHspgw_CallAcceptCB(void *self, void *call)
{
    return 1;
}

int BssHspgw_CallConnectScoCB(void *self, void *call)
{
    return 1;
}

int BssHspgw_CallDisconnectCB(void *self, void *call)
{
    return 1;
}

int BssHspgw_CallDisconnectScoCB(void *self, void *call)
{
    return 1;
}

int BssHspgw_CallRejectCB(void *self, void *call)
{
    return 1;
}

int BssHspgw_CallWriteCB(void *self, void *call)
{
    return 1;
}

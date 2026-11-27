/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

struct SapDrvOps {
    void *init;
    void *deinit;
    void *open;
    void *close;
    void *connect;
    void *disconnect;
    void *status;
    void *response;
    void *setIdle;
    void *op9;
};

int SapDrv_Init(struct SapDrv *d) __asm__("FUN_08164718");
int SapDrv_DeInit(struct SapDrv *d) __asm__("FUN_08164270");
int SapDrv_Open(struct SapDrv *d, void *cb, struct SapDrvIo *io, void *ctx) __asm__("FUN_081642d0");
int SapDrv_Close(struct SapDrv *d) __asm__("FUN_08164328");
int SapDrv_Connect(struct SapDrv *d) __asm__("FUN_08164860");
int SapDrv_Disconnect(struct SapDrv *d, int immediate) __asm__("FUN_08164e84");
int SapDrv_GetStatus(struct SapDrv *d, int a, int b, int *out) __asm__("FUN_0816437a");
int SapDrv_Response(struct SapDrv *d, int kind, const char *str) __asm__("FUN_081643bc");
int SapDrv_SetIdle(struct SapDrv *d) __asm__("FUN_0816468c");
int FUN_08164984();

void SapDrv_GetInterface(struct SapDrvOps *ops) __asm__("FUN_0816420c");

void SapDrv_GetInterface(struct SapDrvOps *ops)
{
    if (ops != 0) {
        ops->init = SapDrv_Init;
        ops->deinit = SapDrv_DeInit;
        ops->open = SapDrv_Open;
        ops->close = SapDrv_Close;
        ops->connect = SapDrv_Connect;
        ops->disconnect = SapDrv_Disconnect;
        ops->status = SapDrv_GetStatus;
        ops->response = SapDrv_Response;
        ops->setIdle = SapDrv_SetIdle;
        ops->op9 = FUN_08164984;
    }
}

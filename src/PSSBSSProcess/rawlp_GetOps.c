/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct rawlp;

struct rawlp_ops {
    int (*init)(struct rawlp *h);
    int (*deinit)(struct rawlp *h);
    int (*open)(struct rawlp *h, const char *name, void *cb, void *ctx);
    int (*close)(struct rawlp *h);
    int (*write)(struct rawlp *h, void *arg);
    int (*receive)(struct rawlp *h);
};

int rawlp_Init(struct rawlp *h) __asm__("FUN_080aeae8");
int rawlp_Deinit(struct rawlp *h) __asm__("FUN_080aeb12");
int rawlp_Open(struct rawlp *h, const char *name, void *cb, void *ctx) __asm__("FUN_080aeb34");
int rawlp_Close(struct rawlp *h) __asm__("FUN_080aeb68");
int rawlp_Write(struct rawlp *h, void *arg) __asm__("FUN_080aeb86");
int rawlp_Receive(struct rawlp *h) __asm__("FUN_080aeba8");

void rawlp_GetOps(struct rawlp_ops *ops) __asm__("FUN_080aeaa4");

void rawlp_GetOps(struct rawlp_ops *ops)
{
    if (ops != 0) {
        ops->init = rawlp_Init;
        ops->deinit = rawlp_Deinit;
        ops->open = rawlp_Open;
        ops->close = rawlp_Close;
        ops->write = rawlp_Write;
        ops->receive = rawlp_Receive;
    }
}

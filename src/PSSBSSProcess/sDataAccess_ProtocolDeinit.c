/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    int pad;
    void *protocol;
    void *buf;
    void *conn;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int dconn_Close(void *c) __asm__("FUN_080ae4c0");
int dproto_Close(void *h) __asm__("FUN_080ae552");

int sDataAccess_ProtocolDeinit(struct DataAccess *self) __asm__("FUN_08062a18");

int sDataAccess_ProtocolDeinit(struct DataAccess *self)
{
    int ret = 0;

    if (self != 0 && self->owner != 0) {
        if (self->protocol != 0) {
            if (dproto_Close(self->protocol) != 0)
                ret = 1;
            internStarRec_PAL_free(self->protocol);
            self->protocol = 0;
        }
        if (self->conn != 0) {
            if (dconn_Close(self->conn) != 0)
                ret = 1;
            internStarRec_PAL_free(self->conn);
            self->conn = 0;
        }
        if (self->buf != 0) {
            internStarRec_PAL_free(self->buf);
            self->buf = 0;
        }
    }
    return ret;
}

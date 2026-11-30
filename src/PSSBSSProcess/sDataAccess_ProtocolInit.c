/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    int pad;
    void *protocol;
    void *buf;
    void *conn;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int dproto_Init(void *h) __asm__("FUN_080ae4f8");
int dconn_Open(void *c) __asm__("FUN_080ae478");

int sDataAccess_ProtocolInit(struct DataAccess *self) __asm__("FUN_08062954");

int sDataAccess_ProtocolInit(struct DataAccess *self)
{
    int ret = 0;
    void *proto;
    void *conn;
    void *buf;

    if (self != 0 && self->owner != 0) {
        if ((proto = internStarRec_PAL_calloc(1, 0x2088)) == 0)
            ret = 1;
        else if ((conn = internStarRec_PAL_calloc(1, 0x20cc)) == 0)
            ret = 1;
        else if ((buf = internStarRec_PAL_calloc(1, 0x1668)) == 0)
            ret = 1;
        else {
            self->buf = buf;
            self->protocol = proto;
            self->conn = conn;
            if (dproto_Init(proto) != 0)
                ret = 1;
            if (dconn_Open(self->conn) != 0)
                ret = 1;
        }
        if (ret != 0) {
            if (self->protocol != 0) {
                internStarRec_PAL_free(self->protocol);
                self->protocol = 0;
            }
            if (self->conn != 0) {
                internStarRec_PAL_free(self->conn);
                self->conn = 0;
            }
            if (self->buf != 0) {
                internStarRec_PAL_free(self->buf);
                self->buf = 0;
            }
        }
    }
    return ret;
}

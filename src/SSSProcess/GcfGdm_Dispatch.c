/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmChan;

struct GdmDisp {
    int (*alloc)(struct GdmDisp *disp, int size, char **buf);
    int (*free)(struct GdmDisp *disp, char *buf);
    int (*send)(struct GdmDisp *disp, struct GdmChan *c, char *buf, int prio);
    int (*sendSync)(struct GdmDisp *disp, struct GdmChan *c, char *buf, int prio);
};

int StarRec_PAL_strlen(const char *s);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);

int GcfGdm_Dispatch(struct GdmDisp *disp, const char *msg, struct GdmChan *c, int flags) __asm__("FUN_0804dcb4");

int GcfGdm_Dispatch(struct GdmDisp *disp, const char *msg, struct GdmChan *c, int flags)
{
    int ret = 0;
    char *buf = 0;
    int len;
    int r;

    if (disp == 0 || msg == 0 || c == 0) {
        ret = 1;
    } else if ((len = StarRec_PAL_strlen(msg)) < 0) {
        ret = 1;
    } else if (disp->alloc(disp, len + 1, &buf) != 0) {
        ret = 1;
    } else {
        StarRec_PAL_memcpy(buf, msg, len);
        buf[len] = 0;
        if (flags == 1) {
            r = disp->sendSync(disp, c, buf, 256);
            if (r != 0) {
                if (disp->free(disp, buf) != 0 || r != 6)
                    ret = 1;
            }
        } else if (disp->send(disp, c, buf, 256) != 0) {
            disp->free(disp, buf);
            ret = 1;
        }
    }
    return ret;
}

#include "btos.h"

struct oppserver {
    struct oppserver *pSelf;
    void *io;
    void *buf;
    unsigned int len;
    void (*doneCb)(void *ctx, int status, struct oppserver *self);
    void *doneCtx;
    void (*putCb)(void *ctx, int a, int b, int c);
    void *putCtx;
    void (*dataCb)(void *ctx, void *buf, unsigned int len);
    void *dataCtx;
    void (*cb7)(void *ctx);
    void *ctx7;
    void (*cb8)(void *ctx);
    void *ctx8;
    int pad38[2];
    void (*closeCb)(void *ctx, int status);
    void *closeCtx;
};

extern int oppserver_busy __asm__("d_083b6ec0");

void internStarRec_PAL_assert(int cond, const char *file, int line, const char *msg) __asm__("FUN_080474bc");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char opp_file[] __asm__("s_08386960");
extern const char scp_msgNull[] __asm__("s_08386988");
extern const char scp_msgFreed[] __asm__("s_083869c8");
extern const char scp_msgBad[] __asm__("s_08386a3c");

#define SCP_CHECK_SELF(self, line, fail) \
    if ((self) == 0) { \
        internStarRec_PAL_assert(0, opp_file, line, scp_msgNull); \
        fail; \
    } else if ((self)->pSelf == 0) { \
        internStarRec_PAL_assert(0, opp_file, line, scp_msgFreed); \
        fail; \
    } else if ((self) != (self)->pSelf) { \
        internStarRec_PAL_assert(0, opp_file, line, scp_msgBad); \
        fail; \
    }

extern const char scp_msgAbortCb[] __asm__("s_08386acc");
extern const char scp_msgContinueCb[] __asm__("s_08386b0c");

void bss_lock(void) __asm__("FUN_081a8e2c");
void bss_unlock(void) __asm__("FUN_081a8e4c");
int io_write(void *io, void *msg, int flags) __asm__("FUN_081d80c0");

struct oppserver_msg {
    int type;
    int arg;
};

extern const char scp_msgAddrNull[] __asm__("s_08386b50");
extern const char scp_msgAddrEmpty[] __asm__("s_08386b90");

#define SCP_CHECK_STR(s, line, nullmsg, emptymsg, fail) \
    if ((s) == 0) { \
        internStarRec_PAL_assert(0, opp_file, line, nullmsg); \
        fail; \
    } else if (*(s) == 0) { \
        internStarRec_PAL_assert(0, opp_file, line, emptymsg); \
        fail; \
    }

#define SCP_CHECK_PTR(p, line, msg, fail) \
    if ((p) == 0) { \
        internStarRec_PAL_assert(0, opp_file, line, msg); \
        fail; \
    }

struct bt_bdaddr {
    unsigned char b[6];
};

struct bt_bdaddr bt_strToAddr(const char *s) __asm__("FUN_081e981c");
struct oppserver *oppserver_new(void) __asm__("FUN_081e279c");
int oppserver_open(struct oppserver *self) __asm__("FUN_081e2858");
int oppserver_closeIo(struct oppserver *self) __asm__("FUN_081e2b3c");
void oppserver_delete(struct oppserver *self) __asm__("FUN_081e27bc");

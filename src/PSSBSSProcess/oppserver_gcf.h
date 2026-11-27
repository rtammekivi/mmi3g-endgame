#include "pss.h"

extern int oppgcf_busy __asm__("d_083b6158");

void internStarRec_PAL_assert(int cond, const char *file, int line, const char *msg) __asm__("FUN_080474bc");

extern const char oppgcf_file[] __asm__("s_0837a970");
extern const char oppgcf_msgHandleNull[] __asm__("s_0837aa90");
extern const char oppgcf_msgHandleFreed[] __asm__("s_0837aad0");
extern const char oppgcf_msgHandleBad[] __asm__("s_0837ab44");

#define OPPGCF_CHECK_SELF(self, line, m0, m1, m2, fail) \
    if ((self) == 0) { \
        internStarRec_PAL_assert(0, oppgcf_file, line, m0); \
        fail; \
    } else if ((self)->pSelf == 0) { \
        internStarRec_PAL_assert(0, oppgcf_file, line, m1); \
        fail; \
    } else if ((self) != (self)->pSelf) { \
        internStarRec_PAL_assert(0, oppgcf_file, line, m2); \
        fail; \
    }

#define OPPGCF_CHECK_PTR(p, line, msg, fail) \
    if ((p) == 0) { \
        internStarRec_PAL_assert(0, oppgcf_file, line, msg); \
        fail; \
    }

struct oppgcf_server {
    struct oppgcf_server *pSelf;
    void *cdispatcher;
    void *config;
    void **dispatcher;
    void *instances;
};

struct oppgcf_handle {
    struct oppgcf_handle *pSelf;
    struct oppgcf_server *server;
    int id;
    void *ctx;
    char *dest;
};

void oppserver_gcfSend(void *cdispatcher, void **gcfStruct) __asm__("FUN_081c7784");
const char *oppserver_gcfResultString(unsigned result) __asm__("FUN_081c76cc");
int StarRec_HexCodecEncode(const char *in, int len, char *out, int *outLen) __asm__("FUN_080473c0");
int StarRec_DynArray_Get(void *array, int index, void *item) __asm__("FUN_0804783c");

extern const char oppgcf_msgRespNull[] __asm__("s_0837b00c");
extern const char oppgcf_msgRespFreed[] __asm__("s_0837b04c");
extern const char oppgcf_msgRespBad[] __asm__("s_0837b0c0");

struct oppgcf_resp {
    struct oppgcf_resp *pSelf;
    struct oppgcf_handle *handle;
    void *cdispatcher;
    void *gcf;
};

void oppserver_gcfRespFree(struct oppgcf_resp *resp) __asm__("FUN_081c7e08");
void oppserver_gcfHandleFree(struct oppgcf_handle *handle) __asm__("FUN_081c8050");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_DynArray_Set(void *array, int index, void *item) __asm__("FUN_08048c5c");
int StarRec_DynArray_GetSize(void *array, unsigned *size) __asm__("FUN_08046f44");
int StarRec_DynArray_DeInit(void **array) __asm__("FUN_080469e8");
extern const char oppgcf_msgInstNull[] __asm__("s_0837ae6c");
extern const char oppgcf_msgInstFreed[] __asm__("s_0837aeb0");
extern const char oppgcf_msgInstBad[] __asm__("s_0837af28");
int oppserver_gcfDeInit(struct oppgcf_server **pInstance) __asm__("FUN_081c81a8");
struct oppgcf_resp *oppserver_gcfRespCreate(void *cdispatcher, void *message) __asm__("FUN_081c8a60");
void *oppserver_gcfGetInstance(struct oppgcf_server *instance, void *message) __asm__("FUN_081c7d20");
extern const char oppgcf_msgMessage[] __asm__("s_0837afb0");
struct oppserver;
struct oppgcf_handle *oppserver_gcfHandleCreate(struct oppgcf_server *instance, const char *dest) __asm__("FUN_081c889c");

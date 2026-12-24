/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_CopyBytes(void *dst, const void *src, unsigned int n) __asm__("FUN_080a7d50");
struct GdmResValue *GdmRes_CreateEmpty(struct GdmRes *res) __asm__("FUN_080a7240");
struct GdmResValue *GdmRes_CreateTemp(struct GdmRes *res, int len) __asm__("FUN_080a70d8");
int GdmRes_CreateStatic(struct GdmRes **out, const void *data) __asm__("FUN_080a83e4");
int GdmRes_Free(struct GdmRes *res) __asm__("FUN_080a8278");

int GdmRes_CreateStatic(struct GdmRes **out, const void *data)
{
    struct GdmRes header;
    int error = 0;
    struct GdmRes *res;
    int size;
    int status;

    if (out == 0)
        return 3;
    size = sizeof(struct GdmRes);
    *out = 0;
    res = 0;
    GdmRes_memset(&header, 0, size);
    header.magic = 0x473a2d29;
    header.ready = 0;
    status = GdmRes_ReadHeader(&header, data);
    if (status != 0)
        return 4;
    header.heap = GdmResHeap_Create(header.f52[0], header.f52[1]);
    if (header.heap == 0)
        return 1;
    res = GdmResHeap_Alloc(header.heap, size, 0);
    if (res == 0) {
        GdmResHeap_Destroy(header.heap);
        return 1;
    }
    GdmRes_CopyBytes(res, &header, size);
    GdmRes_LoadCode(res, data);
    status = res->error;
    if (status != 0) {
        error = status;
        GdmRes_Free(res);
        return error;
    }
    res->stack = GdmResHeap_Alloc(res->heap, res->stackSize * 4, 0);
    if (res->stack == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->refs = GdmResBits_Create(res, res->stackSize);
    if (res->refs == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->sp = 0;
    res->valuePool = GdmResPool_Create(res, 16, 20, 1);
    if (res->valuePool == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->nodePool = GdmResPool_Create(res, 24, 20, 1);
    if (res->nodePool == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->state = 0;
    res->pc = *(const unsigned char **)res->code;
    res->entry = res->pc;
    res->banks[0] = res->stack;
    res->callPool = GdmResPool_Create(res, 20, 4, 1);
    if (res->callPool == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->unwindTo = 0;
    res->event = res->f36[1];
    res->result = -1;
    res->numArgs = 0;
    res->empty = GdmRes_CreateEmpty(res);
    if (res->empty == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->temp = GdmRes_CreateTemp(res, 0);
    if (res->temp == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->args = GdmRes_NewList(res, 1, 0);
    if (res->args == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->breakPool = GdmResPool_Create(res, 12, 10, 0);
    if (res->breakPool == 0) {
        error = 1;
        GdmRes_Free(res);
        return error;
    }
    res->breaks = 0;
    res->runState = 0;
    *out = res;
    return 0;
}

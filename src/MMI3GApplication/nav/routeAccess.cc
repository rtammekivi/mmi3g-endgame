/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "CRGSegInfo.h"

struct SRouteKey {
    char m_data[88];
};

struct SRouteRecord {
    char m_data[136];
};

class IRouteAccess {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual void v16() = 0;
    virtual void v20() = 0;
    virtual int close(int handle) = 0;
    virtual void v28() = 0;
    virtual void v32() = 0;
    virtual void v36() = 0;
    virtual void v40() = 0;
    virtual void v44() = 0;
    virtual int readState(int handle, int part, void *data) = 0;
    virtual int readPart(int handle, int part, int index, void *data) = 0;
    virtual void v56() = 0;
    virtual void v60() = 0;
    virtual void v64() = 0;
    virtual void v68() = 0;
    virtual void v72() = 0;
    virtual void v76() = 0;
    virtual void v80() = 0;
    virtual void v84() = 0;
    virtual void v88() = 0;
    virtual int readRecord(const SRouteKey *key, int part, int index, SRouteRecord *record) = 0;
};

extern IRouteAccess *routeAccess __asm__("d_09cafd0c");

void readRouteKey(const void *position, SRouteKey *key) __asm__("FUN_08286a20");
void convertRecord(void *target, const SRouteRecord *record) __asm__("FUN_082bc314");

int closeRoute(int handle) __asm__("FUN_0829b77c");
int readRouteRecord(const void *position, int part, int index, SRouteRecord *record) __asm__("FUN_0829b874");
int readRouteData(const void *position, int part, int index, void *target) __asm__("FUN_0829b8c8");
int readRoutePart(int handle, int part, int index, void *data) __asm__("FUN_0829bddc");
int readRouteState(int handle, int part, void *data) __asm__("FUN_0829be18");

int closeRoute(int handle)
{
    return routeAccess->close(handle) ? 0 : -1;
}

int readRouteRecord(const void *position, int part, int index, SRouteRecord *record)
{
    SRouteKey key;
    readRouteKey(position, &key);
    return routeAccess->readRecord(&key, part, index, record) ? 0 : -1;
}

int readRouteData(const void *position, int part, int index, void *target)
{
    SRouteRecord record;
    memset(&record, 0, sizeof(record));
    int result = readRouteRecord(position, part, index, &record);
    if (!result)
        convertRecord(target, &record);
    return result;
}

int readRoutePart(int handle, int part, int index, void *data)
{
    return routeAccess->readPart(handle, part, index, data) ? 0 : -1;
}

int readRouteState(int handle, int part, void *data)
{
    return routeAccess->readState(handle, part, data) ? 0 : -1;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct CHBTraceInfo;
class CHBByteStream;
class CPersistencyInterfaceId;
struct CPersistencyDataSetPosition;

void initTraceInfo(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void destroyTraceInfo(const CHBTraceInfo *info) __asm__("FUN_08079644");
void initByteStream(CHBByteStream *stream) __asm__("FUN_0807dd08");
void destroyByteStream(CHBByteStream *stream) __asm__("FUN_0807d524");
void initInterfaceId(CPersistencyInterfaceId *id, int majorVersion, int minorVersion) __asm__("FUN_08084d62");
void destroyInterfaceId(CPersistencyInterfaceId *id) __asm__("FUN_08084da2");
void initPosition(CPersistencyDataSetPosition *position, unsigned offset, unsigned size) __asm__("FUN_08521fac");

extern const CHBTraceInfo tiClient __asm__("d_09cdf5b8");
extern const char sClientTraceName[] __asm__("s_0954dfe0");
extern CHBByteStream sEmptyStream __asm__("d_09cdf5a0");
extern CPersistencyInterfaceId sClientInterfaceId __asm__("d_09cdf598");
extern CPersistencyInterfaceId sFileInterfaceId __asm__("d_09cdf5d0");
extern CPersistencyDataSetPosition sEmptyPosition __asm__("d_09cdf5c8");

void staticInitPersistencyClient(int initialize, int priority) __asm__("FUN_08521da4");
void staticInitPersistencyFileStructs(int initialize, int priority) __asm__("FUN_08522e64");

void staticInitPersistencyClient(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&tiClient, sClientTraceName);
    if (int now = priority == 0xffff && initialize == 1)
        initByteStream(&sEmptyStream);
    if (int now = priority == 0xffff && initialize == 1)
        initInterfaceId(&sClientInterfaceId, 1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyInterfaceId(&sClientInterfaceId);
    if (int now = priority == 0xffff && initialize == 0)
        destroyByteStream(&sEmptyStream);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&tiClient);
}

void staticInitPersistencyFileStructs(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initInterfaceId(&sFileInterfaceId, 1, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initPosition(&sEmptyPosition, 0, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyInterfaceId(&sFileInterfaceId);
}

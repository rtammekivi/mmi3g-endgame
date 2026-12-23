/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct SHBTypeInfo;

extern const SHBTypeInfo segmentInfoType __asm__("d_09d11048");
extern const SHBTypeInfo streamObjectType __asm__("d_09d11128");
extern const SHBTypeInfo objectType __asm__("d_09a6b5e4");

class CNavRISegmentInfo {
public:
    void *castTo(const SHBTypeInfo *type) __asm__("FUN_08e36190");
};

void *CNavRISegmentInfo::castTo(const SHBTypeInfo *type)
{
    void *object = 0;
    if (type == &segmentInfoType)
        object = this;
    else if (type == &objectType)
        object = this;
    else if (type == &streamObjectType)
        object = this;
    return object;
}

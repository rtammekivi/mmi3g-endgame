/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo syncInfo __asm__("d_09cf7894");
extern const char msgIgnoring[] __asm__("s_095e5de4");
extern const char msgPlayerSync[] __asm__("s_095e5e34");
extern const char msgRecorderSync[] __asm__("s_095e5e8c");
extern const char msgUnexpected[] __asm__("s_095e5ee8");

struct CPMedia {
    long long m_msid;
    long long m_fid;
    int m_type;
    CHBString m_name;
    CHBString m_path;
    int m_flags;
    int m_slotFlags;
    int m_slottype;
    int m_storage;
    int m_mediatype;
    int m_controller;
    int m_52;
};

int mediaSyncOptions(const CPMedia *media, int partial) __asm__("FUN_0876d6d4");

class CPMediaSync {
public:
    void syncPlayer(const long long &fid, int options, int priority) __asm__("FUN_0879fc98");
    void syncRecorder(const long long &fid, int options, int priority) __asm__("FUN_0879fbb4");

private:
    int m_0;
};

class CPMediaList {
public:
    void syncMedia(const CPMedia *media, int partial, int priority, int instance) __asm__("FUN_0876da6c");

private:
    int m_0[166];
    CPMediaSync m_664;
};

void CPMediaList::syncMedia(const CPMedia *media, int partial, int priority, int instance)
{
    CHBTrace trace(&syncInfo);
    int options = mediaSyncOptions(media, partial);
    if (!options) {
        trace.info(msgIgnoring, media->m_fid, media->m_slottype, media->m_storage, media->m_mediatype);
    } else if (instance == 0) {
        trace.info(msgPlayerSync, media->m_fid, media->m_slottype, media->m_storage, options);
        m_664.syncPlayer(media->m_fid, options, priority);
    } else if (instance == 1) {
        trace.info(msgRecorderSync, media->m_fid, media->m_slottype, media->m_storage, options);
        m_664.syncRecorder(media->m_fid, options, priority);
    } else {
        trace.error(msgUnexpected, instance);
    }
}

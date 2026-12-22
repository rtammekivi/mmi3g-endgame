/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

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

class CPMediaEntries {
public:
    int count() const { return m_count; }
    CPMedia &operator[](int index) __asm__("FUN_0876eeec");

private:
    int m_count;
    int m_4[26];
};

class CPMediaList {
public:
    void syncEntry(const long long &msid, const long long &fid, const int &partial, const int &priority, const int &instance) __asm__("FUN_0876ef24");

private:
    void syncMedia(const CPMedia *media, int partial, int priority, int instance) __asm__("FUN_0876da6c");

    int m_0[27];
    CPMediaEntries m_108;
    int m_216;
};

void CPMediaList::syncEntry(const long long &msid, const long long &fid, const int &partial, const int &priority, const int &instance)
{
    if (fid != 0 && m_216) {
        for (int i = 0; i < m_108.count(); i++) {
            CPMedia &media = m_108[i];
            if (media.m_fid == fid && media.m_msid == msid) {
                syncMedia(&media, partial, priority, instance);
                break;
            }
        }
    }
}

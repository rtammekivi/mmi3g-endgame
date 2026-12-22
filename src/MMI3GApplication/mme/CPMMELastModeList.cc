/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9CHBStringD1Ev=0x08077774 _ZN9SLastModeC1Ev=0x087836d4 _ZN18CPlaylistEntryListC1ERKS_=0x08780498 _ZN18CPlaylistEntryListaSERKS_=0x08780c34 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _Z10hbListCopyI9SLastModeEvPT_PKS1_i=0x08783b30 _ZN7CHBListI9SLastModeEC1ERKS1_=0x08783c18 _Znaj=0x0807e760 */
void *operator new[](unsigned size) throw();

#include "CHBList.h"
#include "CHBString.h"

class CPlaylistEntryList {
public:
    CPlaylistEntryList(const CPlaylistEntryList &other);
    ~CPlaylistEntryList();
    CPlaylistEntryList &operator=(const CPlaylistEntryList &other);

private:
    int m_0[10];
};

struct SLastMode {
    SLastMode();

    unsigned long long deviceID;
    unsigned long long mediumID;
    long long time;
    unsigned long long entryID;
    long long tracksessionID;
    int browseMode;
    int entryCount;
    int contentFilter;
    int startup;
    CHBString fileName;
    CHBString serialNumber;
    CPlaylistEntryList folderPath;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFilePersistencyMapper[] __asm__("s_095f047c");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFilePersistencyMapper);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<SLastMode>(SLastMode *dst, const SLastMode *src, int n);
template CHBList<SLastMode>::CHBList(const CHBList<SLastMode> &other);

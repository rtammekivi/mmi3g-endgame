/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 memcpy=0x08049910 _ZN12CBTProfileIdC1Ev=0x08f6d364 _ZN12CBTProfileIdD1Ev=0x08f6d3a6 _ZN7CHBListI12CBTProfileIdEC1Ev=0x0847fd40 _ZN7CHBListI12CBTProfileIdED1Ev=0x08480550 _Z10hbListCopyI12CBTProfileIdEvPT_PKS1_i=0x084805fc _ZN7CHBListI12CBTProfileIdE6insertEiiPKS0_=0x084806e0 _ZN7CHBListI12CBTProfileIdE6appendERKS0_=0x0848083c _ZN25CBTConnectionHistoryEntryC1Ev=0x08489164 _ZN25CBTConnectionHistoryEntryD1Ev=0x08489188 _ZN7CHBListI25CBTConnectionHistoryEntryEC1Ev=0x0847fc84 _ZN7CHBListI25CBTConnectionHistoryEntryED1Ev=0x084805a4 _Z10hbListCopyI25CBTConnectionHistoryEntryEvPT_PKS1_i=0x08480a40 _ZN7CHBListI25CBTConnectionHistoryEntryE6insertEiiPKS0_=0x08480abc _ZN7CHBListI25CBTConnectionHistoryEntryE6appendERKS0_=0x08480c28 _ZN12CBTSDPRecordC1Ev=0x08489208 _ZN12CBTSDPRecordD1Ev=0x08489250 _ZN7CHBListI12CBTSDPRecordEC1Ev=0x0848012c _ZN7CHBListI12CBTSDPRecordED1Ev=0x084804d0 _Z10hbListCopyI12CBTSDPRecordEvPT_PKS1_i=0x08481088 _ZN7CHBListI12CBTSDPRecordE6insertEiiPKS0_=0x08481104 _ZN7CHBListI12CBTSDPRecordE6appendERKS0_=0x0848126c _ZN7CHBListIiEC1Ev=0x08480038 _ZN7CHBListIiE6insertEiiPKi=0x08480e10 _ZN7CHBListIiE6appendERKi=0x08480f10 _ZN7CHBListIiE7reserveEi=0x08482c70 _ZN7CHBListIiE6resizeEiRKi=0x08482ce0 _Z10hbListCopyIiEvPT_PKS0_i=0x08480dc0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileSGBluetoothDevice[] __asm__("s_0951e7c0");

struct CBTProfileId {
    CBTProfileId();
    ~CBTProfileId();
    unsigned short uuid;
    unsigned short version;
};

struct CBTConnectionHistoryEntry {
    CBTConnectionHistoryEntry();
    ~CBTConnectionHistoryEntry();
    CBTConnectionHistoryEntry &operator=(const CBTConnectionHistoryEntry &e) __asm__("FUN_084891a0");
    int m_0[6];
};

struct CBTSDPRecord {
    CBTSDPRecord();
    ~CBTSDPRecord();
    CBTSDPRecord &operator=(const CBTSDPRecord &r) __asm__("FUN_0848921e");
    short m_0;
    int m_4;
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileSGBluetoothDevice);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template <> void hbListCopy<int>(int *dst, const int *src, int n);

template <class T> void CHBList<T>::append(const T &value)
{
    insert(m_count, 1, &value);
}

template CHBList<CBTProfileId>::CHBList();
template CHBList<CBTProfileId>::~CHBList();
template void hbListCopy<CBTProfileId>(CBTProfileId *dst, const CBTProfileId *src, int n);
template void CHBList<CBTProfileId>::insert(int index, int n, const CBTProfileId *values);
template void CHBList<CBTProfileId>::append(const CBTProfileId &value);

template CHBList<CBTConnectionHistoryEntry>::CHBList();
template CHBList<CBTConnectionHistoryEntry>::~CHBList();
template void hbListCopy<CBTConnectionHistoryEntry>(CBTConnectionHistoryEntry *dst, const CBTConnectionHistoryEntry *src, int n);
template void CHBList<CBTConnectionHistoryEntry>::insert(int index, int n, const CBTConnectionHistoryEntry *values);
template void CHBList<CBTConnectionHistoryEntry>::append(const CBTConnectionHistoryEntry &value);

template CHBList<CBTSDPRecord>::CHBList();
template CHBList<CBTSDPRecord>::~CHBList();
template void hbListCopy<CBTSDPRecord>(CBTSDPRecord *dst, const CBTSDPRecord *src, int n);
template void CHBList<CBTSDPRecord>::insert(int index, int n, const CBTSDPRecord *values);
template void CHBList<CBTSDPRecord>::append(const CBTSDPRecord &value);

template <> CHBList<int>::CHBList() : m_count(0), m_capacity(0), m_data(0), m_default(0)
{
}

template void CHBList<int>::insert(int index, int n, const int *values);
template void CHBList<int>::append(const int &value);
template void CHBList<int>::reserve(int n);
template void CHBList<int>::resize(int n, const int &fill);

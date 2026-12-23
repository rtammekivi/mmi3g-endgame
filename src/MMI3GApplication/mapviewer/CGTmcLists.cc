/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN11CGTmcStringC1Ev=0x0808b1a4 _ZN11CGTmcStringD1Ev=0x0808b138 _ZN11CGTmcStringC1ERKS_=0x0923b724 _ZN15CGTmcTextStreamC1Ev=0x08d12aa8 _ZN15CGTmcTextStreamD1Ev=0x08d12e04 _ZN12CGTmcIdArrayC1Ev=0x0806244c _ZN12CGTmcIdArrayD1Ev=0x080624a4 _ZN12CGTmcIdArrayC1ERKS_=0x0808aadc _Z10hbListCopyI9CGTmcLinkEvPT_PKS1_i=0x09256df8 _ZN7CHBListI9CGTmcLinkEC1ERKS1_=0x0933318c _Z10hbListCopyI16CGTmcDescriptionEvPT_PKS1_i=0x093333ac _ZN7CHBListI16CGTmcDescriptionE7reserveEi=0x09333428 _ZN7CHBListI16CGTmcDescriptionE6insertEiiPKS0_=0x0934be6c _ZN12CGTmcMessageC1Ev=0x09349b18 _Z10hbListCopyI12CGTmcMessageEvPT_PKS1_i=0x093347f0 _ZN7CHBListI12CGTmcMessageEC1ERKS1_=0x0933489c _ZN7CHBListI12CGTmcMessageE6insertEiiPKS0_=0x0934b698 _ZN7CHBListI12CGTmcMessageE7reserveEi=0x0934b834 _ZN7CHBListI12CGTmcMessageE6resizeEiRKS0_=0x0934b904 _Z10hbListCopyI17CGTmcLocationCodeEvPT_PKS1_i=0x09349c68 _ZN7CHBListI17CGTmcLocationCodeE7reserveEi=0x09349ce4 _ZN7CHBListI17CGTmcLocationCodeEC1ERKS1_=0x0934a67c _ZN7CHBListI17CGTmcLocationCodeE6insertEiiPKS0_=0x0934aec4 _ZN13CGTmcPositionC1Ev=0x09349564 _Z10hbListCopyI13CGTmcPositionEvPT_PKS1_i=0x0934aa98 _ZN7CHBListI13CGTmcPositionEC1ERKS1_=0x0934ab08 _ZN7CHBListI13CGTmcPositionE6insertEiiPKS0_=0x0934ad4c _Z10hbListCopyI9CGTmcTextEvPT_PKS1_i=0x0934c078 _ZN7CHBListI9CGTmcTextE7reserveEi=0x0934c0f4 _ZN7CHBListI9CGTmcTextEC1ERKS1_=0x0934c27c _ZN12CGTmcRequestC1Ev=0x0934d67c _ZN12CGTmcRequestC1ERKS_=0x0934ba8c _Z10hbListCopyI12CGTmcRequestEvPT_PKS1_i=0x0934e768 _ZN7CHBListI12CGTmcRequestEC1ERKS1_=0x0934e7e4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

extern const char tmcRendererFile[] __asm__("s_09a0f5ac");
extern const char tmcDataFile[] __asm__("s_09a137d0");

struct CGTmcLink {
    CGTmcLink() : m_from(0), m_to(0) {}
    CGTmcLink(const CGTmcLink &other) : m_from(other.m_from), m_to(other.m_to) {}

    int m_from;
    int m_to;
};

template <> void hbListCopy(CGTmcLink *dst, const CGTmcLink *src, int n);

struct CGTmcIdArray {
    CGTmcIdArray();
    CGTmcIdArray(const CGTmcIdArray &other);
    ~CGTmcIdArray();
    CGTmcIdArray &operator=(const CGTmcIdArray &other) __asm__("FUN_0808ab5c");

    int m_values[4];
};

struct CGTmcTextStream {
    CGTmcTextStream();
    ~CGTmcTextStream();

    int m_values[8];
};

struct CGTmcDescription {
    CGTmcDescription &operator=(const CGTmcDescription &other) __asm__("FUN_09349de4");

    CGTmcTextStream m_text;
    CGTmcIdArray m_ids;
    int m_values[8];
};

template <> void hbListCopy(CGTmcDescription *dst, const CGTmcDescription *src, int n);

struct CGTmcMessage {
    CGTmcMessage();

    int m_id;
    int m_location;
    short m_event;
    CGTmcIdArray m_ids;
    int m_start;
    int m_end;
};

struct CGTmcLocationCode {
    CGTmcLocationCode() : m_location(0), m_country(0), m_table(0), m_direction(0) {}

    short m_location;
    char m_country;
    char m_table;
    char m_direction;
};

struct CGTmcPosition {
    CGTmcPosition();

    int m_values[3];
};

template <> void hbListCopy(CGTmcPosition *dst, const CGTmcPosition *src, int n);

struct CGTmcString {
    CGTmcString();
    CGTmcString(const CGTmcString &other);
    ~CGTmcString();

    int m_values[4];
};

struct CGTmcText {
    CGTmcString m_text;
};

template <> void hbListCopy(CGTmcText *dst, const CGTmcText *src, int n);

struct CGTmcRequest {
    CGTmcRequest();
    CGTmcRequest(const CGTmcRequest &other);
    ~CGTmcRequest();

    int m_values[2];
};

template <> void hbListCopy(CGTmcRequest *dst, const CGTmcRequest *src, int n);

static inline const char *listFile(const CGTmcMessage *)
{
    return tmcRendererFile;
}

static inline const char *listFile(const CGTmcLocationCode *)
{
    return tmcDataFile;
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, listFile(dst));
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template CHBList<CGTmcLink>::CHBList(const CHBList &other);
template void CHBList<CGTmcDescription>::reserve(int n);
template void CHBList<CGTmcDescription>::insert(int index, int n, const CGTmcDescription *values);
template void hbListCopy(CGTmcMessage *dst, const CGTmcMessage *src, int n);
template CHBList<CGTmcMessage>::CHBList(const CHBList &other);
template void CHBList<CGTmcMessage>::insert(int index, int n, const CGTmcMessage *values);
template void CHBList<CGTmcMessage>::reserve(int n);
template void CHBList<CGTmcMessage>::resize(int n, const CGTmcMessage &fill);
template void hbListCopy(CGTmcLocationCode *dst, const CGTmcLocationCode *src, int n);
template void CHBList<CGTmcLocationCode>::reserve(int n);
template CHBList<CGTmcLocationCode>::CHBList(const CHBList &other);
template void CHBList<CGTmcLocationCode>::insert(int index, int n, const CGTmcLocationCode *values);
template CHBList<CGTmcPosition>::CHBList(const CHBList &other);
template void CHBList<CGTmcPosition>::insert(int index, int n, const CGTmcPosition *values);
template void CHBList<CGTmcText>::reserve(int n);
template CHBList<CGTmcText>::CHBList(const CHBList &other);
template CHBList<CGTmcRequest>::CHBList(const CHBList &other);

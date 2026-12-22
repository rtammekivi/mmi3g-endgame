/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN18CGHydraRequestDataC1Ev=0x08c8b638 _ZN18CGHydraRequestDataC1ER16CHBMessageStream=0x08c8ba38 _ZN7CHBListI17SGContainerHandleEC1Ev=0x08c8b564 _ZN7CHBListIxEC1Ev=0x083f97a4 _ZN7CHBListI15SGElementHandleEC1Ev=0x080af630 _ZN7CHBListItEC1Ev=0x0806244c _ZN7CHBListI17SGContainerHandleE7reserveEi=0x08c8b82c _Z10hbListCopyI17SGContainerHandleEvPT_PKS1_i=0x08c89c24 _Z4readI17SGContainerHandleER16CHBMessageStreamR7CHBListIT_ES2_=0x08c8b8a4 _Z5writeI17SGContainerHandleER16CHBMessageStreamRK7CHBListIT_ES2_=0x08c8b6a8 _Z4readI15SGElementHandleER16CHBMessageStreamR7CHBListIT_ES2_=0x08c8aaf0 _Z5writeI15SGElementHandleER16CHBMessageStreamRK7CHBListIT_ES2_=0x08c8a868 */
#include "CGHydraInterfaceProxy.h"
#include "CHBMessageLists.h"

template <> void hbListCopy(SGContainerHandle *to, const SGContainerHandle *from, int n);
template <> CHBMessageStream &write(const CHBList<SGElementHandle> &list, CHBMessageStream &stream);
template <> CHBMessageStream &read(CHBList<SGElementHandle> &list, CHBMessageStream &stream);
template <> CHBMessageStream &write(const CHBList<long long> &list, CHBMessageStream &stream) __asm__("FUN_084635c4");
template <> CHBMessageStream &read(CHBList<long long> &list, CHBMessageStream &stream) __asm__("FUN_084637e0");
template <> CHBMessageStream &write(const CHBList<unsigned short> &list, CHBMessageStream &stream) __asm__("FUN_080625e4");
template <> CHBMessageStream &read(CHBList<unsigned short> &list, CHBMessageStream &stream) __asm__("FUN_080627b4");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CGHydraRequestData &data) __asm__("FUN_08c8b708");
CHBMessageStream &operator>>(CHBMessageStream &stream, CGHydraRequestData &data) __asm__("FUN_08c8b914");

HB_PLAIN_STREAM(SGContainerHandle)

template void CHBList<SGContainerHandle>::reserve(int n);
template CHBMessageStream &write(const CHBList<SGContainerHandle> &list, CHBMessageStream &stream);
template CHBMessageStream &read(CHBList<SGContainerHandle> &list, CHBMessageStream &stream);

CGHydraRequestData::CGHydraRequestData()
{
}

CGHydraRequestData::CGHydraRequestData(CHBMessageStream &stream)
{
    stream >> *this;
}

CHBMessageStream &operator<<(CHBMessageStream &stream, const CGHydraRequestData &data)
{
    put(stream, data.m_0);
    put(stream, data.m_4);
    write(data.m_area, stream);
    put(stream, data.m_handle);
    write(data.m_36, stream);
    put(stream, data.m_selection);
    stream << data.m_text;
    put(stream, data.m_preferredScale);
    put(stream, data.m_updateFrequency);
    put(stream, data.m_88);
    write(data.m_elements, stream);
    put(stream, data.m_112);
    put(stream, data.m_116);
    write(data.m_attributes, stream);
    put(stream, data.m_136);
    put(stream, data.m_140);
    return stream;
}

CHBMessageStream &operator>>(CHBMessageStream &stream, CGHydraRequestData &data)
{
    get(stream, data.m_0);
    get(stream, data.m_4);
    read(data.m_area, stream);
    get(stream, data.m_handle);
    read(data.m_36, stream);
    get(stream, data.m_selection);
    stream >> data.m_text;
    get(stream, data.m_preferredScale);
    get(stream, data.m_updateFrequency);
    get(stream, data.m_88);
    read(data.m_elements, stream);
    get(stream, data.m_112);
    get(stream, data.m_116);
    read(data.m_attributes, stream);
    get(stream, data.m_136);
    get(stream, data.m_140);
    return stream;
}

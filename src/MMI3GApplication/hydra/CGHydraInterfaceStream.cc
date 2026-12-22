/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI18SGContainerElementE7reserveEi=0x08c8a8c8 _ZN7CHBListI17SGSingleContainerE7reserveEi=0x08c8a9b0 _ZN7CHBListI15SGElementHandleE7reserveEi=0x08c8aa88 _ZN7CHBListI13SGElementTextE7reserveEi=0x08c8ad8c _ZN7CHBListI11CGLayerInfoE7reserveEi=0x080b13e0 _Z10hbListCopyI18SGContainerElementEvPT_PKS1_i=0x08c87f28 _Z10hbListCopyI17SGSingleContainerEvPT_PKS1_i=0x08c88044 _Z10hbListCopyI15SGElementHandleEvPT_PKS1_i=0x08c87e2c _Z10hbListCopyI13SGElementTextEvPT_PKS1_i=0x08c88a70 _Z5writeI18SGContainerElementER16CHBMessageStreamRK7CHBListIT_ES2_=0x08c8a7a8 _Z4readI18SGContainerElementER16CHBMessageStreamR7CHBListIT_ES2_=0x08c8a940 _Z5writeI17SGSingleContainerER16CHBMessageStreamRK7CHBListIT_ES2_=0x08c8a808 _Z4readI17SGSingleContainerER16CHBMessageStreamR7CHBListIT_ES2_=0x08c8aa18 _Z5writeI15SGElementHandleER16CHBMessageStreamRK7CHBListIT_ES2_=0x08c8a868 _Z4readI15SGElementHandleER16CHBMessageStreamR7CHBListIT_ES2_=0x08c8aaf0 _Z5writeI11CGLayerInfoER16CHBMessageStreamRK7CHBListIT_ES2_=0x08c8ab60 _Z4readI11CGLayerInfoER16CHBMessageStreamR7CHBListIT_ES2_=0x08c8aeac _Z5writeI13SGElementTextER16CHBMessageStreamRK7CHBListIT_ES2_=0x08c8abc0 _Z4readI13SGElementTextER16CHBMessageStreamR7CHBListIT_ES2_=0x08c8ae3c */
#include "CGHydraInterface.h"

template <class T> inline void put(CHBMessageStream &stream, const T &value)
{
    stream.transfer((void *)&value, sizeof(T));
}

template <class T> inline void get(CHBMessageStream &stream, T &value)
{
    stream.transfer(&value, sizeof(T));
}

template <> void hbListCopy(SGContainerElement *to, const SGContainerElement *from, int n);
template <> void hbListCopy(SGSingleContainer *to, const SGSingleContainer *from, int n);
template <> void hbListCopy(SGElementHandle *to, const SGElementHandle *from, int n);
template <> void hbListCopy(SGElementText *to, const SGElementText *from, int n);

CHBMessageStream &operator<<(CHBMessageStream &stream, const CGLayerInfo &info) __asm__("FUN_08c8bd08");
CHBMessageStream &operator>>(CHBMessageStream &stream, CGLayerInfo &info) __asm__("FUN_08c8c094");
CHBMessageStream &operator<<(CHBMessageStream &stream, const SGElementText &text) __asm__("FUN_08c8bc78");
CHBMessageStream &operator>>(CHBMessageStream &stream, SGElementText &text) __asm__("FUN_08c8bcc0");

inline CHBMessageStream &operator<<(CHBMessageStream &stream, const int &value)
{
    put(stream, value);
    return stream;
}

inline CHBMessageStream &operator>>(CHBMessageStream &stream, int &value)
{
    get(stream, value);
    return stream;
}

inline CHBMessageStream &operator<<(CHBMessageStream &stream, const SGContainerElement &value)
{
    put(stream, value);
    return stream;
}

inline CHBMessageStream &operator>>(CHBMessageStream &stream, SGContainerElement &value)
{
    get(stream, value);
    return stream;
}

inline CHBMessageStream &operator<<(CHBMessageStream &stream, const SGSingleContainer &value)
{
    put(stream, value);
    return stream;
}

inline CHBMessageStream &operator>>(CHBMessageStream &stream, SGSingleContainer &value)
{
    get(stream, value);
    return stream;
}

inline CHBMessageStream &operator<<(CHBMessageStream &stream, const SGElementHandle &value)
{
    put(stream, value);
    return stream;
}

inline CHBMessageStream &operator>>(CHBMessageStream &stream, SGElementHandle &value)
{
    get(stream, value);
    return stream;
}

template <class T> CHBMessageStream &write(const CHBList<T> &list, CHBMessageStream &stream)
{
    stream << list.count();
    stream << list.m_default;
    for (int i = 0; i < list.m_count; i++)
        stream << list.m_data[i];
    return stream;
}

template <class T> CHBMessageStream &read(CHBList<T> &list, CHBMessageStream &stream)
{
    int count = 0;
    stream >> count;
    stream >> list.m_default;
    list.reserve(count);
    for (int i = 0; i < count; i++)
        stream >> list.m_data[i];
    list.m_count = count;
    return stream;
}

template <> CHBMessageStream &write(const CHBList<int> &list, CHBMessageStream &stream) __asm__("FUN_080ec7f4");
template <> CHBMessageStream &read(CHBList<int> &list, CHBMessageStream &stream) __asm__("FUN_080ec98c");
template <> void CHBList<CGLayerInfo>::reserve(int n);

template void CHBList<SGContainerElement>::reserve(int n);
template CHBMessageStream &write(const CHBList<SGContainerElement> &list, CHBMessageStream &stream);
template CHBMessageStream &read(CHBList<SGContainerElement> &list, CHBMessageStream &stream);
template void CHBList<SGSingleContainer>::reserve(int n);
template CHBMessageStream &write(const CHBList<SGSingleContainer> &list, CHBMessageStream &stream);
template CHBMessageStream &read(CHBList<SGSingleContainer> &list, CHBMessageStream &stream);
template void CHBList<SGElementHandle>::reserve(int n);
template CHBMessageStream &write(const CHBList<SGElementHandle> &list, CHBMessageStream &stream);
template CHBMessageStream &read(CHBList<SGElementHandle> &list, CHBMessageStream &stream);
template CHBMessageStream &write(const CHBList<CGLayerInfo> &list, CHBMessageStream &stream);
template CHBMessageStream &read(CHBList<CGLayerInfo> &list, CHBMessageStream &stream);
template void CHBList<SGElementText>::reserve(int n);
template CHBMessageStream &write(const CHBList<SGElementText> &list, CHBMessageStream &stream);
template CHBMessageStream &read(CHBList<SGElementText> &list, CHBMessageStream &stream);

CHBMessageStream &operator<<(CHBMessageStream &stream, const CGHydraMessageData &data)
{
    write(data.m_layers, stream);
    put(stream, data.m_position);
    put(stream, data.m_range);
    put(stream, data.m_error);
    put(stream, data.m_scale);
    put(stream, data.m_requestId);
    stream << data.m_text;
    put(stream, data.m_492);
    write(data.m_containers, stream);
    put(stream, data.m_container);
    write(data.m_containersFreed, stream);
    put(stream, data.m_596);
    write(data.m_ids, stream);
    write(data.m_handles, stream);
    write(data.m_texts, stream);
    put(stream, data.m_positionAtHandle);
    put(stream, data.m_748);
    return stream;
}

CHBMessageStream &operator>>(CHBMessageStream &stream, CGHydraMessageData &data)
{
    read(data.m_layers, stream);
    get(stream, data.m_position);
    get(stream, data.m_range);
    get(stream, data.m_error);
    get(stream, data.m_scale);
    get(stream, data.m_requestId);
    stream >> data.m_text;
    get(stream, data.m_492);
    read(data.m_containers, stream);
    get(stream, data.m_container);
    read(data.m_containersFreed, stream);
    get(stream, data.m_596);
    read(data.m_ids, stream);
    read(data.m_handles, stream);
    read(data.m_texts, stream);
    get(stream, data.m_positionAtHandle);
    get(stream, data.m_748);
    return stream;
}

CHBMessageStream &operator<<(CHBMessageStream &stream, const SGElementText &text)
{
    stream << (int)text.m_type;
    put(stream, text.m_key);
    stream << text.m_text;
    return stream;
}

CHBMessageStream &operator>>(CHBMessageStream &stream, SGElementText &text)
{
    int type = 0;
    stream >> type;
    text.m_type = type;
    get(stream, text.m_key);
    stream >> text.m_text;
    return stream;
}

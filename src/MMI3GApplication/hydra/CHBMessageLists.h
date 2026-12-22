#ifndef CHBMESSAGELISTS_H
#define CHBMESSAGELISTS_H

#include "CGHydraInterface.h"

template <class T> inline void put(CHBMessageStream &stream, const T &value)
{
    stream.transfer((void *)&value, sizeof(T));
}

template <class T> inline void get(CHBMessageStream &stream, T &value)
{
    stream.transfer(&value, sizeof(T));
}

#define HB_PLAIN_STREAM(T) \
    inline CHBMessageStream &operator<<(CHBMessageStream &stream, const T &value) \
    { \
        put(stream, value); \
        return stream; \
    } \
    inline CHBMessageStream &operator>>(CHBMessageStream &stream, T &value) \
    { \
        get(stream, value); \
        return stream; \
    }

HB_PLAIN_STREAM(int)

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

#endif

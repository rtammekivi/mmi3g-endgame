#ifndef CGHYDRAINTERFACE_H
#define CGHYDRAINTERFACE_H

#pragma interface

#include "CGLayerInfo.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();
void *operator new[](size_t size) throw();

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBMessageStream {
public:
    virtual ~CHBMessageStream();
    virtual int size();
    virtual int available();
    virtual int peek(void *data, int size);
    virtual int transfer(void *data, int size);
};

struct SGPoint {
    int isEmpty() const { return m_x == 0 && m_y == 0; }
    int operator==(const SGPoint &other) const { return m_x == other.m_x && m_y == other.m_y; }
    void clear()
    {
        m_x = 0;
        m_y = 0;
    }
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }

    int m_x;
    int m_y;
};

struct SGArea {
    int operator==(const SGArea &other) const { return m_from == other.m_from && m_to == other.m_to; }
    void clear()
    {
        m_from.clear();
        m_to.clear();
    }
    int isEmpty() const { return m_from.isEmpty() && m_to.isEmpty(); }
    bool intersects(const SGArea &other) const
    {
        return other.m_from.m_x <= m_to.m_x && other.m_from.m_y <= m_to.m_y && other.m_to.m_x >= m_from.m_x
            && other.m_to.m_y >= m_from.m_y;
    }

    SGPoint m_from;
    SGPoint m_to;
};

struct SGContainerElement {
    SGContainerElement() {}

    unsigned m_layer;
    unsigned long long m_container;
    SGArea m_area;
    int m_28;
    int m_32;
};

inline unsigned getHigh(const unsigned long long &value)
{
    return value >> 32;
}

inline unsigned getLow(const unsigned long long &value)
{
    return value;
}

struct SGLitContainerPosition {
    int m_0;
    unsigned short m_tile;
    unsigned short m_element;
};

struct SGRouteContainerOffsets {
    unsigned m_attributes;
    unsigned m_routeTile;
};

struct SGSingleContainer {
    int m_type;
    unsigned m_offset;
    union {
        unsigned m_layer;
        unsigned long long m_position;
        SGLitContainerPosition m_litPosition;
        SGRouteContainerOffsets m_routeOffsets;
    };
    unsigned m_size;
};

struct SGElementHandle {
    short m_type;
    short m_class;
    short m_4;
    short m_6;
};

struct SGElementText {
    int m_type;
    long long m_key;
    CHBString m_text;
};

struct SGRouteKey {
    SGRouteKey() : m_index(0xee)
    {
        m_words[0] = 0;
        m_words[1] = 0;
        m_words[2] = 0;
        m_words[3] = 0;
    }
    SGRouteKey(unsigned char index)
    {
        unsigned *words = m_words;
        words[0] = 0;
        words[1] = 0;
        words[2] = 0;
        words[3] = 0;
        m_index = index;
    }
    SGRouteKey(const SGRouteKey &other) : m_index(other.m_index)
    {
        m_words[0] = other.m_words[0];
        m_words[1] = other.m_words[1];
        m_words[2] = other.m_words[2];
        m_words[3] = other.m_words[3];
    }
    SGRouteKey &operator=(const SGRouteKey &other)
    {
        m_words[0] = other.m_words[0];
        m_words[1] = other.m_words[1];
        m_words[2] = other.m_words[2];
        m_words[3] = other.m_words[3];
        m_index = other.m_index;
        return *this;
    }

    int operator==(const SGRouteKey &other) const
    {
        return m_index == other.m_index && m_words[0] == other.m_words[0] && m_words[1] == other.m_words[1]
            && m_words[2] == other.m_words[2] && m_words[3] == other.m_words[3];
    }

    void set(unsigned a, unsigned b, unsigned c, unsigned d)
    {
        unsigned *words = m_words;
        words[0] = a;
        words[1] = b;
        words[2] = c;
        words[3] = d;
    }
    const char *format(char *text) const __asm__("FUN_08ca8c88");

    unsigned m_words[4];
    unsigned char m_index;
};

struct SGMatchedPosition {
    bool operator==(const SGMatchedPosition &other) const __asm__("FUN_08c8bc06");

    short m_valid;
    int m_4;
    SGPoint m_8;
    SGPoint m_16;
    int m_24;
    SGPoint m_28;
    SGPoint m_36;
    SGRouteKey m_routeKey;
    int m_64;
    int m_68;
    int m_72;
    SGPoint m_76;
};

struct SGContainerChange {
    int m_type;
    unsigned m_layer;
    unsigned long long m_first;
    unsigned long long m_last;
    SGArea m_area;
};

struct SGNavigableRange {
    bool operator==(const SGNavigableRange &other) const __asm__("FUN_08c8bba0");

    int m_0;
    int m_4;
    long long m_8;
    long long m_16;
    SGArea m_24;
};

struct SGErrorPending {
    int operator==(const SGErrorPending &other) const
    {
        return m_0 == other.m_0 && m_4 == other.m_4 && m_8 == other.m_8;
    }

    int m_0;
    int m_4;
    SGPoint m_8;
};

template <> CHBList<CGLayerInfo>::CHBList();
template <> CHBList<CGLayerInfo> &CHBList<CGLayerInfo>::operator=(const CHBList<CGLayerInfo> &other);
template <> CHBList<SGContainerElement>::CHBList();
template <> CHBList<SGContainerElement> &CHBList<SGContainerElement>::operator=(const CHBList<SGContainerElement> &other);
template <> CHBList<SGSingleContainer>::CHBList();
template <> CHBList<SGSingleContainer> &CHBList<SGSingleContainer>::operator=(const CHBList<SGSingleContainer> &other);
template <> CHBList<int>::CHBList();
template <> CHBList<int> &CHBList<int>::operator=(const CHBList<int> &other);
template <> CHBList<SGElementHandle>::CHBList();
template <> CHBList<SGElementHandle> &CHBList<SGElementHandle>::operator=(const CHBList<SGElementHandle> &other);
template <> CHBList<SGElementText>::CHBList();
template <> CHBList<SGElementText> &CHBList<SGElementText>::operator=(const CHBList<SGElementText> &other);

struct CGHydraMessageData {
    CGHydraMessageData();
    CGHydraMessageData(CHBMessageStream &stream);
    CGHydraMessageData(const CGHydraMessageData &other);

    CHBList<CGLayerInfo> m_layers;
    SGMatchedPosition m_position;
    SGNavigableRange m_range;
    SGErrorPending m_error;
    int m_scale;
    int m_requestId;
    CHBString m_text;
    int m_492;
    CHBList<SGContainerElement> m_containers;
    SGSingleContainer m_container;
    CHBList<SGSingleContainer> m_containersFreed;
    int m_596;
    CHBList<int> m_ids;
    CHBList<SGElementHandle> m_handles;
    CHBList<SGElementText> m_texts;
    SGMatchedPosition m_positionAtHandle;
    int m_748;
};

class CHBMessage {
public:
    CHBMessage(const int &address, int kind, unsigned id);
    CHBMessage(const int &address, const CHBMessage &other);
    CHBMessage(CHBMessageStream &stream);
    virtual ~CHBMessage();

private:
    char m_4[52];
};

class CGHydraMessage : public CHBMessage {
public:
    CGHydraMessage(const int &address, int kind, unsigned id);
    CGHydraMessage(const int &address, const CGHydraMessage &other);
    static CGHydraMessage *copy(const CGHydraMessage &other, const int &address) __asm__("FUN_08c8b480");
    void *operator new(size_t size) throw() __asm__("FUN_0807e738");

    CGHydraMessageData m_data;
};

CHBMessageStream &operator<<(CHBMessageStream &stream, const CHBString &text) __asm__("FUN_08077954");
CHBMessageStream &operator>>(CHBMessageStream &stream, CHBString &text) __asm__("FUN_0807809c");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CGHydraMessageData &data) __asm__("FUN_08c8ac20");
CHBMessageStream &operator>>(CHBMessageStream &stream, CGHydraMessageData &data) __asm__("FUN_08c8af20");

#endif

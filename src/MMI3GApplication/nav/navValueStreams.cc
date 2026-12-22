/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CSGMapWindowIdC1Ei=0x080d2bce _ZN14CSGMapWindowIdC1Ev=0x080d2bbc _ZN12CSGMapWindowC1Ev=0x080d2cc8 _ZN12CSGMapWindowC1EiijRK12CSGMapExtentS2_=0x080d2cf4 _ZN20CSGMapWindowResponseC1ERKS_=0x080d23dc _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x0807d454 _ZN9CHBStringD1Ev=0x08077774 _ZN17CSGTmcDataMessageC1Ev=0x080ec3cc _ZN12CSwdlMessageC2Ev=0x08075b40 _ZTV17CSGTmcDataMessage=0x093e6564 _ZN12CTmcDataItemC1Ev=0x080ec3a0 _ZN14SGMapZoomScaleC1ERKS_=0x0810f660 _ZN16CMapGuidanceInfoC1Eiii20CMapGuidanceDistanceRK9CHBString=0x0810f984 */
#include "CHBString.h"

class CHBMessageStream;

CHBMessageStream &operator>>(CHBMessageStream &stream, int &value) __asm__("FUN_0805e9d8");
CHBMessageStream &operator>>(CHBMessageStream &stream, unsigned &value) __asm__("FUN_0805ed94");
CHBMessageStream &operator<<(CHBMessageStream &stream, const int &value) __asm__("FUN_0805e9f6");
CHBMessageStream &operator<<(CHBMessageStream &stream, const unsigned &value) __asm__("FUN_0805edb2");

class CSGMapWindowId {
public:
    CSGMapWindowId();
    CSGMapWindowId(int id);

private:
    int m_id;
};

CHBMessageStream &operator>>(CHBMessageStream &stream, CSGMapWindowId &id) __asm__("FUN_080d2c48");

CHBMessageStream &operator>>(CHBMessageStream &stream, CSGMapWindowId &id)
{
    int value;
    stream >> value;
    id = CSGMapWindowId(value);
    return stream;
}

struct CSGMapExtent {
    CSGMapExtent() : m_x(0), m_y(0) {}
    CSGMapExtent(const CSGMapExtent &other) : m_x(other.m_x), m_y(other.m_y) {}

    int m_x;
    int m_y;
};

CHBMessageStream &operator>>(CHBMessageStream &stream, CSGMapExtent &extent) __asm__("FUN_080d27dc");
CHBMessageStream &operator<<(CHBMessageStream &stream, const CSGMapExtent &extent) __asm__("FUN_080d27fa");

class CSGMapWindow {
public:
    CSGMapWindow();
    CSGMapWindow(int id, int display, unsigned flags, const CSGMapExtent &position, const CSGMapExtent &size);
    CSGMapWindow &operator=(const CSGMapWindow &other) __asm__("FUN_080d1930");
    int id() const __asm__("FUN_080d2d24");
    int display() const __asm__("FUN_080d2d34");
    unsigned flags() const __asm__("FUN_080d2d44");
    int priority() const __asm__("FUN_080d2c94");
    void setPriority(int priority) __asm__("FUN_080d2c84");
    const CSGMapExtent &position() const __asm__("FUN_080d2ca4");
    const CSGMapExtent &size() const __asm__("FUN_080d2cb6");

private:
    int m_id;
    int m_display;
    unsigned m_flags;
    int m_priority;
    CSGMapExtent m_position;
    CSGMapExtent m_size;
};

CHBMessageStream &operator<<(CHBMessageStream &stream, const CSGMapWindow &window) __asm__("FUN_080d2d54");
CHBMessageStream &operator>>(CHBMessageStream &stream, CSGMapWindow &window) __asm__("FUN_080d2df8");

CHBMessageStream &operator<<(CHBMessageStream &stream, const CSGMapWindow &window)
{
    stream << window.id();
    stream << window.display();
    stream << window.priority();
    stream << window.flags();
    stream << window.position();
    stream << window.size();
    return stream;
}

CHBMessageStream &operator>>(CHBMessageStream &stream, CSGMapWindow &window)
{
    int id = 0;
    stream >> id;
    int display = 0;
    stream >> display;
    int priority = 0;
    stream >> priority;
    unsigned flags = 0;
    stream >> flags;
    CSGMapExtent position;
    stream >> position;
    CSGMapExtent size;
    stream >> size;
    window = CSGMapWindow(id, display, flags, position, size);
    window.setPriority(priority);
    return stream;
}

class CSGMapWindowResponse {
public:
    CSGMapWindowResponse(const CSGMapWindowResponse &other);

private:
    CSGMapWindowId m_id;
    CSGMapWindow m_window;
};

CSGMapWindowResponse::CSGMapWindowResponse(const CSGMapWindowResponse &other)
{
    m_id = other.m_id;
    m_window = other.m_window;
}

#pragma interface

class CSwdlMessage {
public:
    CSwdlMessage();
    virtual ~CSwdlMessage();

private:
    int m_4[4];
};

class CTmcDataItem {
public:
    CTmcDataItem();

private:
    int m_0[4];
};

class CSGTmcDataMessage : public CSwdlMessage {
public:
    CSGTmcDataMessage();
    virtual ~CSGTmcDataMessage();

private:
    CTmcDataItem m_item;
};

CSGTmcDataMessage::CSGTmcDataMessage()
{
}

struct SGMapZoomLevel {
    int m_mode;
    int m_index;
};

class SGMapZoomScale {
public:
    SGMapZoomScale(const SGMapZoomScale &other);

private:
    void set(SGMapZoomLevel level, float scale)
    {
        m_level = level;
        m_scale = scale;
    }

    SGMapZoomLevel m_level;
    float m_scale;
};

SGMapZoomScale::SGMapZoomScale(const SGMapZoomScale &other)
{
    set(other.m_level, other.m_scale);
}

struct CMapGuidanceDistance {
    int m_distance;
    int m_time;
};

class CMapGuidanceInfo {
public:
    CMapGuidanceInfo(int id, int kind, int state, CMapGuidanceDistance distance, const CHBString &text);

private:
    int m_id;
    int m_kind;
    int m_state;
    CMapGuidanceDistance m_distance;
    CHBString m_text;
};

CMapGuidanceInfo::CMapGuidanceInfo(int id, int kind, int state, CMapGuidanceDistance distance, const CHBString &text)
    : m_id(id), m_kind(kind), m_state(state), m_distance(distance), m_text(text)
{
}

class CMapViewerState {
public:
    bool operator==(const CMapViewerState &other) const __asm__("FUN_0810f506");

private:
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    unsigned char m_16;
    int m_20;
    int m_24;
    int m_28;
};

bool CMapViewerState::operator==(const CMapViewerState &other) const
{
    return other.m_16 == m_16 && other.m_0 == m_0 && other.m_4 == m_4 && other.m_8 == m_8 && other.m_12 == m_12
        && m_28 == other.m_28 && m_20 == other.m_20;
}

extern const char sPointBegin[] __asm__("s_093e9108");
extern const char sPointX[] __asm__("s_093e9114");
extern const char sPointY[] __asm__("s_093e9120");
extern const char sPointEnd[] __asm__("s_093e912c");

class SGPoint {
public:
    CHBString toString() const __asm__("FUN_0810f59c");

private:
    int m_x;
    int m_y;
};

CHBString SGPoint::toString() const
{
    CHBString text;
    CHBString field;
    text.append(CHBString(sPointBegin));
    field.format(sPointX, m_x);
    text.append(field);
    field.format(sPointY, m_y);
    text.append(field);
    text.append(CHBString(sPointEnd));
    return text;
}

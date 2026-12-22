/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavPositionC1ERKiS1_=0x080c0750 _ZN12CNavPositionD1Ev=0x0834043a _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN20CNavLocationNameListC1Ev=0x085cfb3c _ZN20CNavLocationNameListD1Ev=0x0855e214 */
#include "CHBString.h"
#include "CHBTrace.h"

class CHBStreamReader {
public:
    int read(unsigned short &value) __asm__("FUN_0805e99c");
};

struct CNavPosition {
    CNavPosition(const int &longitude, const int &latitude);
    ~CNavPosition();
    int m_0[2];
};

class CNavLocationEntry {
public:
    CNavLocationEntry();
    ~CNavLocationEntry();
    int type() const __asm__("FUN_0811e4a8");
    CHBString name() const __asm__("FUN_0811e4c8");
    void setType(int type) __asm__("FUN_081270de");
    void setSubtype(int subtype) __asm__("FUN_081517a8");
    void setName(const CHBString &name) __asm__("FUN_0813ecc4");
    void setPosition(const CNavPosition &position) __asm__("FUN_081517b8");

private:
    int m_0[5];
};

class CNavLocation {
public:
    void clear() __asm__("FUN_08343ec4");
    void append(const CNavLocationEntry &entry) __asm__("FUN_083440fc");
};

struct CNavLocationName {
    void convertTo(CNavLocationEntry &entry) const __asm__("FUN_085d0518");

    int m_type;
    int m_subtype;
    CHBString m_name;
    int m_longitude;
    int m_latitude;
};

class CNavLocationNameList {
public:
    CNavLocationNameList();
    ~CNavLocationNameList();
    CNavLocationNameList &operator=(const CNavLocationNameList &other) __asm__("FUN_08565584");
    int count() const { return m_count; }
    const CNavLocationName &operator[](int index) const __asm__("FUN_0856a218");
    void read(CHBStreamReader &stream) __asm__("FUN_085d015c");

private:
    int m_count;
    int m_4[7];
};

struct CNavLocationDescriptor {
    void copy(const CNavLocationNameList &from, CNavLocation &to) const __asm__("FUN_085cfe00");

    unsigned short m_version;
    int m_valid;
    CNavLocationNameList m_location;
    CNavLocationNameList m_detail;
    CNavLocationNameList m_guidable;
};

void convertLocation(const CNavLocationNameList &from, CNavLocation &to) __asm__("FUN_085cd264");
void copyLocation(const CNavLocationNameList &from, CNavLocation &to) __asm__("FUN_085d06c8");
CHBStreamReader &operator>>(CHBStreamReader &stream, CNavLocationDescriptor &location) __asm__("FUN_085d01d0");

extern const CHBTraceInfo traceConvert __asm__("d_09ce1714");
extern const CHBTraceInfo traceCopy __asm__("d_09ce1738");
extern const CHBTraceInfo traceDescriptorCopy __asm__("d_09ce1744");
extern const char sConvertEmptyAbbreviation[] __asm__("s_0958b134");
extern const char sCopyEmptyAbbreviation[] __asm__("s_0958b5a4");
extern const char sDescriptorEmptyAbbreviation[] __asm__("s_0958b698");

enum { COUNTRY_ABBREVIATION = 263 };

void convertLocation(const CNavLocationNameList &from, CNavLocation &to)
{
    CHBTrace trace(&traceConvert);
    to.clear();
    for (short i = 0; i < from.count(); i++) {
        if (from[i].m_type == COUNTRY_ABBREVIATION && from[i].m_name.length() == 0)
            trace.error(sConvertEmptyAbbreviation);
        CNavLocationEntry entry;
        entry.setPosition(CNavPosition(from[i].m_longitude, from[i].m_latitude));
        entry.setName(from[i].m_name);
        entry.setSubtype(from[i].m_subtype);
        entry.setType(from[i].m_type);
        to.append(entry);
    }
}

void CNavLocationDescriptor::copy(const CNavLocationNameList &from, CNavLocation &to) const
{
    CHBTrace trace(&traceCopy);
    int count = from.count();
    to.clear();
    CNavLocationEntry entry;
    for (int i = 0; i < count; i++) {
        from[i].convertTo(entry);
        if (entry.type() == COUNTRY_ABBREVIATION && entry.name().isEmpty())
            trace.error(sCopyEmptyAbbreviation);
        else
            to.append(entry);
    }
}

void copyLocation(const CNavLocationNameList &from, CNavLocation &to)
{
    CHBTrace trace(&traceDescriptorCopy);
    int count = from.count();
    to.clear();
    CNavLocationEntry entry;
    for (int i = 0; i < count; i++) {
        from[i].convertTo(entry);
        if (entry.type() == COUNTRY_ABBREVIATION && entry.name().isEmpty())
            trace.error(sDescriptorEmptyAbbreviation);
        else
            to.append(entry);
    }
}

CHBStreamReader &operator>>(CHBStreamReader &stream, CNavLocationDescriptor &location)
{
    unsigned short version;
    stream.read(version);
    location.m_version = version;
    location.m_valid = location.m_version == 10;
    if (location.m_valid) {
        location.m_location.read(stream);
        location.m_detail.read(stream);
        location.m_guidable.read(stream);
    } else {
        CNavLocationNameList empty;
        location.m_location = empty;
        location.m_detail = empty;
        location.m_guidable = empty;
        empty.read(stream);
        empty.read(stream);
        empty.read(stream);
    }
    return stream;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavPositionD1Ev=0x0834043a _ZN16CNavLocationNameC1Ev=0x085647e4 */
#include "CHBString.h"

class CIntList {
public:
    int count() const { return m_count; }
    void resize(int count, const int &value) __asm__("FUN_0806de7c");
    const int &operator[](int index) const __asm__("FUN_080d3950");
    void append(const int &value) __asm__("FUN_0806dfe8");

private:
    int m_count;
};

class CByteList {
public:
    unsigned count() const { return m_count; }
    const signed char &operator[](int index) const __asm__("FUN_08085ec0");
    void append(const signed char &value) __asm__("FUN_08066ae0");

private:
    unsigned m_count;
};

class CNavContainerData {
public:
    int write(const signed char &value) __asm__("FUN_0805e97e");
};

class CNavContainer {
public:
    CNavContainerData &data() { return m_data; }

private:
    int m_0;
    CNavContainerData m_data;
};

class CNavContainerReader {
public:
    unsigned count() const { return m_count; }
    int read(signed char &value) __asm__("FUN_0805e960");

private:
    int m_0[4];
    unsigned m_count;
};

struct CNavPosition {
    ~CNavPosition();
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");
    int m_0[2];
};

class CHmiLocationName {
public:
    int type() const __asm__("FUN_0811e4a8");
    int subtype() const __asm__("FUN_0811e4b8");
    CHBString name() const __asm__("FUN_0811e4c8");
    CNavPosition position() const __asm__("FUN_0811e4ec");
};

class CHmiLocationNameList {
public:
    int count() const __asm__("FUN_083417e8");
    const CHmiLocationName &at(int index) const __asm__("FUN_08343598");
};

struct CNavLocationName {
    CNavLocationName();
    void convertFrom(const CHmiLocationName &location) __asm__("FUN_085d047c");

    int m_type;
    int m_subtype;
    CHBString m_name;
    int m_longitude;
    int m_latitude;
};

class CNavLocationNameList {
public:
    void clear() __asm__("FUN_085bfff0");
    void append(const CNavLocationName &location) __asm__("FUN_085ce024");
};

class CNavLocationConverter {
public:
    void convertNames(const CHmiLocationNameList &from, CNavLocationNameList &to) __asm__("FUN_085d0284");
};

void convertLocationNames(const CHmiLocationNameList &from, CNavLocationNameList &to) __asm__("FUN_085d07b8");
void copyLocationNames(const CHmiLocationNameList &from, CNavLocationNameList &to) __asm__("FUN_085ce040");
void convertIntList(const CIntList &from, CIntList &to) __asm__("FUN_085cd71c");
void convertToContainer(const CByteList &from, CNavContainer &to) __asm__("FUN_085cd460");
void convertFromContainer(CNavContainerReader &from, CByteList &to) __asm__("FUN_085cd5a0");

void convertIntList(const CIntList &from, CIntList &to)
{
    to.resize(0, 0);
    for (int i = 0; i < from.count(); i++) {
        int value = from[i];
        to.append(value);
    }
}

void convertToContainer(const CByteList &from, CNavContainer &to)
{
    unsigned count = from.count();
    for (unsigned i = 0; i < count; i++)
        to.data().write(from[i]);
}

void convertFromContainer(CNavContainerReader &from, CByteList &to)
{
    unsigned count = from.count();
    for (unsigned i = 0; i < count; i++) {
        signed char value;
        from.read(value);
        to.append(value);
    }
}

void copyLocationNames(const CHmiLocationNameList &from, CNavLocationNameList &to)
{
    to.clear();
    for (short i = 0; i < from.count(); i++) {
        CNavLocationName location;
        location.m_longitude = from.at(i).position().longitude();
        location.m_latitude = from.at(i).position().latitude();
        location.m_name = from.at(i).name();
        location.m_subtype = from.at(i).subtype();
        location.m_type = from.at(i).type();
        to.append(location);
    }
}

void CNavLocationName::convertFrom(const CHmiLocationName &location)
{
    m_type = location.type();
    m_subtype = location.subtype();
    m_name = location.name();
    m_longitude = location.position().longitude();
    m_latitude = location.position().latitude();
}

void CNavLocationConverter::convertNames(const CHmiLocationNameList &from, CNavLocationNameList &to)
{
    int count = from.count();
    to.clear();
    CNavLocationName location;
    for (int i = 0; i < count; i++) {
        location.convertFrom(from.at(i));
        to.append(location);
    }
}

void convertLocationNames(const CHmiLocationNameList &from, CNavLocationNameList &to)
{
    int count = from.count();
    to.clear();
    CNavLocationName location;
    for (int i = 0; i < count; i++) {
        location.convertFrom(from.at(i));
        to.append(location);
    }
}

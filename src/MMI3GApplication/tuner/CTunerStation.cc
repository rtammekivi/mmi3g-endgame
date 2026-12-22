/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CTunerStationC1Ev=0x08f6ca2c _ZN13CTunerStationC1EiiRK9CHBStringhiiiiiii=0x08f6cabc _ZN13CTunerStationC1EiiPKchiiiiiii=0x08f6cb10 _ZN16CTunerRadioTextsC1Ev=0x08f6c718 */
#include "CMostProperty.h"

int textLength(const char *text) __asm__("FUN_0804cc08");
CHBString stationNameFromText(const char *text, int length) __asm__("FUN_08c7ac40");

class CTunerStation {
public:
    CTunerStation();
    CTunerStation(int frequency, int programId, const CHBString &name, unsigned char type, int a, int b, int c, int d,
                  int e, int f, int g);
    CTunerStation(int frequency, int programId, const char *name, unsigned char type, int a, int b, int c, int d, int e,
                  int f, int g);
    bool operator==(const CTunerStation &other) const __asm__("FUN_08f6ccd0");
    void set(int frequency, int programId, const char *name, unsigned char type, int a, int b, int c, int d, int e,
             int f, int g) __asm__("FUN_08f6cf90");
    static bool isSameProgram(const int &a, const int &b, const int &exact) __asm__("FUN_08f6cc28");
    bool isSameStation(const CTunerStation &other, const int &exact) const __asm__("FUN_08f6cc7c");

private:
    int m_frequency;
    int m_programId;
    int m_8;
    int m_12;
    int m_index;
    CHBString m_name;
    unsigned char m_type;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};

CTunerStation::CTunerStation()
    : m_frequency(0), m_programId(0), m_8(0), m_12(0), m_index(-1), m_type(0), m_28(0), m_32(0), m_36(0), m_40(0),
      m_44(0)
{
}

CTunerStation::CTunerStation(int frequency, int programId, const CHBString &name, unsigned char type, int a, int b,
                             int c, int d, int e, int f, int g)
    : m_frequency(frequency), m_programId(programId), m_8(d), m_12(e), m_index(-1), m_name(name), m_type(type),
      m_28(a), m_32(b), m_36(c), m_40(f), m_44(g)
{
}

CTunerStation::CTunerStation(int frequency, int programId, const char *name, unsigned char type, int a, int b, int c,
                             int d, int e, int f, int g)
    : m_frequency(frequency), m_programId(programId), m_8(d), m_12(e), m_index(-1), m_type(type), m_28(a), m_32(b),
      m_36(c), m_40(f), m_44(g)
{
    if (name)
        m_name = stationNameFromText(name, textLength(name));
}

bool CTunerStation::isSameProgram(const int &a, const int &b, const int &exact)
{
    bool same = false;
    int first = a;
    int second = b;
    if (first == second) {
        same = true;
    } else if (exact == 0 && (first & 0xf0ff) == (second & 0xf0ff)) {
        if ((first & 0xf00) > 0x300)
            same = (second & 0xf00) != 0;
        else if ((first & 0xf00) > 0)
            same = (second & 0xf00) > 0x300;
    }
    return same;
}

bool CTunerStation::isSameStation(const CTunerStation &other, const int &exact) const
{
    bool same = false;
    if (other.m_programId && m_programId) {
        int otherId = other.m_programId;
        int id = m_programId;
        if (isSameProgram(id, otherId, exact))
            same = true;
    } else if (other.m_frequency && m_frequency && other.m_frequency == m_frequency) {
        same = true;
    }
    return same;
}

bool CTunerStation::operator==(const CTunerStation &other) const
{
    if (m_frequency == other.m_frequency && m_programId == other.m_programId && m_8 == other.m_8
        && m_12 == other.m_12 && m_index == other.m_index && m_name == other.m_name && m_type == other.m_type
        && m_28 == other.m_28 && m_32 == other.m_32 && m_36 == other.m_36 && m_40 == other.m_40 && m_44 == other.m_44)
        return true;
    return false;
}

void CTunerStation::set(int frequency, int programId, const char *name, unsigned char type, int a, int b, int c, int d,
                        int e, int f, int g)
{
    m_frequency = frequency;
    m_programId = programId;
    if (name)
        m_name = stationNameFromText(name, textLength(name));
    m_type = type;
    m_28 = a;
    m_32 = b;
    m_36 = c;
    m_8 = d;
    m_12 = e;
    m_40 = f;
    m_44 = g;
}

struct CTunerStationNames {
    bool operator==(const CTunerStationNames &other) const __asm__("FUN_08f6ce8c");
    CHBString shortName;
    CHBString longName;
};

bool CTunerStationNames::operator==(const CTunerStationNames &other) const
{
    return shortName == other.shortName && longName == other.longName;
}

struct CTunerRadioTexts {
    CTunerRadioTexts();
    int m_0;
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    CHBString m_artist;
    CHBString m_title;
    CHBString m_album;
    CHBString m_genre;
};

CTunerRadioTexts::CTunerRadioTexts() : m_0(0), m_4(0), m_8(0), m_9(0), m_10(0)
{
}

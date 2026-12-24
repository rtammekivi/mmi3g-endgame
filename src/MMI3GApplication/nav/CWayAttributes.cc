/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CWayAttributes {
    char m_header[130];
    short m_attributes[11];
    int m_values[14];
};

class CWayAttributeFlags {
public:
    void clear() __asm__("FUN_08225228");
    void set(int flag) __asm__("FUN_0822523a");
    int getFlags() __asm__("FUN_0822524e");

private:
    int m_flags;
};

class CWayElement;

class CWay {
public:
    const CWayElement *getElement() __asm__("FUN_082289e4");
};

class CWayTarget {
public:
    void setFlags(int flags) __asm__("FUN_0822407a");
};

int readAttributes(const CWayElement *element, CWayAttributes *attributes) __asm__("FUN_08ecd8e0");

class CWayAttributeReader {
public:
    void update(CWayTarget *target, CWay *way) __asm__("FUN_08225408");
};

void CWayAttributeReader::update(CWayTarget *target, CWay *way)
{
    CWayAttributes attributes;
    if (!readAttributes(way->getElement(), &attributes)) {
        CWayAttributeFlags flags;
        flags.clear();
        if (attributes.m_attributes[0])
            flags.set(4096);
        if (attributes.m_attributes[1])
            flags.set(16384);
        if (attributes.m_attributes[2])
            flags.set(128);
        if (attributes.m_attributes[3])
            flags.set(2048);
        if (attributes.m_attributes[4])
            flags.set(8);
        if (attributes.m_attributes[5])
            flags.set(8192);
        if (attributes.m_attributes[8])
            flags.set(1024);
        if (attributes.m_attributes[10])
            flags.set(64);
        if (attributes.m_attributes[6])
            flags.set(32);
        if (attributes.m_attributes[7])
            flags.set(16);
        target->setFlags(flags.getFlags());
    }
}

struct CCountry {
    bool isSame(const CCountry &other) const
    {
        int value = m_value;
        return other.m_value == value;
    }

    signed char m_value;
};

struct CScoutAttributes {
    int m_values[3];
    int m_way;
    int m_start[3];
    unsigned int m_unused : 5;
    unsigned int m_roadType : 3;
    unsigned int m_unused2 : 2;
    unsigned int m_ferryType : 3;
    unsigned int m_unused3 : 5;
    unsigned int m_isRoundabout : 1;
    unsigned int m_unused4 : 13;
    unsigned int m_unused5 : 8;
    unsigned int m_isTunnel : 1;
    unsigned int m_isToll : 1;
    unsigned int m_isUrban : 1;
    unsigned int m_unused6 : 16;
    unsigned int m_isPrivate : 1;
    unsigned int m_isRestricted : 1;
    unsigned int m_unused7 : 3;
    unsigned int m_direction : 2;
    unsigned int m_unused8 : 30;
    CCountry m_country;
    unsigned int m_unused9 : 1;
    unsigned int m_surface : 2;
    unsigned int m_unused10 : 21;
    char m_unused11[22];
    signed char m_isReverse;
};

class CManeuverData {
public:
    int isValid() __asm__("FUN_082229b0");
    void setAttributes(int flags) __asm__("FUN_0822407a");
    void setStart(const int *start) __asm__("FUN_0821f4ec");
};

class CRouteListCalculator {
public:
    void updateAttributes(const CScoutAttributes &previous, const CScoutAttributes &next) __asm__("FUN_08225260");
    CManeuverData *getManeuver() __asm__("FUN_082240b4");
};

void CRouteListCalculator::updateAttributes(const CScoutAttributes &previous, const CScoutAttributes &next)
{
    CWayAttributeFlags flags;
    flags.clear();
    if (!previous.m_ferryType && previous.m_roadType <= 3)
        flags.set(4096);
    if (previous.m_isToll)
        flags.set(8192);
    if (previous.m_isUrban)
        flags.set(16384);
    if (previous.m_isTunnel)
        flags.set(2048);
    bool isOneWay = false;
    if (previous.m_direction) {
        switch ((unsigned short)previous.m_direction) {
        case 1:
            isOneWay = true;
            break;
        case 2:
            isOneWay = previous.m_isReverse == 1;
            break;
        case 3:
            isOneWay = previous.m_isReverse == 0;
            break;
        }
    }
    if (isOneWay)
        flags.set(8);
    if (previous.m_isPrivate)
        flags.set(1024);
    if (next.m_way && !next.m_country.isSame(previous.m_country))
        flags.set(32768);
    if (previous.m_surface != 1)
        flags.set(128);
    if (previous.m_isRoundabout)
        flags.set(64);
    if (previous.m_isRestricted)
        flags.set(32);
    if (getManeuver()->isValid()) {
        if (flags.getFlags())
            getManeuver()->setAttributes(flags.getFlags());
        getManeuver()->setStart(previous.m_start);
    }
}

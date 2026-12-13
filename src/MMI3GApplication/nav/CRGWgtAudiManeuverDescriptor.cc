/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN19CRGJunctionCalcTurnC1EP15CRGManeuverInfo12CRGWgtConfig=0x082ec3a4 _ZN16CRGJunctionArms8C1Ev=0x082ea884 _ZN16CRGJunctionArms8D1Ev=0x082ea094 _ZN17CRGJunctionArms16C1Ev=0x082eaab4 _ZN17CRGJunctionArms16D1Ev=0x082e9fac _ZN19CRGJunctionCalcTurnD1Ev=0x082ec3c4 memcpy=0x08049910 */
#include "CRGCauseOfUpdate.h"
#include "CRGFlags.h"

struct CRGManElement {
    short m_id;
    int m_type;
    short m_lanes;
};

struct CRGManTurn {
    int m_valid;
    int m_4;
    int m_8;
    short m_angle;
};

struct CRGLaneInfo {
    char m_pad[28];
    int m_mode;
};

class CRGManeuverInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual const CRGManElement *getElement();
    virtual const CRGManTurn *getTurn();
    virtual void v6();
    virtual int getKind();
    virtual short getDestinationAngle();
    virtual int getGuidanceState();
    virtual int isCalculating();
    virtual int isRecalculating();
    virtual void v12();
    virtual int isRightHandTraffic();
    virtual const CRGLaneInfo *getLaneInfo();
};

class TStaticString30 {
public:
    virtual ~TStaticString30();
    void append(const unsigned char &c) __asm__("FUN_082eae5c");
    void clear() __asm__("FUN_082eaec8");
    unsigned int length() const __asm__("FUN_082eb6dc");
    unsigned int size() const __asm__("FUN_082eb6ec");
    unsigned char &operator[](unsigned int i) __asm__("FUN_082eb694");
    int isEmpty() const __asm__("FUN_082eb7f8");

    unsigned char m_data[30];
    unsigned int m_length;
};

void TStaticString30::append(const unsigned char &c)
{
    if (m_length < 30) {
        *(m_data + m_length) = c;
        m_length++;
    }
}

void TStaticString30::clear()
{
    m_length = 0;
}

unsigned int TStaticString30::length() const
{
    return m_length;
}

unsigned int TStaticString30::size() const
{
    return length();
}

unsigned char &TStaticString30::operator[](unsigned int i)
{
    return m_data[i];
}

int TStaticString30::isEmpty() const
{
    return length() == 0;
}

class CRGAudiManDescriptor {
public:
    void setSymbol(int symbol) __asm__("FUN_082eaea0");
    void setDirection(unsigned char direction) __asm__("FUN_082eaeb0");
    void append(unsigned char arm) __asm__("FUN_082eae80");
    void clear() __asm__("FUN_082eaedc");

    char m_symbol;
    unsigned char m_direction;
    TStaticString30 m_arms;
    int m_hasDirection;
};

void CRGAudiManDescriptor::setSymbol(int symbol)
{
    m_symbol = symbol;
}

void CRGAudiManDescriptor::setDirection(unsigned char direction)
{
    m_direction = direction;
    m_hasDirection = 1;
}

void CRGAudiManDescriptor::append(unsigned char arm)
{
    m_arms.append(arm);
}

void CRGAudiManDescriptor::clear()
{
    m_symbol = 0;
    m_direction = 0;
    m_arms.clear();
    m_hasDirection = 0;
}

struct CRGWgtConfig {
    CRGFlags m_flags[3];
    int m_4;
    int m_8;
    int m_allArms;
};

class TStaticBits8 {
public:
    virtual ~TStaticBits8();
    unsigned char &operator[](unsigned int i) __asm__("FUN_082ec454");
    unsigned int size() const __asm__("FUN_082ec714");

    unsigned char m_bits[8];
};

class TStaticString16 {
public:
    virtual ~TStaticString16();
    void append(const unsigned char &c) __asm__("FUN_082ec558");
    void clear() __asm__("FUN_082ec778");

    unsigned char m_data[16];
    unsigned int m_length;
};

void TStaticString16::append(const unsigned char &c)
{
    if (m_length < 16) {
        *(m_data + m_length) = c;
        m_length++;
    }
}

class CRGJunctionArms8 {
public:
    CRGJunctionArms8();
    ~CRGJunctionArms8();
    unsigned char get(unsigned int i) __asm__("FUN_082ea760");
    unsigned int count() __asm__("FUN_082ea7f0");

    void clear() __asm__("FUN_082ecc24");
    void updateMask() __asm__("FUN_082ec724");
    void buildList() __asm__("FUN_082ec7e8");
    void add(unsigned char direction) __asm__("FUN_082eca0c");
    void addMirrored(int right, unsigned char direction) __asm__("FUN_082eca2c");

    unsigned int m_mask;
    TStaticBits8 m_sectors;
    TStaticString16 m_list;
};

void CRGJunctionArms8::updateMask()
{
    m_mask = 0;
    for (unsigned int i = 0; i < m_sectors.size(); i++)
        if (m_sectors[i])
            m_mask |= 1 << i;
}

void CRGJunctionArms8::buildList()
{
    m_list.clear();
    for (unsigned char s = 0; s < 8; s++) {
        if (m_mask & 1 << s) {
            unsigned char direction = s * 32;
            m_list.append(direction);
        }
    }
}

void CRGJunctionArms8::add(unsigned char direction)
{
    m_mask |= 1 << (direction >> 5);
}

void CRGJunctionArms8::addMirrored(int right, unsigned char direction)
{
    if (right)
        direction = -direction;
    add(direction);
}

class CRGJunctionArms16 {
public:
    CRGJunctionArms16();
    ~CRGJunctionArms16();
    unsigned char get(unsigned int i) __asm__("FUN_082ea77c");
    unsigned int count() __asm__("FUN_082ea808");

    void buildList() __asm__("FUN_082ec78c");

    unsigned int m_mask;
    char m_sectors[20];
    TStaticString16 m_list;
};

void CRGJunctionArms16::buildList()
{
    m_list.clear();
    for (unsigned char s = 0; s < 16; s++) {
        if (m_mask & 1 << s) {
            unsigned char direction = s * 16;
            m_list.append(direction);
        }
    }
}

class CRGJunctionCalcTurn {
public:
    CRGJunctionCalcTurn(CRGManeuverInfo *m, CRGWgtConfig config);
    ~CRGJunctionCalcTurn();
    void turnArms(CRGJunctionArms8 &arms, unsigned char &slip) __asm__("FUN_082ecc5c");
    void turnKind(int &kind, int &side) __asm__("FUN_082ec3d4");
    int turnSector(int kind) __asm__("FUN_082ec468");
    int positionSector(int rightHand, short percent) __asm__("FUN_082ec496");
    unsigned char sectorDirection(int sector) __asm__("FUN_082ec528");
    int angleSector(short angle) __asm__("FUN_082ec57c");
    void turnArmsByAngle(int kind, int side, CRGJunctionArms8 &arms) __asm__("FUN_082ec844");
    void turnArmsByType(int kind, int side, CRGJunctionArms8 &arms, int &straight) __asm__("FUN_082eca4c");
    void roundaboutArms(CRGJunctionArms16 &arms, unsigned char &exit) __asm__("FUN_082ecf68");
    void squareArms(CRGJunctionArms16 &arms, unsigned char &exit) __asm__("FUN_082ecdd8");

    CRGManeuverInfo *m_maneuver;
    CRGWgtConfig m_config;
};

CRGJunctionCalcTurn::CRGJunctionCalcTurn(CRGManeuverInfo *m, CRGWgtConfig config)
{
    m_maneuver = m;
    m_config = config;
}

void CRGJunctionCalcTurn::turnKind(int &kind, int &side)
{
    switch (m_maneuver->getElement()->m_type) {
    case 11:
        kind = 1;
        side = 1;
        break;
    case 10:
        kind = 2;
        side = 1;
        break;
    case 12:
        kind = 3;
        side = 1;
        break;
    case 16:
        kind = 1;
        side = 0;
        break;
    case 15:
        kind = 2;
        side = 0;
        break;
    case 17:
        kind = 3;
        side = 0;
        break;
    default:
        kind = 0;
        side = 0;
        break;
    }
}

int CRGJunctionCalcTurn::turnSector(int kind)
{
    int sector;
    switch (kind) {
    case 1:
        sector = 1;
        break;
    case 2:
        sector = 2;
        break;
    case 3:
        sector = 3;
        break;
    default:
        sector = 0;
        break;
    }
    return sector;
}

int CRGJunctionCalcTurn::positionSector(int rightHand, short percent)
{
    if (!rightHand)
        percent = 100 - percent;
    if (percent <= 9)
        return 1;
    if (percent <= 15)
        return 2;
    if (percent <= 21)
        return 3;
    if (percent <= 28)
        return 4;
    if (percent <= 33)
        return 5;
    if (percent <= 40)
        return 6;
    if (percent <= 46)
        return 7;
    if (percent <= 53)
        return 8;
    if (percent <= 60)
        return 9;
    if (percent <= 65)
        return 10;
    if (percent <= 72)
        return 11;
    if (percent <= 77)
        return 12;
    if (percent <= 85)
        return 13;
    if (percent <= 90)
        return 14;
    if (percent <= 99)
        return 15;
    return 0;
}

unsigned char CRGJunctionCalcTurn::sectorDirection(int sector)
{
    int d = (sector << 4) - 128;
    return d & 0xf0;
}

int CRGJunctionCalcTurn::angleSector(short angle)
{
    short a = (angle + 3600) % 360;
    return (a * 16 + 179) / 360 & 15;
}

void CRGJunctionCalcTurn::turnArms(CRGJunctionArms8 &arms, unsigned char &slip)
{
    arms.clear();
    slip = 0;
    int kind;
    int side = 0;
    int straight = 0;
    turnKind(kind, side);
    if (kind == 0)
        return;
    if (m_config.m_flags[2].isSet(1))
        turnArmsByAngle(kind, side, arms);
    else
        turnArmsByType(kind, side, arms, straight);
    if (!m_config.m_flags[2].isSet(4) && kind == 3)
        return;
    if (!m_config.m_flags[2].isSet(2) && kind == 1)
        return;
    if (!m_config.m_flags[2].isSet(8) && kind == 2 && straight)
        return;
    switch (m_maneuver->getElement()->m_lanes) {
    case 0:
    case 1:
        break;
    case 2:
        slip = 1;
        break;
    default:
        slip = 2;
        break;
    }
}

unsigned char directionOf(short angle) __asm__("FUN_082ec670");
int guidanceStateOf(CRGManeuverInfo *m) __asm__("FUN_082ec5dc");

unsigned char directionOf(short angle)
{
    short a = angle + 360;
    return ((a * 2 + 22) / 45 << 4) & 0xf0;
}

int guidanceStateOf(CRGManeuverInfo *m)
{
    int state = 0;
    int type = m->getElement()->m_type;
    switch (type) {
    case 41:
        state = 3;
        switch (m->getGuidanceState()) {
        case 30:
            state = 4;
            break;
        case 31:
            state = 5;
            break;
        case 32:
            state = 2;
            break;
        case 33:
            state = 1;
            break;
        case 34:
            state = 7;
            break;
        case 35:
            state = 8;
            break;
        case 36:
            state = 9;
            break;
        }
        break;
    case 1:
        if (m->isCalculating())
            state = 1;
        else if (m->isRecalculating())
            state = 7;
        break;
    }
    return state;
}

class CRGWgt {
public:
    virtual ~CRGWgt();
};

class CRGWgtAudiManeuverDescriptor : public CRGWgt {
public:
    bool update(CRGManeuverInfo *last, CRGManeuverInfo *cur) __asm__("FUN_082eafd0");
    void build(CRGManeuverInfo *m) __asm__("FUN_082ec280");
    void send() __asm__("FUN_082eb700");

    void buildElement(CRGManeuverInfo *m) __asm__("FUN_082ebbe4");
    void setDirectionSymbol(CRGAudiManDescriptor &d, int symbol, short angle) __asm__("FUN_082eb2c4");
    void setNoSymbol(CRGAudiManDescriptor &d) __asm__("FUN_082eb300");
    void setArrived(CRGAudiManDescriptor &d) __asm__("FUN_082eb318");
    void setStraight(CRGAudiManDescriptor &d) __asm__("FUN_082eb330");
    void setChangeLane(CRGAudiManDescriptor &d, int right) __asm__("FUN_082eb35c");
    void setUturn(CRGAudiManDescriptor &d, int rightHand) __asm__("FUN_082eb398");
    void setPrepareUturn(CRGAudiManDescriptor &d, int rightHand) __asm__("FUN_082eb3d4");
    void setKeepSide(CRGAudiManDescriptor &d, int right) __asm__("FUN_082eb410");
    void setTurnLanes(CRGAudiManDescriptor &d, int side, int angle, CRGManeuverInfo *m) __asm__("FUN_082eb44c");
    void setFork2(CRGAudiManDescriptor &d, int direction) __asm__("FUN_082eb4d0");
    void setFork3(CRGAudiManDescriptor &d, int direction) __asm__("FUN_082eb510");
    void setExit(CRGAudiManDescriptor &d, int right, int lanes, int mainRoad) __asm__("FUN_082eb540");
    void setExitRamp(CRGAudiManDescriptor &d, int right) __asm__("FUN_082eb600");
    void setPrepareRoundabout(CRGAudiManDescriptor &d) __asm__("FUN_082eb63c");
    void setFollowStreet(CRGAudiManDescriptor &d) __asm__("FUN_082eb668");
    void setTurn(CRGAudiManDescriptor &d, int side, int angle, CRGManeuverInfo *m) __asm__("FUN_082eb930");
    void setRoundabout(CRGAudiManDescriptor &d, CRGManeuverInfo *m) __asm__("FUN_082eba24");
    void setSquare(CRGAudiManDescriptor &d, CRGManeuverInfo *m) __asm__("FUN_082ebb0c");

    CRGAudiManDescriptor m_desc;
    CRGCauseOfUpdate m_cause;
    CRGWgtConfig m_config;
};

void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
extern const char s_0947b87c[] __asm__("s_0947b87c");
extern const char s_0947b8ac[] __asm__("s_0947b8ac");
extern const char s_0947b8d8[] __asm__("s_0947b8d8");

bool CRGWgtAudiManeuverDescriptor::update(CRGManeuverInfo *last, CRGManeuverInfo *cur)
{
    m_cause.clear();
    if (!last->getElement() || !cur->getElement())
        return false;
    if (!last->getTurn() || !cur->getTurn())
        return false;
    const CRGManElement *a = last->getElement();
    const CRGManElement *b = cur->getElement();
    if (a->m_id != b->m_id) {
        m_cause.set(1);
    } else if (a->m_type != b->m_type) {
        m_cause.set(2);
    } else if (a->m_lanes != b->m_lanes && (a->m_lanes > 1 || b->m_lanes > 1)) {
        m_cause.set(4);
    }
    if (m_cause.get())
        rgTrace((void *)0x09a32f08, s_0947b87c, m_cause.get(), b->m_id, b->m_type, b->m_lanes);
    if (!m_cause.get()) {
        switch (cur->getKind()) {
        case 0:
        case 1:
        case 4:
            if (last->getKind() == 3 || last->getKind() == 2) {
                if (cur->getTurn()->m_valid)
                    m_cause.set(0x200);
                else
                    m_cause.set(8);
            }
            break;
        case 3:
            if (last->getKind() == 2)
                m_cause.set(16);
            break;
        case 2:
            if (last->getKind() != 3 && last->getKind() != 2)
                m_cause.set(32);
            break;
        }
        if (m_cause.get())
            rgTrace((void *)0x09a32f08, s_0947b8ac, m_cause.get(), cur->getKind(), last->getKind());
    }
    if (!m_cause.get()) {
        int lastState = guidanceStateOf(last);
        int curState = guidanceStateOf(cur);
        if (lastState != curState) {
            m_cause.set(0x80);
        } else if (cur->getElement()->m_type == 41 || cur->getElement()->m_type == 1) {
            if (lastState == 6) {
                if (directionOf(last->getDestinationAngle()) != directionOf(cur->getDestinationAngle()))
                    m_cause.set(64);
            } else if (directionOf(last->getTurn()->m_angle) != directionOf(cur->getTurn()->m_angle)) {
                m_cause.set(0x100);
            }
        }
        if (m_cause.get())
            rgTrace((void *)0x09a32f08, s_0947b8d8, m_cause.get(), lastState, curState);
    }
    return m_cause.get() != 0;
}

void CRGWgtAudiManeuverDescriptor::setDirectionSymbol(CRGAudiManDescriptor &d, int symbol, short angle)
{
    d.setSymbol(symbol);
    d.setDirection(directionOf(angle));
}

void CRGWgtAudiManeuverDescriptor::setNoSymbol(CRGAudiManDescriptor &d)
{
    d.clear();
}

void CRGWgtAudiManeuverDescriptor::setArrived(CRGAudiManDescriptor &d)
{
    d.setSymbol(3);
}

void CRGWgtAudiManeuverDescriptor::setStraight(CRGAudiManDescriptor &d)
{
    d.setSymbol(13);
    d.setDirection(0);
}

void CRGWgtAudiManeuverDescriptor::setChangeLane(CRGAudiManDescriptor &d, int right)
{
    d.setSymbol(12);
    d.setDirection(right ? 0xc0 : 0x40);
}

void CRGWgtAudiManeuverDescriptor::setUturn(CRGAudiManDescriptor &d, int rightHand)
{
    d.setSymbol(25);
    d.setDirection(rightHand ? 0x40 : 0xc0);
}

void CRGWgtAudiManeuverDescriptor::setPrepareUturn(CRGAudiManDescriptor &d, int rightHand)
{
    d.setSymbol(31);
    d.setDirection(rightHand ? 0x40 : 0xc0);
}

void CRGWgtAudiManeuverDescriptor::setKeepSide(CRGAudiManDescriptor &d, int right)
{
    d.setSymbol(35);
    d.setDirection(right ? 0xc0 : 0x40);
}

void CRGWgtAudiManeuverDescriptor::setTurnLanes(CRGAudiManDescriptor &d, int side, int angle, CRGManeuverInfo *m)
{
    d.setSymbol(13);
    d.setDirection(side == 0xc0 ? -angle : angle);
    if (m->getElement()->m_lanes)
        d.append(side == 0xc0 ? 0xc1 : 0x41);
}

void CRGWgtAudiManeuverDescriptor::setFork2(CRGAudiManDescriptor &d, int direction)
{
    d.setSymbol(19);
    d.setDirection(direction);
    d.append(0xff);
}

void CRGWgtAudiManeuverDescriptor::setFork3(CRGAudiManDescriptor &d, int direction)
{
    d.setSymbol(20);
    d.setDirection(direction);
}

extern const int rgExitSymbol[] __asm__("d_0947b97c");
extern const unsigned char rgExitDirection[] __asm__("d_0947b98c");
extern const unsigned char rgExitSecond[] __asm__("d_0947b990");
extern const unsigned char rgExitMain[] __asm__("d_0947b994");

void CRGWgtAudiManeuverDescriptor::setExit(CRGAudiManDescriptor &d, int right, int lanes, int mainRoad)
{
    register int t __asm__("r1");
    if (right)
        t = 1;
    else
        t = 0;
    int i = t;
    if (mainRoad)
        i += 2;
    __asm__("" : : "r"(t));
    d.setSymbol(rgExitSymbol[i]);
    unsigned char v = rgExitDirection[i];
    d.setDirection(v);
    d.append(v);
    if (lanes > 1)
        d.append(rgExitSecond[i]);
    if (mainRoad) {
        if (mainRoad > 1)
            d.append(rgExitMain[i]);
        d.append(0);
    }
}

void CRGWgtAudiManeuverDescriptor::setExitRamp(CRGAudiManDescriptor &d, int right)
{
    d.setSymbol(right ? 15 : 16);
    d.setDirection(0);
    d.append(0);
}

void CRGWgtAudiManeuverDescriptor::setPrepareRoundabout(CRGAudiManDescriptor &d)
{
    d.setSymbol(29);
    d.setDirection(0);
}

void CRGWgtAudiManeuverDescriptor::setFollowStreet(CRGAudiManDescriptor &d)
{
    d.setSymbol(11);
    d.setDirection(0xff);
}

void CRGWgtAudiManeuverDescriptor::setTurn(CRGAudiManDescriptor &d, int side, int angle, CRGManeuverInfo *m)
{
    CRGJunctionArms8 arms;
    unsigned char slip;
    CRGJunctionCalcTurn calc(m, m_config);
    calc.turnArms(arms, slip);
    d.setSymbol(13);
    d.setDirection(side == 0xc0 ? -angle : angle);
    if (slip)
        d.append(side == 0xc0 ? 0xc1 : 0x41);
    for (unsigned int i = 0; i < arms.count(); i++)
        d.append(arms.get(i));
}

void CRGWgtAudiManeuverDescriptor::setRoundabout(CRGAudiManDescriptor &d, CRGManeuverInfo *m)
{
    CRGJunctionArms16 arms;
    unsigned char exit;
    CRGJunctionCalcTurn calc(m, m_config);
    calc.roundaboutArms(arms, exit);
    d.setSymbol(m->isRightHandTraffic() ? 21 : 22);
    d.setDirection(exit);
    if (m->getElement()->m_type != 4)
        d.append(0x80);
    for (unsigned int i = 0; i < arms.count(); i++)
        d.append(arms.get(i));
}

void CRGWgtAudiManeuverDescriptor::setSquare(CRGAudiManDescriptor &d, CRGManeuverInfo *m)
{
    CRGJunctionArms16 arms;
    unsigned char exit;
    CRGJunctionCalcTurn calc(m, m_config);
    calc.squareArms(arms, exit);
    d.setSymbol(m->isRightHandTraffic() ? 23 : 24);
    d.setDirection(exit);
    d.append(0x80);
    for (unsigned int i = 0; i < arms.count(); i++)
        d.append(arms.get(i));
}

void CRGWgtAudiManeuverDescriptor::buildElement(CRGManeuverInfo *m)
{
    if (!m->getElement())
        return;
    const CRGManElement *e = m->getElement();
    switch (e->m_type) {
    case 0:
        setNoSymbol(m_desc);
        break;
    case 11:
        setTurn(m_desc, 0xc0, 32, m);
        break;
    case 12:
        setTurn(m_desc, 0xc0, 96, m);
        break;
    case 16:
        setTurn(m_desc, 0x40, 32, m);
        break;
    case 17:
        setTurn(m_desc, 0x40, 96, m);
        break;
    case 20:
        setStraight(m_desc);
        break;
    case 21:
        setChangeLane(m_desc, 1);
        break;
    case 22:
        setChangeLane(m_desc, 0);
        break;
    case 27:
        setChangeLane(m_desc, 1);
        break;
    case 28:
        setChangeLane(m_desc, 0);
        break;
    case 2:
        setUturn(m_desc, m->isRightHandTraffic());
        break;
    case 24:
        setPrepareUturn(m_desc, m->isRightHandTraffic());
        break;
    case 34:
        setKeepSide(m_desc, 1);
        break;
    case 35:
        setKeepSide(m_desc, 0);
        break;
    case 10:
        if (m->getLaneInfo()->m_mode == 2)
            setTurnLanes(m_desc, 0xc0, 64, m);
        else
            setTurn(m_desc, 0xc0, 64, m);
        break;
    case 15:
        if (m->getLaneInfo()->m_mode == 2)
            setTurnLanes(m_desc, 0x40, 64, m);
        else
            setTurn(m_desc, 0x40, 64, m);
        break;
    case 5:
        setFork2(m_desc, 0xc0);
        break;
    case 6:
        setFork2(m_desc, 0x40);
        break;
    case 7:
        setFork3(m_desc, 0xc0);
        break;
    case 8:
        setFork3(m_desc, 0);
        break;
    case 9:
        setFork3(m_desc, 0x40);
        break;
    case 14:
        setFork2(m_desc, 0xc0);
        break;
    case 19:
        setFork2(m_desc, 0x40);
        break;
    case 13:
        setExit(m_desc, 1, e->m_lanes, 0);
        break;
    case 18:
        setExit(m_desc, 0, e->m_lanes, 0);
        break;
    case 50:
    case 56:
        setExitRamp(m_desc, 1);
        break;
    case 51:
    case 52:
        setExit(m_desc, 1, e->m_lanes, 1);
        break;
    case 53:
        setExit(m_desc, 0, e->m_lanes, 1);
        break;
    case 54:
        setExit(m_desc, 1, e->m_lanes, 2);
        break;
    case 55:
        setExit(m_desc, 0, e->m_lanes, 2);
        break;
    case 23:
        setPrepareRoundabout(m_desc);
        break;
    case 3:
    case 4:
    case 47:
        setRoundabout(m_desc, m);
        if (m_desc.m_arms.isEmpty()) {
            m_desc.clear();
            setFollowStreet(m_desc);
        }
        break;
    case 45:
        setSquare(m_desc, m);
        break;
    case 41:
        switch (guidanceStateOf(m)) {
        case 1:
            setDirectionSymbol(m_desc, 9, m->getTurn()->m_angle);
            break;
        case 2:
            setDirectionSymbol(m_desc, 8, m->getTurn()->m_angle);
            break;
        case 7:
            setDirectionSymbol(m_desc, 10, m->getTurn()->m_angle);
            break;
        case 4:
            setDirectionSymbol(m_desc, 7, m->getTurn()->m_angle);
            break;
        case 8:
            setDirectionSymbol(m_desc, 2, m->getTurn()->m_angle);
            break;
        case 9:
            setDirectionSymbol(m_desc, 4, m->getTurn()->m_angle);
            break;
        case 6:
            setDirectionSymbol(m_desc, 6, m->getDestinationAngle());
            break;
        default:
            setDirectionSymbol(m_desc, 6, m->getTurn()->m_angle);
            break;
        }
        break;
    case 1:
        if (guidanceStateOf(m) == 7)
            setDirectionSymbol(m_desc, 10, 0);
        else
            setFollowStreet(m_desc);
        break;
    case 31:
    case 32:
        setArrived(m_desc);
        break;
    case 25:
    case 26:
    case 42:
    case 46:
        setFollowStreet(m_desc);
        break;
    }
}

void CRGWgtAudiManeuverDescriptor::build(CRGManeuverInfo *m)
{
    m_desc.clear();
    if (!m->getTurn())
        return;
    switch (m->getKind()) {
    case 0:
    case 1:
    case 4:
        if (m_cause.isSet(0x200))
            setDirectionSymbol(m_desc, 9, m->getTurn()->m_angle);
        else
            setNoSymbol(m_desc);
        break;
    case 3:
        setArrived(m_desc);
        break;
    case 2:
        buildElement(m);
        break;
    }
}

struct CRGRingMessage {
    int m_id;
    int m_type;
    int m_number;
    int m_size;
    int m_length;
    unsigned char m_data[260];
};

class CRGRingWriter {
public:
    int write(CRGRingMessage &msg) __asm__("FUN_082d1f18");
    int m_0;
};

int rgTraceEnabled(void *ctx) __asm__("FUN_08e8319c");
int rgFormat(char *buf, int size, const char *format, ...) __asm__("FUN_080492f0");
void rgTraceHex(void *ctx, const char *text, const unsigned char *data, int length) __asm__("FUN_08e82d44");
extern const char s_0947b94c[] __asm__("s_0947b94c");

void CRGWgtAudiManeuverDescriptor::send()
{
    CRGRingMessage msg;
    int zero = 0;
    __asm__("" : "+r"(zero));
    msg.m_id = zero;
    msg.m_type = 0xe8;
    msg.m_size = 0xdc;
    msg.m_number = zero;
    unsigned char *data = msg.m_data;
    char symbol = m_desc.m_symbol;
    if (symbol == 0) {
        msg.m_length = zero;
    } else {
        data[0] = symbol;
        int n = 1;
        if (m_desc.m_hasDirection) {
            data[1] = m_desc.m_direction;
            n = 2;
        }
        for (unsigned int i = 0; i < m_desc.m_arms.size(); i++)
            data[n++] = m_desc.m_arms[i];
        msg.m_length = n;
    }
    if (rgTraceEnabled((void *)0x09a32f08)) {
        char text[10];
        rgFormat(text, 10, s_0947b94c, (unsigned char)msg.m_size, (unsigned char)msg.m_length);
        rgTraceHex((void *)0x09a32f08, text, data, msg.m_length);
    }
    CRGRingWriter writer;
    writer.write(msg);
}

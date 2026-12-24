/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CDeadReckoningPositionSlotC2Ev=0x080b44a4 _ZTV24CDeadReckoningStatistics=0x09a1a710 _ZN24CDeadReckoningStatisticsC2Ev=0x0937483c */
#pragma interface

struct SDeadReckoningPosition {
    int m_kind;
    int m_4;
    int m_longitude;
    int m_latitude;
    int m_heading;
};

struct SDeadReckoningSample {
    int m_0[5];
    SDeadReckoningPosition m_position;
};

class CDeadReckoningPositionSlot {
public:
    CDeadReckoningPositionSlot();
    virtual ~CDeadReckoningPositionSlot();
    virtual void onPosition(const SDeadReckoningSample *sample);

private:
    int m_4[3];
};

class CDeadReckoningStatistics : public CDeadReckoningPositionSlot {
public:
    CDeadReckoningStatistics();
    virtual ~CDeadReckoningStatistics();
    virtual void onPosition(const SDeadReckoningSample *sample) __asm__("FUN_09374674");

private:
    int m_total;
    int m_kind0;
    int m_kind1;
    int m_kind2;
    int m_kind3;
    int m_kind4;
    int m_kind5;
    int m_kind6;
    int m_kind7;
    int m_kind8;
    int m_kind9;
    int m_kind10;
    int m_kind11;
    int m_kind12;
    int m_kind13;
    int m_kind14;
    int m_kind15;
    int m_kind16;
    int m_kind17;
    int m_kind18;
    int m_kind19;
    int m_kind20;
    int m_kind21;
    int m_kind22;
    int m_kind23;
    int m_kind26;
    int m_other;
    int m_longitude;
    int m_latitude;
    short m_heading;
};

CDeadReckoningStatistics::CDeadReckoningStatistics()
    : m_total(0), m_kind0(0), m_kind1(0), m_kind2(0), m_kind3(0), m_kind4(0), m_kind5(0), m_kind6(0), m_kind7(0),
      m_kind8(0), m_kind9(0), m_kind10(0), m_kind11(0), m_kind12(0), m_kind13(0), m_kind14(0), m_kind15(0),
      m_kind16(0), m_kind17(0), m_kind18(0), m_kind19(0), m_kind20(0), m_kind21(0), m_kind22(0), m_kind23(0),
      m_kind26(0), m_other(0), m_longitude(0), m_latitude(0), m_heading(0)
{
}

void CDeadReckoningStatistics::onPosition(const SDeadReckoningSample *sample)
{
    const SDeadReckoningPosition &position = sample->m_position;
    m_longitude = position.m_longitude;
    m_latitude = position.m_latitude;
    m_heading = position.m_heading;
    switch (sample->m_position.m_kind) {
    case 0:
        m_kind0++;
        break;
    case 1:
        m_kind1++;
        break;
    case 2:
        m_kind2++;
        break;
    case 3:
        m_kind3++;
        break;
    case 4:
        m_kind4++;
        break;
    case 5:
        m_kind5++;
        break;
    case 6:
        m_kind6++;
        break;
    case 7:
        m_kind7++;
        break;
    case 8:
        m_kind8++;
        break;
    case 9:
        m_kind9++;
        break;
    case 10:
        m_kind10++;
        break;
    case 11:
        m_kind11++;
        break;
    case 12:
        m_kind12++;
        break;
    case 13:
        m_kind13++;
        break;
    case 14:
        m_kind14++;
        break;
    case 15:
        m_kind15++;
        break;
    case 16:
        m_kind16++;
        break;
    case 17:
        m_kind17++;
        break;
    case 18:
        m_kind18++;
        break;
    case 19:
        m_kind19++;
        break;
    case 20:
        m_kind20++;
        break;
    case 21:
        m_kind21++;
        break;
    case 22:
        m_kind22++;
        break;
    case 23:
        m_kind23++;
        break;
    case 26:
        m_kind26++;
        break;
    default:
        m_other++;
        break;
    }
    m_total++;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CNavStatisticsSlotC2Ev=0x08182f60 _ZTV19CNavEventStatistics=0x09a1a728 _ZN19CNavEventStatisticsC2Ev=0x09374ae8 */
#pragma interface

struct SNavEventSource {
    unsigned short m_id;
    int m_instance;
};

struct SNavEventData {
    int m_type;
    int m_4;
    int m_first;
    int m_second;
    int m_time;
    SNavEventSource m_source;
};

class CNavStatisticsEvent {
public:
    int m_0[5];
    SNavEventData m_data;
};

class CNavStatisticsSlot {
public:
    CNavStatisticsSlot();
    virtual ~CNavStatisticsSlot();
    virtual void count(const CNavStatisticsEvent *event);

private:
    int m_4[3];
};

class CNavEventStatistics : public CNavStatisticsSlot {
public:
    CNavEventStatistics();
    virtual ~CNavEventStatistics();
    virtual void count(const CNavStatisticsEvent *event) __asm__("FUN_093748a8");

private:
    int m_total;
    int m_lastTime;
    int m_type0;
    int m_type1;
    int m_type2;
    int m_type3;
    int m_type4;
    int m_type5;
    int m_type6;
    int m_type7;
    int m_type8;
    int m_type9;
    int m_type10;
    int m_type11;
    int m_type12;
    int m_type13;
    int m_type14;
    int m_type15;
    int m_type16;
    int m_type17;
    int m_type18;
    int m_type21;
    int m_type22;
    int m_type23;
    int m_type30;
    int m_type24;
    int m_type25;
    int m_type26;
    int m_type27;
    int m_type28;
    int m_type29;
    int m_unknown;
    int m_lastFirst;
    int m_lastSecond;
    SNavEventSource m_lastSource;
    unsigned short m_lastSourceId;
};

CNavEventStatistics::CNavEventStatistics()
    : m_total(0), m_lastTime(0x7fff), m_type0(0), m_type1(0), m_type2(0), m_type3(0), m_type4(0), m_type5(0),
      m_type6(0), m_type7(0), m_type8(0), m_type9(0), m_type10(0), m_type11(0), m_type12(0), m_type13(0),
      m_type14(0), m_type15(0), m_type16(0), m_type17(0), m_type18(0), m_type21(0), m_type22(0), m_type23(0),
      m_type30(0), m_type24(0), m_type25(0), m_type26(0), m_type27(0), m_type28(0), m_type29(0), m_unknown(0),
      m_lastFirst(-1), m_lastSecond(-1), m_lastSource(), m_lastSourceId(0)
{
}

void CNavEventStatistics::count(const CNavStatisticsEvent *event)
{
    const SNavEventData &data = event->m_data;
    m_total++;
    m_lastTime = data.m_time;
    m_lastSourceId = (m_lastSource = data.m_source).m_id;
    switch (event->m_data.m_type) {
    case 0:
        m_type0++;
        break;
    case 1:
        m_type1++;
        break;
    case 2:
        m_type2++;
        break;
    case 3:
        m_type3++;
        break;
    case 4:
        m_type4++;
        break;
    case 5:
        m_type5++;
        break;
    case 6:
        m_type6++;
        break;
    case 7:
        m_type7++;
        break;
    case 8:
        m_type8++;
        break;
    case 9:
        m_type9++;
        break;
    case 10:
        m_type10++;
        break;
    case 11:
        m_type11++;
        break;
    case 12:
        m_type12++;
        break;
    case 13:
        m_type13++;
        break;
    case 14:
        m_type14++;
        break;
    case 15:
        m_type15++;
        break;
    case 16:
        m_type16++;
        break;
    case 17:
        m_type17++;
        break;
    case 18:
        m_type18++;
        break;
    case 21:
        m_type21++;
        break;
    case 22:
        m_type22++;
        break;
    case 23:
        m_type23++;
        break;
    case 30:
        m_type30++;
        break;
    case 24:
        m_type24++;
        break;
    case 25:
        m_type25++;
        break;
    case 28:
        m_type28++;
        break;
    case 29:
        m_type29++;
        break;
    case 26:
        m_type26++;
        break;
    case 27:
        m_type27++;
        break;
    default:
        m_unknown++;
        break;
    }
    m_lastFirst = data.m_first;
    m_lastSecond = data.m_second;
}

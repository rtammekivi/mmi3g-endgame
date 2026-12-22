/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CWayPlotterC1EP11CPlotSourcei=0x0822ab78 _ZTV11CWayPlotter=0x09423980 memset=0x0804b7cc */
#pragma interface

extern "C" void *memset(void *data, int value, unsigned int size);

struct CPlotWay {
    int m_values[222];
};

struct CPlotState {
    int m_values[138];
};

class CPlotSource;

class IPlotReader {
public:
    virtual void v0();
    virtual void v1();
    virtual void start(CPlotWay *way);
    virtual void v3();
    virtual void v4();
    virtual int getPosition(CPlotWay *way);
    virtual void v6();
    virtual int getNextPosition(CPlotWay *way);
};

void unlockNdl(const char *file, int line) __asm__("FUN_08235cfc");
int initPlotWay(CPlotSource *source, CPlotWay *way) __asm__("FUN_0822889c");
int getWayCount(CPlotSource *source) __asm__("FUN_08229328");
int isForward(CPlotSource *source) __asm__("FUN_08228d38");
IPlotReader *getForwardReader() __asm__("FUN_0822a6f8");
IPlotReader *getBackwardReader() __asm__("FUN_0822a744");

extern const char s_plotterFile[] __asm__("s_09423b68");

class CWayPlotter {
public:
    CWayPlotter(CPlotSource *source, int mode);
    virtual ~CWayPlotter();

    void restart() __asm__("FUN_0822a950");
    int getCount() __asm__("FUN_0822a9c0");
    int moveTo(int position) __asm__("FUN_0822a800");

private:
    CPlotSource *m_source;
    CPlotWay m_way;
    int m_mode;
    IPlotReader *m_reader;
    int m_start;
    int m_position;
    CPlotState m_state;
    int m_values[1250];
    int m_limit;
    int m_first;
    int m_last;
    int m_current;
};

CWayPlotter::CWayPlotter(CPlotSource *source, int mode)
{
    m_source = source;
    memset(&m_way, 0, sizeof(m_way));
    m_mode = mode;
    m_reader = 0;
    m_start = 0;
    m_position = 0;
    memset(&m_state, 0, sizeof(m_state));
    m_limit = 0;
    m_first = 0;
    m_last = 0;
    m_current = -1;
    initPlotWay(m_source, &m_way);
    if (isForward(source))
        m_reader = getForwardReader();
    else
        m_reader = getBackwardReader();
    restart();
}

void CWayPlotter::restart()
{
    if (m_limit > 0)
        unlockNdl(s_plotterFile, 99);
    m_reader->start(&m_way);
    m_current = 0;
    m_limit = 0;
    m_position = m_start = m_reader->getPosition(&m_way);
    moveTo(0);
}

int CWayPlotter::getCount()
{
    int count = 0;
    if (m_mode) {
        for (m_start = m_reader->getPosition(&m_way); m_start; m_start = m_reader->getNextPosition(&m_way)) {
            m_position = m_start;
            int moved = moveTo(0);
            if (moved > 0)
                count += moved;
            else
                count += 1;
        }
    } else {
        count = getWayCount(m_source);
    }
    restart();
    return count;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc _ZN12CSymbolTableC1Ev=0x082bd404 _ZN12CSpeechStateC1Ev=0x082bb8e4 _ZN9CSymbolIdC1Ev=0x08287284 */
extern "C" void *memset(void *s, int c, unsigned int n);

struct SAnnouncement {
    char m_0[484];
    char m_text[92];
    int m_length;
    char m_580[56];
};

class CAnnouncementBuffers {
public:
    SAnnouncement *current() __asm__("FUN_082bad78");
    char *currentText() __asm__("FUN_082bad9c");
    char *direct() __asm__("FUN_082badca");

    char m_0[132];
    char m_direct[5744];
    SAnnouncement m_first;
    SAnnouncement m_second;
};

class CSymbolId {
public:
    CSymbolId();

    char m_0[3];
};

struct SSymbolEntry {
    char m_0[5];
    CSymbolId m_id;
};

class CSymbolTable {
public:
    CSymbolTable();

    int m_count;
    SSymbolEntry m_entries[85];
};

class IWidgetSink {
public:
    virtual int open(int id, void *data) = 0;
    virtual int close(int id, void *data) = 0;
    virtual int update(int id, void *data) = 0;
    virtual int remove(int id, void *data) = 0;
};

class CWidgetSlot {
public:
    CWidgetSlot();

    void notify(int id) __asm__("FUN_082bb784");

    int m_0;
    int m_id;
    char m_8[48];
    IWidgetSink *m_sink;
    int m_result;
};

class CSpeechState {
public:
    CSpeechState();

    int m_0;
    int m_4;
    long long m_current;
    long long m_next;
    short m_24;
    int m_28[4];
    int m_44;
};

class IRefresh {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void refresh() = 0;
};

class CWidgetContainer {
public:
    void requestUpdate() __asm__("FUN_082bf794");

    IRefresh *m_refresh;
    char m_4[176];
    int m_isRequested;
};

struct SWidgetSource;

int widgetKey(SWidgetSource *source) __asm__("FUN_082bbe9c");
unsigned int widgetKind(int key) __asm__("FUN_0829d558");

SAnnouncement *CAnnouncementBuffers::current()
{
    SAnnouncement *next = &m_second;
    return next->m_length ? next : &m_first;
}

char *CAnnouncementBuffers::currentText()
{
    SAnnouncement *next = &m_second;
    if (next->m_length)
        return next->m_text;
    next = &m_first;
    return next->m_text;
}

char *CAnnouncementBuffers::direct()
{
    SAnnouncement *next = &m_second;
    return next->m_length ? 0 : m_direct;
}

CSymbolTable::CSymbolTable()
{
}

void CWidgetSlot::notify(int id)
{
    if (id == m_id) {
        m_result = 0;
        switch (widgetKind(widgetKey((SWidgetSource *)id))) {
        case 0:
            if (m_sink)
                m_result = m_sink->remove(m_id, m_8);
            break;
        case 1:
        case 3:
        case 4:
            if (m_sink)
                m_result = m_sink->update(m_id, m_8);
            break;
        case 2:
            break;
        }
    }
}

CSpeechState::CSpeechState() : m_0(0), m_4(0), m_current(0), m_next(0), m_24(0)
{
    memset(m_28, 0, sizeof(m_28));
    m_44 = 0;
}

void CWidgetContainer::requestUpdate()
{
    if (m_refresh)
        m_refresh->refresh();
    m_isRequested = 1;
}

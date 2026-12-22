/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CManeuverRecordC1ERK15CManeuverSource=0x082ab8b8 _ZN15CManeuverRecordD1Ev=0x082a7048 _ZN14CSpeechMessageC1Ev=0x082ba998 */
#pragma interface
#include "rgTrace.h"

class CManeuverSource {
};

class CManeuverSources {
public:
    int count() const __asm__("FUN_082a715c");
    const CManeuverSource &at(unsigned int index) const __asm__("FUN_082bca0c");
};

class CManeuverRecord {
public:
    CManeuverRecord(const CManeuverSource &source);
    ~CManeuverRecord();

    void update(int distance) __asm__("FUN_082be8b0");

    char m_0[1796];
};

class IManeuverProvider {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual void v16() = 0;
    virtual void v20() = 0;
    virtual const CManeuverSources *sources() = 0;
};

class CManeuverSlot {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void show(const CManeuverRecord *record) = 0;
    virtual void send() = 0;

    void clear() __asm__("FUN_082bdafc");
};

class CManeuverSlots {
public:
    unsigned int count() const __asm__("FUN_082beed0");
    CManeuverSlot *at(unsigned int index) __asm__("FUN_082beee0");
};

class CSpeechMessage {
public:
    CSpeechMessage();

    char m_data[544];
};

class CManeuverPanel : public CManeuverSlot {
public:
    void reset() __asm__("FUN_082bd300");
};

class CManeuverPanels {
public:
    unsigned int count() const __asm__("FUN_082bc88c");
    CManeuverPanel *at(unsigned int index) __asm__("FUN_082bc89c");

    char m_0[14180];
};

class CManeuverOverview {
public:
    void update(IManeuverProvider *provider) __asm__("FUN_082bcd14");

    int m_0;
    CManeuverPanels m_panels;
    unsigned int m_count;
};

struct CSpeechServer;
struct CMessageBox;

class CManeuverScreenList {
public:
    void update(IManeuverProvider *provider) __asm__("FUN_082befe8");
    void send() __asm__("FUN_082bef50");

    int m_0;
    unsigned int m_count;
    CManeuverSlots m_slots;
};

extern int overviewCounter __asm__("d_09a32f00");
extern STraceChannel traceOverview __asm__("d_09a32f08");
extern const char s_overview[] __asm__("s_09466b08");
extern int messageCounter __asm__("d_09a32f04");

CSpeechServer *speechServer() __asm__("FUN_082d1540");
int describeCount(CSpeechServer *server, CSpeechMessage *message, int id, short count) __asm__("FUN_082d1790");
CMessageBox *messageBox() __asm__("FUN_08f358f8");
int showMessage(CMessageBox *box, const CSpeechMessage *message, STraceChannel *channel) __asm__("FUN_08f35964");

void CManeuverScreenList::update(IManeuverProvider *provider)
{
    m_count = provider->sources()->count();
    for (unsigned int i = 0; i < m_slots.count(); i++)
        m_slots.at(i)->clear();
    for (unsigned int j = 0; j < m_count; j++) {
        CManeuverRecord record(provider->sources()->at(j));
        record.update(-1);
        m_slots.at(j)->show(&record);
    }
}

void CManeuverScreenList::send()
{
    CSpeechMessage message;
    if (!describeCount(speechServer(), &message, ++messageCounter, m_count))
        showMessage(messageBox(), &message, &traceInfo);
    for (unsigned int i = 0; i < m_count; i++)
        m_slots.at(i)->send();
}

void CManeuverOverview::update(IManeuverProvider *provider)
{
    m_count = provider->sources()->count();
    rgTrace(&traceOverview, s_overview, ++overviewCounter, m_count);
    for (unsigned int i = 0; i < m_panels.count(); i++)
        m_panels.at(i)->reset();
    for (unsigned int j = 0; j < m_count; j++) {
        CManeuverRecord record(provider->sources()->at(j));
        record.update(j);
        m_panels.at(j)->show(&record);
    }
}

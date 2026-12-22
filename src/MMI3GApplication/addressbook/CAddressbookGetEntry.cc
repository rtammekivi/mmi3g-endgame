/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CAddressbookCommand.h"
#include "CAddressbookEntry.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cff8ec");
extern const CHBTraceInfo tracePersonViewChanged __asm__("d_09cff8d4");
extern const CHBTraceInfo tracePhoneViewChanged __asm__("d_09cff8c8");
extern const CHBTraceInfo traceAddressViewChanged __asm__("d_09cff8bc");
extern const char s_09685524[];
extern const char s_09685530[];
extern const char s_09685540[];
extern const char s_09685620[];
extern const char s_09685640[];

class CAddressbookGetEntry : public CAddressbookCommand {
public:
    virtual void performCommand() __asm__("FUN_0888af24");
    void personViewChanged() __asm__("FUN_0888b734");
    void phoneViewChanged() __asm__("FUN_0888baa0");
    void addressViewChanged() __asm__("FUN_0888c28c");

private:
    bool readPerson(CHBDmsSqlView *view, int *naviMask, CAddressbookEntry *entry) __asm__("FUN_0888b040");
    bool readPhones(CHBDmsSqlView *view, CAddressbookEntry *entry) __asm__("FUN_0888b820");
    bool readAddresses(CHBDmsSqlView *view, int naviMask, CAddressbookEntry *entry) __asm__("FUN_0888bb88");

    CAddressbookEntry *m_entry;
    CHBVariant m_argument;
    int m_ok;
    int m_naviMask;
    CHBDmsSqlView *m_personView;
    CHBDmsSqlView *m_phoneView;
    CHBDmsSqlView *m_addressView;
};

void CAddressbookGetEntry::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_entry != 0) {
        m_argument = m_entry->id();
        m_ok = 1;
        m_entry->clear();
        m_personView = m_dms->createView(this, s_09685524, 0, -1, 0, 0, &m_argument, -1);
        if (m_personView == 0) {
            trace.info(s_09685530);
            respond(1);
        }
    } else {
        trace.info(s_09685540);
        respond(1);
    }
}

void CAddressbookGetEntry::personViewChanged()
{
    CHBTrace trace(&tracePersonViewChanged);
    m_ok = m_ok && readPerson(m_personView, &m_naviMask, m_entry);
    m_personView->release();
    m_personView = 0;
    m_phoneView = m_dms->createView(this, s_09685620, 0, -1, 0, 0, &m_argument, -1);
    if (m_phoneView == 0) {
        trace.info(s_09685530);
        respond(1);
    }
}

void CAddressbookGetEntry::phoneViewChanged()
{
    CHBTrace trace(&tracePhoneViewChanged);
    m_ok = m_ok && readPhones(m_phoneView, m_entry);
    m_phoneView->release();
    m_phoneView = 0;
    m_addressView = m_dms->createView(this, s_09685640, 0, -1, 0, 0, &m_argument, -1);
    if (m_addressView == 0) {
        trace.info(s_09685530);
        respond(1);
    }
}

void CAddressbookGetEntry::addressViewChanged()
{
    CHBTrace trace(&traceAddressViewChanged);
    m_ok = m_ok && readAddresses(m_addressView, m_naviMask, m_entry);
    m_addressView->release();
    m_addressView = 0;
    if (m_ok)
        respond(0);
    else
        respond(1);
}

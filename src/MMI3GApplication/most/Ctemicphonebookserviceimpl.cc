/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CtemicscpMutexC1Eii=0x08084800 _ZN14CtemicscpMutexD1Ev=0x08084844 _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN17CHBMOSTDeviceStubD2Ev=0x08c55ed0 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN12CMostSessionC1EPvS0_=0x089eda80 _ZN26CtemicphonebookserviceStubC2Ev=0x089dd260 _ZN26CtemicphonebookserviceStubD2Ev=0x089dd28c _ZTV26Ctemicphonebookserviceimpl=0x09723e0c _ZN26CtemicphonebookserviceimplC1Ev=0x089db140 _ZN26CtemicphonebookserviceimplD1Ev=0x089db0a4 _ZN26CtemicphonebookserviceimplD0Ev=0x089dafd4 _ZN26Ctemicphonebookserviceimpl12processEventEv=0x089daec4 _ZThn236_N26Ctemicphonebookserviceimpl12processEventEv=0x089daeb4 _ZThn108_N26CtemicphonebookserviceimplD1Ev=0x089db098 _ZThn108_N26CtemicphonebookserviceimplD0Ev=0x089dafc8 _ZThn216_N26CtemicphonebookserviceimplD1Ev=0x089db088 _ZThn216_N26CtemicphonebookserviceimplD0Ev=0x089dafb8 _ZThn236_N26CtemicphonebookserviceimplD1Ev=0x089db078 _ZThn236_N26CtemicphonebookserviceimplD0Ev=0x089dafa8 _ZN25CtemicphonebookListReaderC1EPKcS1_=0x0922f9e4 _ZN28CtemicphonebookServiceReaderC1EPKciS1_=0x09230724 _ZN16CPhonebookWriterC1EPKcjP26Ctemicphonebookserviceimpl=0x089dcf14 */
#include "Ctemicphonebookserviceimpl.h"

const char *connectionName() __asm__("FUN_0897a800");
int readerPriority() __asm__("FUN_0897a814");
extern const char readerThread[] __asm__("s_09724080");
extern const char writerName[] __asm__("s_09723e74");
extern const char readerName[] __asm__("s_09723e7c");
extern const char threadName[] __asm__("s_09723e84");
extern const char createCalled[] __asm__("s_09723e94");
extern const char numberFormat[] __asm__("d_09723ec8");
extern const char noConnection[] __asm__("d_09723ecc");
extern const char updateCalled[] __asm__("s_09723ed0");
extern const char updateNoMemory[] __asm__("s_09723f24");
extern const char hexFormat[] __asm__("d_09723f78");
extern const char noNumber[] __asm__("d_09723f7c");
extern const char corruptTable[] __asm__("s_09723f80");
extern const char messageNoMemory[] __asm__("s_09723fcc");
extern const char listReceived[] __asm__("s_09724038");

CPhonebookFblockEntry *Ctemicphonebookserviceimpl::createFBlocks(CPhonebookListElement * list, unsigned count)
{
    CHBTrace trace(&phonebookServiceTrace);
    unsigned i = 0;
    CPhonebookFblockEntry *table;
    CHBString writer(writerName);
    CHBString reader(readerName);
    CHBString thread(threadName);
    CHBString name;
    CHBString number;
    trace.info(createCalled);
    if (((count == 0) | (list == 0)) != 0)
        return 0;
    table = static_cast<CPhonebookFblockEntry *>(hbMalloc(count * sizeof(CPhonebookFblockEntry)));
    if (!table) {
        return 0;
    }
    for (; i < count; i++) {
        number.truncate(0);
        number.format(numberFormat, i + 1);
        if (number.length()) {
            name = CHBString() += writer;
            name += number.c_str();
            name += thread;
            table[i].writer = new CPhonebookWriter(name.c_str(), i + 1, this);
            name = CHBString() += reader;
            name += number.c_str();
            name += thread;
            table[i].reader = new CtemicphonebookServiceReader(name.c_str(), list[i].id, noConnection);
            if (table[i].reader && table[i].writer) {
                table[i].reader->setConnectionType(m_reader->connectionType());
                table[i].session = new CMostSession(table[i].reader, table[i].writer);
                table[i].type = list[i].type;
            }
        }
    }
    return table;
}

void Ctemicphonebookserviceimpl::updateFblock()
{
    CHBTrace trace(&phonebookServiceTrace);
    CHBString number;
    trace.info(updateCalled);
    unsigned n = 0;
    if (!m_table)
        return;
    unsigned i = 0;
    char **message = static_cast<char **>(hbMalloc(m_count * 12 + 4));
    if (message) {
        hbMemset(message, 0, m_count * 12 + 4);
        n = 0;
        for (; i < m_count; i++) {
            if (m_table[i].type == 0) {
                if (m_table[i].writer) {
                    int fblock = m_table[i].writer->fblockId();
                    int instance = m_table[i].writer->instanceId();
                    message[n] = static_cast<char *>(hbMalloc(hbStrlen(m_table[i].reader->fblockName()) + 1));
                    if (message[n])
                        hbStrcpy(message[n], m_table[i].reader->fblockName());
                    else
                        trace.error(updateNoMemory);
                    n++;
                    message[n] = static_cast<char *>(hbMalloc(10));
                    if (message[n]) {
                        number.truncate(0);
                        number.format(hexFormat, fblock);
                        if ((unsigned)number.length() < 10)
                            hbStrcpy(message[n], number.c_str());
                        else
                            hbStrcpy(message[n], noNumber);
                    } else {
                        trace.error(updateNoMemory);
                    }
                    n++;
                    message[n] = static_cast<char *>(hbMalloc(10));
                    if (message[n]) {
                        number.truncate(0);
                        number.format(hexFormat, instance);
                        if ((unsigned)number.length() < 10)
                            hbStrcpy(message[n], number.c_str());
                        else
                            hbStrcpy(message[n], noNumber);
                    } else {
                        trace.error(updateNoMemory);
                    }
                } else {
                    trace.error(corruptTable);
                }
                n++;
            }
        }
        if (m_reader)
            m_reader->updateFblocks(message);
        for (n = 0; message[n]; n++)
            hbFree(message[n]);
        hbFree(message);
    } else {
        trace.info(messageNoMemory);
    }
}

void Ctemicphonebookserviceimpl::processEvent()
{
    CHBTrace trace(&phonebookServiceTrace);
    m_mutex.lock(-1);
    CPhonebookListElement * list = 0;
    if (m_reader && !m_table) {
        list = m_reader->getFblockList(m_count);
        trace.info(listReceived, m_count, list);
    }
    if (list) {
        if (!m_table)
            m_table = createFBlocks(list, m_count);
        if (m_table)
            updateFblock();
    }
    if (m_table && m_timer && m_timer->isRunning() == 1)
        m_timer->stop();
    m_mutex.unlock();
}

Ctemicphonebookserviceimpl::Ctemicphonebookserviceimpl()
    : m_reader(0), m_table(0), m_timer(0), m_mutex(1, 0)
{
    const char *connection = connectionName();
    m_reader = new CtemicphonebookListReader(readerThread, connection);
    m_reader->setPriority(readerPriority());
    if (m_reader) {
        CPhonebookListElement * list = m_reader->getFblockList(m_count);
        if (!list) {
            m_timer = new CHBTimer(this);
            if (m_timer)
                m_timer->start(2000, -1);
        } else {
            m_mutex.lock(-1);
            m_table = createFBlocks(list, m_count);
            m_mutex.unlock();
        }
    }
}

Ctemicphonebookserviceimpl::~Ctemicphonebookserviceimpl()
{
    delete m_reader;
}

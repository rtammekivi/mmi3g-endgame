/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CtemicscpMutexC1Eii=0x08084800 _ZN14CtemicscpMutexD1Ev=0x08084844 _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN17CHBMOSTDeviceStubD2Ev=0x08c55ed0 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN12CMostSessionC1EPvS0_=0x089eda80 _ZN22CtemicphoneserviceStubC2Ev=0x089ea2f4 _ZN22CtemicphoneserviceStubD2Ev=0x089ea320 _ZTV22Ctemicphoneserviceimpl=0x09725014 _ZN22CtemicphoneserviceimplC1Ev=0x089df0b8 _ZN22CtemicphoneserviceimplD1Ev=0x089def4c _ZN22CtemicphoneserviceimplD0Ev=0x089dedb0 _ZN22Ctemicphoneserviceimpl12processEventEv=0x089deca0 _ZThn236_N22Ctemicphoneserviceimpl12processEventEv=0x089dec90 _ZThn108_N22CtemicphoneserviceimplD1Ev=0x089def40 _ZThn108_N22CtemicphoneserviceimplD0Ev=0x089deda4 _ZThn216_N22CtemicphoneserviceimplD1Ev=0x089def30 _ZThn216_N22CtemicphoneserviceimplD0Ev=0x089ded94 _ZThn236_N22CtemicphoneserviceimplD1Ev=0x089def20 _ZThn236_N22CtemicphoneserviceimplD0Ev=0x089ded84 _ZN21CtemicphoneListReaderC1EPKcS1_=0x09232c70 _ZN24CtemicphoneServiceReaderC1EPKciS1_=0x09234a94 _ZN12CPhoneWriterC1EPKcjP22Ctemicphoneserviceimpli=0x089e9b1c */
#include "Ctemicphoneserviceimpl.h"

const char *connectionName() __asm__("FUN_0897a7b0");
int readerPriority() __asm__("FUN_0897a7c4");
extern const char readerThread[] __asm__("s_09725200");
extern const char writerName[] __asm__("s_0972507c");
extern const char readerName[] __asm__("s_09725084");
extern const char threadName[] __asm__("s_0972508c");
extern const char createCalled[] __asm__("s_09725098");
extern const char numberFormat[] __asm__("d_097250cc");
extern const char noConnection[] __asm__("d_097250d0");
extern const char updateCalled[] __asm__("s_097250d4");
extern const char updateNoMemory[] __asm__("s_09725124");
extern const char hexFormat[] __asm__("d_09725174");
extern const char corruptTable[] __asm__("s_09725178");
extern const char listReceived[] __asm__("s_097251c0");

CPhoneFblockEntry *Ctemicphoneserviceimpl::createFBlocks(CPhoneListElement * list, unsigned count)
{
    CHBTrace trace(&phoneServiceTrace);
    unsigned i = 0;
    CPhoneFblockEntry *table;
    CHBString writer(writerName);
    CHBString reader(readerName);
    CHBString thread(threadName);
    CHBString name;
    CHBString number;
    trace.info(createCalled);
    if (((count == 0) | (list == 0)) != 0)
        return 0;
    table = static_cast<CPhoneFblockEntry *>(hbMalloc(count * sizeof(CPhoneFblockEntry)));
    if (!table) {
        return 0;
    }
    for (; i < count; i++) {
        number.truncate(0);
        number.format(numberFormat, i + 1);
        if (number.length()) {
            name = CHBString() += writer;
            name += number;
            name += thread;
            table[i].writer = new CPhoneWriter(name.c_str(), i + 1, this, list[i].id);
            name = CHBString() += reader;
            name += number;
            name += thread;
            table[i].reader = new CtemicphoneServiceReader(name.c_str(), list[i].id, noConnection);
            if (table[i].reader && table[i].writer && m_reader) {
                table[i].reader->setConnectionType(m_reader->connectionType());
                table[i].session = new CMostSession(table[i].reader, table[i].writer);
                table[i].state = list[i].state;
                table[i].type = list[i].type;
            }
        }
    }
    return table;
}

void Ctemicphoneserviceimpl::updateFblock()
{
    CHBTrace trace(&phoneServiceTrace);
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
            if (((m_table[i].type == 0) | (m_table[i].type == 3)) != 0) {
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
                        if (number.length())
                            hbStrcpy(message[n], number.c_str());
                    } else {
                        trace.error(updateNoMemory);
                    }
                    n++;
                    message[n] = static_cast<char *>(hbMalloc(10));
                    if (message[n]) {
                        number.truncate(0);
                        number.format(hexFormat, instance);
                        if (number.length())
                            hbStrcpy(message[n], number.c_str());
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
    }
}

void Ctemicphoneserviceimpl::processEvent()
{
    CHBTrace trace(&phoneServiceTrace);
    m_mutex.lock(-1);
    CPhoneListElement * list = 0;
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

Ctemicphoneserviceimpl::Ctemicphoneserviceimpl()
    : m_reader(0), m_table(0), m_timer(0), m_mutex(1, 0)
{
    const char *connection = connectionName();
    m_reader = new CtemicphoneListReader(readerThread, connection);
    m_reader->setPriority(readerPriority());
    if (m_reader) {
        m_reader->requestFblockList();
        CPhoneListElement * list = m_reader->getFblockList(m_count);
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

Ctemicphoneserviceimpl::~Ctemicphoneserviceimpl()
{
    unsigned i = 0;
    m_mutex.lock(-1);
    if (m_table) {
        for (; i < m_count; i++) {
            delete m_table[i].session;
            if (m_table[i].reader)
                delete m_table[i].reader;
            if (m_table[i].writer)
                delete m_table[i].writer;
        }
        m_count = 0;
        m_table = 0;
    }
    m_mutex.unlock();
    delete m_reader;
    if (m_timer) {
        if (m_timer->isRunning() == 1)
            m_timer->stop();
        delete m_timer;
        m_timer = 0;
    }
}

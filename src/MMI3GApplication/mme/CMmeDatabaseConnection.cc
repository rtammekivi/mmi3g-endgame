/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZplRK9CHBStringS1_=0x0806a180 _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListD1Ev=0x0804d4b0 d_09a31390=0x09a31390 memcpy=0x08049910 */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"
#include "CMmeDatabaseConnection.h"

extern const CHBTraceInfo traceDatabase __asm__("d_09cda778");
extern const CHBString dmsServiceName __asm__("d_09d76acc");
extern const char sDisconnect[] __asm__("s_094fd8a8");
extern const char sConnect[] __asm__("s_094fd8c8");
extern const char sAttach[] __asm__("s_094fd8fc");
extern const char sConnected[] __asm__("s_094fd9a4");
extern const char sConnectFailed[] __asm__("s_094fd9c8");
extern const char sRetriesFailed[] __asm__("s_094fd9f8");
extern const char sNotOperable[] __asm__("s_094fda18");
extern const char sAttached[] __asm__("s_094fda34");
extern const char sAttachFailed[] __asm__("s_094fda5c");
extern const char sDisconnected[] __asm__("s_094fda90");
extern const char sTemporary[] __asm__("s_094fdad0");
extern const char sUser[] __asm__("s_094fdad8");
extern const char sLibrary[] __asm__("s_094fdae0");

void CMmeDatabaseConnection::disconnect()
{
    CHBTrace trace(&traceDatabase);
    if (m_service) {
        trace.info(sDisconnect, dmsServiceName.c_str());
        m_service->disconnect(this);
        m_state = DISCONNECTING;
    }
}

void CMmeDatabaseConnection::connect()
{
    CHBTrace trace(&traceDatabase);
    if (m_service) {
        trace.info(sConnect, dmsServiceName.c_str());
        CMmeConfig *config = m_devCtrl->config();
        CHBString database = config->m_36 + config->qdbSection(1);
        CHBString device = m_devCtrl->config()->m_deviceName.c_str();
        m_service->connect(this, dmsServiceName, database, device);
    }
}

void CMmeDatabaseConnection::attach()
{
    CHBTrace trace(&traceDatabase);
    if (m_service) {
        trace.info(sAttach, m_sources[m_index].c_str(), m_names[m_index].c_str());
        const CHBString &name = m_names[m_index];
        const CHBString &source = m_sources[m_index];
        m_service->attach(this, name, source);
    }
}

void CMmeDatabaseConnection::onResult(int request, const CDmsResult &result)
{
    CHBTrace trace(&traceDatabase);
    if (m_state == CONNECTING) {
        if (result.isOk()) {
            trace.info(sConnected, dmsServiceName.c_str());
            m_index = 0;
            attach();
            m_retries = 0;
            m_state = ATTACHING;
        } else {
            trace.error(sConnectFailed, dmsServiceName.c_str(), result.m_error);
            switch (result.m_error) {
            case 5:
            case 50:
                if (m_retries <= 9) {
                    m_retries++;
                    m_timer.start(m_retries * 50, 1);
                } else {
                    trace.error(sRetriesFailed);
                    trace.error(sNotOperable);
                    m_state = DISCONNECTED;
                    m_devCtrl->onDatabaseState(0, 0);
                }
                break;
            default:
                trace.error(sNotOperable);
                m_state = DISCONNECTED;
                m_devCtrl->onDatabaseState(0, 0);
                break;
            }
        }
    } else if (m_state == ATTACHING) {
        if (result.isOk()) {
            trace.info(sAttached, m_sources[m_index].c_str(), m_names[m_index].c_str());
            m_index++;
            if (m_index < m_sources.count()) {
                attach();
                m_retries = 0;
            } else {
                activateTables();
                m_devCtrl->onDatabaseState(1, 0);
                m_state = CONNECTED;
            }
        } else {
            trace.error(sAttachFailed, m_sources[m_index].c_str(), m_names[m_index].c_str(), result.m_error);
            if (m_retries <= 9) {
                m_retries++;
                m_timer.start(m_retries * 50, 1);
            } else {
                trace.error(sRetriesFailed);
                trace.error(sNotOperable);
                m_state = DISCONNECTED;
                m_devCtrl->onDatabaseState(0, 0);
            }
        }
    } else if (m_state == DISCONNECTING) {
        trace.info(sDisconnected, dmsServiceName.c_str());
        m_state = DISCONNECTED;
        m_devCtrl->onDatabaseState(0, 0);
    }
}

void CMmeDatabaseConnection::setConnected(int isConnected)
{
    CHBTrace trace(&traceDatabase);
    if (isConnected) {
        if (m_state == DISCONNECTED) {
            m_index = -1;
            connect();
            m_retries = 0;
            m_sources.clear();
            m_names.clear();
            m_sources.append(m_devCtrl->config()->m_40 + m_devCtrl->config()->qdbSection(2));
            m_names.append(sTemporary);
            if (m_devCtrl->config()->m_customSection.length()) {
                m_sources.append(m_devCtrl->config()->m_36 + m_devCtrl->config()->qdbSection(3));
                m_names.append(sUser);
            }
            m_sources.append(m_devCtrl->config()->m_36 + m_devCtrl->config()->qdbSection(0));
            m_names.append(sLibrary);
            m_state = CONNECTING;
        } else if (m_state == CONNECTED) {
            m_devCtrl->onDatabaseState(1, 1);
        }
    }
}

/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZTVN3Ndr7CLibNdrE=0x0992e764 _ZTVN3Ndr11INdrChannelE=0x0992e738 _ZN3Ndr7CLibNdrC1Ev=0x08f53998 _ZN3Ndr7CLibNdrD1Ev=0x08f53a1c _ZN3Ndr7CLibNdrD0Ev=0x08f53abc _ZN3Ndr11INdrChannelD2Ev=0x08f5394c _ZN9CNdrMutexC1EPKc=0x08f5687c _ZN9CNdrMutexD1Ev=0x08f56968 _ZTV13CInfoXMessage=0x0992e528 _ZN13CInfoXMessageC1Ev=0x08f514c0 _ZN13CInfoXMessageD1Ev=0x08f51538 _ZdlPv=0x0807e414 _ZN3Ndr10CLibSocketC1Ev=0x08f54120 _ZN3Ndr10CLibResMgrC1Ev=0x08f55844 _Znwj=0x0807e738 memcpy=0x08049910 strtok_r=0x08048f70 strncmp=0x0804b0cc strlen=0x0804cc08 inet_addr=0x0804a940 */
#include "CLibNdr.h"
#include "CLibResMgr.h"
#include "CLibSocket.h"
#include "ndrTrace.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
char *strtok_r(char *text, const char *delimiter, char **rest);
int strncmp(const char *text, const char *other, unsigned length);
unsigned strlen(const char *text);
unsigned inet_addr(const char *name);
}

extern const char *localHost __asm__("d_09a5c45c");
extern const char *localAddress __asm__("d_09a5c458");
extern const char sMutexName[] __asm__("s_0992e7a8");
extern const char sDataMutexName[] __asm__("s_0992e7b0");
extern const char sDelimiter[] __asm__("s_0992e7c0");
extern const char sSocketOpen[] __asm__("s_0992e7c4");
extern const char sSocketAllocationFailed[] __asm__("s_0992e800");
extern const char sOpenSucceeded[] __asm__("s_0992e82c");
extern const char sOpenFailed[] __asm__("s_0992e864");
extern const char sManagerOpen[] __asm__("s_0992e898");
extern const char sManagerAllocationFailed[] __asm__("s_0992e8d4");
extern const char sSocketFailed[] __asm__("s_0992e900");
extern const char sManagerFailed[] __asm__("s_0992e930");
extern const char sCommandFailed[] __asm__("s_0992e960");

namespace Ndr {

void destroyChannel(INdrChannel *channel)
{
    delete channel;
}

CLibNdr::CLibNdr()
    : m_mode(-1), m_connection(0), m_command(-1), m_notification(-1), m_mutex(sMutexName), m_dataMutex(sDataMutexName)
{
}

INdrChannel *createChannel()
{
    return new CLibNdr;
}

CLibNdr::~CLibNdr()
{
    m_dataMutex.lock(-1);
    m_mutex.lock(-1);
    if (m_connection != 0)
        delete m_connection;
    m_mutex.unlock();
    m_dataMutex.unlock();
}

int CLibNdr::open(const char *command, const char *notification)
{
    int result = -1;
    char name[256];
    memcpy(name, command, sizeof name);
    name[sizeof name - 1] = 0;
    char *rest = 0;
    strtok_r(name, sDelimiter, &rest);
    m_dataMutex.lock(-1);
    m_mutex.lock(-1);
    if (strncmp(name, localHost, strlen(localHost)) == 0 || strncmp(name, localAddress, strlen(localAddress)) == 0 || inet_addr(name) != (unsigned)-1) {
        if (m_connection == 0) {
            m_connection = new CLibSocket;
            if (m_connection != 0) {
                result = m_notification = m_command = m_connection->open(command);
                if (result >= 0) {
                    m_mode = 0;
                } else {
                    delete m_connection;
                    m_connection = 0;
                    ndrTraceError(sSocketFailed);
                }
            } else {
                ndrTraceError(sSocketAllocationFailed);
                result = -1;
            }
        } else {
            ndrTraceError(sSocketOpen);
            result = -1;
        }
    } else {
        if (m_connection == 0) {
            m_connection = new CLibResMgr;
            if (m_connection != 0) {
                result = m_command = m_connection->open(command);
                m_notification = m_connection->openNotification(notification);
                if (result >= 0 && m_notification >= 0) {
                    m_mode = 1;
                } else {
                    delete m_connection;
                    m_connection = 0;
                    m_command = -1;
                    m_notification = -1;
                    ndrTraceError(sManagerFailed);
                }
            } else {
                ndrTraceError(sManagerAllocationFailed);
            }
        } else {
            ndrTraceError(sManagerOpen);
        }
    }
    m_mutex.unlock();
    m_dataMutex.unlock();
    if (result >= 0)
        ndrTraceError(sOpenSucceeded, command, notification);
    else
        ndrTraceError(sOpenFailed, command, notification);
    return result;
}

int CLibNdr::close()
{
    int result = 0;
    m_dataMutex.lock(-1);
    m_mutex.lock(-1);
    if (m_connection != 0) {
        int command = m_connection->close(m_command);
        int notification = m_connection->close(m_notification);
        m_command = -1;
        m_notification = -1;
        delete m_connection;
        m_connection = 0;
        m_mode = -1;
        result = command | notification;
    }
    m_mutex.unlock();
    m_dataMutex.unlock();
    return result;
}

CInfoXMessage CLibNdr::command(const CInfoXMessage &message)
{
    CInfoXMessage result;
    m_mutex.lock(-1);
    if (m_connection != 0 && m_command >= 0) {
        result = m_connection->command(m_command, message);
        m_mutex.unlock();
    } else {
        m_mutex.unlock();
        int id = message.id();
        unsigned index = message.index();
        result.setType(-1);
        result.setId(id);
        result.setIndex(index);
        ndrTraceError(sCommandFailed, id, index);
    }
    return result;
}

int CLibNdr::getLibraryVersion(int *major, int *minor, const char **date)
{
    int result = 0;
    m_mutex.lock(-1);
    if (m_connection != 0) {
        result = m_connection->getLibraryVersion(major, minor, date);
    } else {
        *major = 0;
        *minor = 0;
        if (date != 0)
            *date = 0;
    }
    m_mutex.unlock();
    return result;
}

int CLibNdr::getServerVersion(int *major, int *minor, const char **date)
{
    int result = 0;
    m_mutex.lock(-1);
    if (m_connection != 0) {
        result = m_connection->getServerVersion(major, minor, date);
    } else {
        *major = 0;
        *minor = 0;
        if (date != 0)
            *date = 0;
    }
    m_mutex.unlock();
    return result;
}

int CLibNdr::wait(int timeout)
{
    int result = -1;
    m_dataMutex.lock(-1);
    if (m_connection != 0 && m_notification >= 0)
        result = m_connection->wait(m_notification, timeout);
    m_dataMutex.unlock();
    return result;
}

int CLibNdr::readNotification(CInfoXMessage &message)
{
    int result = -1;
    m_mutex.lock(-1);
    if (m_connection != 0)
        result = m_connection->readNotification(m_notification, message);
    m_mutex.unlock();
    return result;
}

}

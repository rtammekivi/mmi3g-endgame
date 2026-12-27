/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZdlPv=0x0807e414 socket=0x0804c380 send=0x0804be94 close=0x0804d12c strlen=0x0804cc08 strerror=0x080491bc __get_errno_ptr=0x0804acc0 sscanf=0x0804b4d8 ntohl=0x0804b238 _ZTV11CSocketBase=0x0992f3f8 _ZN11CSocketBaseC2Eiii=0x08f57160 _ZN11CSocketBaseD0Ev=0x08f57390 _ZN11CSocketBaseD1Ev=0x08f573e8 _ZN11CSocketBaseD2Ev=0x08f57434 _ZN9CNdrMutexC1EPKc=0x08f5687c _ZN9CNdrMutexD1Ev=0x08f56968 recv=0x0804b6b4 */
#include "CSocketBase.h"
#include "ndrTrace.h"

extern "C" {
int socket(int domain, int type, int protocol);
int send(int socket, const void *data, unsigned length, int flags);
int recv(int socket, void *data, unsigned length, int flags);
int close(int descriptor);
unsigned strlen(const char *text);
char *strerror(int error);
int *__get_errno_ptr();
int sscanf(const char *text, const char *format, ...);
unsigned ntohl(unsigned value);
}

extern const char sMutexName[] __asm__("s_0992f410");
extern const char sConstructFailed[] __asm__("s_0992f418");
extern const char sCreateFailed[] __asm__("s_0992f44c");
extern const char sSendFailed[] __asm__("s_0992f488");
extern const char sReceiveError[] __asm__("s_0992f4ac");
extern const char sInterrupted[] __asm__("s_0992f4d4");
extern const char sNoBuffer[] __asm__("s_0992f504");
extern const char sAddressFormat[] __asm__("s_0992f540");

enum { InternetFamily = 2, Interrupted = 4 };

CSocketBase::CSocketBase(int create, int type, int protocol)
    : m_protocol(protocol), m_type(type), m_socket(-1), m_state(Closed), m_mutex(sMutexName)
{
    if (create == 0)
        return;
    m_socket = socket(InternetFamily, type, protocol);
    if (m_socket == -1) {
        ndrTraceError(sConstructFailed, strerror(*__get_errno_ptr()));
        return;
    }
    m_state = Created;
}

int CSocketBase::create()
{
    int created = 0;
    if ((m_state == Released || m_state == Closed) != 0) {
        m_socket = socket(InternetFamily, m_type, m_protocol);
        if (m_socket == -1) {
            ndrTraceError(sCreateFailed, strerror(*__get_errno_ptr()));
        } else {
            m_state = Created;
            created = 1;
        }
    } else if (m_state == Created) {
        created = 1;
    }
    return created;
}

int CSocketBase::send(const void *data, int length)
{
    if ((m_state != Connected || data == 0) != 0)
        return -1;
    if (length == -1)
        length = strlen((const char *)data);
    m_mutex.lock(-1);
    int sent = ::send(m_socket, data, length, 0);
    if (sent == -1) {
        ndrTraceError(sSendFailed, strerror(*__get_errno_ptr()));
        m_mutex.unlock();
    } else {
        m_mutex.unlock();
    }
    return sent;
}

void CSocketBase::close()
{
    m_mutex.lock(-1);
    if (m_state != Released) {
        if (m_socket != -1)
            ::close(m_socket);
        m_socket = -1;
        m_state = Released;
    }
    m_mutex.unlock();
}

CSocketBase::~CSocketBase()
{
    if (m_state == Connected)
        close();
}

unsigned parseAddress(const char *text)
{
    if (text == 0)
        return 0;
    unsigned first = 0;
    unsigned second = 0;
    unsigned third = 0;
    unsigned fourth = 0;
    if (sscanf(text, sAddressFormat, &first, &second, &third, &fourth) != 4)
        return 0;
    return ntohl(first << 24 | second << 16 | third << 8 | fourth);
}

static inline void store(int &result, const int &value)
{
    result = value;
}

static inline bool isFailure(int result, const int &failure)
{
    return result == failure;
}

int CSocketBase::receive(void *data, int *length)
{
    if (m_state != Connected)
        return 0;
    if ((*length == 0 || data == 0) != 0)
        return 0;
    int received = -1;
    if (data != 0) {
        int error;
        do {
            error = 0;
            store(received, recv(m_socket, data, *length, 0));
            if (isFailure(received, -1)) {
                error = *__get_errno_ptr();
                if (error == Interrupted)
                    ndrTraceInfo(sInterrupted);
                else
                    ndrTraceInfo(sReceiveError, strerror(error));
            }
        } while (error == Interrupted);
    } else {
        ndrTraceError(sNoBuffer);
    }
    return received;
}

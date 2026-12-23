/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZdlPv=0x0807e414 memset=0x0804b7cc memcpy=0x08049910 htons=0x0804c6ac ntohs=0x0804b9e0 connect=0x0804baf8 gethostbyname=0x0804c540 strlen=0x0804cc08 strncpy=0x0804b1ac strcpy=0x08048cd0 strtok_r=0x08048f70 strtol=0x0804a400 select=0x08049f30 _ZTV13CClientSocket=0x0992eb04 _ZN13CClientSocketC1Ev=0x08f55348 _ZN13CClientSocketD1Ev=0x08f55390 _ZN13CClientSocketD0Ev=0x08f553c0 _ZN11CSocketBaseC2Eiii=0x08f57160 _ZN11CSocketBaseD2Ev=0x08f57434 */
#include "CClientSocket.h"
#include "ndrTrace.h"

struct HostEntry {
    char *m_name;
    char **m_aliases;
    int m_type;
    int m_length;
    char **m_addresses;
};

struct DescriptorSet {
    int m_bits[8];
};

struct TimeValue {
    int m_seconds;
    int m_microseconds;
};

extern "C" {
void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
unsigned short htons(unsigned short value);
unsigned short ntohs(unsigned short value);
int connect(int socket, const SocketAddress *address, unsigned length);
HostEntry *gethostbyname(const char *name);
unsigned strlen(const char *text);
char *strncpy(char *target, const char *source, unsigned size);
char *strcpy(char *target, const char *source);
char *strtok_r(char *text, const char *delimiters, char **state);
long strtol(const char *text, char **end, int base);
int select(int count, DescriptorSet *read, DescriptorSet *write, DescriptorSet *except, TimeValue *timeout);
}

extern const char sConnect[] __asm__("s_0992eb1c");
extern const char sConnected[] __asm__("s_0992eb40");
extern const char sConnectFailed[] __asm__("s_0992eb5c");
extern const char sNoSocket[] __asm__("s_0992eb88");
extern const char sNoConnection[] __asm__("s_0992ebc0");
extern const char sNameTooLong[] __asm__("s_0992ebf4");
extern const char sSeparator[] __asm__("s_0992ec30");
extern const char sNoPort[] __asm__("s_0992ec34");
extern const char sNoName[] __asm__("s_0992ec6c");

enum { StreamSocket = 1, InternetFamily = 2, TcpProtocol = 6, ConnectTimeout = 5000 };

CClientSocket::CClientSocket()
    : CSocketBase(0, StreamSocket, TcpProtocol), m_port(0)
{
    m_host[0] = 0;
    memset(&m_address, 0, sizeof m_address);
}

CClientSocket::~CClientSocket()
{
    close();
}

int CClientSocket::write(int, const void *data, int length)
{
    int result = -1;
    if (m_state == Connected && m_socket != 0) {
        if (send(data, length) == length)
            result = 0;
    }
    return result;
}

int CClientSocket::read(void *data, int length)
{
    int result = 0;
    int count = receive(data, &length);
    if (count > 0)
        result = count;
    else if (m_state == Connected)
        close();
    return result;
}

int CClientSocket::disconnect()
{
    if (m_state == Connected)
        close();
    return 0;
}

int CClientSocket::connect(const unsigned *address, int port, int)
{
    SocketAddress target;
    memset(&target, 0, sizeof target);
    target.m_family = InternetFamily;
    target.m_port = htons(port);
    target.m_address = *address;
    ndrTraceError(sConnect, target.m_address, ntohs(target.m_port));
    if (::connect(m_socket, &target, sizeof target) == 0) {
        ndrTraceInfo(sConnected);
        m_state = Connected;
        return 1;
    }
    ndrTraceError(sConnectFailed, target.m_address, target.m_port);
    return 0;
}

int CClientSocket::connect(const char *host, int port, int timeout)
{
    unsigned address = parseAddress(host);
    if (address == 0) {
        HostEntry *entry = gethostbyname(host);
        if (entry == 0)
            return 0;
        memcpy(&address, *entry->m_addresses, sizeof address);
    }
    return connect(&address, port, timeout);
}

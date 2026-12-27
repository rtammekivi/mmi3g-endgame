/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x0805765c _ZN5TListIP10CIOSObjectED0Ev=0x0805778c _ZN5TListIP10CIOSObjectE3addEiS1_=0x08057874 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08057142 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08057eb4 _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08057ee6 _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08057f34 _ZN5TListIP10CIOSObjectE7findKeyEi=0x08057f70 _ZN5TListIP10CIOSObjectE7findObjES1_=0x08057fa6 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08057fe0 _ZN5TListIP10CIOSObjectE5objAtEi=0x08057104 _ZN5TListIP10CIOSObjectE5keyAtEi=0x08058020 _ZN5TListIP10CIOSObjectE5countEv=0x08057132 _ZN5TListIP10CIOSObjectE5clearEv=0x0805761c _ZN5TListIP10CIOSObjectE4findEiS1_=0x080577b8 _ZN5TListIP10CIOSObjectE8removeAtEi=0x08057da4 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x0805804c _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08057c90 _ZN5TListIP10CIOSObjectE4growERKi=0x080577fc _ZN5TListIP10CIOSObjectE9freeIndexEv=0x08057604 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08057cb0 _ZTV5TListIP10CIOSObjectE=0x0808e684 */
/* asmtree-syms: _ZTV17CServerSocketTask=0x0808e310 _ZN17CServerSocketTaskC1EiPKcS1_iii=0x08057cd4 _ZN17CServerSocketTaskD0Ev=0x0805768c _ZN17CServerSocketTaskD1Ev=0x08057718 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN11CSocketBaseC1Eiii=0x08087c64 _ZN11CSocketBaseD1Ev=0x08087f20 _ZN10CIOSSocketC1Eii=0x0805fe4c */
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "CServerSocketTask.h"
#include "CTrace.h"
#include "CComponent.h"

extern CClassInfo serverSocketTaskClass __asm__("d_0809b4dc");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
extern CIOSSocket invalidSocket __asm__("d_0809b3a8");
extern const char *socketPath __asm__("d_08099794");
extern CClassInfo iosObjectClass __asm__("d_0809abf8");
extern CClassInfo componentClass __asm__("d_080a4118");
extern CClassInfo seActClass __asm__("d_080a402c");
void *operator new(unsigned) throw();
void sleepMs(unsigned ms) __asm__("FUN_080822f8");
CContainer *rootObject() __asm__("FUN_08048abc");

const char *CServerSocketTask::className()
{
    const char *n = serverSocketTaskClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CServerSocketTask::thread()
{
    return &mThread;
}

void CServerSocketTask::setMaxClients(int n)
{
    mMaxClients = n;
}

CIOSObject *CServerSocketTask::cast(const CClassInfo *info)
{
    if (info == &serverSocketTaskClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CContainer::cast(info);
}


int CServerSocketTask::setPort(const char *s)
{
    if (strlen(s) <= 3)
        return 0;
    if (mPort < 1)
        debugStd("No valid port specified");
    else
        threadInit();
    return 0;
}

int CServerSocketTask::send(int id, const void *buf, int len)
{
    mSock.send(buf, len);
    return 0;
}

int CServerSocketTask::v43()
{
    return 0;
}

int CServerSocketTask::closeClient(int fd)
{
    mSock.close();
    return 0;
}

int CServerSocketTask::bind(int family, int port)
{
    int ok = 0;
    if (mSock.state() == 1) {
        struct sockaddr_in a;
        a.sin_family = family;
        a.sin_addr.s_addr = 0;
        a.sin_port = htons(port);
        if (::bind(mSock.fd(), (struct sockaddr *)&a, 16) == 0)
            ok = 1;
        else
            debugErr("CServerSocketTask::Bind --- error (%s)\n", strerror(errno));
    }
    return ok;
}

int CServerSocketTask::listen(int *backlog)
{
    if (mSock.state() != 1)
        return 0;
    int r = ::listen(mSock.fd(), *backlog);
    if (r != 0)
        debugErr("CServerSocketTask::Listen --- error (%s)\n", strerror(errno));
    else
        mSock.setState(4);
    return r == 0;
}

int CServerSocketTask::checkFD()
{
    int ok = 0;
    if (access(socketPath, 0) == 0 && mSock.fd() <= 0) {
        if (mSock.create()) {
            if (bind(AF_INET, mPort)) {
                ok = 1;
                listen(&mBacklog);
            } else {
                debugStd("CServerSocketTask::checkFD() failed, could not bind socket\n");
            }
        } else {
            debugStd("CServerSocketTask::checkFD() failed, could not create socket\n");
        }
    }
    return ok;
}

int CServerSocketTask::threadInit()
{
    debugStd("Ndr::CServerSocketTask::init()\n");
    if (access(socketPath, 0) == 0) {
        if (mSock.create()) {
            if (bind(AF_INET, mPort))
                listen(&mBacklog);
            else
                debugStd("CServerSocketTask::init() failed, could not bind socket\n");
        } else {
            debugStd("CServerSocketTask::init() failed, could not create socket\n");
        }
    }
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

int CServerSocketTask::accept(struct sockaddr *addr, int *len)
{
    int fd = -1;
    if (mSock.state() == 4) {
        fd = ::accept(mSock.fd(), addr, len);
        if (fd == -1)
            debugErr("CServerSocketTask::Accept --- error (%s)\n", strerror(errno));
    }
    return fd;
}

int CServerSocketTask::threadRun()
{
    fd_set fds;
    struct timeval tv;
    int len = 16;
    int n;
    if (checkFD() == 0) {
        FD_ZERO(&fds);
        int fd = mSock.fd();
        if (__builtin_expect(fd != -1, 1)) {
            FD_SET(fd, &fds);
            int max = mSock.fd();
            for (int i = 0; i < mMaxClients; i++) {
                int c = ((CIOSSocket *)mClients.objAt(i))->mSock.fd();
                if (c < 0)
                    break;
                FD_SET(c, &fds);
                if (c > max)
                    max = c;
            }
            tv.tv_sec = 5;
            tv.tv_usec = 0;
            int r = select(max + 1, &fds, 0, 0, &tv);
            if (r == -1) {
                debugErr("CServerSocketTask: select error (%s)", strerror(errno));
                sleepMs(5000);
            } else if (r != 0) {
                int l = mSock.fd();
                if (__builtin_expect(FD_ISSET(l, &fds) != 0, 0)) {
                    debugInfo("CServerSocketTask: connection request");
                    if (mMaxClients > mClients.count()) {
                        int c = accept((struct sockaddr *)&mAddr, &len);
                        if (c != -1) {
                            CIOSSocket *s;
                            if (id() == 0x7c00000e) {
                                s = new CIOSSocket(0x10b0001, c);
                                rootObject()->addMember(0x10b0001, s, 0);
                            } else {
                                s = new CIOSSocket(0x10b0000, c);
                            }
                            int id = mCount;
                            mCount = id + 1;
                            mClients.add(id, s);
                            s->mSock.setOption(1);
                        }
                    } else {
                        debugErr("CServerSocketTask::runLoop() too many open connections\n");
                        int c = accept((struct sockaddr *)&mAddr, &len);
                        closeClient(c);
                    }
                }
                for (int i = 0; i < mMaxClients; i++) {
                    CIOSObject *s = mClients.objAt(i);
                    CSocketBase *k = &((CIOSSocket *)s)->mSock;
                    int c = k->fd();
                    if (c < 0)
                        break;
                    if (FD_ISSET(c, &fds)) {
                        n = 0x4000;
                        int got = k->receive(mBuf, &n);
                        if (got <= 0) {
                            lock(id());
                            k->close();
                            mClients.removeObj(s);
                            if (id() == 0x7c00000e)
                                rootObject()->removeMember(s, 0);
                            delete s;
                            unlock();
                        } else
                            ((CIOSSocket *)s)->receive(got, mBuf);
                    }
                }
            }
            return 1;
        }
    }
    sleepMs(5000);
    return 1;
}

void CServerSocketTask::threadExit(int timeout)
{
    mSock.close();
    mThread.stop(timeout);
}

CServerSocketTask::~CServerSocketTask()
{
}

CServerSocketTask::CServerSocketTask(int id, const char *name, const char *b, int port, int prio, int policy)
    : CContainer(id, name, b), mThread(prio, policy), mSock(0, SOCK_STREAM, 6),
      mClients(&invalidSocket, 20, 10)
{
    mPort = port;
    mBacklog = 4;
    mCount = 0;
    mMaxClients = 4;
    memset(&mAddr, 0, sizeof(mAddr));
    memset(mBuf, 0, sizeof(mBuf));
}

template class TList<CIOSObject *>;

CIOSObject *CComponent::cast(const CClassInfo *info)
{
    if (info == &componentClass)
        return this;
    return info == &iosObjectClass ? this : 0;
}

CIOSObject *CSeAct::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &seActClass, 1))
        return this;
    return CComponent::cast(info);
}

void iosSocketInit(CIOSSocket *s, int id) __asm__("FUN_0805fdec");
void iosSocketExit(CIOSSocket *s) __asm__("FUN_0805feb4");

void staticInit(int init, int prio) __asm__("FUN_08057e20");
void globalInit() __asm__("FUN_0805807c");
void globalExit() __asm__("FUN_08058098");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&serverSocketTaskClass, "CServerSocketTask");
    if (int c = (prio == 0xffff) & (init == 1))
        iosSocketInit(&invalidSocket, -1);
    if (int c = (prio == 0xffff) & (init == 0))
        iosSocketExit(&invalidSocket);
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&serverSocketTaskClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}

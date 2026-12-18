/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25CSGDriveHandlerClientBaseC2EPv=0x080684d8 _ZN25CSGDriveHandlerClientBaseD2Ev=0x08068544 _ZN25CSGDriveHandlerClientBaseD1Ev=0x080685c4 _ZN25CSGDriveHandlerClientBaseD0Ev=0x08068644 _ZTV25CSGDriveHandlerClientBase=0x0807b17c _ZN18CHBClient_08069088C2Ev=0x08069088 _ZN18CHBClient_08069088D2Ev=0x080690ac _ZN20CHBListener_080719f0C2Ev=0x080719f0 _ZN20CHBListener_080719f0D2Ev=0x08071a08 _ZdlPv=0x08054dcc _Znwj=0x080550a0 _ZN19CSGDriveHandlerInfoC1EPKvii=0x080692c0 */
class CHBMessage;
class CHBClient_08069088;
class CHBListener_080719f0;

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

class CSGDriveHandlerBroker {
public:
    static CSGDriveHandlerBroker *attach(void *context, CHBListener_080719f0 *listener) __asm__("FUN_08068b90");
    void detach(CHBClient_08069088 *client) __asm__("FUN_08068c08");
    void removeListener(CHBListener_080719f0 *listener) __asm__("FUN_08068bc0");

};

class CHBClient_08069088 {
public:
    CHBClient_08069088();
    virtual ~CHBClient_08069088();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBListener_080719f0 {
public:
    CHBListener_080719f0();
    virtual ~CHBListener_080719f0();
    virtual void notify1() = 0;
    virtual void notify2() = 0;
};

class CSGDriveHandlerClientBase : public CHBClient_08069088, public CHBListener_080719f0 {
public:
    CSGDriveHandlerClientBase(void *context);
    virtual ~CSGDriveHandlerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08068732");
    virtual void vf3() __asm__("FUN_080686c0");
    virtual void vf4() __asm__("FUN_080686d4");
    virtual void vf5() __asm__("FUN_080686e8");
    virtual void notify1() __asm__("FUN_08068708");
    virtual void notify2() __asm__("FUN_08068724");

private:
    CSGDriveHandlerBroker *m_broker;
    int m_24;
};

extern const char sourceFile[] __asm__("s_0807b1bc");

CSGDriveHandlerClientBase::CSGDriveHandlerClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGDriveHandlerBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGDriveHandlerClientBase::~CSGDriveHandlerClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

struct CHBStream;
struct CHBStreamString;
struct CHBStreamBool;
struct CHBStreamList;

struct CSGLoaderInfo {
    int m_0;
    CHBStreamString *m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    CHBStreamBool *m_24;
    CHBStreamList *m_28;
};

CHBStream &operator<<(CHBStream &s, const int &v) __asm__("FUN_080500e4");
CHBStream &operator<<(CHBStream &s, CHBStreamString *const &v) __asm__("FUN_0805242c");
CHBStream &operator<<(CHBStream &s, CHBStreamBool *const &v) __asm__("FUN_08047cc4");
CHBStream &operator<<(CHBStream &s, CHBStreamList *const &v) __asm__("FUN_08063a48");
CHBStream &operator<<(CHBStream &s, const CSGLoaderInfo &info) __asm__("FUN_08068464");

CHBStream &operator<<(CHBStream &s, const CSGLoaderInfo &info)
{
    s << info.m_0;
    s << info.m_4;
    s << info.m_8;
    s << info.m_12;
    s << info.m_16;
    s << info.m_20;
    s << info.m_24;
    s << info.m_28;
    return s;
}

void *operator new(unsigned size) throw();

struct CSGDriveHandlerInfo {
    CSGDriveHandlerInfo(const void *info, int id, int kind);
    char m_0[60];
};

CSGDriveHandlerInfo *newDriveHandlerInfo(void *self, const int *info) __asm__("FUN_08068878");

CSGDriveHandlerInfo *newDriveHandlerInfo(void *self, const int *info)
{
    return new CSGDriveHandlerInfo(info + 2, 0x202, *info);
}

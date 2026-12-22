/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBObjectC2Ev=0x08075388 _ZN26CSGVideoManagementStubBaseC2Ev=0x0847d1d8 _ZN21CDataSetProfileClientC2Ev=0x0847abac _ZN22CVideoManagementAccessC2Ev=0x08427338 _ZN16CVideoStubAccessC1ERK9CHBStringP22CVideoManagementAccess=0x0842cfec _ZN17CVideoPersistencyC1ERK9CHBStringR16CVideoStubAccess=0x08523eb4 _ZN19CVideoFocusNotifierC1ER16CVideoStubAccess=0x0842e138 _ZN13CVideoManagerC1EP26CSGVideoManagementStubBaseP21CDataSetProfileClientR19CVideoFocusNotifier=0x0842ab90 _ZTV23CVideoManagementDevCtrl=0x09510754 _ZTV19CVideoConfigHandler=0x09510098 _ZN23CVideoManagementDevCtrlC1Ev=0x08427418 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceVideoManagementDevCtrl __asm__("d_09cdbec0");
extern const char msgConstructor[] __asm__("s_0951093c");

int currentThread() __asm__("FUN_0807543c");
const char *const &threadName(const int &thread) __asm__("FUN_08074a88");

class CHBObject {
public:
    CHBObject();
    virtual void object0();
    virtual void object1();

private:
    int m_4[4];
};

class CSGVideoManagementStubBase {
public:
    CSGVideoManagementStubBase();
    virtual void stub0();
    virtual void stub1();
    virtual void stub2();
    virtual void stub3();
    virtual void stub4();
    virtual void stub5();
    virtual void stub6();
    virtual void stub7();
    virtual void stub8();
    virtual void stub9();
    virtual void stub10();
    virtual void stub11();
    virtual void stub12();
    virtual void stub13();
    virtual void stub14();
    virtual void stub15();
    virtual void stub16();
    virtual void stub17();
    virtual void stub18();
    virtual void stub19();
    virtual void stub20();
    virtual void stub21();
    virtual void stub22();
    virtual void stub23();
    virtual void stub24();
    virtual void stub25();
    virtual void stub26();
    virtual void stub27();
    virtual void stub28();
    virtual void stub29();
    virtual void stub30();
    virtual void stub31();
    virtual void stub32();
    virtual void stub33();
    virtual void stub34();
    virtual void stub35();
    virtual void stub36();

private:
    int m_4[33];
};

class CDataSetProfileClient {
public:
    CDataSetProfileClient();
    virtual void profile0();
    virtual void profile1();
    virtual void profile2();
    virtual void profile3();
    virtual void profile4();
    virtual void profile5();
    virtual void profile6();
    virtual void profile7();
    virtual void profile8();

private:
    int m_4[31];
};

class CVideoManagementAccess {
public:
    CVideoManagementAccess();
    virtual void access0();
    virtual void access1();
};

class CVideoStubAccess {
public:
    CVideoStubAccess(const CHBString &name, CVideoManagementAccess *access);

private:
    int m_0[119];
};

class CVideoPersistency {
public:
    CVideoPersistency(const CHBString &name, CVideoStubAccess &stub);

private:
    int m_0[29];
};

class CVideoConfigHandler {
public:
    virtual void config0();
};

class CVideoFocusNotifier {
public:
    CVideoFocusNotifier(CVideoStubAccess &stub);

private:
    int m_0[2];
};

class CVideoManager {
public:
    CVideoManager(CSGVideoManagementStubBase *stub, CDataSetProfileClient *profile, CVideoFocusNotifier &notifier);

private:
    int m_0[37];
};

class CVideoManagementDevCtrl : public CHBObject,
                                public CSGVideoManagementStubBase,
                                public CDataSetProfileClient,
                                public CVideoManagementAccess {
public:
    CVideoManagementDevCtrl();
    virtual void devctrl0();
    virtual void devctrl1();
    virtual void devctrl2();
    virtual void devctrl3();
    virtual void devctrl4();
    virtual void devctrl5();
    virtual void devctrl6();
    virtual void devctrl7();
    virtual void devctrl8();
    virtual void devctrl9();
    virtual void devctrl10();
    virtual void devctrl11();
    virtual void devctrl12();
    virtual void devctrl13();
    virtual void devctrl14();
    virtual void devctrl15();
    virtual void devctrl16();
    virtual void devctrl17();
    virtual void devctrl18();
    virtual void devctrl19();
    virtual void devctrl20();
    virtual void devctrl21();
    virtual void devctrl22();
    virtual void devctrl23();
    virtual void devctrl24();
    virtual void devctrl25();
    virtual void devctrl26();
    virtual void devctrl27();
    virtual void devctrl28();
    virtual void devctrl29();
    virtual void devctrl30();
    virtual void devctrl31();
    virtual void devctrl32();
    virtual void devctrl33();

private:
    CVideoManagementDevCtrl *self() __asm__("FUN_084273f0");
    void init() __asm__("FUN_08427400");

    CHBString m_threadName;
    CVideoStubAccess m_stubAccess;
    CVideoPersistency m_persistency;
    CVideoConfigHandler m_configHandler;
    CVideoFocusNotifier m_focusNotifier;
    CVideoManager m_manager;
    int m_loaded[5];
};

CVideoManagementDevCtrl::CVideoManagementDevCtrl()
    : m_threadName(threadName(currentThread())), m_stubAccess(m_threadName, self()),
      m_persistency(m_threadName, m_stubAccess), m_focusNotifier(m_stubAccess),
      m_manager(this, this, m_focusNotifier)
{
    m_loaded[0] = 0;
    m_loaded[1] = 0;
    m_loaded[2] = 0;
    m_loaded[3] = 0;
    m_loaded[4] = 0;
    CHBTrace trace(&traceVideoManagementDevCtrl);
    trace.info(msgConstructor);
    init();
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/lmgr */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN9THBVectorIiED1Ev=0x08475114 _ZN16CTVTunerPresCtrlD1Ev=0x089b0138 _ZN16CTVTunerPresCtrlD0Ev=0x089afd90 _ZTV16CTVTunerPresCtrl=0x09713f78 _ZN13CTVTunerProxyD2Ev=0x091beebc _ZN16CTVTunerListenerD2Ev=0x08478f18 _ZN24CVideoManagementListenerD2Ev=0x0847e96c _ZN17CTVTunerSubSystemD2Ev=0x08fbaeb8 _ZN12CPersistenceD2Ev=0x08527160 _ZN18CPersistenceClientD2Ev=0x0871a394 _ZN13CPresCtrlBaseD2Ev=0x080753b4 */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"
#include "GLayermanagerClient.h"

extern const CHBTraceInfo d_09d084e4 __asm__("d_09d084e4");
extern const char s_09714620[] __asm__("s_09714620");
extern const char s_09714630[] __asm__("s_09714630");
extern const char s_09714648[] __asm__("s_09714648");
extern const char s_0971465c[] __asm__("s_0971465c");
extern const char s_09714694[] __asm__("s_09714694");

class CTVTunerProxy {
public:
    virtual ~CTVTunerProxy();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();

private:
    char m_4[588];
};

class CTVTunerListener {
public:
    virtual ~CTVTunerListener();
    virtual void v2();

private:
    char m_4[12];
};

class CVideoManagementListener {
public:
    virtual ~CVideoManagementListener();
    virtual void v2();

private:
    char m_4[12];
};

class CTVTunerSubSystem {
public:
    virtual ~CTVTunerSubSystem();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();

private:
    char m_4[104];
};

class CPersistence {
public:
    virtual ~CPersistence();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();

private:
    char m_4[104];
};

class CPersistenceClient {
public:
    virtual ~CPersistenceClient();
    virtual void v2();

private:
    char m_4[12];
};

class CPresCtrlBase {
public:
    virtual ~CPresCtrlBase();
};

class CTVTunerDevCtrl;
class CVideoManagementDevCtrl;
class CPersistenceBroker;
class CClientRegistry;

void removeTVTunerListener(CTVTunerDevCtrl *ctrl, unsigned id, CTVTunerListener *listener) __asm__("FUN_08478000");
void releaseTVTuner(const char *name) __asm__("FUN_08477f8c");
void removeVideoListener(CVideoManagementDevCtrl *ctrl, unsigned id, CVideoManagementListener *listener) __asm__("FUN_0847dcc0");
void releaseVideoManagement(const char *name) __asm__("FUN_0847dc4c");
const char **getProgramName() __asm__("FUN_0804d424");
void removeClient(CClientRegistry *registry, const CHBString &name) __asm__("FUN_085296cc");
void releaseClientRegistry(CClientRegistry *registry) __asm__("FUN_085295c0");
void removePersistenceClient(CPersistenceBroker *broker, unsigned id, CPersistenceClient *client) __asm__("FUN_08719604");
void releasePersistence(const char *name) __asm__("FUN_08719578");

enum {
    TVTUNER_DISPLAYABLE = 26
};

template <class T> class THBVector {
public:
    ~THBVector();

private:
    int m_0[3];
};

class CTVTunerPresCtrl : public CTVTunerProxy, public CTVTunerListener, public CVideoManagementListener,
                         public CTVTunerSubSystem, public CPersistence, public CPersistenceClient, public CPresCtrlBase {
public:
    virtual ~CTVTunerPresCtrl();
    void stopVideo() __asm__("FUN_089b22c4");

private:
    int m_35c[4];
    CTVTunerDevCtrl *m_tvTuner;
    CVideoManagementDevCtrl *m_video;
    CPersistenceBroker *m_persistence;
    CClientRegistry *m_registry;
    int m_37c;
    CHBString m_name;
    int m_384;
    THBVector<int> m_channels;
    int m_394[9];
    int m_videoRunning;
};

CTVTunerPresCtrl::~CTVTunerPresCtrl()
{
    CHBTrace trace(&d_09d084e4);
    removeTVTunerListener(m_tvTuner, 0xc0000000, this);
    removeTVTunerListener(m_tvTuner, 0xc0000001, this);
    removeTVTunerListener(m_tvTuner, 0xc0000005, this);
    removeTVTunerListener(m_tvTuner, 0xc000000e, this);
    removeTVTunerListener(m_tvTuner, 0xc0000004, this);
    removeTVTunerListener(m_tvTuner, 0xc0000002, this);
    removeTVTunerListener(m_tvTuner, 0xc0000006, this);
    removeTVTunerListener(m_tvTuner, 0xc000000d, this);
    removeTVTunerListener(m_tvTuner, 0xc0000007, this);
    removeTVTunerListener(m_tvTuner, 0xc0000009, this);
    removeTVTunerListener(m_tvTuner, 0xc000000a, this);
    removeTVTunerListener(m_tvTuner, 0xc000000b, this);
    removeTVTunerListener(m_tvTuner, 0xc000000c, this);
    removeTVTunerListener(m_tvTuner, 0xc000000f, this);
    removeTVTunerListener(m_tvTuner, 0xc0000010, this);
    removeTVTunerListener(m_tvTuner, 0xc0000011, this);
    removeTVTunerListener(m_tvTuner, 0xc0000012, this);
    removeTVTunerListener(m_tvTuner, 0xc0000014, this);
    removeTVTunerListener(m_tvTuner, 0x80000004, this);
    removeTVTunerListener(m_tvTuner, 0x80000001, this);
    removeTVTunerListener(m_tvTuner, 0x80000007, this);
    removeTVTunerListener(m_tvTuner, 0x80000010, this);
    removeTVTunerListener(m_tvTuner, 0xc0000016, this);
    removeTVTunerListener(m_tvTuner, 0x80000003, this);
    removeTVTunerListener(m_tvTuner, 0x80000011, this);
    removeTVTunerListener(m_tvTuner, 0xc0000003, this);
    removeTVTunerListener(m_tvTuner, 0xc0000017, this);
    releaseTVTuner(s_09714620);
    removeVideoListener(m_video, 0xc0000000, this);
    if (m_videoRunning)
        stopVideo();
    releaseVideoManagement(s_09714630);
    {
        CHBString name(*getProgramName());
        removeClient(m_registry, name);
    }
    releaseClientRegistry(m_registry);
    removePersistenceClient(m_persistence, 0x80000003, this);
    removePersistenceClient(m_persistence, 0x80000002, this);
    releasePersistence(s_09714648);
    trace.info(s_0971465c, lmgrUnregisterDisplayable(TVTUNER_DISPLAYABLE));
    trace.info(s_09714694, lmgrComponentDisconnect());
}

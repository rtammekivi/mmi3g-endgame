#ifndef CTVTUNERPRESCTRL_H
#define CTVTUNERPRESCTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"
#include "GLayermanagerClient.h"

class CTVTunerProxy {
public:
    CTVTunerProxy();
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
    CTVTunerListener();
    virtual ~CTVTunerListener();
    virtual void v2();

private:
    char m_4[12];
};

class CVideoManagementListener {
public:
    CVideoManagementListener();
    virtual ~CVideoManagementListener();
    virtual void v2();

private:
    char m_4[12];
};

class CTVTunerSubSystem {
public:
    CTVTunerSubSystem();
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
    CPersistence();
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
    CPersistenceClient();
    virtual ~CPersistenceClient();
    virtual void v2();

private:
    char m_4[12];
};

class CPresCtrlBase {
public:
    CPresCtrlBase();
    virtual ~CPresCtrlBase();

private:
    int m_4[4];
};

class CTVTunerDevCtrl;
class CVideoManagementDevCtrl;
class CPersistenceBroker;
class CClientRegistry;
class CDisplayManagementPresCtrl;

void removeTVTunerListener(CTVTunerDevCtrl *ctrl, unsigned id, CTVTunerListener *listener) __asm__("FUN_08478000");
void addTVTunerListener(CTVTunerDevCtrl *ctrl, unsigned id, CTVTunerListener *listener) __asm__("FUN_08477fec");
CTVTunerDevCtrl *getTVTuner(const char *name) __asm__("FUN_08477f60");
void startTVTuner(CTVTunerDevCtrl *ctrl, int enabled) __asm__("FUN_08478068");
void releaseTVTuner(const char *name) __asm__("FUN_08477f8c");
void removeVideoListener(CVideoManagementDevCtrl *ctrl, unsigned id, CVideoManagementListener *listener) __asm__("FUN_0847dcc0");
void addVideoListener(CVideoManagementDevCtrl *ctrl, unsigned id, CVideoManagementListener *listener) __asm__("FUN_0847dcac");
CVideoManagementDevCtrl *getVideoManagement(const char *name) __asm__("FUN_0847dc20");
void releaseVideoManagement(const char *name) __asm__("FUN_0847dc4c");
const char **getProgramName() __asm__("FUN_0804d424");
void removeClient(CClientRegistry *registry, const CHBString &name) __asm__("FUN_085296cc");
void addClient(CClientRegistry *registry, const CHBString &name) __asm__("FUN_08529688");
CClientRegistry *getClientRegistry(const char *name) __asm__("FUN_0852954c");
void releaseClientRegistry(CClientRegistry *registry) __asm__("FUN_085295c0");
void removePersistenceClient(CPersistenceBroker *broker, unsigned id, CPersistenceClient *client) __asm__("FUN_08719604");
void addPersistenceClient(CPersistenceBroker *broker, unsigned id, CPersistenceClient *client) __asm__("FUN_087195f0");
CPersistenceBroker *getPersistence(const char *name) __asm__("FUN_0871951c");
void releasePersistence(const char *name) __asm__("FUN_08719578");
CDisplayManagementPresCtrl *getDisplayManagement(const char *name) __asm__("FUN_0917b38c");

enum {
    TVTUNER_DISPLAYABLE = 26,
    AUX1_DISPLAYABLE = 29,
    AUX2_DISPLAYABLE = 30,
    VIDEOTEXT_DISPLAYABLE = 31
};

template <class T> class THBVector {
public:
    THBVector();
    ~THBVector();

private:
    int m_0[3];
};

class CTVTunerPresCtrl : public CTVTunerProxy, public CTVTunerListener, public CVideoManagementListener,
                         public CTVTunerSubSystem, public CPersistence, public CPersistenceClient, public CPresCtrlBase {
public:
    CTVTunerPresCtrl();
    virtual ~CTVTunerPresCtrl();
    void createDisplayables() __asm__("FUN_089b1cdc");
    void stopVideo() __asm__("FUN_089b22c4");

private:
    CTVTunerDevCtrl *m_tvTuner;
    CVideoManagementDevCtrl *m_video;
    CPersistenceBroker *m_persistence;
    CClientRegistry *m_registry;
    CDisplayManagementPresCtrl *m_displayManagement;
    CHBString m_name;
    char m_384;
    char m_385;
    THBVector<int> m_channels;
    int m_394[9];
    int m_videoRunning;
    int m_width;
    int m_height;
    int m_epgState;
};

#endif

#ifndef CGTMCSHM2SGTMCDEVCTRL_H
#define CGTMCSHM2SGTMCDEVCTRL_H

#pragma interface

#include "CGTmcShmDevCtrlCmdCtrl.h"
#include "CGTmcNavDevCtrl.h"
#include "CTmcSharedMemoryReader.h"
#include "CTmcStorageIdUpdates.h"
#include "CTmcStorage.h"

class CTmcSourceHandle {
public:
    CTmcSourceHandle();

private:
    int m_value;
};

CTmcSourceHandle tmcSourceHandle(const int &sources) __asm__("FUN_080d4814");

class CTmcSourceSelection {
public:
    CTmcSourceSelection();
    ~CTmcSourceSelection() {}
    CTmcSourceSelection &operator=(const CTmcSourceSelection &other) __asm__("FUN_080d4d5c");
    CHBString toString() const __asm__("FUN_080f6804");

    unsigned m_selectionMask;
    unsigned m_sourceMask;
    unsigned char m_isUnicode;
    unsigned char m_source[3];
    unsigned char m_decoder[3];
    CHBString m_parameter;
};

class CTmcSourceSelections {
public:
    CTmcSourceSelections();
    ~CTmcSourceSelections();
    int count() const { return m_count; }
    const CTmcSourceSelection &operator[](int index) const __asm__("FUN_080d5be8");
    void append(const CTmcSourceSelection &selection) __asm__("FUN_080d70e0");

private:
    int m_count;
    int m_data[7];
};

class CTmcSourceEntry {
public:
    CTmcSourceEntry();
    ~CTmcSourceEntry() {}
    CTmcSourceEntry &operator=(const CTmcSourceSetting &other) __asm__("FUN_080d4ddc");

    unsigned m_selectionMask;
    unsigned m_sourceMask;
    unsigned char m_isUnicode;
    int : 0;
    unsigned char m_source[3];
    unsigned char m_decoder[3];
    CHBString m_parameter;
};

class CTmcSourceEntries : public CTmcSourceTable {
public:
    CTmcSourceEntries();
    ~CTmcSourceEntries();
    void append(const CTmcSourceEntry &entry) __asm__("FUN_080d6d84");
};

struct CTmcDirectoryEntry {
    const int &messageId() const { return m_messageId; }
    const int &generalArea() const { return m_generalArea; }
    const int &changeCount() const { return m_changeCount; }
    const int &flags() const { return m_flags; }

    int m_messageId;
    int m_generalArea;
    int m_changeCount;
    int m_flags;
};

class CTmcDirectory {
public:
    CTmcDirectory();
    ~CTmcDirectory();
    int count() const { return m_count; }
    const CTmcDirectoryEntry &operator[](int index) const __asm__("FUN_080d5a64");
    void append(const CTmcDirectoryEntry &entry) __asm__("FUN_080d86d8");

private:
    int m_count;
    int m_data[6];
};

class CTmcMessageReader : public CTmcSharedMemoryReader {
public:
    int areaCode(int storageId, unsigned short &area) const __asm__("FUN_080fb468");
    int areaExtension(int storageId, unsigned short &extension) const __asm__("FUN_080fb49c");
    int changeCount(int storageId, unsigned short &count) const __asm__("FUN_080fb6a2");
    int isUrgent(int storageId, int &value) const __asm__("FUN_080fb0ec");
    int isLocal(int storageId, int &value) const __asm__("FUN_080fb164");
    int isForecast(int storageId, int &value) const __asm__("FUN_080fb1a0");
    int isClosed(int storageId, int &value) const __asm__("FUN_080fb218");
    int isDanger(int storageId, int &value) const __asm__("FUN_080fb1dc");
};

class CSGTmcDevCtrlStub {
public:
    CSGTmcDevCtrlStub();
    virtual ~CSGTmcDevCtrlStub();
    virtual void dispatch();
    virtual void getInterfaceVersion();
    virtual void setState(int state);
    virtual void setMessageDirectory(const CTmcDirectory &directory) __asm__("FUN_0810de5c");
    virtual void setCurrentCountry(unsigned short country) __asm__("FUN_0810de20");
    virtual void setCountryName(const CHBString &name);
    virtual void setLocationTableAvailable(int isAvailable);
    virtual void setAvailableLocationTables(const CTmcLocationTables &tables) __asm__("FUN_0810dec4");
    virtual void requestGetMessages(const CTmcDirectory &directory);
    virtual void requestSetTmcSources(const int &sources);
    virtual void requestSetTmcSourceTable(const CTmcSourceSelections &selections);
    virtual void responseGetMessages();
    virtual void responseSetTmcSourceTable(const CTmcSourceSelections &selections) __asm__("FUN_0810dad4");
    virtual void onClientAttached();
    virtual void onClientDetached();

private:
    int m_4[48];
};

class CTmcReferenceProvider {
public:
    CTmcReferenceProvider();
    virtual int update(CTmcReferencePosition &position);
    virtual int update(int context);
    virtual void referencePosition(CTmcReferencePosition &position);
    virtual void referenceDirection(int &direction);
};

class CGTmcShm2SGTmcDevCtrl;

class CGTmcCentralBuilder4SGTmc {
public:
    static void *operator new(unsigned size) throw();
    CGTmcCentralBuilder4SGTmc(CGTmcShm2SGTmcDevCtrl *control);
    virtual ~CGTmcCentralBuilder4SGTmc();
    virtual void v08();
    virtual void setCurrentCountry(unsigned short country);

private:
    int m_4[10];
};

class CHBTimer;

struct CHBTimerEvent {
    int m_0[5];
    CHBTimer *m_timer;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(const CHBTimerEvent &event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    int operator==(const CHBTimer &other) const __asm__("FUN_080949b0");
    void start(int milliseconds, int isSingleShot) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

class CTmcRequestHandles {
public:
    CTmcRequestHandles();
    ~CTmcRequestHandles();
    const int &operator[](int index) const __asm__("FUN_08073230");
    void append(const int &handle) __asm__("FUN_0806dfe8");
    void erase(int first, int last) __asm__("FUN_08080b58");

private:
    int m_0[4];
};

class CTmcBuilderListener {
public:
    CTmcBuilderListener();
    virtual ~CTmcBuilderListener();
    virtual void updateMsg(const CTmcStorageIdUpdates &updates);
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v32();
    virtual void v36();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v52();
    virtual void v56();
    virtual void v60();
};

class CTmcDevCtrlConfig {
public:
    virtual ~CTmcDevCtrlConfig();
    virtual CTmcStorageBase *tmcList();
    virtual void v12();
    virtual int useDataHandler();
    virtual void v20();
    virtual void v24();
    virtual int maximumCount();
};

class CGTmcShm2SGTmcDevCtrl : public CSGTmcDevCtrlStub,
                              public CGTmcComponent,
                              public CSGTmcCmdCtrlClientBase,
                              public CTmcDataListener,
                              public CGTmcNavDevCtrl,
                              public CHBTimerListener,
                              public CTmcBuilderListener,
                              public CTmcReferenceProvider {
public:
    CGTmcShm2SGTmcDevCtrl(CTmcDevCtrlConfig *config);
    virtual ~CGTmcShm2SGTmcDevCtrl();
    virtual void setMessageDirectory(const CTmcDirectory &directory) __asm__("FUN_080d5a9c");
    virtual void setCurrentCountry(unsigned short country) __asm__("FUN_080d4928");
    virtual void setAvailableLocationTables(const CTmcLocationTables &tables) __asm__("FUN_080d5e44");
    virtual void requestGetMessages(const CTmcDirectory &directory) __asm__("FUN_080d7df8");
    virtual void requestSetTmcSources(const int &sources) __asm__("FUN_080d4838");
    virtual void requestSetTmcSourceTable(const CTmcSourceSelections &selections) __asm__("FUN_080d6e84");
    virtual void responseSetTmcSourceTable(const CTmcSourceSelections &selections) __asm__("FUN_080d5c20");
    virtual void setDataHandler(CGTmcDataHandler *dataHandler);
    virtual void onMessages(const CTmcEventList &events, const CTmcIdList &storageIds) __asm__("FUN_080d79e8");
    virtual void onDetails(const CTmcEventList &events, const CTmcIdList &storageIds);
    virtual void onReferenceChanged(const CTmcReferencePosition &position) __asm__("FUN_080d88e4");
    virtual void onRouteDistanceChanged(int distance);
    virtual void updateMsg(const CTmcStorageIdUpdates &updates) __asm__("FUN_080d8988");
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v32();
    virtual void v36();
    virtual void v52();
    virtual void v56();
    virtual void v40();
    virtual void v48();
    virtual void v136();
    virtual void referencePosition(CTmcReferencePosition &position);
    virtual void referenceDirection(int &direction);
    virtual void onStateUpdate(const char &value, const int &state) __asm__("FUN_080d4b58");
    virtual void onLocationTableAvailableUpdate(const int &isAvailable, const int &state) __asm__("FUN_080d4bf8");
    virtual void onAvailableLocationTablesUpdate(const CTmcLocationTables &tables, const int &state) __asm__("FUN_080d5d78");
    virtual void onReceptionUpdate(const int &reception, const int &state) __asm__("FUN_080d4c78");
    virtual void onCurrentCountryUpdate(const CTmcCountry &country, const int &state) __asm__("FUN_080d4a94");
    virtual void responseTmcCmdCtrl_SetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080d71f0");
    virtual void onTimer(const CHBTimerEvent &event) __asm__("FUN_080d8850");

private:
    void initialize() __asm__("FUN_080d4690");
    int getMessageDirectoryElement(const int &storageId, CTmcDirectoryEntry &entry) const __asm__("FUN_080d4e34");
    void dumpTmcList() __asm__("FUN_080d4f4c");
    void updateMessageDirectory() __asm__("FUN_080d86f4");
    CSGTmcCmdCtrlClientBase &client() { return *this; }
    int context()
    {
        CTmcReferenceProvider &provider = *this;
        return (int)&provider;
    }

    CGTmcDataHandler *m_dataHandler;
    CTmcMessageReader *m_shmReader;
    CTmcStorageBase *m_tmcList;
    CGTmcCentralBuilder4SGTmc *m_builder;
    CTmcSourceHandle m_sources;
    int m_isUpdatePending;
    CHBTimer m_timer;
    int m_isUpdateDelayed;
    int m_isTimerRunning;
    CTmcRequestHandles m_requests;
    int m_400;
    int m_useDataHandler;
    int m_maximumCount;
    CTmcReferencePosition m_position;
};

#endif

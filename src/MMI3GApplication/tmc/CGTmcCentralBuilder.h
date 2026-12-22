#ifndef CGTMCCENTRALBUILDER_H
#define CGTMCCENTRALBUILDER_H

#pragma interface

#include "CGTmcDataHandler.h"
#include "CHBString.h"
#include "CSGTmcCmdCtrlClientBase.h"

class CSGTmcWndCmdStub;
class CTmcEventList;
class CTmcIdList;
class CTmcSourceTable;

class CTmcAllocated {
public:
    void *operator new(unsigned size) throw();
};

class CTmcWindowConfiguration {
public:
    CTmcWindowConfiguration();
    ~CTmcWindowConfiguration();
    void toString(CHBString &text) const __asm__("FUN_080f4014");

private:
    int m_bitmask;
    int m_halfSideLength;
    int m_interval;
    int m_enableDistanceFilter;
};

class CTmcDataListener {
public:
    CTmcDataListener() {}
    virtual ~CTmcDataListener();
    virtual void onMessages(const CTmcEventList &events, const CTmcIdList &storageIds);
    virtual void onDetails(const CTmcEventList &events, const CTmcIdList &storageIds);
    virtual void setDataHandler(CGTmcDataHandler *dataHandler);
};

class CGTmcShmDevCtrlCmdCtrl;

struct CTmcCmdCtrlAttributes {
    const int &state() const { return m_state; }
    int m_0[36];
    int m_state;
    int m_148[8];
    int m_stateStatus;
};

class CGTmcShmDevCtrlCmdCtrlClient : public CSGTmcCmdCtrlClientBase {
public:
    static void *operator new(unsigned size) throw();
    CGTmcShmDevCtrlCmdCtrlClient(CSGTmcWndCmdStub *stub, CGTmcCentralBuilder *builder);
    virtual ~CGTmcShmDevCtrlCmdCtrlClient();
    void onStateUpdate(const signed char &state, const int &status) __asm__("FUN_080e1e86");
    void onReceptionUpdate(const signed char &reception, const int &status) __asm__("FUN_080e1ef6");
    void setTask(CTmcTask *task) __asm__("FUN_080e200c");
    int requestSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080d2fc0");

private:
    CSGTmcWndCmdStub *m_stub;
    CGTmcCentralBuilder *m_builder;
    CGTmcShmDevCtrlCmdCtrl *m_cmdCtrl;
};

class CTmcWindow {
public:
    CTmcWindow(const CHBString &name, int id, int size);
    const CHBString &name() const __asm__("FUN_080df254");
    int id() const __asm__("FUN_080df264");
    int size() const __asm__("FUN_080df274");

private:
    CHBString m_name;
    int m_id;
    int m_size;
};

class CTmcWindows {
public:
    CTmcWindows();
    ~CTmcWindows();
    int count() const { return m_count; }
    CTmcWindow &operator[](int index) __asm__("FUN_080df770");
    void append(const CTmcWindow &window) __asm__("FUN_080dfaf0");

private:
    int m_count;
    int m_data[5];
};

class CGTmcCentralBuilderBase : public CTmcAllocated {
public:
    CTmcTask *task() const __asm__("FUN_080e2074");
    CGTmcDataHandler *dataHandler() const __asm__("FUN_080e2084");
    CGTmcCentralBuilderBase();
    virtual ~CGTmcCentralBuilderBase();
    virtual void addWindow(const CHBString &name, int id, int size);
    virtual void setCountry(unsigned short country);
    virtual void setState(int state);
    virtual void refresh();
    virtual void v24();
    virtual CGTmcShmDevCtrlCmdCtrlClient *client();
    virtual void setConfiguration(const CTmcWindowConfiguration &configuration);
    virtual void createTask(int refresh);
    void attach(const int &address, const int &length, const int &pid, const CHBString &path, const int &offset)
        __asm__("FUN_080df088");

protected:
    void initializeTask() __asm__("FUN_080df130");

    int m_isAttached;
    CGTmcDataHandler *m_dataHandler;
    CTmcSharedMemory *m_memory;
    CTmcTask *m_task;
    int m_address;
    int m_length;
    int m_pid;
    CHBString m_path;
    int m_offset;
};

class CGTmcCentralBuilder : public CGTmcCentralBuilderBase {
public:
    CGTmcCentralBuilder(CTmcDataListener *listener, CSGTmcWndCmdStub *stub, CPTmcConfig *config);
    virtual ~CGTmcCentralBuilder();
    virtual void addWindow(const CHBString &name, int id, int size);
    virtual void setCountry(unsigned short country) __asm__("FUN_080df3a4");
    virtual void setState(int state);
    virtual void refresh();
    virtual CGTmcShmDevCtrlCmdCtrlClient *client();
    virtual void setConfiguration(const CTmcWindowConfiguration &configuration);
    virtual void createTask(int refresh) __asm__("FUN_080df7a8");

private:
    int createWindowHandler(const CHBString &name, int id, int size) __asm__("FUN_080df2a4");

    CPTmcConfig *m_config;
    unsigned short m_country;
    int m_state;
    int m_windowCount;
    CTmcWindows m_windows;
    CGTmcShmDevCtrlCmdCtrlClient *m_client;
    CTmcWindowConfiguration m_configuration;
};

#endif

#ifndef CGTMCSHMDEVCTRLCMDCTRL_H
#define CGTMCSHMDEVCTRLCMDCTRL_H

#pragma interface

#include "CGTmcShmDevCtrl.h"

class CTmcCountry {
public:
    const unsigned short &code() const { return m_code; }

    unsigned short m_code;
    CHBString m_name;
};

class CTmcClientEntry {
public:
    CTmcClientEntry(const CHBString &name, int hierarchy);
    ~CTmcClientEntry();
    CHBString name() const __asm__("FUN_080e2040");
    int hierarchy() const __asm__("FUN_080e2064");

private:
    CHBString m_name;
    int m_hierarchy;
};

class CTmcClientEntries {
public:
    CTmcClientEntries();
    ~CTmcClientEntries();
    int count() const { return m_count; }
    CTmcClientEntry &operator[](int index) __asm__("FUN_080e258c");
    void append(const CTmcClientEntry &entry) __asm__("FUN_080e2ad0");

private:
    int m_count;
    int m_data[4];
};

class CSGTmcCmdCtrlStub {
public:
    CSGTmcCmdCtrlStub();
    virtual ~CSGTmcCmdCtrlStub();
    virtual void dispatch();
    virtual void getInterfaceVersion();
    virtual void setState(int state);
    virtual void setCurrentCountry(const CTmcCountry &country) __asm__("FUN_080f2518");
    virtual void setMessageDirectory(int directory);
    virtual void setAvailableLocationTables(const CTmcLocationTables &tables) __asm__("FUN_080f25b0");
    virtual void v32();
    virtual void v36();
    virtual void v40();
    virtual void setMessageCount(int count);
    virtual void setReception(int reception);
    virtual void v52();
    virtual void v56();
    virtual void requestSetTmcSourceTable(const CTmcSourceTable &table);
    virtual void requestRegisterClientListener(const CHBString &name, const int &hierarchy);
    virtual void responseSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080f1fd4");
    virtual void onClientAttached();
    virtual void onClientDetached();

private:
    int m_4[49];
};

class CGTmcShmDevCtrlCmdCtrl : public CSGTmcCmdCtrlStub {
public:
    static void *operator new(unsigned size) throw();
    CGTmcShmDevCtrlCmdCtrl(CGTmcShmDevCtrlCmdCtrlClient *client, CGTmcCentralBuilder *builder);
    virtual ~CGTmcShmDevCtrlCmdCtrl();
    virtual void setCurrentCountry(const CTmcCountry &country) __asm__("FUN_080e2264");
    virtual void setAvailableLocationTables(const CTmcLocationTables &tables) __asm__("FUN_080e2688");
    virtual void requestSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080e27f8");
    virtual void requestRegisterClientListener(const CHBString &name, const int &hierarchy) __asm__("FUN_080e2aec");
    virtual void responseSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080e2740");
    void setTask(CTmcTask *task) __asm__("FUN_080e25c4");

private:
    CGTmcShmDevCtrlCmdCtrlClient *m_client;
    CTmcTask *m_task;
    CTmcClientEntries m_clients;
    CGTmcDataHandler *m_dataHandler;
};

#endif

#ifndef IMPORTEXPORTAH_H
#define IMPORTEXPORTAH_H

#pragma interface
#include "CHBFileStream.h"
#include "CHBTrace.h"
#include "CSGNavRouteMemoryProxy.h"
#include "CSPHNavPresCtrl.h"

class CNavDestinationList {
public:
    CNavDestinationList();
    ~CNavDestinationList();
    CNavDestinationList &operator=(const CNavDestinationList &other) __asm__("FUN_0816fe3c");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0814ef20");
    CHBOutputStream &write(CHBOutputStream &stream) const __asm__("FUN_0814f014");

private:
    int m_data[29];
};

class CNavRouteDataList : public CNavRouteList {
public:
    CNavRouteDataList();
    ~CNavRouteDataList();
    void operator=(const CNavRouteDataList &other) __asm__("FUN_0817dc8c");
    void read(CHBInputStream &stream) __asm__("FUN_0817e634");
    int write(CHBOutputStream &stream) const __asm__("FUN_0817e060");

private:
    int m_data[65];
};

class CImportExportFSM {
public:
    char m_pad0[136];
    CNavDestinationList m_lastDestinations;
    CNavRouteDataList m_memoryTours;
    CNavRouteDataList m_persistentRoute;
};

class CSPHNavImportExportCtrl {
public:
    CSGNavRouteMemoryListener *routeMemoryListener() { return (CSGNavRouteMemoryListener *)m_routeMemoryListener; }

    char m_pad0[16];
    char m_routeMemoryListener[16];
    char m_pad32[8];
    CSGNavRouteMemoryProxy *m_routeMemoryProxy;
};

class ImportExportAh {
public:
    virtual ~ImportExportAh();
    virtual void setStatus(const int &status);
    void setPersistentRoute(const CNavRouteDataList &routes, const int &status) __asm__("FUN_0859c858");
    void saveToFile(const CHBString &fileName, const CNavDestinationList &lastDestinations, const CNavRouteDataList &memoryTours,
                    const CNavRouteDataList &persistentRoute) __asm__("FUN_0859c92c");
    void readFromFile(const CHBString &fileName) __asm__("FUN_0859ca88");

private:
    int m_4;
    CSPHNavImportExportCtrl *m_listener;
    CSPHNavPresCtrl *m_ctrl;
    CImportExportFSM *m_fsm;
};

#endif

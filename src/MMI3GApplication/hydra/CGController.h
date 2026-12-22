#ifndef CGCONTROLLER_H
#define CGCONTROLLER_H

#pragma interface

#include "CGHydraInterface.h"
#include "CGHydraServer.h"
#include "CGFileResource.h"

class CGController {
public:
    CGController(CGHydraServer *server);
    virtual ~CGController();
    virtual void destroy();
    virtual void printVersionInformation(int type);
    virtual bool openDirect(const CHBString &fileName);
    virtual bool open(CGFileResource *resource);
    virtual bool close(CGFileResource *resource);
    virtual void releaseMemory();
    virtual void checkBusy();
    virtual void slot9();
    virtual void requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area);
    virtual void requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container);
    virtual void requestGetMultipleContainers(int token, int client, unsigned layer,
                                              CHBList<unsigned long long> containers);
    virtual void requestFreeContainer(const SGSingleContainer &container);
    virtual bool requestSetPreferredScale(unsigned scale);
    virtual bool requestSetPositionUpdateFrequency(unsigned interval);
    virtual void getLayers(unsigned type, CHBList<CGLayerInfo> &layers);
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();

    CGHydraServer *m_server;
    int m_changed;
};

#endif

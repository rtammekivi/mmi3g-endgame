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
    virtual void getElementIds(const CHBList<SGElementHandle> &handles, CHBList<int> &ids);
    virtual void getElementHandles(unsigned layer, CHBList<SGElementHandle> &handles);
    virtual void requestGetExtendedElementInformation(const int &token, const unsigned &layer,
                                                      const unsigned long long &container, const int &elementIndex,
                                                      const CHBList<unsigned short> &types);
    virtual bool getMatchedPositionOnRoute(int token, unsigned layer, const SGMatchedPosition &position);

    CGHydraServer *m_server;
    int m_changed;
};

#endif

#ifndef CGNAVDEVCONFIGURATION_H
#define CGNAVDEVCONFIGURATION_H

#pragma interface

#include "CGNavDevCtrl.h"

class CGNavDevConfiguration {
public:
    virtual ~CGNavDevConfiguration();
    virtual CHBString name() const;
    virtual CGNavDevAFA *createAudio(CGNavDevCtrl *controller);
    virtual CGNavDevETC *createControl(CGNavDevCtrl *controller);
    virtual CGNavDevLI *createLocationInput(CGNavDevCtrl *controller);
    virtual CGNavDevOnOff *createOnOff(CGNavDevCtrl *controller);
    virtual CGNavDevRGSM *createRouteGuidance(CGNavDevCtrl *controller);
    virtual CGNavDevSO *createSpeechOutput(CGNavDevCtrl *controller);
    virtual CGNavDevCommandQueue *createCommandQueue(CGNavDevCtrl *controller, const char *name);
    virtual CGNavDevZip *createZipCodeExpander(CGNavDevCtrl *controller);
    virtual CGNavDevRT *createRouteTree(CGNavDevCtrl *controller);
    virtual CGNavDevDISK *createDisk(CGNavDevCtrl *controller);
    virtual CGNavDevSDS *createSpeech(CGNavDevCtrl *controller);
    virtual CGNavDevLANG *createLanguage(CGNavDevCtrl *controller);
    virtual CGNavDevPrepareRoute *createPrepareRoute(CGNavDevCtrl *controller);
    virtual CGNavDevLastDescriptor *createLastDescriptor(CGNavDevCtrl *controller);
    virtual CGNavDevRRD *createRoadDistance(CGNavDevCtrl *controller);
    virtual CGNavDevIntersection *createIntersection(CGNavDevCtrl *controller);
    virtual CGNavDevWP *createWaypoints(CGNavDevCtrl *controller);
    virtual int deviceOptions() const;
    virtual int brokerOptions() const;
};

#endif

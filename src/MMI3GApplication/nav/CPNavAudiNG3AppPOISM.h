#ifndef CPNAVAUDING3APPPOISM_H
#define CPNAVAUDING3APPPOISM_H

#pragma interface
#include "CGNavAppPOISM.h"

class CPNavAudiNG3AppPOISM : public CGNavAppPOISM {
public:
    CPNavAudiNG3AppPOISM(CGNavAppImpl *ctrl, int narrowList, int enableValueCount, int handleNameRotation, int a,
                         int b, const CHBString &wildcard, int pageSize);
    virtual ~CPNavAudiNG3AppPOISM();
    virtual int isSpellable() __asm__("FUN_0856f664");
};

#endif

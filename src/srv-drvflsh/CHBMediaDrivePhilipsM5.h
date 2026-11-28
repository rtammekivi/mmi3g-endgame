#ifndef CHBMEDIADRIVEPHILIPSM5_H
#define CHBMEDIADRIVEPHILIPSM5_H

#include "CHBMediaDriveSpecificImpl.h"

class CHBMediaDrivePhilipsM5 : public CHBMediaDriveSpecificImpl
{
public:
    CHBMediaDrivePhilipsM5(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDrivePhilipsM5();

private:
    unsigned short mModes[4];
};

#endif

#ifndef CHBMEDIADRIVEPANAYGFD13290_H
#define CHBMEDIADRIVEPANAYGFD13290_H

#include "CHBMediaDriveSpecificImpl.h"

class CHBMediaDrivePanaYGFD13290 : public CHBMediaDriveSpecificImpl
{
public:
    CHBMediaDrivePanaYGFD13290(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDrivePanaYGFD13290();
};

#endif

#ifndef CHBMEDIADRIVEPANAYGFD63790_H
#define CHBMEDIADRIVEPANAYGFD63790_H

#include "CHBMediaDriveSpecificImpl.h"

class CHBMediaDrivePanaYGFD63790 : public CHBMediaDriveSpecificImpl
{
public:
    CHBMediaDrivePanaYGFD63790(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDrivePanaYGFD63790();
};

#endif

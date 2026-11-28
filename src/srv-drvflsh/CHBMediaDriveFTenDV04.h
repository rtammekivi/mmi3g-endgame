#ifndef CHBMEDIADRIVEFTENDV04_H
#define CHBMEDIADRIVEFTENDV04_H

#include "CHBMediaDriveFTenDVBase.h"

class CHBMediaDriveFTenDV04 : public CHBMediaDriveFTenDVBase
{
public:
    CHBMediaDriveFTenDV04(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDriveFTenDV04();

    virtual int getDriveTemperature(short &temperature);
    virtual bool isUpdatePossible(unsigned int &bufferSize) const;
};

#endif

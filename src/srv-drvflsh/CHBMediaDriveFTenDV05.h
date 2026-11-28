#ifndef CHBMEDIADRIVEFTENDV05_H
#define CHBMEDIADRIVEFTENDV05_H

#include "CHBMediaDriveFTenDVBase.h"

class CHBMediaDriveFTenDV05 : public CHBMediaDriveFTenDVBase
{
public:
    CHBMediaDriveFTenDV05(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDriveFTenDV05();

    virtual int getDriveTemperature(short &temperature);
    virtual bool isUpdatePossible(unsigned int &bufferSize) const;
};

#endif

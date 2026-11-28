#ifndef CHBMEDIADRIVEFTENDV05B3_H
#define CHBMEDIADRIVEFTENDV05B3_H

#include "CHBMediaDriveFTenDVBase.h"

class CHBMediaDriveFTenDV05B3 : public CHBMediaDriveFTenDVBase
{
public:
    CHBMediaDriveFTenDV05B3(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDriveFTenDV05B3();

    virtual int getDriveTemperature(short &temperature);
    virtual bool isUpdatePossible(unsigned int &bufferSize) const;
};

#endif

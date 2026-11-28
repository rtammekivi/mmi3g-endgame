#ifndef CHBMEDIADRIVEFTENDV05B3F_H
#define CHBMEDIADRIVEFTENDV05B3F_H

#include "CHBMediaDriveFTenDVBase.h"

class CHBMediaDriveFTenDV05B3F : public CHBMediaDriveFTenDVBase
{
public:
    CHBMediaDriveFTenDV05B3F(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDriveFTenDV05B3F();

    virtual int getDriveTemperature(short &temperature);
    virtual bool isUpdatePossible(unsigned int &bufferSize) const;
};

#endif

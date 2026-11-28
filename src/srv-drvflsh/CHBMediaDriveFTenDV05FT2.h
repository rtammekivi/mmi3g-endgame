#ifndef CHBMEDIADRIVEFTENDV05FT2_H
#define CHBMEDIADRIVEFTENDV05FT2_H

#include "CHBMediaDriveFTenDVBase.h"

class CHBMediaDriveFTenDV05FT2 : public CHBMediaDriveFTenDVBase
{
public:
    CHBMediaDriveFTenDV05FT2(const CHBMediaDriveAtapiDevice &atapiDevice);
    virtual ~CHBMediaDriveFTenDV05FT2();

    virtual int getDriveTemperature(short &temperature);
    virtual bool isUpdatePossible(unsigned int &bufferSize) const;
};

#endif

#include "CHBMediaDriveFTenDV05FT2.h"
#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveIdStrings.h"
#include "CHBMediaDriveSenseData.h"

static CHBMediaDriveIdStrings sDriveIdStrings[] = {
    CHBMediaDriveIdStrings(CHBMediaDriveString("FJ-TEN"), CHBMediaDriveString("DVD-ROM DV-05FT2"))};

CHBMediaDriveFTenDV05FT2::CHBMediaDriveFTenDV05FT2(const CHBMediaDriveAtapiDevice &atapiDevice)
    : CHBMediaDriveFTenDVBase(atapiDevice, sDriveIdStrings, 1)
{
}

CHBMediaDriveFTenDV05FT2::~CHBMediaDriveFTenDV05FT2()
{
}

int CHBMediaDriveFTenDV05FT2::getDriveTemperature(short &temperature)
{
    int ret;
    CHBMediaDriveSenseData senseData(20);
    if (mAtapiDevice.getSenseData(senseData) == 0) {
        ret = 1;
        temperature = senseData.getAdditionalData()[0] * 10;
    } else {
        ret = -4;
        temperature = 0;
    }
    return ret;
}

bool CHBMediaDriveFTenDV05FT2::isUpdatePossible(unsigned int &bufferSize) const
{
    bufferSize = 0x40000;
    return true;
}

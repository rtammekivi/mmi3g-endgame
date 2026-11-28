#include <stdlib.h>
#include <string.h>
#include "CHBMediaDriveFTenDV04.h"
#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveIdStrings.h"
#include "CHBMediaDriveInquiryInfo.h"
#include "CHBMediaDriveSenseData.h"
#include "CHBMediaDriveVerboseOutput.h"

static const short sTemperatures[256] = {
    6500, 1150, 1130, 1120, 1100, 1080, 1070, 1060, 1040, 1030, 1020, 1010,
    990, 980, 970, 960, 950, 940, 930, 920, 910, 900, 890, 880,
    880, 870, 860, 850, 850, 840, 830, 820, 820, 810, 800, 880,
    790, 780, 780, 770, 770, 760, 750, 750, 740, 740, 730, 720,
    720, 710, 710, 700, 700, 690, 690, 680, 680, 670, 670, 660,
    660, 650, 650, 640, 640, 640, 630, 630, 620, 620, 610, 610,
    610, 600, 600, 590, 590, 590, 580, 580, 580, 570, 570, 560,
    560, 560, 550, 550, 550, 540, 540, 530, 530, 530, 520, 520,
    520, 510, 510, 500, 500, 500, 490, 490, 490, 480, 480, 480,
    470, 470, 460, 460, 460, 450, 450, 450, 440, 440, 440, 430,
    430, 430, 420, 420, 420, 410, 410, 410, 400, 400, 400, 390,
    390, 390, 380, 380, 380, 380, 370, 370, 370, 360, 360, 360,
    350, 350, 350, 340, 340, 340, 330, 330, 330, 330, 320, 320,
    320, 310, 310, 310, 300, 300, 300, 290, 290, 290, 280, 280,
    280, 270, 270, 270, 260, 260, 260, 250, 250, 250, 240, 240,
    230, 230, 230, 220, 220, 220, 210, 210, 210, 200, 200, 200,
    190, 190, 180, 180, 180, 170, 170, 160, 160, 160, 150, 150,
    140, 140, 140, 130, 130, 120, 120, 110, 110, 100, 100, 90,
    90, 90, 80, 80, 70, 70, 60, 50, 50, 40, 40, 30,
    30, 20, 20, 10, 0, -10, -10, -20, -30, -30, -40, -50,
    -60, -60, -70, -80, -90, -100, -110, -120, -130, -140, -150, -160,
    -160, -170, -180, -190
};

static CHBMediaDriveIdStrings sDriveIdStrings[] = {
    CHBMediaDriveIdStrings(CHBMediaDriveString("FJ-TEN"), CHBMediaDriveString("DVD-ROM DV-04")),
    CHBMediaDriveIdStrings(CHBMediaDriveString("FJ-TEN"), CHBMediaDriveString("DVD-ROM DV-04FT1")),
    CHBMediaDriveIdStrings(CHBMediaDriveString("FJ-TEN"), CHBMediaDriveString("DVD-ROM DV-04FT2"))};

CHBMediaDriveFTenDV04::CHBMediaDriveFTenDV04(const CHBMediaDriveAtapiDevice &atapiDevice)
    : CHBMediaDriveFTenDVBase(atapiDevice, sDriveIdStrings, 3)
{
}

CHBMediaDriveFTenDV04::~CHBMediaDriveFTenDV04()
{
}

int CHBMediaDriveFTenDV04::getDriveTemperature(short &temperature)
{
    int ret;
    CHBMediaDriveSenseData senseData(20);
    if (mAtapiDevice.getSenseData(senseData) == 0) {
        unsigned char value = senseData.getAdditionalData()[0];
        ret = 1;
        if (value == 0)
            ret = -3;
        temperature = sTemperatures[value];
    } else {
        ret = -4;
        temperature = 0;
    }
    return ret;
}

bool CHBMediaDriveFTenDV04::isUpdatePossible(unsigned int &bufferSize) const
{
    bool ret = false;
    CHBMediaDriveInquiryInfo inquiryInfo;
    int error = mAtapiDevice.getInquiryInfo(inquiryInfo);
    if (error == 0) {
        char version[5];
        memcpy(version, inquiryInfo.getRevisionLevel().c_str(), sizeof(version));
        HBVERBOSE("Current version of single drive: %s", version);
        if (atoi(version) > 1120 || version[3] > 'A') {
            ret = true;
            bufferSize = 0x30000;
        }
    } else {
        HBVERBOSE("::isUpdatePossible: getInquiryInfo failed with error %d", error);
    }
    return ret;
}

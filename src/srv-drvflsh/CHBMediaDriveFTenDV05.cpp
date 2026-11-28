#include "CHBMediaDriveFTenDV05.h"
#include "CHBMediaDriveAtapiDevice.h"
#include "CHBMediaDriveIdStrings.h"
#include "CHBMediaDriveSenseData.h"

static const short sTemperatures[256] = {
    1280, 1270, 1240, 1220, 1200, 1180, 1160, 1150, 1130, 1110, 1100, 1080,
    1070, 1060, 1050, 1040, 1020, 1010, 1000, 990, 980, 970, 950, 940,
    930, 920, 910, 900, 890, 880, 880, 870, 860, 850, 840, 830,
    820, 810, 810, 800, 790, 790, 780, 770, 770, 760, 750, 750,
    740, 740, 730, 730, 720, 720, 710, 710, 700, 700, 690, 680,
    680, 670, 670, 670, 660, 660, 650, 650, 640, 640, 630, 630,
    630, 620, 620, 610, 610, 600, 600, 590, 590, 590, 580, 580,
    570, 570, 570, 560, 560, 550, 550, 550, 540, 540, 540, 530,
    530, 520, 520, 520, 510, 510, 510, 500, 500, 500, 490, 490,
    480, 480, 480, 470, 470, 470, 460, 460, 460, 450, 450, 450,
    440, 440, 440, 430, 430, 430, 420, 420, 420, 410, 410, 410,
    400, 400, 400, 390, 390, 390, 380, 380, 380, 380, 370, 370,
    370, 360, 360, 360, 350, 350, 350, 340, 340, 340, 330, 330,
    330, 320, 320, 320, 310, 310, 310, 300, 300, 300, 290, 290,
    290, 280, 280, 280, 270, 270, 270, 260, 260, 260, 250, 250,
    250, 240, 240, 240, 230, 230, 230, 220, 220, 220, 210, 210,
    200, 200, 200, 190, 190, 190, 180, 180, 180, 170, 170, 160,
    160, 160, 150, 150, 140, 140, 140, 130, 130, 120, 120, 110,
    110, 110, 100, 100, 90, 90, 80, 80, 70, 70, 60, 60,
    50, 50, 50, 40, 30, 30, 20, 10, 10, 0, 0, -10,
    -20, -20, -30, -40, -40, -50, -60, -70, -70, -80, -90, -100,
    -110, -120, -130, -140
};

static CHBMediaDriveIdStrings sDriveIdStrings[] = {
    CHBMediaDriveIdStrings(CHBMediaDriveString("FJ-TEN"), CHBMediaDriveString("DVD-ROM DV-05"))};

CHBMediaDriveFTenDV05::CHBMediaDriveFTenDV05(const CHBMediaDriveAtapiDevice &atapiDevice)
    : CHBMediaDriveFTenDVBase(atapiDevice, sDriveIdStrings, 1)
{
}

CHBMediaDriveFTenDV05::~CHBMediaDriveFTenDV05()
{
}

int CHBMediaDriveFTenDV05::getDriveTemperature(short &temperature)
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

bool CHBMediaDriveFTenDV05::isUpdatePossible(unsigned int &bufferSize) const
{
    bufferSize = 0x40000;
    return true;
}

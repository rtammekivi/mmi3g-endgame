#include <stdlib.h>
#include <string.h>
#include "CHBMediaDrivePassThrough.h"

void CHBMediaDrivePassThrough::setCommand(unsigned char command)
{
    mpPassThru->cam_cdb[0] = command;
}

CHBMediaDrivePassThrough::~CHBMediaDrivePassThrough()
{
    free(mpPassThru);
    mpPassThru = 0;
}

CHBMediaDrivePassThrough::CHBMediaDrivePassThrough()
    : mSenseSize(0), mDataSize(0), mSize(sizeof(CAM_PASS_THRU))
{
    mpPassThru = (CAM_PASS_THRU *)malloc(mSize);
    initPassThroughStructure();
}

CHBMediaDrivePassThrough::CHBMediaDrivePassThrough(unsigned int senseSize)
    : mSenseSize(senseSize), mDataSize(0), mSize(senseSize + sizeof(CAM_PASS_THRU))
{
    mpPassThru = (CAM_PASS_THRU *)malloc(mSize);
    initPassThroughStructure();
}

CHBMediaDrivePassThrough::CHBMediaDrivePassThrough(unsigned int senseSize, unsigned int dataSize)
    : mSenseSize(senseSize), mDataSize(dataSize), mSize(senseSize + dataSize + sizeof(CAM_PASS_THRU))
{
    mpPassThru = (CAM_PASS_THRU *)malloc(mSize);
    initPassThroughStructure();
}

void CHBMediaDrivePassThrough::initPassThroughStructure()
{
    memset(mpPassThru, 0, mSize);
    CAM_PASS_THRU *passThru = mpPassThru;
    passThru->cam_flags = CAM_DIR_NONE;
    if (mSenseSize != 0) {
        passThru->cam_sense_ptr = sizeof(CAM_PASS_THRU);
        passThru->cam_sense_len = mSenseSize;
    }
    if (mDataSize != 0) {
        passThru->cam_data_ptr = mSenseSize + sizeof(CAM_PASS_THRU);
        passThru->cam_dxfer_len = mDataSize;
    }
    passThru->cam_timeout = 0;
    passThru->cam_cdb_len = 12;
}

void CHBMediaDrivePassThrough::setDirection(EHBPassThroughDirection direction)
{
    mpPassThru->cam_flags &= ~CAM_DIR_NONE;
    mpPassThru->cam_flags |= direction;
}

void CHBMediaDrivePassThrough::enableAutoSense(bool enable)
{
    if (enable == true)
        mpPassThru->cam_flags &= ~CAM_DIS_AUTOSENSE;
    else
        mpPassThru->cam_flags |= CAM_DIS_AUTOSENSE;
}

void CHBMediaDrivePassThrough::setCdbValue(unsigned char index, unsigned char value)
{
    if (index < 12)
        mpPassThru->cam_cdb[index] = value;
}

unsigned char CHBMediaDrivePassThrough::getCdbValue(unsigned char index) const
{
    unsigned char value = 0;
    if (index < 12)
        value = mpPassThru->cam_cdb[index];
    return value;
}

void byteToBinary(unsigned char value, char *buffer, unsigned int size)
{
    if (buffer != 0 && size != 0) {
        unsigned int count = 8;
        if (size < 8)
            count = size;
        for (unsigned int i = 0; count > i; i++)
            buffer[i] = ((0x80 >> i) & value) ? '1' : '0';
    }
}

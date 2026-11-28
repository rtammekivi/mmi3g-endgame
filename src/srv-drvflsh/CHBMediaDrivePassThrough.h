#ifndef CHBMEDIADRIVEPASSTHROUGH_H
#define CHBMEDIADRIVEPASSTHROUGH_H

#include <sys/cpt.h>

class CHBMediaDrivePassThrough
{
public:
    enum EHBPassThroughDirection
    {
        eDirIn = CAM_DIR_IN,
        eDirOut = CAM_DIR_OUT,
        eDirNone = CAM_DIR_NONE
    };

    CHBMediaDrivePassThrough(unsigned int senseSize, unsigned int dataSize);
    CHBMediaDrivePassThrough(unsigned int senseSize);
    CHBMediaDrivePassThrough();
    virtual ~CHBMediaDrivePassThrough();

    void setCommand(unsigned char command);
    void setDirection(EHBPassThroughDirection direction);
    void enableAutoSense(bool enable);
    void setCdbValue(unsigned char index, unsigned char value);
    unsigned char getCdbValue(unsigned char index) const;

private:
    void initPassThroughStructure();

    unsigned int mSenseSize;
    unsigned int mDataSize;
    unsigned int mSize;
    CAM_PASS_THRU *mpPassThru;
};

void byteToBinary(unsigned char value, char *buffer, unsigned int size);

#endif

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

    unsigned int getSenseSize() const { return mSenseSize; }
    unsigned char *getSenseData() const
    {
        return mSenseSize != 0 ? (unsigned char *)mpPassThru + sizeof(CAM_PASS_THRU) : 0;
    }
    unsigned int getDataSize() const { return mDataSize; }
    unsigned int getSize() const { return mSize; }
    CAM_PASS_THRU *getPassThru() const { return mpPassThru; }
    unsigned char *getData() const
    {
        return mDataSize != 0 ? (unsigned char *)mpPassThru + mSenseSize + sizeof(CAM_PASS_THRU) : 0;
    }

private:
    void initPassThroughStructure();

    unsigned int mSenseSize;
    unsigned int mDataSize;
    unsigned int mSize;
    CAM_PASS_THRU *mpPassThru;
};

void byteToBinary(unsigned char value, char *buffer, unsigned int size);

#endif

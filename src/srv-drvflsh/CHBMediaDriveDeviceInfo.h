#ifndef CHBMEDIADRIVEDEVICEINFO_H
#define CHBMEDIADRIVEDEVICEINFO_H

#include <string.h>

class CHBMediaDriveDeviceInfo
{
public:
    CHBMediaDriveDeviceInfo();
    virtual ~CHBMediaDriveDeviceInfo();

    void clear() { memset(mData, 0, sizeof(mData)); }
    unsigned char *getData() { return mData; }
    unsigned int getSize() const { return sizeof(mData); }

private:
    unsigned char mData[0x60];
};

#endif

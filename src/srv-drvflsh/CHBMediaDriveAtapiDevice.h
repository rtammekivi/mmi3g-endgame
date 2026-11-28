#ifndef CHBMEDIADRIVEATAPIDEVICE_H
#define CHBMEDIADRIVEATAPIDEVICE_H

class CHBMediaDriveInquiryInfo;
class CHBMediaDriveSenseData;

class CHBMediaDriveAtapiDevice
{
public:
    int getInquiryInfo(CHBMediaDriveInquiryInfo &inquiryInfo) const;
    int getSenseData(CHBMediaDriveSenseData &senseData) const;
};

#endif

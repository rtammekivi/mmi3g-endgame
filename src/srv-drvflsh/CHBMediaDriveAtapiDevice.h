#ifndef CHBMEDIADRIVEATAPIDEVICE_H
#define CHBMEDIADRIVEATAPIDEVICE_H

class CHBMediaDriveInquiryInfo;
class CHBMediaDrivePassThrough;
class CHBMediaDriveSenseData;
class CHBMediaDriveString;

class CHBMediaDriveAtapiDevice
{
public:
    int sendMediaPassThrough(CHBMediaDrivePassThrough &passThrough) const;
    int sendMediaUpdDrv(const CHBMediaDriveString &fileName) const;
    int getInquiryInfo(CHBMediaDriveInquiryInfo &inquiryInfo) const;
    int getSenseData(CHBMediaDriveSenseData &senseData) const;
    int testUnitReady(CHBMediaDriveSenseData &senseData) const;
};

#endif

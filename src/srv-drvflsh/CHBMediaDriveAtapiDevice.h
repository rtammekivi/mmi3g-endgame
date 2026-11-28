#ifndef CHBMEDIADRIVEATAPIDEVICE_H
#define CHBMEDIADRIVEATAPIDEVICE_H

class CHBMediaDriveSenseData;

class CHBMediaDriveAtapiDevice
{
public:
    int getSenseData(CHBMediaDriveSenseData &senseData) const;
};

#endif

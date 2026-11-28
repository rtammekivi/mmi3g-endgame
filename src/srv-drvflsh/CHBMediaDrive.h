#ifndef CHBMEDIADRIVE_H
#define CHBMEDIADRIVE_H

#include "CHBMediaDriveSpecificImplBase.h"

class CHBMediaDrive
{
public:
    int getLoaderState();
    CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult getDriveUpdateState() const;
    int getUpdResultCategory(CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult result) const;
    int getDriveUpdateProgress() const;
};

#endif

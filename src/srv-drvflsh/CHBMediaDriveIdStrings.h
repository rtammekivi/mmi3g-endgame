#ifndef CHBMEDIADRIVEIDSTRINGS_H
#define CHBMEDIADRIVEIDSTRINGS_H

#include "CHBMediaDriveString.h"

class CHBMediaDriveIdStrings
{
public:
    CHBMediaDriveIdStrings(const CHBMediaDriveString &vendorId, const CHBMediaDriveString &deviceId);
    CHBMediaDriveIdStrings(const CHBMediaDriveIdStrings &other);
    ~CHBMediaDriveIdStrings();

    bool checkDeviceId(const CHBMediaDriveString &vendorId, const CHBMediaDriveString &deviceId) const;

private:
    CHBMediaDriveString mVendorId;
    CHBMediaDriveString mDeviceId;
};

#endif

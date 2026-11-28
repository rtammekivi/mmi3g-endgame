#include "CHBMediaDriveIdStrings.h"
#include "CHBMediaDriveVerboseOutput.h"

CHBMediaDriveIdStrings::CHBMediaDriveIdStrings(const CHBMediaDriveString &vendorId, const CHBMediaDriveString &deviceId)
    : mVendorId(vendorId), mDeviceId(deviceId)
{
}

CHBMediaDriveIdStrings::CHBMediaDriveIdStrings(const CHBMediaDriveIdStrings &other)
    : mVendorId(other.mVendorId), mDeviceId(other.mDeviceId)
{
}

CHBMediaDriveIdStrings::~CHBMediaDriveIdStrings()
{
}

bool CHBMediaDriveIdStrings::checkDeviceId(const CHBMediaDriveString &vendorId, const CHBMediaDriveString &deviceId) const
{
    HBVERBOSE("vendorID  [%s]==[%s]==%x, device: [%s]==[%s]==%x", vendorId.getBuffer(), mVendorId.getBuffer(),
              vendorId == mVendorId, deviceId.getBuffer(), mDeviceId.getBuffer(), deviceId == mDeviceId);
    return vendorId == mVendorId && deviceId == mDeviceId;
}

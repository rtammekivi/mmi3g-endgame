#include "CHBMediaDrive.h"
#include "CHBMediaDriveVerboseOutput.h"

CHBMediaDrive::CHBMediaDrive(const CHBMediaDriveString &deviceName, const CHBMediaDriveString &updateDeviceName)
    : mpImpl(0),
      mAtapiDevice(deviceName),
      mUpdateDevice(updateDeviceName),
      mInitCount(0)
{
}

CHBMediaDrive::~CHBMediaDrive()
{
    mpImpl = 0;
}

bool CHBMediaDrive::identifyConnectedDrive()
{
    bool identified = (mpImpl != 0);
    if (!identified) {
        CHBMediaDriveInquiryInfo inquiryInfo;
        if (mAtapiDevice.getInquiryInfo(inquiryInfo) == 0) {
            HBVERBOSE("Drive: VendorID='%s', ProductID='%s', Revision='%s'", inquiryInfo.getVendorId().c_str(),
                      inquiryInfo.getProductId().c_str(), inquiryInfo.getRevisionLevel().c_str());
            mInquiryInfo = inquiryInfo;
            identified = true;
        }
    }
    return identified;
}

void CHBMediaDrive::initDrive()
{
    mInitCount++;
    if (mpImpl != 0)
        mpImpl->initDrive();
}

int CHBMediaDrive::setDriveSpeed(const CHBMediaDriveSpecificImplBase::EHBDriveSpeeds &speed)
{
    int result = -5;
    if (mpImpl != 0)
        result = mpImpl->setDriveSpeed(speed);
    return result;
}

int CHBMediaDrive::getDriveTemperatureStatus()
{
    int result = -1;
    if (mpImpl != 0)
        result = mpImpl->getDriveTemperatureStatus();
    return result;
}

int CHBMediaDrive::getDriveTemperture(short &temperature)
{
    int result = -1;
    if (mpImpl != 0)
        result = mpImpl->getDriveTemperature(temperature);
    return result;
}

int CHBMediaDrive::getLoaderState()
{
    int result = 16;
    if (mpImpl != 0)
        result = mpImpl->getLoaderState();
    return result;
}

int CHBMediaDrive::getCurrentSlot(unsigned char &slot)
{
    int result = -1;
    if (mpImpl != 0)
        result = mpImpl->getCurrentSlot(slot);
    return result;
}

int CHBMediaDrive::setActiveSlot(unsigned char slot, CHBMediaDriveSpecificImplBase::EHBSetActiveSlotCommand command)
{
    int result = -1;
    if (mpImpl != 0)
        result = mpImpl->setActiveSlot(slot, command);
    return result;
}

int CHBMediaDrive::isDriveCompletelyEmpty(unsigned int &discCount)
{
    discCount = 0;
    int result = -1;
    if (mpImpl != 0)
        result = mpImpl->isDriveCompletelyEmpty(discCount);
    return result;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult CHBMediaDrive::getDriveUpdateState() const
{
    CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult result = CHBMediaDriveSpecificImplBase::eUpdateError5;
    if (mpImpl != 0)
        result = mpImpl->getUpdateResult();
    return result;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult
CHBMediaDrive::updateDriveFirmware(const CHBMediaDriveString &fileName, unsigned int fileCRC,
                                   CHBMediaDriveCRC::CRCTypes type)
{
    CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult result = CHBMediaDriveSpecificImplBase::eUpdateError5;
    if (mpImpl != 0) {
        if (getDriveUpdateState() == CHBMediaDriveSpecificImplBase::eUpdateRunning)
            result = CHBMediaDriveSpecificImplBase::eUpdateRunning;
        else
            result = mpImpl->updateDriveFirmware(mUpdateDevice, fileName, fileCRC, type);
    }
    return result;
}

int CHBMediaDrive::getUpdResultCategory(CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult result) const
{
    static int category = -40;
    if (mpImpl != 0)
        category = CHBMediaDriveSpecificImplBase::getUpdateResultCategory(result);
    return category;
}

int CHBMediaDrive::getDriveUpdateProgress() const
{
    int progress = -100;
    if (mpImpl != 0)
        progress = mpImpl->getUpdateProgress();
    return progress;
}

bool CHBMediaDrive::checkSlotBitsAtMechanismState(unsigned char &slotBits)
{
    bool result = true;
    if (mpImpl != 0)
        result = mpImpl->checkSlotBitsAtMechanismState(slotBits);
    return result;
}

int CHBMediaDrive::getMediaBCAcode(short &code, unsigned char *data)
{
    int result = 0;
    if (mpImpl != 0)
        result = mpImpl->getMediaBCAcode(code, data);
    return result;
}

int CHBMediaDrive::getMechanicalStatus(unsigned char *status1, unsigned char *status2, unsigned char *status3,
                                       unsigned char *status4)
{
    int result = 0;
    if (mpImpl != 0)
        result = mpImpl->getMechanicalStatus(status1, status2, status3, status4);
    return result;
}

void CHBMediaDrive::executeInitialDriveAction()
{
    if (mpImpl != 0)
        mpImpl->executeInitialDriveAction();
}

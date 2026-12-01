#include <errno.h>
#include <string.h>
#include <unistd.h>
#include "CHBMediaDriveSpecificImpl.h"
#include "CHBMediaDriveFile.h"
#include "CHBMediaDriveIdStrings.h"
#include "CHBMediaDriveVerboseOutput.h"

CHBMediaDriveSpecificImplBase::CHBMediaDriveSpecificImplBase(const EHBDriveFirmwareUpdateResult &result,
                                                             const CHBMediaDriveIdStrings *idStrings,
                                                             unsigned int idStringsCount,
                                                             const CHBMediaDriveAtapiDevice &atapiDevice)
    : mUpdateResult(result), mUpdateProgress(-100), mpIdStrings(idStrings), mIdStringsCount(idStringsCount),
      mAtapiDevice(atapiDevice)
{
}

CHBMediaDriveSpecificImplBase::~CHBMediaDriveSpecificImplBase()
{
    mpIdStrings = 0;
    mIdStringsCount = 0;
}

void CHBMediaDriveSpecificImplBase::driveImplSleep(unsigned int milliseconds) const
{
    while (milliseconds != 0)
        milliseconds = delay(milliseconds);
}

int CHBMediaDriveSpecificImplBase::checkDevice(const CHBMediaDriveString &vendorId,
                                               const CHBMediaDriveString &deviceId) const
{
    int index = -1;
    for (unsigned int i = 0; mIdStringsCount > i; i++) {
        if (mpIdStrings != 0 && mpIdStrings[i].checkDeviceId(vendorId, deviceId) == true) {
            index = i;
            break;
        }
    }
    return index;
}

unsigned int CHBMediaDriveSpecificImplBase::loadFirmwareFile(CHBMediaDriveFile &file, unsigned char *buffer,
                                                             unsigned int bufferSize) const
{
    unsigned int totalBytesRead = 0;
    if (buffer != 0) {
        unsigned int fileSize = file.getSize();
        if (file.seek(0, CHBMediaDriveFile::eBegin) == true) {
            unsigned int reading = (fileSize > bufferSize) ? bufferSize : fileSize;
            HBVERBOSE("File length=%d, firmwareDataBufferSize size=%d, reading=%d", fileSize, bufferSize, reading);
            if (reading != 0) {
                bool ok = true;
                while ((reading > totalBytesRead) & (ok == true)) {
                    unsigned int bytesRead = file.read(reading - totalBytesRead, buffer + totalBytesRead);
                    int error = errno;
                    if (error != 0)
                        HBVERBOSE("Error reading firmware update file! filesize: %d -> %s", fileSize,
                                  strerror(errno));
                    while ((bytesRead == 0) & (error == EINTR)) {
                        bytesRead = file.read(fileSize - totalBytesRead, buffer + totalBytesRead);
                        error = errno;
                        if (error != 0)
                            HBVERBOSE("Error reading firmware update file! filesize: %d -> %s", fileSize,
                                      strerror(errno));
                    }
                    if (bytesRead != 0)
                        totalBytesRead += bytesRead;
                    else
                        ok = false;
                }
            } else {
                HBVERBOSE("Error loading firmware: There is no data to read from the update file! (file size: %d, "
                          "firmwareDataBufferSize: %d))",
                          fileSize, bufferSize);
            }
        } else {
            HBVERBOSE("Error seeking to beginning of firmware update file! filesize: %d -> %s", fileSize,
                      strerror(errno));
        }
    } else {
        HBVERBOSE("Error loading firmware: Received 0 pointer as data buffer!");
    }
    HBVERBOSE("returning totalBytesRead: %d", totalBytesRead);
    return totalBytesRead;
}

bool CHBMediaDriveSpecificImplBase::checkFileCRCAndCalcDriveCRC(const unsigned char *const data,
                                                                const unsigned int size, const unsigned int fileCRC,
                                                                const CHBMediaDriveCRC::CRCTypes type,
                                                                const SHBFirmwareUpdatePage *const pages,
                                                                const unsigned int pageCount) const
{
    CHBMediaDriveCRC crc(type);
    unsigned int pageIndex = 0;
    const unsigned char *pageEnd = 0;
    CHBMediaDriveCRC *pageCRC = 0;
    if (data != 0) {
        const unsigned char *current = data;
        const unsigned char *end = data + size;
        if (pages != 0) {
            pageEnd = current + pages[0].size;
            pageCRC = pages[0].pCRC;
        }
        while (end != current) {
            unsigned int value = *current;
            if (pageCRC != 0)
                pageCRC->calcCRC(value);
            crc.calcCRC(value);
            current++;
            if (pageEnd == current && pages != 0) {
                pageIndex++;
                register int z __asm__ ("r3") = 0;
                pageEnd = (const unsigned char *)z;
                pageCRC = (CHBMediaDriveCRC *)z;
                if (pageCount > pageIndex) {
                    register const SHBFirmwareUpdatePage *p __asm__ ("r0") = &pages[pageIndex];
                    pageEnd = current + p->size;
                    pageCRC = p->pCRC;
                    __asm__ ("" : : "r" (p));
                }
            }
        }
    }
    bool ret = true;
    if (type != 0)
        ret = fileCRC == crc.getCRC();
    return ret;
}

int CHBMediaDriveSpecificImplBase::getUpdateResultCategory(EHBDriveFirmwareUpdateResult result)
{
    static const unsigned int count = sizeof(msUpdateResultCotegories) / sizeof(msUpdateResultCotegories[0]);
    int category = -40;
    bool found = false;
    for (unsigned int i = 0; (i < count) & !found; i++) {
        if (result == msUpdateResultCotegories[i].result) {
            category = msUpdateResultCotegories[i].category;
            found = true;
        }
    }
    return category;
}

CHBMediaDriveSpecificImpl::CHBMediaDriveSpecificImpl(const EHBDriveFirmwareUpdateResult &result,
                                                     const CHBMediaDriveIdStrings *idStrings,
                                                     unsigned int idStringsCount,
                                                     const CHBMediaDriveAtapiDevice &atapiDevice)
    : CHBMediaDriveSpecificImplBase(result, idStrings, idStringsCount, atapiDevice)
{
}

CHBMediaDriveSpecificImpl::~CHBMediaDriveSpecificImpl()
{
}

int CHBMediaDriveSpecificImpl::setDriveSpeed(const EHBDriveSpeeds &speed)
{
    HBVERBOSE("setDriveSpeed - not overloaded");
    return -2;
}

int CHBMediaDriveSpecificImpl::getDriveTemperatureStatus()
{
    HBVERBOSE("getDriveTemperatureStatus - not overloaded");
    return -1;
}

int CHBMediaDriveSpecificImpl::getDriveTemperature(short &temperature)
{
    HBVERBOSE("getDriveTemperature - not overloaded");
    return -2;
}

int CHBMediaDriveSpecificImpl::getLoaderState()
{
    HBVERBOSE("getLoaderState - not overloaded");
    return 16;
}

int CHBMediaDriveSpecificImpl::getCurrentSlot(unsigned char &slot)
{
    HBVERBOSE("getCurrentSlot - not overloaded");
    return -2;
}

int CHBMediaDriveSpecificImpl::setActiveSlot(unsigned char slot, EHBSetActiveSlotCommand command)
{
    HBVERBOSE("setActiveSlot - not overloaded");
    return -2;
}

int CHBMediaDriveSpecificImpl::isDriveCompletelyEmpty(unsigned int &discCount)
{
    discCount = 0;
    return -1;
}

CHBMediaDriveSpecificImplBase::EHBDriveFirmwareUpdateResult
CHBMediaDriveSpecificImpl::updateDriveFirmware(const CHBMediaDriveAtapiDevice &atapiDevice,
                                               const CHBMediaDriveString &fileName, unsigned int fileCRC,
                                               CHBMediaDriveCRC::CRCTypes type)
{
    mUpdateResult = eUpdateNotSupported;
    return eUpdateNotSupported;
}

void CHBMediaDriveSpecificImpl::initDrive()
{
}

bool CHBMediaDriveSpecificImpl::checkSlotBitsAtMechanismState(unsigned char &slotBits)
{
    return true;
}

int CHBMediaDriveSpecificImpl::getMediaBCAcode(short &code, unsigned char *data)
{
    return 0;
}

int CHBMediaDriveSpecificImpl::getMechanicalStatus(unsigned char *status1, unsigned char *status2,
                                                   unsigned char *status3, unsigned char *status4)
{
    return 0;
}

void CHBMediaDriveSpecificImpl::executeInitialDriveAction()
{
}

const CHBMediaDriveSpecificImplBase::SHBUpdateResultCategory
    CHBMediaDriveSpecificImplBase::msUpdateResultCotegories[18] = {
        {eUpdateFinished, 1},       {eUpdateRunning, 0},        {eUpdateFailed, -21},
        {eUpdateNotSupported, -40}, {eUpdateError3, -21},       {eUpdateError4, -30},
        {eUpdateError5, -40},       {eUpdateError6, 1},         {eUpdateError7, -40},
        {eUpdateError8, -30},       {eUpdateError9, -40},       {eUpdateError10, -30},
        {eUpdateError11, -30},      {eUpdateError12, -21},      {eUpdateError13, -20},
        {eUpdateError14, -40},      {eUpdateError15, -40},      {eUpdateError16, -21}};

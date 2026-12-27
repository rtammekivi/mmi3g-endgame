#include <stdio.h>
#include <string.h>

#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CEmergencyImageManager.hpp"
#include "swdl/CEmergencySwdlDevCtrl.hpp"
#include "swdl/CSwdlFile.hpp"
#include "swdl/CSwdlFlash.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_ctor);
TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_dtor);
TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_eraseOrphanedImageHeaders);
TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_checkConsistency);
TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_isNewIfsRootOverwritingOldEmergencyIfs);
TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_isImageRemoved);
TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_isImageMoved);
TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_isImageUpdated);
TRACE_SCOPE_DEF(project_devctrl_swdl_CEmergencyImageManager_getNewIfsRoot);

SMetaInfoImage::SMetaInfoImage()
    : mAddress(0),
      mSize(0)
{
}

bool CEmergencyImageManager::isImageUpdated(SMetaInfoImage const& image) const
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_isImageUpdated);
    CASWDLMetaInfo* pMetaInfo = CEmergencySwdlDevCtrl::getMetaInfo();
    CSwdlString version;
    bool isUpdated = false;
    if (pMetaInfo->getValue(CEmergencySwdlDevCtrl::getDeviceName(), image.mName, CEmergencySwdlDevCtrl::getHwIndex(), 0,
            CEmergencySwdlDevCtrl::getUpdateType(image.mName), "version", version)
        && !version.isEmpty())
    {
        isUpdated = true;
    }
    return isUpdated && (image.mType == SMetaInfoImage::IFS_ROOT || image.mType == SMetaInfoImage::EFS);
}

struct SIfsStartupHeader
{
    UInt32 mSignature;
    UInt32 mReserved[8];
    UInt32 mStoredSize;
    UInt32 mReserved1[54];
};

struct SHbcifsHeader
{
    char mSignature[8];
    UInt32 mReserved;
    UInt32 mSize;
    UInt32 mReserved1[12];
};

struct SImageHeader
{
    char mSignature[8];
    UInt32 mSize;
    UInt32 mReserved[20];
};

UInt32 CEmergencyImageManager::getIfsSize(UInt32 address)
{
    UInt8 buffer[257];
    CSwdlFlash flash;
    if (flash.access(CSwdlFlash::READ, address, sizeof(buffer), buffer) == 0)
    {
        if ((buffer[0] | (buffer[1] << 8) | (buffer[2] << 16) | (buffer[3] << 24)) == 0x00ff7eeb)
        {
            SIfsStartupHeader header;
            memcpy(&header, buffer, sizeof(header));
            return header.mStoredSize;
        }
        if (memcmp(buffer, "hbcifs", strlen("hbcifs")) == 0)
        {
            SHbcifsHeader header;
            memcpy(&header, buffer, sizeof(header));
            return header.mSize + sizeof(header);
        }
        if (memcmp(buffer, "imagefs", strlen("imagefs")) == 0)
        {
            SImageHeader header;
            memcpy(&header, buffer, sizeof(header));
            return header.mSize;
        }
    }
    return 0;
}

Int32 CEmergencyImageManager::getImageType(CSwdlString const& name)
{
    CSwdlString lowerName(name);
    lowerName = lowerName.toLower();
    if (lowerName == "ipl")
    {
        return SMetaInfoImage::IPL;
    }
    if (lowerName == "fpga")
    {
        return SMetaInfoImage::FPGA;
    }
    if (lowerName == "emergencyfpga")
    {
        return SMetaInfoImage::EMERGENCY_FPGA;
    }
    if (lowerName == "ifsneededforapplication")
    {
        return SMetaInfoImage::IFS_ROOT;
    }
    if (lowerName == "emergencyifs")
    {
        return SMetaInfoImage::EMERGENCY_IFS;
    }
    if (lowerName == "efsneededforapplication")
    {
        return SMetaInfoImage::EFS;
    }
    return SMetaInfoImage::UNKNOWN;
}

CEmergencyImageManager::~CEmergencyImageManager()
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_dtor);
}

void CEmergencyImageManager::printImages()
{
    for (Int32 i = 0; i < mOldImages.getSize(); ++i)
    {
        SMetaInfoImage& image = mOldImages[i];
        printf("Old image[%d]: %s %d, 0x%x 0x%x\n", i, image.mName.getBuffer(), image.mType, image.mAddress,
            image.mSize);
    }
    for (Int32 i = 0; i < mNewImages.getSize(); ++i)
    {
        SMetaInfoImage& image = mNewImages[i];
        printf("New image[%d]: %s %d, 0x%x 0x%x\n", i, image.mName.getBuffer(), image.mType, image.mAddress,
            image.mSize);
    }
}

bool CEmergencyImageManager::isInNewImage(UInt32 address) const
{
    for (Int32 i = 0; i < mNewImages.getSize(); ++i)
    {
        if (mNewImages[i].mAddress <= address && address <= mNewImages[i].mAddress + mNewImages[i].mSize)
        {
            return true;
        }
    }
    return false;
}

bool CEmergencyImageManager::eraseOrphanedEfsHeaders()
{
    if (CEmergencySwdlDevCtrl::getMetaInfo()->hasKey("skipEraseOrphanedEfsHeaders-Emg"))
    {
        return true;
    }
    CSwdlFlash flash;
    bool isClean = true;
    UInt32 flashSize = flash.getFlashSize();
    UInt32 sectorSize = flash.getSectorSize();
    for (UInt32 address = 0; address < flashSize; address += sectorSize)
    {
        if (!isInNewImage(address) && isEfsHeader(address))
        {
            removeHeader(address);
            isClean = false;
        }
    }
    return isClean;
}

SMetaInfoImage CEmergencyImageManager::getNewIfsRoot() const
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_getNewIfsRoot);
    UInt32 address = 0xffffffff;
    Int32 index = -1;
    for (UInt16 i = 0; i < mNewImages.getSize(); ++i)
    {
        if (mNewImages[i].mType == SMetaInfoImage::IFS_ROOT && mNewImages[i].mAddress < address)
        {
            address = mNewImages[i].mAddress;
            index = i;
        }
    }
    return mNewImages[index];
}

bool CEmergencyImageManager::isImageMoved(SMetaInfoImage const& image, bool isNew) const
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_isImageMoved);
    if (!isImageUpdated(image))
    {
        return false;
    }
    CSwdlVector<SMetaInfoImage> const& images = isNew ? mNewImages : mOldImages;
    for (UInt16 i = 0; i < images.getSize(); ++i)
    {
        if (image.mName == images[i].mName)
        {
            return image.mAddress != images[i].mAddress;
        }
    }
    return false;
}

bool CEmergencyImageManager::isImageRemoved(SMetaInfoImage const& image) const
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_isImageRemoved);
    for (UInt16 i = 0; i < mNewImages.getSize(); ++i)
    {
        if (image.mName == mNewImages[i].mName)
        {
            return false;
        }
    }
    return true;
}

bool CEmergencyImageManager::checkConsistency()
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_checkConsistency);
    mError = ERROR_NONE;
    if (CEmergencySwdlDevCtrl::getMetaInfo()->hasKey("skipCheckConsistencyImages"))
    {
        return true;
    }
    CSwdlFlash flash;
    UInt32 sectorSize = flash.getSectorSize();
    for (UInt16 i = 0; i < mNewImages.getSize(); ++i)
    {
        UInt32 address = mNewImages[i].mAddress;
        if (address != address / sectorSize * sectorSize)
        {
            mError = ERROR_SECTOR_BORDER;
            localTraceServerScope.sendFormattedError("Target image %u is not flashed at sector border (%x)!", i,
                mNewImages[i].mAddress);
            return false;
        }
        if (isImageMoved(mNewImages[i], false) && !checkIfOverwrittenImagesAreUpdated(mNewImages[i]))
        {
            mError = ERROR_INCONSISTENT;
            localTraceServerScope.sendFormattedError("Target layout is inconsistent to current layout (%u)!", i);
            return false;
        }
        for (UInt16 j = 0; j < mNewImages.getSize(); ++j)
        {
            if (mNewImages[i].mName != mNewImages[j].mName && areImagesOverlapping(mNewImages[i], mNewImages[j]))
            {
                mError = ERROR_OVERLAPPING;
                do
                {
                    localTraceServerScope.sendFormattedError(
                        "Inconsistent target layout (%s [%u] and %s [%u] are overlapping)!",
                        mNewImages[i].mName.getBuffer(), i, mNewImages[j].mName.getBuffer(), j);
                } while (0);
                return false;
            }
        }
    }
    return true;
}

bool CEmergencyImageManager::eraseOrphanedImageHeaders()
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_eraseOrphanedImageHeaders);
    bool isOk = true;
    if (CEmergencySwdlDevCtrl::getMetaInfo()->hasKey("skipEraseOrphanedImageHeaders-Emg"))
    {
        return true;
    }
    for (UInt16 i = 0; i < mOldImages.getSize(); ++i)
    {
        if (isImageRemoved(mOldImages[i]) || isImageMoved(mOldImages[i], true))
        {
            if (!removeHeader(mOldImages[i].mAddress))
            {
                mError = ERROR_ERASE;
                isOk = false;
            }
        }
    }
    return isOk;
}

bool CEmergencyImageManager::isNewIfsRootOverwritingOldEmergencyIfs() const
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_isNewIfsRootOverwritingOldEmergencyIfs);
    for (UInt16 i = 0; i < mNewImages.getSize(); ++i)
    {
        if (mOldImages[i].mType == SMetaInfoImage::EMERGENCY_IFS)
        {
            SMetaInfoImage ifsRoot(getNewIfsRoot());
            bool isOverlapping = areImagesOverlapping(mOldImages[i], ifsRoot);
            if (isOverlapping)
            {
                localTraceServerScope.sendFormattedError("New ifs root overwrites EmIfs!");
            }
            return isOverlapping;
        }
    }
    return false;
}

void CEmergencyImageManager::readNewImages(CSwdlVector<SMetaInfoImage>& images)
{
    images.clear();
    CASWDLMetaInfo* pMetaInfo = CEmergencySwdlDevCtrl::getMetaInfo();
    pMetaInfo->resetImageIndex();
    THBVector<CHBString> names;
    Int32 section;
    while ((section = pMetaInfo->findNextImage(mDevice)) != -1)
    {
        CSwdlString address(pMetaInfo->getValue(section, "ImageStartAddress"));
        CSwdlString size(pMetaInfo->getValue(section, "ImageSize"));
        CSwdlString type(pMetaInfo->getValue(section, "ImageType"));
        if (!address.isEmpty() && !size.isEmpty() && !type.isEmpty())
        {
            SMetaInfoImage image;
            image.mName = pMetaInfo->getImageName(section);
            sscanf(address.getBuffer(), "%x", &image.mAddress);
            sscanf(size.getBuffer(), "%u", &image.mSize);
            image.mType = getImageType(type);
            if (image.mType != SMetaInfoImage::UNKNOWN && names.find(image.mName.getString()) == -1)
            {
                images.append(image);
                names.push_back(image.mName.getString());
            }
        }
    }
}

void CEmergencyImageManager::readOldImages(CSwdlVector<SMetaInfoImage>& images)
{
    images.clear();
    {
        SMetaInfoImage image;
        image.mName = "ipl";
        image.mAddress = 0;
        image.mSize = 0x40000;
        image.mType = SMetaInfoImage::IPL;
        images.append(image);
    }
    {
        SMetaInfoImage image;
        image.mName = "fpga";
        image.mAddress = 0x40000;
        image.mSize = 0xc0000;
        image.mType = SMetaInfoImage::FPGA;
        images.append(image);
    }
    {
        SMetaInfoImage image;
        image.mName = "fpga-emg";
        image.mAddress = 0x100000;
        image.mSize = 0xc0000;
        image.mType = SMetaInfoImage::EMERGENCY_FPGA;
        images.append(image);
    }
    {
        SMetaInfoImage image;
        image.mName = "ifs-emg";
        image.mAddress = 0x1c0000;
        image.mSize = getIfsSize(0x1c0000);
        image.mType = SMetaInfoImage::EMERGENCY_IFS;
        images.append(image);
    }
    CSwdlFileIn file;
    CSwdlString directory("/etc/imageInfo/");
    file.openDirectory(directory);
    CSwdlString name;
    CSwdlString type;
    while (file.readDirectory(name, &type))
    {
        if (!(type == "FILE"))
        {
            continue;
        }
        Int32 position = name.lastIndexOf("-info.txt", 0);
        if (position < 0 || position != name.length() - 9)
        {
            continue;
        }
        if (!file.open(directory + name, true, true))
        {
            continue;
        }
        SMetaInfoImage image;
        image.mName = name.substr(0, position);
        CSwdlString line;
        while (file.readLine(line))
        {
            if (line.startsWith("startAddress = \""))
            {
                sscanf(line.substr(16).getBuffer(), "%x", &image.mAddress);
            }
            else if (line.startsWith("size = \""))
            {
                sscanf(line.substr(8).getBuffer(), "%x", &image.mSize);
            }
        }
        file.close();
        if (image.mSize == 0)
        {
            image.mSize = getIfsSize(image.mAddress);
            if (image.mSize == 0)
            {
                continue;
            }
            image.mType = SMetaInfoImage::IFS_ROOT;
        }
        else
        {
            image.mType = SMetaInfoImage::EFS;
        }
        images.append(image);
    }
}

CEmergencyImageManager::CEmergencyImageManager(CHBString const& device)
    : mOldImages(1, 1),
      mNewImages(1, 1),
      mError(ERROR_NONE),
      mDevice(device)
{
    TRACE_SCOPE(project_devctrl_swdl_CEmergencyImageManager_ctor);
    readOldImages(mOldImages);
    readNewImages(mNewImages);
    printImages();
}

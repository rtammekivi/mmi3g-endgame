#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "swdl/SwdlAssert.hpp"
#include "swdl/SwdlRetry.hpp"
#include "swdl/CEmergencySwdlDevCtrl.hpp"
#include "swdl/CSwdlFile.hpp"

CHBMutex CEmergencySwdlDevCtrl::sMetaInfoMutex(true, false);
CHBString CEmergencySwdlDevCtrl::sFlashThreadName("SwdlDevCtrlFlashWorkerThread");
CSwdlString CEmergencySwdlDevCtrl::sDeviceName("");
CSwdlString CEmergencySwdlDevCtrl::sUpdateFileName("/HBpersistence/SWDL/update.txt");

void sleepMs(Int32 milliseconds);
void runScript(char const* pName);

bool CEmergencySwdlDevCtrl::isFpgaInitNeeded()
{
    mEraseOrphanedHeaders = false;
    CSwdlFlash flash;
    UInt32 header = 0;
    if (flash.access(CSwdlFlash::READ, 0x40000, sizeof(header), &header) != 0)
    {
#line 2091
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        printf("ERROR: Couldn't read FPGA header!\n");
        return true;
    }
    UInt32 info = 0;
    if (flash.access(CSwdlFlash::READ, 0x40004, sizeof(info), &info) != 0)
    {
#line 2100
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        printf("ERROR: Couldn't read FPGA info!\n");
        return true;
    }
    if (header == 0xffffffff)
    {
        if (info == 0xffffffff)
        {
            printf("We have to erase the FPGA, init the FPGA persistence and delete the orphaned headers (if there are any).\n");
            mEraseOrphanedHeaders = true;
            return true;
        }
        else if (info == 0xaddaadda)
        {
            printf("We have to erase orphaned headers\n");
            mEraseOrphanedHeaders = true;
            return false;
        }
        else if (info == 0x29922992)
        {
            printf("FPGA info is complete. Orphaned headers are already deleted (if there were any).\n");
            return false;
        }
        else
        {
#line 2126
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("ERROR: FPGA %x is unknown!\n", info);
            printf("We will try to init the FPGA persistence and delete the orphaned headers!!!\n", info);
            return true;
        }
    }
#line 2134
    doCheapAssert(__LINE__, HB_SOURCE_FILE);
    printf("ERROR: FPGA header %x isn't erased!\n", header);
    return true;
}

bool CEmergencySwdlDevCtrl::writeFpga(UInt32 address, UInt32 value)
{
    CSwdlFlash flash;
    if (flash.access(CSwdlFlash::WRITE, address, sizeof(value), &value) != 0)
    {
#line 246
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return false;
    }
    return true;
}

void CEmergencySwdlDevCtrl::processEvent(CASWDLEmergencySourceEvent const& event)
{
    onMounted(event.isAvailable());
}

Int32 CEmergencySwdlDevCtrl::convertFlashError(Int32 error)
{
    if (error == 0x2201)
    {
        return 7;
    }
    if (error == 0x2202)
    {
        return 25;
    }
    if (error == 0x2314)
    {
        return 23;
    }
    if (error == 0x2302)
    {
        return 8;
    }
    if (error == 0x2204)
    {
        return 22;
    }
#line 1819
    doCheapAssert(__LINE__, HB_SOURCE_FILE);
    return 24;
}

UInt8 CEmergencySwdlDevCtrl::getHwIndex()
{
#line 1760
    HB_CHEAP_ASSERT(sHwIndex != 0);
    UInt8 index = sHwIndex;
    index = (index >> 4) * 10 + (index & 0xf) - 90;
    if (index < 1 || index > 59)
    {
#line 1771
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        index = 0;
    }
    return index;
}

void CEmergencySwdlDevCtrl::onProgress(SSwdlProgress const& progress)
{
    CSPEmergencySwdlDevCtrlStub::setProgress(progress.mPercent);
}

void CEmergencySwdlDevCtrl::finish(Int32 error)
{
    CSPEmergencySwdlDevCtrlStub::setError(error);
    CSPEmergencySwdlDevCtrlStub::sendFinished(false);
}

void CEmergencySwdlDevCtrl::skipFile(CSwdlString const& name, UInt32& position, CSwdlBuffer const& buffer)
{
    printf("skipFile %s %u\n", name.getBuffer(), position);
    position += name.length() + 1;
    UInt32 size = getUInt32(buffer, position);
    position += 4;
#line 630
    HB_CHEAP_ASSERT(size < 0xc0000);
    position += size + 4;
}

bool CEmergencySwdlDevCtrl::extractFile(CSwdlString const& name, CSwdlString const& target, UInt32& position,
    CSwdlBuffer const& buffer)
{
    printf("extractFile %s %s 0x%x\n", name.getBuffer(), target.getBuffer(), position);
    position += name.length() + 1;
    UInt32 size = getUInt32(buffer, position);
    position += 4;
#line 597
    HB_CHEAP_ASSERT(size < 0xc0000);
    CSwdlCrc32 crc(true);
    for (UInt32 i = 0; i < size; ++i)
    {
        crc.add(buffer.get()[position + i]);
    }
    UInt32 checksum = getUInt32(buffer, position + size);
    if (crc.getValue() != checksum)
    {
#line 607
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return false;
    }
    CSwdlFileOut file;
    file.create(target);
    if (!file.open(target, true) || !file.write(buffer.get() + position, size) || !file.close())
    {
#line 615
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return false;
    }
    position += size + 4;
    return true;
}

bool CEmergencySwdlDevCtrl::extractUpdateFile()
{
    CSwdlFlash flash;
    CSwdlBuffer buffer(new UInt8[0xc0000], true);
    if (flash.access(CSwdlFlash::READ, 0x40000, 0xc0000, buffer.get()) != 0)
    {
#line 511
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return false;
    }
    UInt32 position = 0;
    while (position < 0xc0000)
    {
        if (memcmp(buffer.get() + position, "@SWDL File@", 12) != 0)
        {
            ++position;
        }
        else
        {
            position += 12;
            char name[200];
            strcpy(name, reinterpret_cast<char*>(buffer.get() + position));
            if (strcmp(name, getUpdateFileName().getBuffer()) == 0)
            {
                if (!extractFile(name, "/dev/shmem/SWDL_update.txt", position, buffer))
                {
#line 529
                    doCheapAssert(__LINE__, HB_SOURCE_FILE);
                    return false;
                }
                return true;
            }
            else
            {
                skipFile(name, position, buffer);
            }
        }
    }
    return false;
}

bool CEmergencySwdlDevCtrl::setDefaultInfo()
{
    mUseDefaultInfo = true;
    sprintf(mInfo.mVariant, "%u", mHwVariant + 9300);
    sprintf(mInfo.mHwIndex, "%u", getHwIndex());
    strcpy(mInfo.mRegion, "<noRegion>");
    mInfo.mIgnoreRegionVariant = true;
    mInfo.mStep = 0;
    mInfo.mITHwIndex = 0;
    mInfo.mLoop = false;
    mInfo.mRepeat = 0;
    mInfo.mChecksum = mInfo.calculateChecksum();
    mIsRegionValid = false;
    return true;
}

CSwdlString CEmergencySwdlDevCtrl::getPersistencePath(CSwdlString const& name)
{
    return CSwdlString("/HBpersistence/SWDL/") + name;
}

bool CEmergencySwdlDevCtrl::readText(char* pText, CSwdlString const& name)
{
    CSwdlFileIn file;
    CSwdlString line;
    if (!file.open(getPersistencePath(name), false, true) || !file.readLine(line))
    {
        return false;
    }
    line.replace('\r', '\0');
    line.replace('\n', '\0');
    strcpy(pText, line.getBuffer());
    return true;
}

void CEmergencySwdlDevCtrl::readRegion()
{
    CSwdlFileIn file;
    UInt8 region = 0;
    if (file.open("/HBpersistence/SWDL/region.txt.z", false, true) && file.readByte(region))
    {
        mInfo.mIgnoreRegionVariant = false;
        if (region == 1)
        {
            strcpy(mInfo.mRegion, "Europe");
        }
        else if (region == 2)
        {
            strcpy(mInfo.mRegion, "USA");
        }
        else if (region == 3)
        {
            strcpy(mInfo.mRegion, "Japan");
        }
        else if (region == 4)
        {
            strcpy(mInfo.mRegion, "China");
        }
        else if (region == 7)
        {
            strcpy(mInfo.mRegion, "Korea");
        }
        else if (region == 8)
        {
            strcpy(mInfo.mRegion, "RoW");
        }
        else
        {
#line 2033
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            strcpy(mInfo.mRegion, "<unknown>");
            mInfo.mIgnoreRegionVariant = true;
        }
        mInfo.mChecksum = mInfo.calculateChecksum();
        mIsRegionValid = true;
    }
}

bool CEmergencySwdlDevCtrl::readFlag(bool& value, CSwdlString const& name)
{
    CSwdlFileIn file;
    UInt8 number = 0;
    if (!file.open(getPersistencePath(name), false, true) || !file.readByte(number))
    {
        return false;
    }
    value = number != 0;
    return true;
}

bool CEmergencySwdlDevCtrl::readNumber(UInt8& value, CSwdlString const& name, bool isText)
{
    CSwdlFileIn file;
    return file.open(getPersistencePath(name), isText, true) && file.readByte(value);
}

bool CEmergencySwdlDevCtrl::readInfo()
{
    mInfo.mVersion = 1;
    if (!readText(mInfo.mVariant, "MuVariant.txt") || !readText(mInfo.mHwIndex, "MuHwIndex.txt"))
    {
        sprintf(mInfo.mVariant, "%u", mHwVariant + 9300);
        sprintf(mInfo.mHwIndex, "%u", getHwIndex());
    }
    if (!readText(mInfo.mRegion, "info/MuRegion.txt") || !readNumber(mInfo.mStep, "Log/SubDirsIndex.txt", false)
        || !readNumber(mInfo.mITHwIndex, "IT/hwIndex.txt", true)
        || !readFlag(mInfo.mIgnoreRegionVariant, "info/IgnoreRegionVariant.txt")
        || !readFlag(mInfo.mLoop, "Log/SubDirsRestart.txt") || !readNumber(mInfo.mRepeat, "Log/RepeatCo.unt", false))
    {
        strcpy(mInfo.mRegion, "<noRegion>");
        mInfo.mStep = 0;
        mInfo.mITHwIndex = 0;
        mInfo.mIgnoreRegionVariant = true;
        mInfo.mLoop = false;
        mInfo.mRepeat = 0;
        mIsRegionValid = false;
    }
    else
    {
        mIsRegionValid = true;
    }
    mInfo.mChecksum = mInfo.calculateChecksum();
    return true;
}

void CEmergencySwdlDevCtrl::openMetaInfo()
{
    printf("SWDL: open metainfo %s\n", (mMetaInfoPath + "/metainfo2.txt").getBuffer());
    mFileRequest = spFileAccess->open(mFileHandle, (mMetaInfoPath + "/metainfo2.txt").getBuffer(), "rb", 0xffff);
    mRequestID = mFileRequest;
}

void CEmergencySwdlDevCtrl::onUnmounted(bool)
{
}

void CEmergencySwdlDevCtrl::onOpened(UInt32 size)
{
    CSPEmergencySwdlDevCtrlStub::setFileAccessStatus(false);
    mFileTimer.stop();
    mFileAccessTimer.stop();
    printf("SWDL: open finished (%u)\n", size);
    if (mpBuffer == 0 || size > mBufferSize)
    {
        if (mpBuffer != 0)
        {
            delete[] mpBuffer;
            mpBuffer = 0;
        }
        UInt32 bufferSize = 0x1e00000;
        if (size > 0x1e00000)
        {
            bufferSize = size;
        }
        mpBuffer = new UInt8[bufferSize];
        mBufferSize = bufferSize;
    }
    if (mpBuffer == 0)
    {
        mBufferSize = 0;
        finish(17);
        return;
    }
    mFileSize = size;
    mBytesRead = 0;
    UInt32 count = size;
    if (count > 0x80000)
    {
        count = 0x80000;
    }
    CSPEmergencySwdlDevCtrlStub::setFileAccessType(false);
    mFileTimer.start(30000, 1);
    mRequestID = spFileAccess->read(mpBuffer, 1, count, mFileHandle, 0x100);
}

CSwdlString CEmergencySwdlDevCtrl::getNextSubDir()
{
    CSwdlString number;
    number << mSubDirIndex;
    CSwdlString path;
    if (mSubDirIndex > 1)
    {
        path = spFileAccess->getPath();
        path = path.substr(0, path.length() - number.length() - 1);
    }
    else
    {
        path = spFileAccess->getPath();
    }
    CSwdlFileIn file;
    if (file.exists(path + "/" + number + "/metainfo2.txt", false))
    {
        return path + "/" + number;
    }
    return "";
}

bool CEmergencySwdlDevCtrl::matches(char const* pText, char const* pTag, UInt32 length)
{
#line 1303
    HB_CHEAP_ASSERT(pText != 0 && pTag != 0);
    if (pText == 0 || pTag == 0)
    {
        return false;
    }
    for (UInt32 i = 0; i < length; ++i)
    {
        if (pText[i] >= 'A' && pText[i] <= 'Z')
        {
            if (pText[i] + 0x20 != pTag[i])
            {
                return false;
            }
        }
        else if (pText[i] != pTag[i])
        {
            return false;
        }
    }
    return true;
}

CSwdlString CEmergencySwdlDevCtrl::removeLeadingZeros(CSwdlString const& number)
{
    UInt32 start = number.startsWith("0x") ? 2 : 0;
    CSwdlString result(number);
    while (result.length() > start + 1 && result.charAt(start) == '0')
    {
        result = (start == 2 ? CSwdlString("0x") : CSwdlString("")) + result.substr(start + 1);
    }
    return result;
}

bool CEmergencySwdlDevCtrl::isRegionIgnored()
{
    if (mIsRegionValid)
    {
        return mInfo.mIgnoreRegionVariant;
    }
    return mInfo.mIgnoreRegionVariant || !mUseUpdateFile;
}

CSwdlString CEmergencySwdlDevCtrl::getRegion()
{
    return mInfo.mRegion;
}

CASWDLMetaInfo* CEmergencySwdlDevCtrl::getMetaInfo()
{
    if (spMetaInfo == 0)
    {
        spMetaInfo = new CASWDLMetaInfo(sMetaInfoMutex);
    }
#line 1249
    HB_CHEAP_ASSERT(spMetaInfo != 0);
    return spMetaInfo;
}

bool CEmergencySwdlDevCtrl::usesSubDirs()
{
    return !getMetaInfo()->getValue("[common]", "UseSubDirs").isEmpty();
}

bool CEmergencySwdlDevCtrl::isReleaseList()
{
    return getMetaInfo()->getValue("[common]", "release").isEmpty();
}

void CEmergencySwdlDevCtrl::extractFiles()
{
    CSwdlFlash flash;
    CSwdlBuffer buffer(new UInt8[0xc0000], true);
    if (flash.access(CSwdlFlash::READ, 0x40000, 0xc0000, buffer.get()) != 0)
    {
#line 1688
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return;
    }
    UInt32 position = 0;
    while (position < 0xc0000)
    {
        if (memcmp(buffer.get() + position, "@SWDL File@", 12) != 0)
        {
            ++position;
        }
        else
        {
            position += 12;
            char name[200];
            strcpy(name, reinterpret_cast<char*>(buffer.get() + position));
            extractFile(name, name, position, buffer);
        }
    }
}

bool CEmergencySwdlDevCtrl::saveInfo(UInt32 address)
{
#line 1325
    HB_CHEAP_ASSERT(mInfo.mVersion == 1);
    CASWDLFpgaPersistenceInfo current;
    CASWDLFpgaPersistenceInfo erased;
    memset(&erased, 0xff, sizeof(erased));
    CSwdlFlash flash;
    if (flash.access(CSwdlFlash::READ, address, sizeof(current), &current) != 0)
    {
#line 1336
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return false;
    }
    if (memcmp(&current, &erased, sizeof(current)) != 0)
    {
        UInt8 content[200];
        flash.access(CSwdlFlash::READ, address, sizeof(content), content);
        for (UInt32 i = 0; i < sizeof(current); ++i)
        {
            if (reinterpret_cast<UInt8*>(&current)[i] != 0xff)
            {
                printf("Info field in FPGA not erased: %x is %u (%u)!!!\n", address + i,
                    reinterpret_cast<UInt8*>(&current)[i], content[i]);
            }
        }
#line 1356
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return false;
    }
    if (flash.access(CSwdlFlash::WRITE, address, sizeof(mInfo), &mInfo) != 0)
    {
#line 1363
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return false;
    }
    return true;
}

CSwdlString CEmergencySwdlDevCtrl::getVariant()
{
    CSwdlString variant;
    UInt32 number = mHwVariant + 9300;
    if (mHwVariant < 200)
    {
        variant << number;
        CSPEmergencySwdlDevCtrlStub::setVariant(variant.getString());
        return variant;
    }
#line 1459
    doCheapAssert(__LINE__, HB_SOURCE_FILE);
    return "";
}

CSwdlVector<UInt32> CEmergencySwdlDevCtrl::getBlockedIDs()
{
#line 1710
    doCheapAssert(__LINE__, HB_SOURCE_FILE);
    return CSwdlVector<UInt32>(1, 1);
}

CSwdlVector<UInt32> getBlockedIDs()
{
    return CEmergencySwdlDevCtrl::getBlockedIDs();
}

CSwdlString CEmergencySwdlDevCtrl::getDeviceName()
{
#line 1753
    HB_CHEAP_ASSERT(!sDeviceName.isEmpty());
    return sDeviceName;
}

bool CEmergencySwdlDevCtrl::isVariantIgnored()
{
    return mInfo.mIgnoreRegionVariant;
}

CSwdlString CEmergencySwdlDevCtrl::getUpdateType(CSwdlString const& image)
{
    CASWDLMetaInfoKey key(image, getHwIndex(), 0, 1);
    CSwdlString device(getDeviceName());
    return getMetaInfo()->getUpdateType(device, key, 0);
}

CSwdlString CEmergencySwdlDevCtrl::getFileName(CSwdlString const& image)
{
    CSwdlString fileName;
    if (!getMetaInfo()->getValue(getDeviceName(), image, getHwIndex(), 0, getUpdateType(image),
            "filename", fileName))
    {
        return "";
    }
    CSwdlString version;
    if (getMetaInfo()->getValue(getDeviceName(), image, getHwIndex(), 0, getUpdateType(image),
            "version", version))
    {
        UInt32 number = 0;
        sscanf(version.getBuffer(), "%u", &number);
        CSPEmergencySwdlDevCtrlStub::setReleaseVersion(number);
    }
    CSwdlString path(getMetaInfo()->getPath(CSwdlString("MU") + getVariant(), image, mInfo.mHwIndex, "default",
        getUpdateType(image), fileName));
    return path;
}

bool CEmergencySwdlDevCtrl::hasFpgaImage()
{
    return !getFileName("fpga").isEmpty();
}

CSwdlString CEmergencySwdlDevCtrl::getSourcePath()
{
#line 1790
    HB_CHEAP_ASSERT(spFileAccess != 0);
    return spFileAccess->getPath();
}

Int32 CEmergencySwdlDevCtrl::saveFile(CSwdlString const& path, UInt32 address)
{
    CSwdlString mark("@SWDL File@");
    CSwdlFlash flash;
    if (flash.access(CSwdlFlash::WRITE, address, mark.length(), const_cast<char*>(mark.getBuffer())) != 0)
    {
#line 1951
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return -1;
    }
    UInt32 position = address + mark.length() + 1;
    if (flash.access(CSwdlFlash::WRITE, position, path.length(), const_cast<char*>(path.getBuffer())) != 0)
    {
#line 1955
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return -1;
    }
    position += path.length() + 1;
    CSwdlFileIn file;
    Int32 size = file.getSize(path);
    if (size == -1)
    {
#line 1961
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return -1;
    }
    if (flash.access(CSwdlFlash::WRITE, position, sizeof(size), &size) != 0)
    {
#line 1964
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return -1;
    }
    position += sizeof(size);
    if (!file.open(path, true, true))
    {
#line 1968
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return -1;
    }
    UInt8 buffer[10000];
    CSwdlCrc32 crc(true);
    while (!file.isEndOfFile())
    {
        UInt32 count = 0;
        if (!file.read(buffer, sizeof(buffer), count))
        {
#line 1976
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            return -1;
        }
        if (flash.access(CSwdlFlash::WRITE, position, count, buffer) != 0)
        {
#line 1980
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            return -1;
        }
        position += count;
        for (UInt32 i = 0; i < count; ++i)
        {
            crc.add(buffer[i]);
        }
    }
    UInt32 checksum = crc.getValue();
    if (flash.access(CSwdlFlash::WRITE, position, sizeof(checksum), &checksum) != 0)
    {
#line 1992
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return -1;
    }
    position += sizeof(checksum);
    return position - address;
}

Int32 CEmergencySwdlDevCtrl::saveDirectory(CSwdlString const& path, UInt32 address)
{
    UInt32 start = address;
    CSwdlFileIn directory;
    if (!directory.isDirectory(path, false))
    {
        return 0;
    }
    directory.openDirectory(path);
    CSwdlString name;
    CSwdlString type;
    while (directory.readDirectory(name, &type))
    {
        if (type == "ERR")
        {
#line 1916
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            return -1;
        }
        else if (type == "DIR")
        {
            Int32 size = saveDirectory(path + "/" + name, address);
            if (size == -1)
            {
#line 1922
                doCheapAssert(__LINE__, HB_SOURCE_FILE);
                return -1;
            }
            address += size;
        }
        else if (type == "FILE")
        {
            Int32 size = saveFile(path + "/" + name, address);
            if (size == -1)
            {
#line 1930
                doCheapAssert(__LINE__, HB_SOURCE_FILE);
                return -1;
            }
            address += size;
        }
        else
        {
#line 1935
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
        }
    }
    return address - start;
}

Int32 CEmergencySwdlDevCtrl::saveFiles(CSwdlString const& path, UInt32 address)
{
    Int32 size = saveDirectory(path, address);
    if (size == -1)
    {
#line 1881
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return -1;
    }
    if (size == 0)
    {
        return 0;
    }
    UInt32 end = 0;
    CSwdlFlash flash;
    if (flash.access(CSwdlFlash::WRITE, address + size, sizeof(end), &end) != 0)
    {
#line 1889
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return -1;
    }
    return size + sizeof(end);
}

void CEmergencySwdlDevCtrl::initFpga()
{
#line 162
    HB_CHEAP_ASSERT(mInitFpga);
    CSwdlFileIn file;
    UInt32 address = 0x40008;
    bool hasInfo = file.isDirectory("/HBpersistence/SWDL/info", false);
    if (hasInfo)
    {
        if (!readInfo())
        {
            finish(10);
            return;
        }
        Int32 size = saveInfo(address);
        if (size == 0)
        {
#line 179
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("Save info to fpga failed!\n");
            finish(13);
            return;
        }
        address += size;
        size = saveFiles("/HBpersistence/SWDL", address);
        if (size == -1)
        {
#line 189
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("Save SWDL persistence to FPGA failed!\n");
            finish(15);
            return;
        }
        address += size;
        saveFiles("/HBpersistence/FSC", address);
        if (!writeFpga(0x40004, 0xaddaadda))
        {
#line 207
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("Update FPGA info flag (I) failed!\n");
            finish(29);
            return;
        }
        if (!mpImageManager->eraseOrphanedImageHeaders())
        {
#line 216
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("Erase orphaned image headers failed!\n");
            finish(19);
            return;
        }
        if (!writeFpga(0x40004, 0x29922992))
        {
#line 224
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("Update FPGA info flag (II) failed!\n");
            finish(30);
            return;
        }
    }
    else
    {
        setDefaultInfo();
        readRegion();
    }
}

void runScript(char const* pName)
{
    Int32 result = runCommand(pName);
    if (result == -1)
    {
#line 2071
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        printf("shell could not be run for %s\n", pName);
    }
    else
    {
        printf("result of running command %s is %d\n", pName, (result >> 8) & 0xff);
    }
}

void CEmergencySwdlDevCtrl::restartEfsDriver(bool automount)
{
    printf("SWDL: Stopping EFS driver!\n");
    runScript("stop_efs_driver.sh");
    if (automount)
    {
        printf("SWDL: Starting EFS driver (automount)!\n");
        runScript("start_efs_driver.sh");
        CSwdlFileOut out;
        CSwdlFileIn in;
        UInt8 count = 0;
        while (!in.isDirectory("/HBpersistence/SWDL", false) && count < 50)
        {
            printf("/HBpersistence/SWDL not found!\n");
            out.createDirectory("/HBpersistence/SWDL");
            sleepMs(25);
            ++count;
        }
#line 1501
        HB_CHEAP_ASSERT(in.isDirectory("/HBpersistence/SWDL", false));
    }
    else
    {
        printf("SWDL: Starting EFS driver (no automount)!\n");
        runScript("start_efs_driver.sh -a");
        sleepMs(500);
    }
}

bool CEmergencySwdlDevCtrl::copyUpdateFile()
{
    restartEfsDriver(true);
    CSwdlFileIn in;
    if (!in.exists(getUpdateFileName(), false))
    {
        printf("%s doesn't exist\n", getUpdateFileName().getBuffer());
        return false;
    }
#line 552
    if (!HB_CHEAP_VERIFY(in.open(getUpdateFileName(), true, true)))
    {
        printf("Open %s for reading failed\n", getUpdateFileName().getBuffer());
        return false;
    }
    CSwdlFileOut out;
    CSwdlString target("/dev/shmem/SWDL_update.txt");
    if (!out.open(target, true))
    {
#line 560
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        printf("Open %s for writing failed\n", target.getBuffer());
        return false;
    }
    CSwdlBuffer buffer(new UInt8[5000], true);
    UInt32 count = 0;
    while (!in.isEndOfFile())
    {
        if (!in.read(buffer.get(), 5000, count))
        {
#line 571
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("Error while reading from %s\n", getUpdateFileName().getBuffer());
            return false;
        }
        if (!out.write(buffer.get(), count))
        {
#line 577
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("Error while writing to %s\n", target.getBuffer());
            return false;
        }
    }
    return true;
}

void CEmergencySwdlDevCtrl::remountEfs()
{
    CSwdlFileIn in;
    CSwdlFileOut out;
    CSwdlString path("/HBpersistence/SWDL/checkEfs.txt");
    out.remove(path);
    out.create(path);
    int file = retryOpen(path.getBuffer(), 0x302, 0x1b6);
    if (file == -1)
    {
        printf("Opening %s failed (%d %d). We assume production mode and remount the flash\n", path.getBuffer(), file,
            errno);
        runCommand("mount_efs_rw.sh");
    }
    else
    {
        printf("We assume production mode is not active\n");
        retryClose(file);
        out.remove(path);
    }
}

void CEmergencySwdlDevCtrl::updateFpga()
{
    restartEfsDriver(false);
    mpImageManager->eraseOrphanedEfsHeaders();
    mIsFpgaUpdate = true;
    mStep = STEP_ERASE;
    CSPEmergencySwdlDevCtrlStub::setImageName("FPGA");
    CSwdlString fileName(getFileName("fpga"));
    mFileRequest = spFileAccess->open(mFileHandle, fileName.getBuffer(), "rb", 0x100);
    mRequestID = mFileRequest;
    mImageAddress = 0x40000;
    CSwdlFlashParam param(CSwdlFlashParam::ERASE, 0x40000, 0xc0000, 0, 0, 0);
    mFlashThread = param.start(sFlashThreadName.getBuffer());
    if (mFlashThread == HBOSTypes::noThreadContextID)
    {
        finish(21);
    }
    mIsFlashing = true;
    mIsErased = false;
    mIsFileRead = false;
}

void CEmergencySwdlDevCtrl::programFlash()
{
    mStep = STEP_PROGRAM;
    CSPEmergencySwdlDevCtrlStub::setPhase(3);
    CSPEmergencySwdlDevCtrlStub::setProgress(0);
    CSwdlFlashParam param(CSwdlFlashParam::PROGRAM, mImageAddress + 4, mFileSize - 4, mpBuffer + 4, 0, 0);
    mFlashThread = param.start(sFlashThreadName.getBuffer());
    if (mFlashThread == HBOSTypes::noThreadContextID)
    {
        finish(21);
    }
    mIsFlashing = true;
}

bool CEmergencySwdlDevCtrl::eraseFpga()
{
    mStep = STEP_ERASE;
    CSPEmergencySwdlDevCtrlStub::setPhase(2);
    CSPEmergencySwdlDevCtrlStub::setProgress(0);
    CSwdlFlashParam param(CSwdlFlashParam::ERASE, 0x40000, 3, 0, 0, 0);
    mFlashThread = param.start(sFlashThreadName.getBuffer());
    if (mFlashThread == HBOSTypes::noThreadContextID)
    {
        finish(21);
        return false;
    }
    mIsFlashing = true;
    return true;
}

CEmergencySwdlDevCtrl::~CEmergencySwdlDevCtrl()
{
    if (mFileRequest != 0 && mFileHandle != -1)
    {
#line 116
        HB_CHEAP_ASSERT(spFileAccess != 0);
        spFileAccess->close(mFileHandle);
        mFileHandle = -1;
    }
    if (mpFileAccessEvent != 0)
    {
        delete mpFileAccessEvent;
        mpFileAccessEvent = 0;
    }
    if (spFileAccess != 0)
    {
        delete spFileAccess;
        spFileAccess = 0;
    }
    if (mpBuffer != 0)
    {
        delete[] mpBuffer;
        mpBuffer = 0;
    }
    mBufferSize = 0;
    if (mpImageManager != 0)
    {
        delete mpImageManager;
        mpImageManager = 0;
    }
    if (spMetaInfo != 0)
    {
        delete spMetaInfo;
        spMetaInfo = 0;
    }
    if (mpScriptManager != 0)
    {
        delete mpScriptManager;
        mpScriptManager = 0;
    }
    sDeviceName = "";
}

bool CEmergencySwdlDevCtrl::checkMetaInfoFile()
{
    CSwdlString checksum(getMetaInfo()->getValue("[common]", "metafilechecksum"));
    bool isSkipAllowed = getMetaInfo()->hasKey("skipMetaCRC");
    for (Int32 i = 0; i < mUpdateLines.getSize(); ++i)
    {
        CSwdlString const& line = mUpdateLines[i];
        if (line.startsWith("MetafileCRC = "))
        {
            CSwdlString value(line.substr(14));
            value.trimmed();
            return (value == "skip" && isSkipAllowed) || value == checksum.getBuffer();
        }
    }
#line 2384
    doCheapAssert(__LINE__, HB_SOURCE_FILE);
    return false;
}

bool CEmergencySwdlDevCtrl::checkMetaInfoChecksum()
{
#line 1027
    HB_CHEAP_ASSERT(mpBuffer != 0);
    if (mpBuffer == 0)
    {
        return false;
    }
    if (!mUpdateFileName.isEmpty() && !checkMetaInfoFile())
    {
        return false;
    }
    if (getMetaInfo()->hasKey("skipMetaCRC"))
    {
        return true;
    }
    CSwdlCrc32 crc(true);
    char tag[] = "metafilechecksum";
    for (UInt32 i = 0; i < mFileSize; ++i)
    {
        if (matches(reinterpret_cast<char*>(mpBuffer + i), tag, sizeof(tag) - 1))
        {
            while (i < mFileSize && memcmp(mpBuffer + i, "\r\n", 2) != 0 && memcmp(mpBuffer + i, "\n", 1) != 0)
            {
                ++i;
            }
            if (i + 1 < mFileSize && memcmp(mpBuffer + i, "\r\n", 2) == 0)
            {
                i += 2;
            }
            else if (i < mFileSize && memcmp(mpBuffer + i, "\n", 1) == 0)
            {
                ++i;
            }
        }
        if (i < mFileSize)
        {
            crc.add(mpBuffer[i]);
        }
    }
    CSwdlString expected(getMetaInfo()->getValue("[common]", tag));
    if (expected.length() == 0)
    {
        return false;
    }
    expected = expected.toLower();
    if (!expected.startsWith("0x"))
    {
        expected = CSwdlString("0x") + expected;
        if (expected.charAt(expected.length() - 1) != 'H' && expected.charAt(expected.length() - 1) != 'h')
        {
            expected += "h";
        }
        else
        {
            expected = expected.toLower();
        }
    }
    char checksum[20];
    sprintf(checksum, "0x%xh", crc.getValue());
    expected = removeLeadingZeros(expected);
    if (expected.compare(checksum, true) == 0)
    {
        return true;
    }
#line 1096
    doCheapAssert(__LINE__, HB_SOURCE_FILE);
    getMetaInfo()->clear();
    return false;
}

bool CEmergencySwdlDevCtrl::saveUpdateLines()
{
#line 2306
    HB_CHEAP_ASSERT(mUpdateLines.getSize() != 0);
    Int32 i;
    for (i = 0; i < mUpdateLines.getSize(); ++i)
    {
        CSwdlString& line = mUpdateLines[i];
        if (!line.endsWith("\n"))
        {
            line += "\n";
        }
    }
    CSwdlCrc32 crc(true);
    for (i = 0; i < mUpdateLines.getSize(); ++i)
    {
        CSwdlString const& line = mUpdateLines[i];
        if (line.startsWith("CRC = ") || line == "skipCrc = true")
        {
            continue;
        }
        for (UInt32 j = 0; j < line.length(); ++j)
        {
            crc.add(line.charAt(j));
        }
    }
    remountEfs();
    CSwdlFileOut file;
    if (file.open(getUpdateFileName(), true))
    {
        CSwdlString checksum;
        (checksum << "CRC = ").setDecimal(false) << crc.getValue() << "\n";
        if (!file.writeText(checksum))
        {
            return false;
        }
        for (Int32 i = 0; i < mUpdateLines.getSize(); ++i)
        {
            if (mUpdateLines[i].startsWith("CRC = ") || mUpdateLines[i] == "skipCrc = true")
            {
                continue;
            }
            if (!file.writeText(mUpdateLines[i]))
            {
                return false;
            }
        }
        return file.close();
    }
    return false;
}

void CEmergencySwdlDevCtrl::confirmEmergencyImages()
{
    CSwdlString device;
    device << "MU" << mHwVariant + 9300;
    CSwdlString fpga("fpga-emg");
    CSwdlString ifs("ifs-emg");
    char name[32];
    char image[32];
    char type[32];
    char layout[32];
    char version[32];
    char state[32];
    UInt32 hwIndex;
    UInt32 subIndex = 0;
    UInt32 priority = 0;
    UInt32 count = 0;
    version[0] = '\0';
    state[0] = '\0';
    for (Int32 i = 0; i < mUpdateLines.getSize(); ++i)
    {
        CSwdlString const& line = mUpdateLines[i];
        Int32 number = sscanf(line.getBuffer(), "[%[^\\]\\%u\\%[^\\]\\%u\\%[^\\]\\%[^]]]=%[^;];%u;%[^;];%u",
            name, &hwIndex, image, &subIndex, type, layout, state, &priority, version, &count);
        if (number == 10 && device == name && fpga != image && ifs != image)
        {
            mUpdateLines[i] = mUpdateLines[i].replace("=TODO;", "=DONE;");
        }
    }
}

void CEmergencySwdlDevCtrl::saveUpdateState()
{
    confirmEmergencyImages();
    if (!saveUpdateLines())
    {
    }
}

void CEmergencySwdlDevCtrl::finishScripts()
{
    if (mUseUpdateFile)
    {
        saveUpdateState();
    }
    updateFpga();
}

void CEmergencySwdlDevCtrl::onTimer(CHBTimerEvent const& event)
{
    if (mFileTimer.isExpired(event))
    {
        CSPEmergencySwdlDevCtrlStub::setFileAccessDuration(30);
        CSPEmergencySwdlDevCtrlStub::setFileAccessStatus(true);
        mFileAccessTimer.start(5000, -1);
    }
    else if (mFileAccessTimer.isExpired(event))
    {
        CSPEmergencySwdlDevCtrlStub::setFileAccessDuration(getFileAccessDuration() + 1);
    }
    else if (mScriptTimer.isExpired(event))
    {
#line 335
        HB_CHEAP_ASSERT(mpScriptManager != 0);
        if (!mpScriptManager->isRunning())
        {
            mScriptTimer.stop();
            finishScripts();
        }
    }
}

bool CEmergencySwdlDevCtrl::updateNextImage()
{
    while (mImageIndex < mImages.getSize())
    {
        CSwdlString fileName(getFileName(mImages[mImageIndex].mName));
        if (mpImageManager->isImageUpdated(mImages[mImageIndex]) && !fileName.isEmpty())
        {
            CSPEmergencySwdlDevCtrlStub::setImageName(mImages[mImageIndex].mName.getString());
            CSPEmergencySwdlDevCtrlStub::setImageIndex(mImageIndex);
            mStep = STEP_ERASE;
            CSPEmergencySwdlDevCtrlStub::setPhase(2);
            CSPEmergencySwdlDevCtrlStub::setProgress(0);
            printf("SWDL: open file %s\n", fileName.getBuffer());
            mFileRequest = spFileAccess->open(mFileHandle, fileName.getBuffer(), "rb", 0x100);
            mRequestID = mFileRequest;
            mImageAddress = mpImageManager->getImages()[mImageIndex].mAddress;
            CSwdlFlashParam param(CSwdlFlashParam::ERASE, mImageAddress, mpImageManager->getImages()[mImageIndex].mSize,
                0, 0, 0);
            mFlashThread = param.start(sFlashThreadName.getBuffer());
            if (mFlashThread == HBOSTypes::noThreadContextID)
            {
                finish(21);
            }
            mIsFlashing = true;
            mIsErased = false;
            mIsFileRead = false;
            return true;
        }
        ++mImageIndex;
    }
    return false;
}

bool CEmergencySwdlDevCtrl::mountNextMedium()
{
    if (mMediumIndex < mMedia.getSize())
    {
        UInt8 index = mMediumIndex;
        ++mMediumIndex;
        printf("SWDL: Mount from medium %d (%u)\n", mMedia[index], index);
        mSource.mount(mMedia[index]);
        return true;
    }
    printf("SWDL: No medium left!\n");
    return false;
}

void CEmergencySwdlDevCtrl::continueAfterMetaInfoError(Int32 error)
{
    printf("SWDL: contAfterMetainfoError\n");
    if (!mUseUpdateFile)
    {
        if (!mountNextMedium())
        {
            finish(0);
        }
    }
    else
    {
        finish(error);
    }
}

void CEmergencySwdlDevCtrl::checkNextSubDir()
{
    ++mSubDirIndex;
    printf("SWDL: CheckNextSubDir %d\n", mSubDirIndex);
    CSwdlString path(getNextSubDir());
    if (path.isEmpty())
    {
        if (!mountNextMedium())
        {
            finish(0);
        }
    }
    else
    {
        spFileAccess->setPath(path);
        openMetaInfo();
    }
}

void CEmergencySwdlDevCtrl::onFileError(Int32 error, Int32 code, CSwdlString const& fileName)
{
    CSPEmergencySwdlDevCtrlStub::setFileAccessStatus(false);
    mFileTimer.stop();
    mFileAccessTimer.stop();
    printf("SWDL: file error %d (%d, %s)!\n", error, code, fileName.getBuffer());
    if (mIsMetaInfoRead && !mUseUpdateFile)
    {
        if (!mountNextMedium())
        {
            finish(0);
        }
    }
    else
    {
#line 900
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        finish(28);
    }
}

void CEmergencySwdlDevCtrl::onMounted(bool success)
{
    printf("SWDL: mount %s\n", success ? "OK" : "failed");
    if (!mUseUpdateFile)
    {
        if (success)
        {
            openMetaInfo();
        }
        else if (!mountNextMedium())
        {
            finish(0);
        }
    }
    else if (success)
    {
        mSource.setPath("");
        mSource.setUseSubDirs(false);
        openMetaInfo();
    }
    else
    {
        finish(16);
    }
}

void CEmergencySwdlDevCtrl::startMount()
{
    mIsMetaInfoRead = true;
    if (mUseUpdateFile)
    {
        mSource.parse(mUpdateLines);
        mSource.mount(mSource.getMedium());
    }
    else if (!mountNextMedium())
    {
        finish(0);
    }
}

void CEmergencySwdlDevCtrl::initImages()
{
#line 1471
    HB_CHEAP_ASSERT(mpImageManager != 0);
    mImages = mpImageManager->getImages();
    CSPEmergencySwdlDevCtrlStub::setMaxImages(mImages.getSize());
    mImageIndex = 0;
}

void CEmergencySwdlDevCtrl::useMetaInfo()
{
    mIsMetaInfoRead = false;
    mpImageManager = new CEmergencyImageManager(CHBString("MU") + getVariant().getString());
#line 1267
    HB_CHEAP_ASSERT(mpImageManager != 0);
    if (!mpImageManager->checkConsistency())
    {
        finish(20);
    }
    else if (mpImageManager->isNewIfsRootOverwritingOldEmergencyIfs())
    {
        finish(31);
    }
    else
    {
        restartEfsDriver(false);
        initImages();
        updateNextImage();
    }
}

bool CEmergencySwdlDevCtrl::isFiltered(CSwdlString const& section, CSwdlString const& tag, CSwdlString const& value)
{
    CSwdlVector<CSwdlString> values(1, 1);
    CSwdlString entry;
    UInt8 index = 1;
    do
    {
        CSwdlString key(tag);
        if (index > 1)
        {
            key << index;
        }
        ++index;
        entry = getMetaInfo()->getValue(section, key);
        if (entry.length() != 0)
        {
            entry = entry.toUpper();
            values.append(entry);
        }
    } while (entry.length() != 0);
    CSwdlString upperValue(value.toUpper());
    bool isFiltered = values.find(upperValue) == -1;
    printf("filterTag %s %s %s: %d\n", section.getBuffer(), tag.getBuffer(), value.getBuffer(), isFiltered);
    return isFiltered;
}

bool CEmergencySwdlDevCtrl::isRegionFiltered(CSwdlString const& section)
{
    if (isRegionIgnored() || getMetaInfo()->hasKey("skipCheckRegion"))
    {
        return false;
    }
    return isFiltered(section, "region", getRegion());
}

bool CEmergencySwdlDevCtrl::isVariantFiltered(CSwdlString const& section)
{
    if (isVariantIgnored() || getMetaInfo()->hasKey("skipCheckSignatureAndVariant"))
    {
        return false;
    }
    return isFiltered(section, "variant", getVariant());
}

CSwdlString CEmergencySwdlDevCtrl::getReleasePath()
{
    CSwdlString result;
    CASWDLMetaInfo* pMetaInfo = getMetaInfo();
    CSwdlString release(pMetaInfo->getValue("[common]", "release"));
    CSwdlString section;
    UInt32 index = 1;
    CSwdlString name;
    do
    {
        section = "[";
        section << "common_Release_" << index << "]";
        ++index;
        name = pMetaInfo->getValue(section, "name");
        if (!name.isEmpty())
        {
            CSwdlString path(pMetaInfo->getValue(section, "path"));
            if (path.isEmpty())
            {
#line 1406
                doCheapAssert(__LINE__, HB_SOURCE_FILE);
                continue;
            }
            if (!isVariantFiltered(section) && !isRegionFiltered(section))
            {
                result = path;
                break;
            }
        }
    } while (!name.isEmpty());
    return result;
}

void CEmergencySwdlDevCtrl::checkNextRelease()
{
    printf("SWDL: CheckNextRelease\n");
    CSwdlString path(getReleasePath());
    if (path.isEmpty())
    {
        if (!mountNextMedium())
        {
            finish(0);
        }
    }
    else
    {
        spFileAccess->setPath(spFileAccess->getPath() + "/" + path);
        openMetaInfo();
    }
}

bool CEmergencySwdlDevCtrl::checkRegion()
{
    if (getMetaInfo()->hasKey("skipCheckRegion") || isRegionIgnored())
    {
        return true;
    }
    CSwdlString region(getRegion());
    CSPEmergencySwdlDevCtrlStub::setRegion(region.getString());
    region = region.toUpper();
    if (region == "<unknown>")
    {
        return false;
    }
    CSwdlVector<CSwdlString> regions(1, 1);
    regions.shrink();
    UInt8 index = 1;
    CSwdlString entry;
    do
    {
        CSwdlString key("region");
        if (index > 1)
        {
            key << index;
        }
        ++index;
        entry = getMetaInfo()->getValue("[common]", key);
        if (entry.length() != 0)
        {
            entry = entry.toUpper();
            regions.append(entry);
        }
    } while (entry.length() != 0);
    if (isRegionIgnored() && regions.find(region) == -1)
    {
        return false;
    }
    return true;
}

bool CEmergencySwdlDevCtrl::checkVariant()
{
    if (getMetaInfo()->hasKey("skipCheckSignatureAndVariant"))
    {
        return true;
    }
    CSwdlVector<CSwdlString> variants(1, 1);
    variants.shrink();
    UInt8 index = 1;
    CSwdlString entry;
    do
    {
        CSwdlString key("variant");
        if (index > 1)
        {
            key << index;
        }
        ++index;
        entry = getMetaInfo()->getValue("[common]", key);
        if (entry.length() != 0)
        {
            entry = entry.toUpper();
            variants.append(entry);
        }
    } while (entry.length() != 0);
    if (variants.getSize() > 0)
    {
        CSwdlString variant(getVariant());
        if (variants.find(variant) == -1)
        {
            return false;
        }
    }
    else
    {
        return false;
    }
    CSwdlString layout("[MU");
    layout << getVariant() << "\\IMAGELAYOUT\\";
    CASWDLMetaInfo* pMetaInfo = getMetaInfo();
    CSwdlString section;
    Int32 i = 0;
    do
    {
        section = pMetaInfo->getSection(i);
        ++i;
        section = section.toUpper();
    } while (section.length() != 0 && !section.startsWith(layout));
    if (section.length() == 0)
    {
        printf("Imagelayout %s not found\n", layout.getBuffer());
    }
    return section.length() != 0;
}

void CEmergencySwdlDevCtrl::parseMetaInfo()
{
    printf("SWDL: parse metainfo\n");
    Int32 line = 0;
    if (getMetaInfo()->parse(mpBuffer, mFileSize, line))
    {
        printf("SWDL: parse failed\n");
        continueAfterMetaInfoError(2);
    }
    else if ((!mUseUpdateFile && usesSubDirs()) || (mSubDirIndex > 0 && !hasFpgaImage()))
    {
        printf("SWDL: check next subdir\n");
        checkNextSubDir();
    }
    else if (!mUseUpdateFile && isReleaseList())
    {
        printf("SWDL: check next release\n");
        checkNextRelease();
    }
    else if (!checkMetaInfoChecksum())
    {
        continueAfterMetaInfoError(18);
    }
    else if (!checkVariant())
    {
        printf("SWDL: check signature and variant failed\n");
        continueAfterMetaInfoError(4);
    }
    else if (!checkRegion())
    {
        continueAfterMetaInfoError(3);
    }
    else
    {
        printf("SWDL: use metainfo\n");
        useMetaInfo();
    }
}

void CEmergencySwdlDevCtrl::onRead(Int32, UInt32 count)
{
    CSPEmergencySwdlDevCtrlStub::setFileAccessStatus(false);
    mFileTimer.stop();
    mFileAccessTimer.stop();
    printf("SWDL: read finished (%u, %u)\n", count, mBytesRead);
    if (mBytesRead == 0 && !mIsMetaInfoRead)
    {
#line 832
        HB_CHEAP_ASSERT(mFileSize >= 4);
        HB_CHEAP_ASSERT(count >= 4);
        mFirstWord = (static_cast<char>(mpBuffer[3]) << 24) | (mpBuffer[2] << 16) | (mpBuffer[1] << 8) | mpBuffer[0];
    }
    mBytesRead += count;
    if (mBytesRead < mFileSize)
    {
        UInt32 size = mFileSize - mBytesRead;
        if (size > 0x80000)
        {
            size = 0x80000;
        }
        CSPEmergencySwdlDevCtrlStub::setFileAccessType(false);
        mFileTimer.start(30000, 1);
        mRequestID = spFileAccess->read(mpBuffer + mBytesRead, 1, size, mFileHandle, 0x100);
        if (mIsErased)
        {
            CSPEmergencySwdlDevCtrlStub::setPhase(1);
            CSPEmergencySwdlDevCtrlStub::setProgress(static_cast<UInt8>(static_cast<double>(mBytesRead) / static_cast<double>(mFileSize) * 100.0));
        }
    }
    else
    {
        spFileAccess->close(mFileHandle);
        mFileHandle = -1;
        if (mIsMetaInfoRead)
        {
            mFileRequest = 0;
            parseMetaInfo();
        }
        else if (mIsErased)
        {
            mIsErased = false;
            programFlash();
        }
        else
        {
            mIsFileRead = true;
        }
    }
}

void CEmergencySwdlDevCtrl::getChecksums(THBVector<UInt32>& checksums)
{
    CASWDLMetaInfo* pMetaInfo = getMetaInfo();
    checksums.resize(0, 0);
    if (!pMetaInfo->hasKey("skipCRC"))
    {
        CSwdlString value;
        CSwdlString key;
        UInt32 index = 0;
        while (true)
        {
            key = "CheckSum";
            if (index != 0)
            {
                key << index;
            }
            bool hasChecksum = pMetaInfo->getValue(getDeviceName(), getImageName(), getHwIndex(), 0,
                getUpdateType(getImageName()), key, value);
            if (!hasChecksum)
            {
                break;
            }
            ++index;
            UInt32 checksum = 0;
            sscanf(value.getBuffer(), "%x", &checksum);
            checksums.push_back(checksum);
        }
    }
}

void CEmergencySwdlDevCtrl::verifyFlash()
{
    mStep = STEP_VERIFY;
    CSPEmergencySwdlDevCtrlStub::setPhase(5);
    CSPEmergencySwdlDevCtrlStub::setProgress(0);
    THBVector<UInt32> checksums;
    getChecksums(checksums);
    CSwdlFlashParam param(CSwdlFlashParam::VERIFY, mImageAddress, mFileSize, 0, &checksums, mFirstWord);
    mFlashThread = param.start(sFlashThreadName.getBuffer());
    if (mFlashThread == HBOSTypes::noThreadContextID)
    {
        finish(21);
    }
    mIsFlashing = true;
}

bool CEmergencySwdlDevCtrl::startScripts()
{
    CSwdlString step;
    step << "[MU" << mHwVariant + 9300 << "\\0\\dummy\\" << getHwIndex() << "\\default\\application]=DONE;1;default;2";
    CHBStringVector steps;
    steps.push_back(step.getString());
    mpScriptManager = new CASWDLScriptManager;
#line 2180
    HB_CHEAP_ASSERT(mpScriptManager != 0);
    mpScriptManager->queue(1, steps);
    if (mpScriptManager->run(false))
    {
        mScriptTimer.start(1000, -1);
        return true;
    }
    return false;
}

void CEmergencySwdlDevCtrl::runScripts()
{
    restartEfsDriver(true);
    remountEfs();
    extractFiles();
    if (!startScripts())
    {
        finishScripts();
    }
}

bool CEmergencySwdlDevCtrl::readUpdateFile(CSwdlString const& path)
{
    mUpdateLines.clear();
    mUpdateLines.shrink();
    CSwdlString fileName(getUpdateFileName());
    if (!path.isEmpty())
    {
        fileName = path;
    }
    CSwdlFileIn file;
    if (file.open(fileName, true, true))
    {
        CSwdlString line;
        UInt32 checksum = 0;
        bool isCrcSkipped = false;
        while (file.readLine(line))
        {
            printf("update.txt: %s\n", line.getBuffer());
            mUpdateLines.append(line);
            if (line.startsWith("CRC = "))
            {
                sscanf(line.getBuffer(), "CRC = %x", &checksum);
            }
            else if (line == "skipCrc = true")
            {
                isCrcSkipped = true;
            }
        }
        file.close();
        CSwdlCrc32 crc(true);
        for (Int32 i = 0; i < mUpdateLines.getSize(); ++i)
        {
            CHBString const& text = mUpdateLines[i].getString();
            bool isChecksum = text.find("CRC = ") == text.getStart();
            if (!isChecksum)
            {
                for (UInt32 j = 0; j < text.getLength(); ++j)
                {
                    crc.add(text[j]);
                }
                crc.add('\n');
            }
        }
        if (!isCrcSkipped && crc.getValue() != checksum)
        {
#line 2255
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
            printf("CRC wrong: %x %x\n", crc.getValue(), checksum);
            mUpdateLines.clear();
            return false;
        }
        return true;
    }
    return false;
}

void CEmergencySwdlDevCtrl::start()
{
    if (!mUseDefaultInfo && !CASWDLFpgaPersistenceInfo::search(0x40000, mInfo))
    {
        finish(9);
        return;
    }
    if (!mInfo.isValid())
    {
        finish(11);
        return;
    }
    printf("FPGA info header %s\n", mInfo.mMagic);
    printf("FPGA info version %u\n", mInfo.mVersion);
    printf("FPGA info variant %s\n", mInfo.mVariant);
    printf("FPGA info HW index MU %s\n", mInfo.mHwIndex);
    printf("FPGA info region %s\n", mInfo.mRegion);
    printf("FPGA info step %u\n", mInfo.mStep);
    printf("FPGA info HW index IT %u\n", mInfo.mITHwIndex);
    printf("FPGA info ignore region/variant %d\n", mInfo.mIgnoreRegionVariant);
    printf("FPGA info loop %d\n", mInfo.mLoop);
    printf("FPGA info repeat %u\n", mInfo.mRepeat);
    printf("FPGA info CRC %x\n", mInfo.mChecksum);
    if (mInfo.mStep != 0)
    {
        mMetaInfoPath << mInfo.mStep;
    }
    if (extractUpdateFile())
    {
        printf("Use update.txt from FPGA\n");
        mUseUpdateFile = true;
        mUpdateFileName = "/dev/shmem/SWDL_update.txt";
        readUpdateFile("/dev/shmem/SWDL_update.txt");
    }
    else if (copyUpdateFile())
    {
        printf("Use update.txt from persistence\n");
        mUseUpdateFile = true;
        mUpdateFileName = "/dev/shmem/SWDL_update.txt";
        readUpdateFile("/dev/shmem/SWDL_update.txt");
    }
    else
    {
        printf("Don't use update.txt\n");
    }
    sDeviceName = CSwdlString("MU") + getVariant();
    CSPEmergencySwdlDevCtrlStub::setDeviceName(sDeviceName.getString());
    startMount();
}

void CEmergencySwdlDevCtrl::startFpgaInit()
{
    initFpga();
    mInitFpga = false;
    start();
}

void CEmergencySwdlDevCtrl::onFinished()
{
#line 352
    HB_CHEAP_ASSERT(mIsFlashing);
    HB_CHEAP_ASSERT(mFlashThread != HBOSTypes::noThreadContextID);
    CHBThread::join(mFlashThread);
    mFlashThread = HBOSTypes::noThreadContextID;
    mIsFlashing = false;
    if (getResult() > 0)
    {
#line 361
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        restartEfsDriver(true);
        finish(convertFlashError(getResult()));
        return;
    }
    CSPEmergencySwdlDevCtrlStub::setProgress(getPercent());
    if (mInitFpga)
    {
        startFpgaInit();
        return;
    }
    if (mStep == STEP_ERASE)
    {
        if (mIsFileRead)
        {
            mIsFileRead = false;
            programFlash();
        }
        else
        {
            mIsErased = true;
        }
    }
    else if (mStep == STEP_PROGRAM)
    {
        verifyFlash();
    }
    else if (mStep == STEP_VERIFY)
    {
        ++mImageIndex;
        if (!mIsFpgaUpdate)
        {
            if (!updateNextImage())
            {
                runScripts();
            }
        }
        else
        {
            restartEfsDriver(true);
            if (getMetaInfo()->hasKey("ForceIocUpdateFromEmergency"))
            {
                printf("Found tag 'ForceIocUpdateFromEmergency'\n");
                CSwdlFileOut out;
                CSwdlFileIn in;
                UInt8 count = 0;
                while (!in.isDirectory("/HBpersistence/SWDL", false) && count < 50)
                {
                    printf("/HBpersistence/SWDL not found!\n");
                    out.createDirectory("/HBpersistence/SWDL");
                    sleepMs(25);
                    ++count;
                }
#line 422
                HB_CHEAP_ASSERT(in.isDirectory("/HBpersistence/SWDL", false));
                CSwdlString fileName(getUpdateFileName());
                out.create(fileName);
                out.open(fileName, true);
                out.writeText("MetafileCRC = skip\n");
                out.writeText("Source = CD\n");
                out.writeText("Path = /\n");
                out.writeText("Use DSIv2 = true\n");
                CSwdlString step;
                step << "[MuIOC\\0\\Main\\" << getHwIndex() << "\\default\\bootloader]=TODO;1\n";
                out.writeText(step);
                step = "";
                step << "[MuIOC\\0\\Main\\" << getHwIndex() << "\\default\\application]=TODO;1\n";
                out.writeText(step);
            }
            CSPEmergencySwdlDevCtrlStub::sendFinished(true);
        }
    }
    else
    {
#line 449
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
}

void CEmergencySwdlDevCtrl::startUpdate(UInt8 const& hwIndex, UInt8 const& hwVariant)
{
    printf("SWDL: startUpdate HW index %u, variant %u\n", hwIndex, hwVariant + 9300);
    sHwIndex = hwIndex;
    mHwVariant = hwVariant;
    CSPEmergencySwdlDevCtrlStub::setPhase(4);
    if (isFpgaInitNeeded())
    {
        mInitFpga = true;
        eraseFpga();
    }
    else
    {
        start();
    }
}

CEmergencySwdlDevCtrl::CEmergencySwdlDevCtrl()
    : CGProgressCtrl(1),
      mImages(1, 1),
      mImageIndex(0),
      mFlashThread(HBOSTypes::noThreadContextID),
      mUseUpdateFile(false),
      mIsMetaInfoRead(false),
      mFileRequest(0),
      mFileHandle(-1),
      mFileSize(0),
      mImageAddress(0),
      mpBuffer(0),
      mBufferSize(0),
      mSource(this),
      mpImageManager(0),
      mStep(STEP_NONE),
      mIsFlashing(false),
      mIsErased(false),
      mIsFileRead(false),
      mIsFpgaUpdate(false),
      mFirstWord(0),
      mHwVariant(0),
      mMedia(1, 1),
      mMediumIndex(0),
      mUseDefaultInfo(false),
      mInitFpga(false),
      mEraseOrphanedHeaders(false),
      mFileTimer(*this, "EmergencyDevCtrl"),
      mFileAccessTimer(*this, "EmergencyDevCtrlFileAccess"),
      mScriptTimer(*this, "EmergencyScript"),
      mBytesRead(0),
      mpScriptManager(0),
      mUpdateLines(1, 1),
      mReserved1(0),
      mIsRegionValid(false),
      mSubDirIndex(0)
{
    CASWDLEmergencySourceEventClient::registerClient(this);
    mpFileAccessEvent = new CASWDLEmergencyProcessFileAccessEvent(this);
#line 98
    HB_CHEAP_ASSERT(mpFileAccessEvent != 0);
#line 99
    spFileAccess = new CASWDLEmergencyFSFileAccess(this, mpFileAccessEvent);
    HB_CHEAP_ASSERT(spFileAccess != 0);
    mSource.setFileAccess(spFileAccess);
    mMedia.append(MEDIUM_USB);
    mMedia.append(MEDIUM_SD1);
    mMedia.append(MEDIUM_SD2);
    mMedia.append(MEDIUM_CD);
}

CHBVersion CEmergencySwdlDevCtrl::getVersion() const
{
    return CHBVersion(0, 5);
}

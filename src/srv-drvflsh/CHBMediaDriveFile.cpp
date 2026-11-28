#include <string.h>
#include "CHBMediaDriveFile.h"
#include "CHBMediaDriveVerboseOutput.h"

const char *CHBMediaDriveFile::sOptions[eOptionsMax] = {"ab", "rb", "wb", "r+b"};

CHBMediaDriveFile::CHBMediaDriveFile()
    : mpFile(0)
{
    memset(mFileName, 0, sizeof(mFileName));
}

CHBMediaDriveFile::~CHBMediaDriveFile()
{
    close();
}

bool CHBMediaDriveFile::close()
{
    bool ret = false;
    if (isOpened() == true && fclose(mpFile) == 0) {
        ret = true;
        mpFile = 0;
    }
    return ret;
}

bool CHBMediaDriveFile::open(const char *name, EXOptions option)
{
    if (name != 0 && option != eOptionsMax) {
        if (isOpened() == true) {
            fclose(mpFile);
            mpFile = 0;
        }
        unsigned int length = strlen(name);
        if (length < sizeof(mFileName) - 1) {
            strncpy(mFileName, name, length);
            mFileName[length] = 0;
            mpFile = fopen(mFileName, sOptions[option]);
        }
    }
    return isOpened();
}

bool CHBMediaDriveFile::seek(int offset, EXSeekOrigin origin)
{
    bool ret = false;
    if (isOpened() == true) {
        int whence = SEEK_CUR;
        switch (origin) {
        case eBegin:
            whence = SEEK_SET;
            break;
        case eEnd:
            whence = SEEK_END;
            break;
        default:
            break;
        }
        ret = fseek(mpFile, offset, whence) == 0;
    }
    return ret;
}

unsigned int CHBMediaDriveFile::read(unsigned int size, unsigned char *buffer)
{
    unsigned int ret = 0;
    if (isOpened() == true && buffer != 0)
        ret = fread(buffer, 1, size, mpFile);
    else
        HBVERBOSE("read result: isOpened = %d, buf = %p", isOpened(), buffer);
    return ret;
}

unsigned int CHBMediaDriveFile::write(unsigned int size, const unsigned char *buffer)
{
    unsigned int ret = 0;
    if (isOpened() == true && buffer != 0)
        ret = fwrite(buffer, 1, size, mpFile);
    return ret;
}

bool CHBMediaDriveFile::flush()
{
    bool ret = false;
    if (isOpened() == true)
        ret = fflush(mpFile) == 0;
    return ret;
}

bool CHBMediaDriveFile::isErrorSet() const
{
    bool ret = false;
    if (isOpened() == true)
        ret = ferror(mpFile) != 0;
    return ret;
}

long CHBMediaDriveFile::getPosition() const
{
    long ret = -1;
    if (isOpened() == true)
        ret = ftell(mpFile);
    return ret;
}

long CHBMediaDriveFile::getSize()
{
    long size = -1;
    if (isOpened() == true) {
        long position = ftell(mpFile);
        if (position != -1 && fseek(mpFile, 0, SEEK_END) == 0) {
            size = ftell(mpFile);
            if (fseek(mpFile, position, SEEK_SET) != 0)
                size = -1;
        }
    }
    return size;
}

bool CHBMediaDriveFile::atEOF() const
{
    bool ret = true;
    if (isOpened() == true)
        ret = feof(mpFile) != 0;
    return ret;
}

bool CHBMediaDriveFile::remove(const char *name)
{
    bool ret = false;
    if (name != 0)
        ret = ::remove(name) == 0;
    return ret;
}

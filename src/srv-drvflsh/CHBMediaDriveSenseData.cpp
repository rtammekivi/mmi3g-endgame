#include <string.h>
#include "CHBMediaDriveSenseData.h"

const unsigned int CHBMediaDriveSenseData::msDefaultDataSize = 18;

CHBMediaDriveSenseData::CHBMediaDriveSenseData()
    : mSize(msDefaultDataSize)
{
    mpData = new unsigned char[msDefaultDataSize];
}

CHBMediaDriveSenseData::CHBMediaDriveSenseData(unsigned int size)
    : mSize(size)
{
    mpData = new unsigned char[size];
}

CHBMediaDriveSenseData::~CHBMediaDriveSenseData()
{
    delete[] mpData;
}

void CHBMediaDriveSenseData::setData(const unsigned char *data, unsigned int size)
{
    if (data != 0 && size != 0) {
        unsigned int length = size;
        if (length > mSize)
            length = mSize;
        memcpy(mpData, data, length);
    } else {
        memset(mpData, 0, mSize);
    }
}

bool CHBMediaDriveSenseData::isValid() const
{
    if (mSize == 0)
        return false;
    return (mpData[0] & 0x80) != 0;
}

const unsigned char *CHBMediaDriveSenseData::getAdditionalData() const
{
    if (mSize > 18)
        return mpData + 18;
    return 0;
}

unsigned char CHBMediaDriveSenseData::getSenseKey() const
{
    if (mSize > 2)
        return mpData[2] & 0x0f;
    return 0;
}

unsigned char CHBMediaDriveSenseData::getAdditionalSenseCode() const
{
    if (mSize > 12)
        return mpData[12];
    return 0;
}

unsigned char CHBMediaDriveSenseData::getAdditionalSenseCodeQualifier() const
{
    if (mSize > 13)
        return mpData[13];
    return 0;
}

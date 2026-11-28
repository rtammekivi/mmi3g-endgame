#include <string.h>
#include "CHBMediaDriveInquiryInfo.h"

CHBMediaDriveInquiryInfo::CHBMediaDriveInquiryInfo()
    : mSize(msDefaultDataSize)
{
    mpData = new unsigned char[msDefaultDataSize];
}

CHBMediaDriveInquiryInfo::CHBMediaDriveInquiryInfo(unsigned int size)
    : mSize(size)
{
    mpData = new unsigned char[size];
}

CHBMediaDriveInquiryInfo::~CHBMediaDriveInquiryInfo()
{
    if (mpData != 0)
        delete[] mpData;
}

void CHBMediaDriveInquiryInfo::setData(const unsigned char *data, unsigned int size)
{
    bool valid = (data != 0 && size != 0);
    if (valid) {
        if (size > mSize)
            size = mSize;
        memcpy(mpData, data, size);
    } else
        memset(mpData, 0, mSize);
}

CHBMediaDriveString CHBMediaDriveInquiryInfo::getVendorId() const
{
    CHBMediaDriveString vendorId("");
    if (mSize > 15) {
        vendorId = CHBMediaDriveString((const char *)mpData, 8, 8).trim();
    }
    return vendorId;
}

CHBMediaDriveString CHBMediaDriveInquiryInfo::getProductId() const
{
    CHBMediaDriveString productId("");
    if (mSize > 31) {
        productId = CHBMediaDriveString((const char *)mpData, 16, 16).trim();
    }
    return productId;
}

CHBMediaDriveString CHBMediaDriveInquiryInfo::getRevisionLevel() const
{
    CHBMediaDriveString revisionLevel("");
    if (mSize > 35) {
        revisionLevel = CHBMediaDriveString((const char *)mpData, 32, 4).trim();
    }
    return revisionLevel;
}

CHBMediaDriveInquiryInfo::CHBMediaDriveInquiryInfo(const CHBMediaDriveInquiryInfo &other)
    : mSize(other.mSize), mpData(0)
{
    mpData = new unsigned char[mSize];
    if (mpData != 0)
        memcpy(mpData, other.mpData, other.mSize);
}

CHBMediaDriveInquiryInfo &CHBMediaDriveInquiryInfo::operator=(const CHBMediaDriveInquiryInfo &other)
{
    if (this != &other) {
        if (mSize != other.mSize) {
            if (mpData != 0)
                delete[] mpData;
            mSize = other.mSize;
            mpData = new unsigned char[mSize];
        }
        if (mpData != 0)
            memcpy(mpData, other.mpData, other.mSize);
    }
    return *this;
}

const unsigned int CHBMediaDriveInquiryInfo::msDefaultDataSize;

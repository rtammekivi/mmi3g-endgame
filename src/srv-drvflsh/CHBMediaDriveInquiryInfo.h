#ifndef CHBMEDIADRIVEINQUIRYINFO_H
#define CHBMEDIADRIVEINQUIRYINFO_H

#include "CHBMediaDriveString.h"

class CHBMediaDriveInquiryInfo
{
public:
    CHBMediaDriveInquiryInfo();
    CHBMediaDriveInquiryInfo(unsigned int size);
    CHBMediaDriveInquiryInfo(const CHBMediaDriveInquiryInfo &other);
    virtual ~CHBMediaDriveInquiryInfo();

    CHBMediaDriveInquiryInfo &operator=(const CHBMediaDriveInquiryInfo &other);
    void setData(const unsigned char *data, unsigned int size);
    CHBMediaDriveString getVendorId() const;
    CHBMediaDriveString getProductId() const;
    CHBMediaDriveString getRevisionLevel() const;

    unsigned int getSize() const { return mSize; }
    unsigned char *getData() const { return mpData; }

    static const unsigned int msDefaultDataSize = 0x3a;

private:
    unsigned int mSize;
    unsigned char *mpData;
};

#endif

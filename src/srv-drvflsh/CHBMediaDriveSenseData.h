#ifndef CHBMEDIADRIVESENSEDATA_H
#define CHBMEDIADRIVESENSEDATA_H

class CHBMediaDriveSenseData
{
public:
    CHBMediaDriveSenseData();
    CHBMediaDriveSenseData(unsigned int size);
    virtual ~CHBMediaDriveSenseData();

    void setData(const unsigned char *data, unsigned int size);
    bool isValid() const;
    const unsigned char *getAdditionalData() const;
    unsigned char getSenseKey() const;
    unsigned char getAdditionalSenseCode() const;
    unsigned char getAdditionalSenseCodeQualifier() const;

    unsigned int getSize() const { return mSize; }
    unsigned char *getData() const { return mpData; }

    static const unsigned int msDefaultDataSize;

private:
    unsigned int mSize;
    unsigned char *mpData;
};

#endif

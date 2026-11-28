#ifndef CHBMEDIADRIVESTRING_H
#define CHBMEDIADRIVESTRING_H

class CHBMediaDriveString
{
public:
    CHBMediaDriveString();
    CHBMediaDriveString(const char *s);
    CHBMediaDriveString(const char *s, unsigned int offset, unsigned int length);
    CHBMediaDriveString(const CHBMediaDriveString &other);
    virtual ~CHBMediaDriveString();

    bool operator==(const CHBMediaDriveString &other) const;
    CHBMediaDriveString &operator=(const CHBMediaDriveString &other);
    void subString(const char *s, unsigned int offset, unsigned int length);
    CHBMediaDriveString trim() const;
    const char *getBuffer() const;
    const char *c_str() const { return mpBuffer != 0 ? mpBuffer : mpsEmptyString; }

    static const char *const mpsEmptyString;

private:
    char *mpBuffer;
};

#endif

#ifndef CHBMEDIADRIVEFILE_H
#define CHBMEDIADRIVEFILE_H

#include <stdio.h>

class CHBMediaDriveFile
{
public:
    enum EXOptions
    {
        eAppend,
        eRead,
        eWrite,
        eReadWrite,
        eOptionsMax
    };

    enum EXSeekOrigin
    {
        eBegin,
        eCurrent,
        eEnd
    };

    CHBMediaDriveFile();
    virtual ~CHBMediaDriveFile();

    bool close();
    bool open(const char *name, EXOptions option);
    bool seek(int offset, EXSeekOrigin origin);
    unsigned int read(unsigned int size, unsigned char *buffer);
    unsigned int write(unsigned int size, const unsigned char *buffer);
    bool flush();
    bool isErrorSet() const;
    long getPosition() const;
    long getSize();
    bool atEOF() const;
    bool isOpened() const { return mpFile != 0; }

    static bool remove(const char *name);

    static const char *sOptions[eOptionsMax];

private:
    FILE *mpFile;
    char mFileName[0x100];
};

#endif

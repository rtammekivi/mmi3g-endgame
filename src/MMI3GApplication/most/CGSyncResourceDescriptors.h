#ifndef CGSYNCRESOURCEDESCRIPTORS_H
#define CGSYNCRESOURCEDESCRIPTORS_H

#include "CGRPMJob.h"

#pragma interface

class CSyncChannelNumbers {
public:
    int count() const { return m_count; }
    const unsigned char &operator[](int index) const __asm__("FUN_08085ec0");

private:
    int m_count;
    int m_4[3];
};

class CGSyncChannelResourceDescriptor : public CResourceDescriptorBase {
public:
    int serialize(unsigned char *data, int size) __asm__("FUN_0904a5d4");

private:
    unsigned short m_application;
    CSyncChannelNumbers m_channels;
    unsigned char m_delay;
};

class CGSyncSinkResourceDescriptor : public CResourceDescriptorBase {
public:
    int serialize(unsigned char *data, int size) __asm__("FUN_0904a808");
    void printDescription() __asm__("FUN_0904a874");

private:
    unsigned short m_application;
    unsigned m_sourceKey;
    unsigned m_sinkKey;
};

#endif

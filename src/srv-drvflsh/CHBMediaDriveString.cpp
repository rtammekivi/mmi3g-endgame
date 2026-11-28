#include <stdlib.h>
#include <string.h>
#include "CHBMediaDriveString.h"

CHBMediaDriveString::CHBMediaDriveString()
    : mpBuffer(0)
{
}

CHBMediaDriveString::CHBMediaDriveString(const char *s)
    : mpBuffer(0)
{
    if (s != 0)
        mpBuffer = strdup(s);
}

CHBMediaDriveString::~CHBMediaDriveString()
{
    if (mpBuffer != 0) {
        free(mpBuffer);
        mpBuffer = 0;
    }
}

bool CHBMediaDriveString::operator==(const CHBMediaDriveString &other) const
{
    if (mpBuffer == 0)
        return false;
    return strcmp(mpBuffer, other.mpBuffer) == 0;
}

CHBMediaDriveString &CHBMediaDriveString::operator=(const CHBMediaDriveString &other)
{
    if (this != &other) {
        if (mpBuffer != 0) {
            free(mpBuffer);
            mpBuffer = 0;
        }
        mpBuffer = strdup(other.mpBuffer);
    }
    return *this;
}

CHBMediaDriveString::CHBMediaDriveString(const CHBMediaDriveString &other)
    : mpBuffer(0)
{
    if (other.mpBuffer != 0)
        mpBuffer = strdup(other.mpBuffer);
}

void CHBMediaDriveString::subString(const char *s, unsigned int offset, unsigned int length)
{
    if (mpBuffer != 0) {
        free(mpBuffer);
        mpBuffer = 0;
    }
    if (s != 0) {
        mpBuffer = (char *)malloc(length + 1);
        if (mpBuffer != 0) {
            memset(mpBuffer, 0, length + 1);
            memcpy(mpBuffer, s + offset, length);
        }
    }
}

CHBMediaDriveString CHBMediaDriveString::trim() const
{
    CHBMediaDriveString result;
    if (mpBuffer != 0) {
        unsigned int end = strlen(mpBuffer) - 1;
        unsigned int start = 0;
        while (start < end && mpBuffer[start] == ' ')
            start++;
        while (end >= start && mpBuffer[end] == ' ')
            end--;
        result = CHBMediaDriveString(mpBuffer, start, end - start + 1);
    }
    return result;
}

CHBMediaDriveString::CHBMediaDriveString(const char *s, unsigned int offset, unsigned int length)
    : mpBuffer(0)
{
    subString(s, offset, length);
}

const char *CHBMediaDriveString::getBuffer() const
{
    return mpBuffer;
}

const char *const CHBMediaDriveString::mpsEmptyString = "";

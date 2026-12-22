#ifndef CLWTSDSDATACOLLECTOR_H
#define CLWTSDSDATACOLLECTOR_H

#pragma interface

#include "CISLitText.h"

class ILwtSDSDataCollector {
public:
    ILwtSDSDataCollector();
    virtual ~ILwtSDSDataCollector();
    virtual int getData(int type, char *buffer, int size) = 0;
    virtual int moveToFirst() = 0;
    virtual int moveToNext() = 0;
};

class CLwtSDSDataCollectorBase : public ILwtSDSDataCollector {
public:
    enum {
        ColumnText = 0,
        ColumnPhoneme = 1,
        ColumnIdentifier = 2,
        ColumnPoiIdentifier = 3,
        ColumnDirection = 4,
        ColumnDistance = 5,
        ColumnPosition = 6,
        ColumnIcon = 7,
        ColumnOrthographicTile = 8,
        ColumnPhonemeTile = 9,
        ColumnNumber = 10,
        ColumnStatistics = 11,
        ColumnCategory = 12
    };

    CLwtSDSDataCollectorBase();
    virtual ~CLwtSDSDataCollectorBase();

    int encodeIdentifier(char *text, unsigned size, unsigned long long identifier) __asm__("FUN_08f0c8d0");
    unsigned long long decodeIdentifier(const char *text, int unusedBits) __asm__("FUN_08f0c990");
    int convertToUtf8(char *text, int size, char *buffer, int bufferSize) __asm__("FUN_08f0ca64");
    int writeIdentifier(char *text, int size, const CISLitLocation &location) __asm__("FUN_08f22ae8");
};

int formatPhoneme(char *text, int size, const char *phoneme, unsigned flags, const char *separator) __asm__("FUN_08f0c69c");

#endif

#include <stdlib.h>
#include "CHBMediaDriveCRC.h"

CHBMediaDriveCRC::~CHBMediaDriveCRC()
{
    mCalcFunction = 0;
}

unsigned int CHBMediaDriveCRC::invertBitOrder(unsigned int value, unsigned int bits)
{
    unsigned int result = 0;
    unsigned int mask = 1;
    for (unsigned int bit = 1 << (bits - 1); bit != 0; bit >>= 1) {
        if (value & mask)
            result |= bit;
        mask <<= 1;
    }
    return result;
}

void CHBMediaDriveCRC::clearCRC()
{
    if (!mReflected)
        mCRC = mInit ^ mFinalXor;
    else
        mCRC = invertBitOrder(mInit, mWidth) ^ mFinalXor;
}

CHBMediaDriveCRC::CHBMediaDriveCRC(CRCTypes type)
    : mCRC(0), mInit(0), mFinalXor(0), mWidth(0), mReflected(false), mCalcFunction(0)
{
    for (unsigned int i = 0; i < 6 && mCalcFunction == 0; i++) {
        if (type == mCRCCalcFunctions[i].type) {
            mCalcFunction = mCRCCalcFunctions[i].function;
            mInit = mCRCCalcFunctions[i].init;
            mFinalXor = mCRCCalcFunctions[i].finalXor;
            mWidth = mCRCCalcFunctions[i].width;
            mReflected = mCRCCalcFunctions[i].reflected;
        }
    }
    clearCRC();
}

void CHBMediaDriveCRC::calcCRC(const CHBCRCLookupTable &table, const unsigned char *data, unsigned int size)
{
    if (data != 0) {
        unsigned int i = 0;
        unsigned int crc = mCRC ^ mFinalXor;
        unsigned int index = 0;
        while (size > i) {
            if (mReflected == 1) {
                index = crc & 0xff;
                crc >>= 8;
            } else {
                index = crc >> (mWidth - 8);
                index &= 0xff;
                crc <<= 8;
            }
            index ^= data[i];
            crc ^= table.getValue(index);
            i++;
        }
        mCRC = (crc ^ mFinalXor) & (0xffffffff >> (32 - mWidth));
    }
}

void CHBMediaDriveCRC::calcSum(const unsigned char *data, unsigned int size)
{
    if (data != 0) {
        const unsigned char *end = data + size;
        for (; end != data; data++)
            mCRC += *data;
        mCRC &= 0xffffffff >> (32 - mWidth);
    }
}

void CHBMediaDriveCRC::calcRightRotatedSum(const unsigned char *data, unsigned int size)
{
    if (data != 0) {
        const unsigned char *end = data + size;
        unsigned int carry = (mCRC & 1) << (mWidth - 1);
        for (; end != data; data++) {
            mCRC = (mCRC >> 1) | carry;
            mCRC += *data;
        }
        mCRC &= 0xffffffff >> (32 - mWidth);
    }
}

void CHBMediaDriveCRC::CHBCRCLookupTable::initTable(unsigned int polynom, unsigned int width, bool reflected)
{
    for (unsigned int i = 0; mSize > i; i++) {
        mpTable[i] = reflected ? invertBitOrder(i, 8) : i;
        mpTable[i] <<= width - 8;
        unsigned int topBit = 1 << (width - 1);
        for (unsigned int bit = 0; bit < 8; bit++) {
            if (mpTable[i] & topBit)
                mpTable[i] = (mpTable[i] << 1) ^ polynom;
            else
                mpTable[i] <<= 1;
        }
        if (reflected == 1)
            mpTable[i] = invertBitOrder(mpTable[i], width);
    }
}

void CHBMediaDriveCRC::calcCRC16(const unsigned char *data, unsigned int size)
{
    static CHBCRCLookupTable table(256, 0x1021, mWidth, mReflected);
    calcCRC(table, data, size);
}

void CHBMediaDriveCRC::calcCRC32(const unsigned char *data, unsigned int size)
{
    static CHBCRCLookupTable table(256, 0x04c11db7, mWidth, mReflected);
    calcCRC(table, data, size);
}

void CHBMediaDriveCRC::calcCRCXModem(const unsigned char *data, unsigned int size)
{
    static CHBCRCLookupTable table(256, 0x8404, mWidth, mReflected);
    calcCRC(table, data, size);
}

void CHBMediaDriveCRC::calcCRCZModem16(const unsigned char *data, unsigned int size)
{
    static CHBCRCLookupTable table(256, 0x1021, mWidth, mReflected);
    calcCRC(table, data, size);
}

CHBMediaDriveCRC::CHBCRCLookupTable::CHBCRCLookupTable(unsigned int size, unsigned int polynom, unsigned int width,
                                                       bool reflected)
    : mSize(size)
{
    mpTable = (unsigned int *)malloc(size << 2);
    initTable(polynom, width, reflected);
}

CHBMediaDriveCRC::CHBCRCLookupTable::~CHBCRCLookupTable()
{
    free(mpTable);
    mpTable = 0;
}

const CHBMediaDriveCRC::SCRCCalcFunction CHBMediaDriveCRC::mCRCCalcFunctions[6] = {
    {eCRC16, 0xffff, 0, 16, false, &CHBMediaDriveCRC::calcCRC16},
    {eCRC32, 0xffffffff, 0xffffffff, 32, true, &CHBMediaDriveCRC::calcCRC32},
    {eCRCXModem, 0xffff, 0, 16, true, &CHBMediaDriveCRC::calcCRCXModem},
    {eCRCZModem16, 0, 0, 16, false, &CHBMediaDriveCRC::calcCRCZModem16},
    {eSum, 0, 0, 16, false, &CHBMediaDriveCRC::calcSum},
    {eRightRotatedSum, 0, 0, 16, false, &CHBMediaDriveCRC::calcRightRotatedSum},
};

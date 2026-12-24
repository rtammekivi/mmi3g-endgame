#ifndef CDIAGPARAMETERS_H
#define CDIAGPARAMETERS_H

#pragma interface

#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;

extern "C" {
void *memcpy(void *to, const void *from, size_t size);
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
size_t strlen(const char *text);
int sprintf(char *to, const char *format, ...);
int absValue(int value) __asm__("FUN_0804cdac");
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum EDiagParameterType {
    DIAG_INVALID = 0,
    DIAG_INT8 = 2,
    DIAG_UINT8 = 3,
    DIAG_INT16 = 4,
    DIAG_UINT16 = 5,
    DIAG_INT32 = 6,
    DIAG_UINT32 = 7,
    DIAG_UINT24 = 8,
    DIAG_BYTE_ARRAY = 9,
    DIAG_UINT8_PTR = 10
};

enum EDiagByteOrder {
    DIAG_BIG_ENDIAN = 0,
    DIAG_LITTLE_ENDIAN = 1
};

EDiagByteOrder hostByteOrder() __asm__("FUN_08fd5d88");

class CDiagByteOrder {
public:
    CDiagByteOrder(EDiagByteOrder order);
    EDiagByteOrder get() const __asm__("FUN_08fd59f8");

private:
    EDiagByteOrder m_order;
};

enum EDiagOwnership {
    DIAG_SHARE_DATA = 0,
    DIAG_COPY_DATA = 1
};

class CDiagParameter {
public:
    CDiagParameter();
    CDiagParameter(signed char value);
    CDiagParameter(unsigned char value);
    CDiagParameter(short value);
    CDiagParameter(unsigned short value);
    CDiagParameter(int value);
    CDiagParameter(unsigned value);
    CDiagParameter(int value, int size);
    CDiagParameter(const CDiagParameter &other);
    CDiagParameter(size_t size, const unsigned char *data, EDiagOwnership ownership);
    ~CDiagParameter();
    CDiagParameter &operator=(const CDiagParameter &other) __asm__("FUN_08fd5ca4");
    EDiagParameterType type() const __asm__("FUN_08fd3b7c");
    unsigned length() const __asm__("FUN_08fd3b8c");
    const unsigned char *data() const __asm__("FUN_08fd3b9c");
    const unsigned char *shared() const __asm__("FUN_08fd59e8");
    signed char int8() const __asm__("FUN_08fd5980");
    unsigned char uint8() const __asm__("FUN_08fd5992");
    short int16() const __asm__("FUN_08fd59a4");
    unsigned short uint16() const __asm__("FUN_08fd59b6");
    int int32() const __asm__("FUN_08fd59c8");
    unsigned uint32() const __asm__("FUN_08fd59d8");
    int size() const __asm__("FUN_08fd5d14");
    unsigned char *serialize(unsigned char *to, const CDiagByteOrder &order) const __asm__("FUN_08fd5d98");
    const char *toString() const __asm__("FUN_08fd5f3c");
    int skip(int count) __asm__("FUN_08fd6104");

private:
    EDiagParameterType m_type;
    int m_value;
    size_t m_size;
    unsigned char *m_data;
    const unsigned char *m_shared;
    CDiagByteOrder m_order;
};

class CDiagParameterList {
public:
    CDiagParameterList();
    CDiagParameterList(const CDiagParameterList &other);
    ~CDiagParameterList();
    int count() const { return m_count; }
    const CDiagParameter &at(int index) const __asm__("FUN_08fd6378");
    CDiagParameter &at(int index) __asm__("FUN_08fd6818");
    void append(const CDiagParameter &parameter) __asm__("FUN_08fd6e14");
    void remove(int first, int last) __asm__("FUN_08fd6a00");
    void removeLast() __asm__("FUN_08fd62e0");

private:
    int m_count;
    int m_capacity;
    CDiagParameter *m_data;
    CDiagParameter m_default;
};

class CDiagDataBlocks;

class CDiagParameterSet {
public:
    CDiagParameterSet(int override);
    virtual ~CDiagParameterSet();
    int isOverride() const __asm__("FUN_08fd5970");

private:
    int m_override;
};

enum EDiagAccess {
    DIAG_BY_VALUE = 0,
    DIAG_RAW = 1
};

class CDiagParameters : public CDiagParameterSet {
public:
    CDiagParameters();
    CDiagParameters(int override, const CDiagDataBlocks *blocks);
    CDiagParameters(const CDiagParameters &other);
    virtual ~CDiagParameters();
    CDiagParameters &operator=(const CDiagParameters &other) __asm__("FUN_08fd48cc");
    virtual CDiagParameters *clone() const;
    virtual const char *toString() const;
    int size() const;
    unsigned count() const __asm__("FUN_08fd62d0");
    void serialize(unsigned char *to, const CDiagByteOrder &order) const __asm__("FUN_08fd648c");
    void serialize(unsigned char *to) const __asm__("FUN_08fd64e8");
    const CDiagParameter &parameter(unsigned short index, EDiagAccess access) const __asm__("FUN_08fd65b0");
    CDiagParameter &parameter(unsigned short index, EDiagAccess access) __asm__("FUN_08fd6850");
    signed char int8(unsigned short index) const __asm__("FUN_08fd6780");
    unsigned char uint8(unsigned short index) const __asm__("FUN_08fd6780");
    int int32(unsigned short index) const __asm__("FUN_08fd6760");
    int valueCount() const __asm__("FUN_08fd67a4");
    int skip(int count) __asm__("FUN_08fd6a78");
    int clip(int first, int last) __asm__("FUN_08fd6bb0");
    void append(signed char value) __asm__("FUN_08fd70fc");
    void append(unsigned char value) __asm__("FUN_08fd70c4");
    void append(short value) __asm__("FUN_08fd708c");
    void append(unsigned short value) __asm__("FUN_08fd7054");
    void append(int value) __asm__("FUN_08fd701c");
    void append(unsigned value) __asm__("FUN_08fd6fe4");
    void append(const CDiagParameter &parameter) __asm__("FUN_08fd6e14");
    void append(unsigned count, const unsigned char *bytes) __asm__("FUN_08fd6e2c");
    void append(unsigned size, const unsigned char *data, EDiagOwnership ownership) __asm__("FUN_08fd6e90");
    void setByteOrder(EDiagByteOrder order) __asm__("FUN_08fd62ac");
    int isIndexed() const __asm__("FUN_093b1afc");
    void setIndexed() __asm__("FUN_093b1b0c");
    void setArray() __asm__("FUN_093b1b1e");

private:
    CDiagParameterList m_list;
    int m_44;
    int m_48;
    CDiagByteOrder m_order;
};

#endif

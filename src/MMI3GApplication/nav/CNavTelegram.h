#ifndef CNAVTELEGRAM_H
#define CNAVTELEGRAM_H

class CNavBitStream {
public:
    void put(int value, int bits) __asm__("FUN_08e7d578");
    int finish() __asm__("FUN_08e7d614");

private:
    int m_0[6];
};

class CNavTelegram {
public:
    void begin() __asm__("FUN_093875f4");
    void begin(char *buffer, int size) __asm__("FUN_093875f4");
    int putText(const char *text, int length) __asm__("FUN_0938763c");
    int putWords(const int *words, int count) __asm__("FUN_093876f4");
    void put(int value, int bits) __asm__("FUN_08f33a5c");
    void putPair(int first, int firstBits, int second, int secondBits) __asm__("FUN_08f33c64");
    int finish() __asm__("FUN_08f33a3c");

protected:
    int m_0;
    int m_4;
    CNavBitStream m_stream;
};

class CNavTextTelegram : public CNavTelegram {
public:
    int encode() __asm__("FUN_08f33ab0");

private:
    const char *m_text;
    int m_length;
};

struct SNavRouteOptions {
    unsigned short m_number;
    unsigned char m_kind;
    unsigned char m_class;
    unsigned char m_level;
    unsigned char m_values[5];
};

class CNavOptionsTelegram : public CNavTelegram {
public:
    int encode() __asm__("FUN_08f33b60");

private:
    const SNavRouteOptions *m_options;
};

struct SNavManeuverFields {
    char m_0;
    char m_1;
    char m_2;
    char m_3;
    char m_4;
    char m_5;
    char m_6;
    char m_7;
    char m_8;
    char m_9;
    char m_10;
    short m_12;
};

class CNavManeuverTelegram : public CNavTelegram {
public:
    int encode() __asm__("FUN_08f33cc8");

private:
    const SNavManeuverFields *m_fields;
};

class CNavBlockTelegram : public CNavTelegram {
public:
    void encode() __asm__("FUN_08f34360");

private:
    const char *m_data;
    int m_size;
    int m_state;
    int m_position;
    int m_isCompressed;
};

struct SNavRouteInfo {
    int m_0;
    int m_source;
    int m_destination;
    int m_flags;
    int m_length;
    int m_time;
    int m_delay;
    int m_28[14];
    short m_84;
    char m_86[18];
    unsigned int m_kinds;
    char m_108[32];
    short m_140;
    short m_142;
    unsigned short m_ways;
    unsigned short m_146;
    unsigned short m_148;
    unsigned short m_150;
    unsigned short m_152;
    unsigned short m_154;
    unsigned short m_156;
    unsigned short m_158;
    unsigned short m_160;
    unsigned short m_162;
    unsigned short m_164;
    unsigned short m_166;
    unsigned short m_168;
    unsigned short m_170;
    char m_172[52];
    int m_wayList;
};

struct SNavRouteReference {
    int m_id;
    int m_kind;
    int m_index;
    int m_count;
};

class CNavRouteTelegram : public CNavTelegram {
public:
    enum { Head, Details, Ways, Done };
    enum { MaxWays = 24 };

    int encodeDetails() __asm__("FUN_08f344e4");
    int encodeHead() __asm__("FUN_08f34784");
    int encodeWays() __asm__("FUN_08f348d0");
    int encode() __asm__("FUN_08f34a14");
    int criteriaOf(int flags) __asm__("FUN_08f354a8");

private:
    void putField(int index, int value, int bits)
    {
        if (value) {
            put(index, 5);
            put(value, bits);
        }
    }

    const SNavRouteInfo *m_route;
    const SNavRouteReference *m_reference;
    int m_40;
    int m_state;
    int m_wayCount;
    int m_wayIndex;
};

class CNavNameTelegram : public CNavTelegram {
public:
    int encode() __asm__("FUN_08f34cec");

private:
    const char *m_name;
};

class CNavBinaryTelegram : public CNavTelegram {
public:
    int encode() __asm__("FUN_08f34eb8");

private:
    int m_kind;
    const signed char *m_data;
    int m_size;
    int m_id;
};

struct SNavDestinationEntry {
    enum { Coordinates = 264 };

    union {
        char m_text[128];
        struct {
            int m_country;
            int m_longitude;
            int m_latitude;
            int m_street;
            int m_number;
        } m_place;
    };
    int m_kind;
    int m_detail;
};

struct SNavDestination {
    enum { MaxEntries = 8 };

    SNavDestinationEntry m_entries[MaxEntries];
    int m_id;
    int m_reference;
    int m_type;
    int m_valueCount;
    int m_values[32];
    int m_options;
    int m_flags;
};

class CNavDestinationTelegram : public CNavTelegram {
public:
    int encode() __asm__("FUN_08f350e0");

private:
    const SNavDestination *m_destination;
};

class CNavVersionTelegram : public CNavTelegram {
public:
    int encode(char *buffer, int size) __asm__("FUN_08f34ac4");
};

#endif

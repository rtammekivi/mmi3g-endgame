#ifndef CTVHI01TYPES_H
#define CTVHI01TYPES_H

#include "CHBString.h"

#pragma interface

class CValueStream;

struct CTVTime {
    const unsigned char &hour() const { return m_hour; }
    const unsigned char &minute() const { return m_minute; }
    const unsigned char &second() const { return m_second; }

    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

struct CTVEvent {
    CTVEvent();
    bool operator==(const CTVEvent &event) const __asm__("FUN_0847404c");
    void set(const char *name, const CTVTime &start, const CTVTime &end)
    {
        m_name = name;
        m_start = start;
        m_end = end;
    }

    CHBString m_name;
    CTVTime m_start;
    CTVTime m_end;
};

struct CTVEpgEvent {
    CTVEpgEvent();
    CTVEpgEvent &operator=(const CTVEpgEvent &event) __asm__("FUN_08474b48");

    CHBString m_name;
    CTVTime m_start;
    CTVTime m_end;
    unsigned char m_genre;
    unsigned char m_rating;
    unsigned char m_language;
    unsigned char m_format;
};

struct CTVEpgDetails {
    CTVEpgDetails();

    CHBString m_name;
    CTVTime m_start;
    CTVTime m_end;
    unsigned char m_genre;
    unsigned char m_rating;
    unsigned char m_language;
    unsigned char m_format;
    CHBString m_title;
    CHBString m_subtitle;
    CHBString m_description;
    CHBString m_extended;
};

struct CTVEventInfo {
    CTVEventInfo();
    ~CTVEventInfo();
    bool operator==(const CTVEventInfo &info) const __asm__("FUN_08474264");

    int m_index;
    int m_status;
    CHBString m_station;
    CTVEvent m_current;
    CTVEvent m_next;
};

struct CTVEpgInfo {
    CTVEpgInfo();
    ~CTVEpgInfo();

    int m_index;
    int m_status;
    CTVEpgDetails m_current;
    CTVEpgDetails m_next;
};

struct CTVSignal {
    unsigned m_quality;
    int m_locked;
    int m_standard;
};

struct CTVFlags {
    unsigned char m_scrambled;
    unsigned char m_radio;
};

struct CTVServiceIds {
    int m_ids[5];
};

struct CTVStation {
    CTVStation();
    ~CTVStation();
    CTVStation &operator=(const CTVStation &station) __asm__("FUN_08474bb8");

    int m_index;
    CHBString m_name;
    CHBString m_ensemble;
    int m_state;
    unsigned char m_preset;
    CTVSignal m_signal;
    CTVFlags m_flags;
    CTVServiceIds m_ids;
    int m_standard;
    CTVEpgEvent m_event;
};

struct CTVPageList {
    CTVPageList() __asm__("FUN_0806244c");
    ~CTVPageList();
    int equals(const CTVPageList &list) const __asm__("FUN_08474554");
    int count() const { return m_count; }
    void resize(int count, const unsigned short &value) __asm__("FUN_0806b6c8");
    void append(const unsigned short &value) __asm__("FUN_08064768");

    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
};

struct CTVTeletext {
    CTVTeletext();
    ~CTVTeletext() {}
    bool operator==(const CTVTeletext &teletext) const __asm__("FUN_08474580");

    int m_page;
    CTVTime m_time;
    int m_status;
    int m_language;
    CTVPageList m_pages;
};

struct CTVKeyCommand {
    CTVKeyCommand();

    int m_type;
    char m_group;
    char m_key;
};

#endif

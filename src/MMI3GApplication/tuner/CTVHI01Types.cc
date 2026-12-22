/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CTVKeyCommandC1Ev=0x084748a6 _ZN12CTVEventInfoC1Ev=0x084748e0 _ZN10CTVStationC1Ev=0x08474750 _ZN10CTVEpgInfoC1Ev=0x084749ec _ZN11CTVTeletextC1Ev=0x08475474 _ZN8CTVEventC1Ev=0x084748c8 _ZN11CTVEpgEventC1Ev=0x08474738 _ZN13CTVEpgDetailsC1Ev=0x08474994 _ZN11CTVPageListC1Ev=0x0806244c _ZN11CTVPageListD1Ev=0x080624a4 memcpy=0x08049910 memset=0x0804b7cc __movstrSI12_i4=0x0804d180 _ZdaPv=0x0807e79c */
#include "CTVHI01Types.h"

extern const char emptyText[] __asm__("s_0951dda4");
extern const CTVSignal unknownSignal __asm__("d_0951dda8");

CTVKeyCommand::CTVKeyCommand() : m_type(255), m_group(0), m_key(0)
{
}

CTVEventInfo::CTVEventInfo()
{
    m_index = 0;
    m_status = 255;
    m_station = emptyText;
    CTVTime none = {0};
    m_current.set(emptyText, none, none);
    m_next.set(emptyText, none, none);
}

bool CTVEventInfo::operator==(const CTVEventInfo &info) const
{
    return m_index == info.m_index && m_status == info.m_status && m_station == info.m_station
        && m_current == info.m_current && m_next == info.m_next;
}

bool CTVEvent::operator==(const CTVEvent &event) const
{
    return m_name == event.m_name && m_start.hour() == event.m_start.hour()
        && m_start.minute() == event.m_start.minute() && m_start.second() == event.m_start.second()
        && m_end.hour() == event.m_end.hour() && m_end.minute() == event.m_end.minute()
        && m_end.second() == event.m_end.second();
}

CTVEpgEvent &CTVEpgEvent::operator=(const CTVEpgEvent &event)
{
    m_name = event.m_name;
    m_start = event.m_start;
    m_end = event.m_end;
    m_genre = event.m_genre;
    m_rating = event.m_rating;
    m_language = event.m_language;
    m_format = event.m_format;
    return *this;
}

CTVStation::CTVStation()
{
    m_index = 0;
    m_name = emptyText;
    m_ensemble = emptyText;
    m_state = 255;
    CTVSignal signal = unknownSignal;
    m_preset = 0;
    m_signal = signal;
    CTVFlags flags = {0, 0};
    m_flags = flags;
    CTVServiceIds ids = {{0}};
    m_ids = ids;
    m_standard = 255;
    CTVTime none = {0};
    m_event.m_name = emptyText;
    m_event.m_start = none;
    m_event.m_end = none;
    m_event.m_genre = 0;
    m_event.m_rating = 0;
    m_event.m_language = 0;
    m_event.m_format = 0;
}

CTVStation &CTVStation::operator=(const CTVStation &station)
{
    m_index = station.m_index;
    m_name = station.m_name;
    m_ensemble = station.m_ensemble;
    m_state = station.m_state;
    m_preset = station.m_preset;
    m_signal = station.m_signal;
    m_flags = station.m_flags;
    m_ids = station.m_ids;
    m_standard = station.m_standard;
    m_event = station.m_event;
    return *this;
}

CTVEpgInfo::CTVEpgInfo()
{
    m_index = 0;
    m_status = 255;
    CTVTime none = {0};
    m_current.m_name = emptyText;
    m_current.m_start = none;
    m_current.m_end = none;
    m_current.m_genre = 0;
    m_current.m_rating = 0;
    m_current.m_language = 0;
    m_current.m_format = 0;
    m_current.m_title = emptyText;
    m_current.m_subtitle = emptyText;
    m_current.m_description = emptyText;
    m_current.m_extended = emptyText;
    m_next.m_name = emptyText;
    m_next.m_start = none;
    m_next.m_end = none;
    m_next.m_genre = 0;
    m_next.m_rating = 0;
    m_next.m_language = 0;
    m_next.m_format = 0;
    m_next.m_title = emptyText;
    m_next.m_subtitle = emptyText;
    m_next.m_description = emptyText;
    m_next.m_extended = emptyText;
}

CTVTeletext::CTVTeletext()
{
    m_page = 0;
    CTVTime none = {0};
    m_time = none;
    m_status = 255;
    m_language = 255;
    m_pages.resize(0, 0);
}

bool CTVTeletext::operator==(const CTVTeletext &teletext) const
{
    return m_page == teletext.m_page && m_time.hour() == teletext.m_time.hour()
        && m_time.minute() == teletext.m_time.minute() && m_time.second() == teletext.m_time.second()
        && m_status == teletext.m_status
        && m_language == teletext.m_language && m_pages.equals(teletext.m_pages);
}

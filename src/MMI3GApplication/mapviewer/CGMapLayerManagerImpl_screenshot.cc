/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/browser */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 printf=0x08048fc4 gettimeofday=0x0804b724 system=0x08049bcc _ZN7CHBDateC1Ev=0x08c7cc34 _ZN7CHBTimeC1Ev=0x08c7c45a _ZN14CHBDateAndTimeC1Ey=0x08c7c560 _ZN14CHBDateAndTimeD1Ev=0x08c7c572 */
#include "CGMapLayerManagerImpl.h"
#include "CHBString.h"

class CHBDate {
public:
    CHBDate();
    ~CHBDate() {}

    unsigned short m_year;
    unsigned char m_month;
    unsigned char m_day;
};

class CHBTime {
public:
    CHBTime();
    ~CHBTime() {}

    unsigned char m_hours;
    unsigned char m_minutes;
    unsigned char m_seconds;
    unsigned m_microseconds;
};

class CHBDateAndTime {
public:
    CHBDateAndTime(unsigned long long microseconds);
    ~CHBDateAndTime();
    void setUnixMicroseconds(unsigned long long unixMicroseconds) __asm__("FUN_08c7c59c");
    void getTime(CHBTime &time, int zone) const __asm__("FUN_08c7c7c4");
    void getDate(CHBDate &date) const __asm__("FUN_08c7cb54");

private:
    unsigned long long m_microseconds;
};

struct timeval {
    unsigned tv_sec;
    long tv_usec;
};

extern "C" {
int printf(const char *format, ...);
int gettimeofday(timeval *now, void *zone);
int system(const char *command);
}

extern const char s_requestSaveScreenshot[] __asm__("s_0983aff8");
extern const char s_fileName[] __asm__("s_0983b028");
extern const char s_takeScreenshot[] __asm__("s_0983b048");

void CGMapLayerManagerImpl::requestSaveScreenshot(const CHBString &directory)
{
    printf(s_requestSaveScreenshot);
    CHBString path;
    timeval now;
    gettimeofday(&now, 0);
    unsigned long long microseconds = now.tv_sec;
    microseconds *= 1000000;
    CHBDateAndTime dateAndTime(now.tv_sec);
    dateAndTime.setUnixMicroseconds(microseconds);
    CHBDate date;
    CHBTime time;
    dateAndTime.getDate(date);
    dateAndTime.getTime(time, 0);
    path.format(s_fileName, date.m_year, date.m_month, date.m_day, time.m_hours, time.m_minutes, time.m_seconds,
                directory.c_str());
    CHBString command;
    command.format(s_takeScreenshot, path.c_str());
    system(command.c_str());
}

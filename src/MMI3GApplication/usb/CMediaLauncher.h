#ifndef CMEDIALAUNCHER_H
#define CMEDIALAUNCHER_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

class CMediaLauncherInfo {
public:
    CMediaLauncherInfo();
    CMediaLauncherInfo(const int &type);
    ~CMediaLauncherInfo();
    void setError(int error) { m_error = error; }

private:
    int m_0[14];
    int m_error;
    int m_3c[2];
};

class CMediaLauncherEvent {
public:
    CMediaLauncherEvent();
    CMediaLauncherEvent(const CMediaLauncherInfo &info);
    ~CMediaLauncherEvent();
    void add(const CMediaLauncherInfo &info) __asm__("FUN_089c47f0");
    void send() __asm__("FUN_089c4090");

private:
    int m_0[20];
};

struct CMediaLauncherRequest {
    char m_0[228];
    char m_name[148];
};

class CMediaLauncherUnplugJob {
public:
    int unplug() __asm__("FUN_089c40b0");

private:
    int isStopped() const { return m_stopped != 0; }

    int m_0[5];
    volatile int m_stopped;
    int m_18[3];
    CHBString m_name;
};

class CMediaLauncherReader {
public:
    void parse(const char *text) __asm__("FUN_089c4d70");
    int parseLine(const CHBString &line, CMediaLauncherInfo &info) __asm__("FUN_089c4a70");
};

#endif

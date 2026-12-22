#ifndef CPERSISTENTNAVITEM_H
#define CPERSISTENTNAVITEM_H

#pragma interface

class CInterfaceVersion {
public:
    CInterfaceVersion(int major, int minor);
    ~CInterfaceVersion();

private:
    int m_0[2];
};

class CPersistentNavItem {
public:
    CPersistentNavItem(int id, const CInterfaceVersion &version, int flags, int mode, void *storage);
    virtual ~CPersistentNavItem();
    virtual void load() = 0;
    virtual void save() = 0;

private:
    int m_4[5];
};

class CPersistentNavSettings : public CPersistentNavItem {
public:
    CPersistentNavSettings(void *storage);
    virtual ~CPersistentNavSettings();

private:
    short m_value;
};

class CPersistentNavOptions : public CPersistentNavItem {
public:
    CPersistentNavOptions(void *storage);
    virtual ~CPersistentNavOptions();

private:
    short m_value;
};

class CPersistentNavVoice : public CPersistentNavItem {
public:
    CPersistentNavVoice(void *storage);
    virtual ~CPersistentNavVoice();

private:
    short m_value;
};

class CPersistentNavDisplay : public CPersistentNavItem {
public:
    CPersistentNavDisplay(void *storage);
    virtual ~CPersistentNavDisplay();

private:
    short m_value;
};

class CPersistentNavTraffic : public CPersistentNavItem {
public:
    CPersistentNavTraffic(void *storage);
    virtual ~CPersistentNavTraffic();

private:
    short m_value;
};

class CPersistentNavState : public CPersistentNavItem {
public:
    CPersistentNavState(void *storage);
    virtual ~CPersistentNavState();

private:
    int m_value;
};

#endif

#ifndef CMMEREMOTEBLOCK_H
#define CMMEREMOTEBLOCK_H

#pragma interface

#include "CMostPropertyBase.h"

class CMostRemoteBlock {
public:
    CMostRemoteBlock(unsigned char id, int instance, int client, void *bus, int isRemote);
    virtual ~CMostRemoteBlock();

    int setRegistered(int isRegistered) __asm__("FUN_0808fa64");
    void registerProperty(CMostPropertyBase *property) __asm__("FUN_08091478");

    void setVersion(unsigned char major, unsigned char minor, unsigned char build)
    {
        m_majorVersion = major;
        m_minorVersion = minor;
        m_buildVersion = build;
    }

protected:
    unsigned char m_id;
    int m_8[41];
    unsigned char m_majorVersion;
    unsigned char m_minorVersion;
    unsigned char m_buildVersion;
    int m_b0[1221];
};

class CMmeFunction116 : public CMostPropertyBase {
public:
    CMmeFunction116();

private:
    int m_data[95];
};

class CMmeFunction120 : public CMostPropertyBase {
public:
    CMmeFunction120();

private:
    int m_data[101];
};

class CMmeFunction121 : public CMostPropertyBase {
public:
    CMmeFunction121();

private:
    int m_data[130];
};

class CMmeFunction122 : public CMostPropertyBase {
public:
    CMmeFunction122();

private:
    int m_data[130];
};

class CMmeFunction123 : public CMostPropertyBase {
public:
    CMmeFunction123();

private:
    int m_data[107];
};

class CMmeFunction124 : public CMostPropertyBase {
public:
    CMmeFunction124();

private:
    int m_data[113];
};

class CMmeFunction125 : public CMostPropertyBase {
public:
    CMmeFunction125();

private:
    int m_data[160];
};

class CMmeRemoteBlock : public CMostRemoteBlock {
public:
    CMmeRemoteBlock(unsigned char id, int instance, int client, void *bus, void *existing);
    virtual ~CMmeRemoteBlock();

    void registerProperties(unsigned char id, void *existing) __asm__("FUN_09006518");

private:
    CMmeFunction116 m_function116;
    CMmeFunction120 m_function120;
    CMmeFunction121 m_function121;
    CMmeFunction122 m_function122;
    CMmeFunction123 m_function123;
    CMmeFunction124 m_function124;
    CMmeFunction125 m_function125;
};

#endif

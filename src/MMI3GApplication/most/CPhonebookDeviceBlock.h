#ifndef CPHONEBOOKDEVICEBLOCK_H
#define CPHONEBOOKDEVICEBLOCK_H

#pragma interface

#include "CMostPropertyBase.h"

class CMostDeviceBlock {
public:
    CMostDeviceBlock(unsigned char id, unsigned instance, void *device, void *client, void *existing);
    virtual ~CMostDeviceBlock();

private:
    int m_4[45];
};

class CPhonebookFunction093 : public CMostPropertyBase {
public:
    CPhonebookFunction093();

private:
    int m_data[119];
};

class CPhonebookFunction204 : public CMostPropertyBase {
public:
    CPhonebookFunction204();

private:
    int m_data[110];
};

class CPhonebookFunction205 : public CMostPropertyBase {
public:
    CPhonebookFunction205();

private:
    int m_data[98];
};

class CPhonebookFunction400 : public CMostPropertyBase {
public:
    CPhonebookFunction400();

private:
    int m_data[154];
};

class CPhonebookFunction410 : public CMostPropertyBase {
public:
    CPhonebookFunction410();

private:
    int m_data[154];
};

class CPhonebookFunction420 : public CMostPropertyBase {
public:
    CPhonebookFunction420();

private:
    int m_data[154];
};

class CPhonebookFunction430 : public CMostPropertyBase {
public:
    CPhonebookFunction430();

private:
    int m_data[154];
};

class CPhonebookFunction500 : public CMostPropertyBase {
public:
    CPhonebookFunction500();

private:
    int m_data[154];
};

class CPhonebookFunction600 : public CMostPropertyBase {
public:
    CPhonebookFunction600();

private:
    int m_data[154];
};

class CPhonebookFunction700 : public CMostPropertyBase {
public:
    CPhonebookFunction700();

private:
    int m_data[154];
};

class CPhonebookFunctiond00 : public CMostPropertyBase {
public:
    CPhonebookFunctiond00();

private:
    int m_data[107];
};

class CPhonebookFunction080 : public CMostPropertyBase {
public:
    CPhonebookFunction080();

private:
    int m_data[130];
};

class CPhonebookFunction081 : public CMostPropertyBase {
public:
    CPhonebookFunction081();

private:
    int m_data[113];
};

class CPhonebookFunction090 : public CMostPropertyBase {
public:
    CPhonebookFunction090();

private:
    int m_data[119];
};

class CPhonebookFunction091 : public CMostPropertyBase {
public:
    CPhonebookFunction091();

private:
    int m_data[101];
};

class CPhonebookFunction092 : public CMostPropertyBase {
public:
    CPhonebookFunction092();

private:
    int m_data[119];
};

class CPhonebookFunction094 : public CMostPropertyBase {
public:
    CPhonebookFunction094();

private:
    int m_data[98];
};

class CPhonebookFunction093List : public CMostPropertyBase {
public:
    CPhonebookFunction093List();

private:
    int m_data[142];
};

class CPhonebookDeviceBlock : public CMostDeviceBlock {
public:
    CPhonebookDeviceBlock(unsigned char id, unsigned instance, void *device, void *client, void *existing);
    virtual ~CPhonebookDeviceBlock();

    void registerProperties(unsigned char id, void *existing) __asm__("FUN_0900c728");

private:
    CPhonebookFunction093 m_function093;
    CPhonebookFunction204 m_function204;
    CPhonebookFunction205 m_function205;
    CPhonebookFunction400 m_function400;
    CPhonebookFunction410 m_function410;
    CPhonebookFunction420 m_function420;
    CPhonebookFunction430 m_function430;
    CPhonebookFunction500 m_function500;
    CPhonebookFunction600 m_function600;
    CPhonebookFunction700 m_function700;
    CPhonebookFunctiond00 m_functiond00;
    CPhonebookFunction080 m_function080;
    CPhonebookFunction081 m_function081;
    CPhonebookFunction090 m_function090;
    CPhonebookFunction091 m_function091;
    CPhonebookFunction092 m_function092;
    CPhonebookFunction094 m_function094;
    CPhonebookFunction093List m_function093List;
};

#endif

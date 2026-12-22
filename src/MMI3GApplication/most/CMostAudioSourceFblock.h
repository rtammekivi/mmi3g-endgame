#ifndef CMOSTAUDIOSOURCEFBLOCK_H
#define CMOSTAUDIOSOURCEFBLOCK_H

#pragma interface

#include "CMostFblock.h"

class CMostSourceProperty116 : public CMostPropertyBase {
public:
    CMostSourceProperty116();
    ~CMostSourceProperty116();
    int m_data[118];
};

class CMostSourceProperty120 : public CMostPropertyBase {
public:
    CMostSourceProperty120();
    ~CMostSourceProperty120();
    int m_data[120];
};

class CMostSourceProperty121 : public CMostPropertyBase {
public:
    CMostSourceProperty121();
    ~CMostSourceProperty121();
    int m_data[149];
};

class CMostSourceProperty122 : public CMostPropertyBase {
public:
    CMostSourceProperty122();
    ~CMostSourceProperty122();
    int m_data[149];
};

class CMostSourceProperty123 : public CMostPropertyBase {
public:
    CMostSourceProperty123();
    ~CMostSourceProperty123();
    int m_data[130];
};

class CMostSourceProperty124 : public CMostPropertyBase {
public:
    CMostSourceProperty124();
    ~CMostSourceProperty124();
    int m_data[136];
};

class CMostSourceProperty125 : public CMostPropertyBase {
public:
    CMostSourceProperty125();
    ~CMostSourceProperty125();
    int m_data[119];
};

class CMostAudioSourceFblock : public CMostStandardFblock {
public:
    CMostAudioSourceFblock(unsigned char instance);
    virtual ~CMostAudioSourceFblock();

    void registerProperties(unsigned char instance) __asm__("FUN_084fd09c");

private:
    CMostSourceProperty116 m_property116;
    CMostSourceProperty120 m_property120;
    CMostSourceProperty121 m_property121;
    CMostSourceProperty122 m_property122;
    CMostSourceProperty123 m_property123;
    CMostSourceProperty124 m_property124;
    CMostSourceProperty125 m_property125;
};

#endif

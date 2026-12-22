#ifndef CSPSWDLDEVCTRLPROXY_H
#define CSPSWDLDEVCTRLPROXY_H

#pragma interface

#include "CSPSwdlStubs.h"

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_major;
    short m_minor;
    short m_patch;
};

class CSPSwdlDevCtrlNotification {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");

    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_44[12];
    const CSwdlDevCtrlData &data() const { return m_data; }
    const int &state() const { return m_data.m_state; }
    const int &mode() const { return m_data.m_mode; }
    const int &source() const { return m_data.m_source; }
    const int &progress() const { return m_data.m_progress; }
    const int &step() const { return m_data.m_step; }
    const int &error() const { return m_data.m_error; }
    const int &media() const { return m_data.m_media; }
    const int &result() const { return m_data.m_result; }
    const int &phase() const { return m_data.m_phase; }

    CSwdlDevCtrlData m_data;
};

struct CSPSwdlReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

class CSPSwdlDevCtrlProxy {
public:
    void handleMessage(const CSPSwdlDevCtrlNotification &message) __asm__("FUN_086c3714");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    void *m_vptr;
    char m_4[32];
    CInterfaceVersion m_version;
    char m_42[58];
    int m_state;
    int m_mode;
    int m_source;
    int m_progress;
    CSwdlNumberList m_devices;
    CSwdlNumberList m_modules;
    int m_step;
    int m_error;
    int m_media;
    int m_result;
    int m_phase;
    int m_attributeValidity[11];
    int m_requestValidity[17];
    CSwdlNumberList m_names;
    CSwdlNumberList m_types;
    CSwdlByteList m_flags;
    unsigned char m_number;
    int m_blockSize;
    unsigned char m_isLame;
    CSwdlVersionList m_moduleVersions;
    CSwdlNumberList m_moduleNames;
    int m_372;
    short m_kind;
    CHBString m_name;
    short m_action;
    CHBString m_path;
    int m_position;
    int m_size;
    CSwdlVersionList m_moduleSizes;
    CSwdlVersionList m_moduleChecksums;
};

#endif

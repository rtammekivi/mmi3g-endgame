#ifndef CSPSWDLSTUBS_H
#define CSPSWDLSTUBS_H

#pragma interface

#include "CHBString.h"

class CSwdlNumberList {
public:
    CSwdlNumberList();
    ~CSwdlNumberList();
    CSwdlNumberList &operator=(const CSwdlNumberList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CSwdlByteList {
public:
    CSwdlByteList();
    ~CSwdlByteList();
    CSwdlByteList &operator=(const CSwdlByteList &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CSwdlVersionList {
public:
    CSwdlVersionList();
    ~CSwdlVersionList();
    CSwdlVersionList &operator=(const CSwdlVersionList &other) __asm__("FUN_080d6bd4");

private:
    int m_0[4];
};

class CSwdlConfiguration {
public:
    CSwdlConfiguration &operator=(const CSwdlConfiguration &other) __asm__("FUN_08607d54");

private:
    int m_0[9];
};

class CSPStubClient {
public:
    int m_0;
    int m_4;
    int m_address;
};

class CSPStubClientList {
public:
    CSPStubClient &at(int index) __asm__("FUN_08060c80");

private:
    int m_0;
};

class CSwdlConfigData {
public:
    CSwdlConfiguration m_configuration;
    CHBString m_path;
    CSwdlConfiguration m_defaults;
    CSwdlNumberList m_modules;
    CSwdlVersionList m_versions;
    CSwdlVersionList m_sizes;
    CSwdlVersionList m_checksums;
};

class CSPSwdlConfigMessage {
public:
    enum { Request = 512, Update = 514 };

    CSPSwdlConfigMessage(const int &address, int kind, unsigned id);

    char m_0[56];
    CSwdlConfigData m_data;
};

class CSPSwdlConfigStub {
public:
    enum { SetModules = 0x80000000 };
    enum { Configuration = 0xc0000000, Path = 0xc0000001, Defaults = 0xc0000002 };

    void requestSetModules(const CSwdlNumberList &modules, const CSwdlVersionList &versions,
                           const CSwdlVersionList &sizes, const CSwdlVersionList &checksums) __asm__("FUN_086bee24");
    void notify(unsigned id) __asm__("FUN_086beef8");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CSPSwdlConfigMessage *createUpdate(CSPStubClient &client) __asm__("FUN_086bede4");
    void sendUpdate(int client, CSPSwdlConfigMessage *message) __asm__("FUN_0806ed8c");
    void sendRequest(int client, CSPSwdlConfigMessage *message) __asm__("FUN_0806f404");

    char m_0[16];
    CSPStubClientList m_clients;
    char m_20[88];
    CSwdlConfiguration m_configuration;
    CHBString m_path;
    CSwdlConfiguration m_defaults;
    int m_configurationValidity;
    int m_pathValidity;
    int m_defaultsValidity;
};

class CSwdlDevCtrlData {
public:
    CSwdlDevCtrlData(const CSwdlDevCtrlData &other);
    const int &blockSize() const { return m_blockSize; }
    const int &position() const { return m_position; }
    const int &size() const { return m_size; }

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
    CSwdlNumberList m_names;
    CSwdlNumberList m_types;
    CSwdlByteList m_flags;
    unsigned char m_number;
    int m_blockSize;
    unsigned char m_isLame;
    CSwdlVersionList m_moduleVersions;
    CSwdlNumberList m_moduleNames;
    int m_code;
    unsigned short m_kind;
    CHBString m_name;
    unsigned short m_action;
    CHBString m_path;
    int m_position;
    int m_size;
    CSwdlVersionList m_moduleSizes;
    CSwdlVersionList m_moduleChecksums;
};

class CSPSwdlDevCtrlMessage {
public:
    enum { Request = 512, Update = 514 };

    CSPSwdlDevCtrlMessage(const int &address, int kind, unsigned id);

    char m_0[56];
    CSwdlDevCtrlData m_data;
};

class CSPSwdlDevCtrlStub {
public:
    enum { SetBlockSize = 0x80000002 };
    enum { State = 0xc0000000, Devices, Progress, Mode, Source, Modules, Error, Step, Media, Result, Phase };

    void requestSetBlockSize(const int &blockSize, const unsigned char &number, const unsigned char &isLame)
        __asm__("FUN_086c1ed4");
    void notify(unsigned id) __asm__("FUN_086c20ec");

    const int &state() const { return m_state; }
    const int &mode() const { return m_mode; }
    const int &source() const { return m_source; }
    const int &progress() const { return m_progress; }
    const int &step() const { return m_step; }
    const int &error() const { return m_error; }
    const int &media() const { return m_media; }
    const int &result() const { return m_result; }
    const int &phase() const { return m_phase; }

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CSPSwdlDevCtrlMessage *createUpdate(CSPStubClient &client) __asm__("FUN_086c175c");
    void sendUpdate(int client, CSPSwdlDevCtrlMessage *message) __asm__("FUN_0806ed8c");
    void sendRequest(int client, CSPSwdlDevCtrlMessage *message) __asm__("FUN_0806f404");

    char m_0[16];
    CSPStubClientList m_clients;
    char m_20[88];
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
    int m_stateValidity;
    int m_modeValidity;
    int m_sourceValidity;
    int m_progressValidity;
    int m_devicesValidity;
    int m_modulesValidity;
    int m_stepValidity;
    int m_errorValidity;
    int m_mediaValidity;
    int m_resultValidity;
    int m_phaseValidity;
};

#endif

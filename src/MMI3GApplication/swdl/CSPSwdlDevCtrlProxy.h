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

class CHBClient_086c3d20;
class CHBListener_093d4d2c;

class CSPSwdlDevCtrlProxy {
public:
    static CSPSwdlDevCtrlProxy *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_086c2c84");
    void detach(CHBClient_086c3d20 *client) __asm__("FUN_086c2d54");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_086c2ce4");
    void request(int id, CHBClient_086c3d20 *client) __asm__("FUN_086c2d2c");
    void cancel(int id, CHBClient_086c3d20 *client) __asm__("FUN_086c2d40");
    const int &state() const { return m_state; }
    int stateValidity() const { return m_stateValidity; }
    const int &mode() const { return m_mode; }
    int modeValidity() const { return m_modeValidity; }
    const int &source() const { return m_source; }
    int sourceValidity() const { return m_sourceValidity; }
    const int &progress() const { return m_progress; }
    int progressValidity() const { return m_progressValidity; }
    const CSwdlNumberList &devices() const { return m_devices; }
    int devicesValidity() const { return m_devicesValidity; }
    const CSwdlNumberList &modules() const { return m_modules; }
    int modulesValidity() const { return m_modulesValidity; }
    const int &step() const { return m_step; }
    int stepValidity() const { return m_stepValidity; }
    const int &error() const { return m_error; }
    int errorValidity() const { return m_errorValidity; }
    const int &media() const { return m_media; }
    int mediaValidity() const { return m_mediaValidity; }
    const int &result() const { return m_result; }
    int resultValidity() const { return m_resultValidity; }
    const int &phase() const { return m_phase; }
    int phaseValidity() const { return m_phaseValidity; }
    const CSwdlNumberList &names() const { return m_names; }
    int namesValidity() const { return m_namesValidity; }
    const int &blockSize() const { return m_blockSize; }
    int blockSizeValidity() const { return m_blockSizeValidity; }
    const CSwdlVersionList &moduleVersions() const { return m_moduleVersions; }
    int moduleVersionsValidity() const { return m_moduleVersionsValidity; }
    const CSwdlNumberList &moduleNames() const { return m_moduleNames; }
    int moduleNamesValidity() const { return m_moduleNamesValidity; }
    const CSwdlByteList &flags() const { return m_flags; }
    int flagsValidity() const { return m_flagsValidity; }
    const unsigned char &number() const { return m_number; }
    int numberValidity() const { return m_numberValidity; }
    const unsigned char &isLame() const { return m_isLame; }
    int isLameValidity() const { return m_isLameValidity; }
    const unsigned short &kind() const { return m_kind; }
    int kindValidity() const { return m_kindValidity; }
    const CHBString &name() const { return m_name; }
    int nameValidity() const { return m_nameValidity; }
    const int &code() const { return m_code; }
    int codeValidity() const { return m_codeValidity; }
    const unsigned short &action() const { return m_action; }
    int actionValidity() const { return m_actionValidity; }
    const CHBString &path() const { return m_path; }
    int pathValidity() const { return m_pathValidity; }
    const int &position() const { return m_position; }
    int positionValidity() const { return m_positionValidity; }
    const CSwdlNumberList &types() const { return m_types; }
    int typesValidity() const { return m_typesValidity; }
    const CSwdlVersionList &moduleSizes() const { return m_moduleSizes; }
    int moduleSizesValidity() const { return m_moduleSizesValidity; }
    const CSwdlVersionList &moduleChecksums() const { return m_moduleChecksums; }
    int moduleChecksumsValidity() const { return m_moduleChecksumsValidity; }
    const int &size() const { return m_size; }
    int sizeValidity() const { return m_sizeValidity; }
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
    int m_stateValidity;
    int m_devicesValidity;
    int m_progressValidity;
    int m_modeValidity;
    int m_sourceValidity;
    int m_modulesValidity;
    int m_errorValidity;
    int m_stepValidity;
    int m_mediaValidity;
    int m_resultValidity;
    int m_phaseValidity;
    int m_namesValidity;
    int m_blockSizeValidity;
    int m_moduleVersionsValidity;
    int m_moduleNamesValidity;
    int m_flagsValidity;
    int m_numberValidity;
    int m_isLameValidity;
    int m_kindValidity;
    int m_nameValidity;
    int m_codeValidity;
    int m_actionValidity;
    int m_pathValidity;
    int m_positionValidity;
    int m_typesValidity;
    int m_moduleSizesValidity;
    int m_moduleChecksumsValidity;
    int m_sizeValidity;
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

#endif

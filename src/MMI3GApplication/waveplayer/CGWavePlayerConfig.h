#ifndef CGWAVEPLAYERCONFIG_H
#define CGWAVEPLAYERCONFIG_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

void *operator new(unsigned) throw() __asm__("FUN_0807e738");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum EWaveSampleFormat { WAVE_16_BIT = 1, WAVE_32_BIT = 2 };

struct CWaveDeviceDescription {
    void *m_vtable;
    CHBString m_resource;
    CHBString m_threadName;
    unsigned char m_device;
    unsigned char m_card;
    int m_format;
    int m_samplerate;
    int m_timeout;
    unsigned char m_timeoutDivisor;
    int m_fragmentSize;
    short m_fragments;
    short m_buffers;
};

class CWaveDeviceConfig {
public:
    CWaveDeviceConfig();
    CWaveDeviceConfig(const CWaveDeviceConfig &config);
    virtual ~CWaveDeviceConfig();
    CWaveDeviceConfig &operator=(const CWaveDeviceConfig &config) __asm__("FUN_08543344");
    CWaveDeviceConfig &operator=(const CWaveDeviceDescription &description) __asm__("FUN_085441d4");

    CHBString m_resource;
    unsigned char m_channels;
    CHBString m_threadName;
    unsigned char m_card;
    unsigned char m_device;
    int m_timeout;
    unsigned char m_timeoutDivisor;
    int m_samplerate;
    int m_fragmentSize;
    short m_fragments;
    short m_buffers;
};

class CWaveDeviceConfigList {
public:
    CWaveDeviceConfigList();
    CWaveDeviceConfigList(const CWaveDeviceConfigList &list);
    ~CWaveDeviceConfigList();
    CWaveDeviceConfigList &operator=(const CWaveDeviceConfigList &list) __asm__("FUN_085435d0");
    CWaveDeviceConfig &at(int index) __asm__("FUN_08543610");
    int count() const { return m_count; }
    int isEmpty() const { return m_count == 0; }
    void clear() __asm__("FUN_08544b10");
    void squeeze() __asm__("FUN_085445b4");
    void remove(int first, int last) __asm__("FUN_085436d8");

private:
    int m_count;
    int m_capacity;
    CWaveDeviceConfig *m_data;
    CWaveDeviceConfig m_default;
};

class CWaveFileNameList {
public:
    CWaveFileNameList();
    ~CWaveFileNameList();
    int count() const { return m_count; }
    CHBString &at(int index) __asm__("FUN_080643b4");

private:
    int m_count;
    int m_data[3];
};

enum { WAVE_FILE_LOOP = 1 };
enum { WAVE_LOOP_PARTS = 3 };

class CWaveFileConfig {
public:
    CWaveFileConfig();
    CWaveFileConfig(const CWaveFileConfig &config);
    virtual ~CWaveFileConfig();
    CWaveFileConfig &operator=(const CWaveFileConfig &config) __asm__("FUN_085446a4");

    int m_kind;
    int m_8;
    CHBString m_name;
    CWaveFileNameList m_parts;
    int m_32;
    int m_samplerate;
};

class CWaveFileConfigMap {
public:
    CWaveFileConfigMap();
    CWaveFileConfigMap(const CWaveFileConfigMap &map);
    ~CWaveFileConfigMap();
    int count() const { return m_count; }
    int find(const unsigned char &index) const __asm__("FUN_0854516c");
    CWaveFileConfig &at(int position) __asm__("FUN_085447f8");
    void clear() __asm__("FUN_085462ac");
    void squeeze() __asm__("FUN_08545b84");

private:
    int m_count;
    int m_data[15];
};

class CMOSTChannelSetUp {
public:
    CMOSTChannelSetUp(const CHBString &source, int channels, const CHBString &sink, int m_16, int m_20, int m_24);
    CMOSTChannelSetUp(const CMOSTChannelSetUp &setUp);
    ~CMOSTChannelSetUp();

private:
    int m_data[5];
};

class CMOSTChannelConfig {
public:
    CMOSTChannelConfig();
    CMOSTChannelConfig(const CMOSTChannelConfig &config);
    ~CMOSTChannelConfig();
    int insert(const unsigned char &index, const CMOSTChannelSetUp &setUp) __asm__("FUN_081c4668");

private:
    int m_data[11];
};

class CMOSTSubDevice {
public:
    CMOSTSubDevice(int instanceId, const char *subsystem, int mode, CMOSTChannelConfig channels);
    virtual void v0();

private:
    int m_data[14];
};

class CMOSTWaveDevice : public CMOSTSubDevice {
public:
    CMOSTWaveDevice(int instanceId, const char *subsystem, int mode, CMOSTChannelConfig channels);
    virtual void v0();
};

class CWaveHWConfig {
public:
    CWaveHWConfig();
    CWaveHWConfig(unsigned char instanceId, CWaveDeviceConfig device, const CWaveFileConfigMap &files);
    virtual int card();
    virtual int device();
    virtual CHBString resource();
    virtual int instanceId();
    virtual bool isIndexAccessible(unsigned char index) __asm__("FUN_0854564c");
    virtual int getFile(unsigned char index) __asm__("FUN_0854553c");
    virtual int isContinuous(unsigned char index);
    virtual int getLoopBegin(unsigned char index);
    virtual int getLoopBody(unsigned char index);
    virtual int getLoopEnd(unsigned char index);
    virtual int channels();
    virtual int defaultSamplerate();
    virtual int samplerate(unsigned char index) __asm__("FUN_085452b4");
    virtual CHBString threadName();
    virtual int fragments();
    virtual int buffers();
    virtual int vf16();
    virtual CMOSTWaveDevice *createDevice() __asm__("FUN_08546538");
    virtual int vf18();
    virtual int vf19();
    virtual int vf20();
    virtual ~CWaveHWConfig();

private:
    int getFileRetry(const char *name) __asm__("FUN_085443a4");
    int getLoopFile(int position, int part) __asm__("FUN_08544810");

    unsigned char m_card;
    unsigned char m_device;
    unsigned char m_instanceId;
    CHBString m_resource;
    unsigned char m_channels;
    CHBString m_threadName;
    CWaveFileConfigMap m_files;
    CMOSTChannelConfig m_channelConfig;
    int m_timeout;
    unsigned char m_timeoutDivisor;
    int m_samplerate;
    int m_fragmentSize;
    short m_fragments;
    short m_buffers;
};

class CWaveHWConfigEntry {
public:
    CWaveHWConfigEntry();
    ~CWaveHWConfigEntry();
    CWaveHWConfigEntry &operator=(const CWaveHWConfigEntry &entry) __asm__("FUN_08545c54");

    unsigned char m_instanceId;
    CWaveHWConfig *m_config;
};

class CWaveHWConfigMap {
public:
    CWaveHWConfigMap();
    ~CWaveHWConfigMap();
    int count() const { return m_count; }
    int find(const unsigned char &instanceId) const __asm__("FUN_08545948");
    int insert(const unsigned char &instanceId, CWaveHWConfig *const &config) __asm__("FUN_08545ec8");
    CWaveHWConfig *&at(int position) __asm__("FUN_08544998");
    CWaveHWConfigEntry &entry(int position) __asm__("FUN_085449b0");
    void clear() __asm__("FUN_08546120");
    void squeeze() __asm__("FUN_08545fd0");

private:
    int m_count;
    int m_data[6];
};

class CGWavePlayerConfig {
public:
    CGWavePlayerConfig();
    virtual void load(const void *configuration) __asm__("FUN_0854631c");
    virtual ~CGWavePlayerConfig();
    CWaveFileConfig getFile(unsigned char index) __asm__("FUN_085451d0");
    CWaveDeviceConfigList getDevices(int samplerate, unsigned variant) __asm__("FUN_08544b4c");
    CWaveHWConfig &getHWConfig(unsigned char instanceId, CWaveDeviceConfig device) __asm__("FUN_0854678c");
    unsigned char instanceCount() const { return m_devices.count(); }

private:
    unsigned char m_4;
    CWaveDeviceConfigList m_devices;
    CWaveFileConfigMap m_files;
    CWaveHWConfigMap m_hwConfigs;
    CWaveHWConfig m_defaultHWConfig;
};

#endif

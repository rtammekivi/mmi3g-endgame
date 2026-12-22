#ifndef CDIAGCONFIG_H
#define CDIAGCONFIG_H

#pragma interface

#include "CDiagParameters.h"
#include "CHBString.h"

struct FILE;

void *operator new(size_t size) throw();


class CDiagDataListener {
public:
    virtual ~CDiagDataListener();
    virtual void onExternData(int size, const unsigned char *data, int isNotification, const unsigned char *header,
        unsigned char channel) = 0;
};

class CDiagRequest {
public:
    CDiagParameters parameters() const __asm__("FUN_08fd9168");
};

class CDiagConfigMap;

class CDiagConfigEntry {
public:
    CDiagConfigEntry(const char *name, CDiagConfigMap *items, int isMain);
    ~CDiagConfigEntry();
    int isValid() const __asm__("FUN_08fdaecc");
    int start() __asm__("FUN_08fdaee4");
    void load(FILE *file) __asm__("FUN_08fdaeb4");

private:
    void *m_reader;
};

struct CDiagConfigItem {
    CHBString m_name;
    CDiagConfigEntry *m_entry;
};

class CDiagConfigMap {
public:
    CDiagConfigMap();
    ~CDiagConfigMap();
    int count() const { return m_count; }
    CDiagConfigItem &at(int index) __asm__("FUN_08fd93b4");
    void insert(const CHBString &name, CDiagConfigEntry *entry) __asm__("FUN_08fdac7c");
    CDiagConfigEntry *find(const CHBString &name) __asm__("FUN_08fda984");

private:
    int m_count;
    int m_4[6];
};

class CDiagConfigBase {
public:
    virtual ~CDiagConfigBase();
};

class CDiagConfig : public CDiagConfigBase {
public:
    CDiagConfig(const char *name, const char *fallbackName);
    virtual ~CDiagConfig();
    virtual int request(CDiagRequest *request, CDiagParameters *parameters, unsigned char channel);
    virtual int c3();
    virtual int notify(CDiagRequest *request, CDiagParameters *parameters, unsigned char channel);
    virtual int c5();
    void setListener(CDiagDataListener *listener) __asm__("FUN_08fd9120");
    int isValid() __asm__("FUN_08fd93c8");
    int start() __asm__("FUN_08fd9444");

private:
    int m_isLoaded;
    CDiagDataListener *m_listener;
    CDiagConfigMap *m_items;
    CDiagConfigEntry *m_mainEntry;
};

#endif

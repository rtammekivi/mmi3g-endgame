#ifndef CGSNAVFILE_H
#define CGSNAVFILE_H

#pragma interface
#include "CGSNavEntryData.h"

struct SGSNavParameter {
    SGSNavParameter(const CHBString &name, const CHBString &text);
    ~SGSNavParameter();

    CHBString m_name;
    CHBString m_text;
};

class CGSNavParameterList {
public:
    CGSNavParameterList();
    ~CGSNavParameterList();
    SGSNavParameter &operator[](int index) __asm__("FUN_0868accc");
    void append(const SGSNavParameter &parameter) __asm__("FUN_08dbdd20");
    void remove(int first, int last) __asm__("FUN_08dbd578");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[4];
};

void parseParameters(void *target, const CHBString &text, CGSNavParameterList &parameters) __asm__("FUN_08dbdd3c");

class CGSNavValueListObserver {
public:
    virtual void updateValues(const CNavValueListPage &values, CNavIdList &ids);
};

class CGSNavFileData {
public:
    CGSNavFileData();
    ~CGSNavFileData();

protected:
    CGSNavLocationInfoAttribute m_locationInfo;
    CGSNavFlagAttribute m_isLocationSet;
    CGSNavPathAttribute m_preparedPath;
    CGSNavDestinationsInfoAttribute m_listInfo;
    CGSNavFileInfoAttribute m_fileInfo;
    CGSNavLocationReference m_location;
    CGSNavLocationReference m_currentLocation;
    CGSNavAppProxyReference m_proxyReference;
};

class CGSNavFile;
typedef void (CGSNavFile::*GSNavFileCallback)();

class CGSNavFileCommand : public CNavCommand {
public:
    explicit CGSNavFileCommand(int id);
    virtual ~CGSNavFileCommand();
    void connect(CGSNavFile *target, GSNavFileCallback callback, int isPending, int reserved) __asm__("FUN_08dad492");

private:
    int m_16[5];
};

class CGSNavFileEvents {
public:
    explicit CGSNavFileEvents(CGSNavFile *target);
    ~CGSNavFileEvents();
    void connect(unsigned id, GSNavFileCallback callback) __asm__("FUN_08dc1bec");
    CSGNavAppEventListener *listener(unsigned id) __asm__("FUN_08dc0e24");

private:
    int m_0[12];
};

class CGSNavFile : public CGSNavFileData {
public:
    explicit CGSNavFile(int id);
    void responsePrepareListFileResult() __asm__("FUN_08dc066c");
    void determineFileType() __asm__("FUN_08dc0720");
    void updateFileStatus() __asm__("FUN_08dc08f8");
    void responseValueList() __asm__("FUN_08dc0e7c");
    void getFileInfo(unsigned criterion) __asm__("FUN_08dc0f70");
    void splitNames(const CHBString &text, CNavStringList &names) __asm__("FUN_08dc114c");
    void responseGetListInfo() __asm__("FUN_08dc1294");
    void createFile(const CHBString &description) __asm__("FUN_08dc15f0");
    void getFile(const CHBString &description, unsigned criterion) __asm__("FUN_08dc183c");

private:
    CGSNavFileCommand m_attachCommand;
    CGSNavValueListObserver *m_observer;
    int m_isLoading;
    CSGNavAppProxy *m_proxy;
    CHBString m_path;
    CGSNavTownLocation m_townLocation;
    CGSNavStreetLocation m_streetLocation;
    CNavLocation *m_request;
    CHBString m_format;
    int m_criterion;
    CNavValueListPage m_values;
    CGSNavFileEvents m_events;
    CNavIdList m_ids;
};

#endif

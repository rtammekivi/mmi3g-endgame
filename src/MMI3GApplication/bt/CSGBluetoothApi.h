#ifndef CSGBLUETOOTHAPI_H
#define CSGBLUETOOTHAPI_H

#pragma interface

struct CBSSMessageId {
    int id;
    int sub;
};

class CSGBluetoothApi;
class CHBString;

class CBSSHandle {
public:
    virtual ~CBSSHandle();
    int check(const char *name, const CHBString &a) __asm__("FUN_08f71680");
    int checkObj(const char *name, const void *a) __asm__("FUN_08f7161c");
    int checkInt(const char *name, const int &a) __asm__("FUN_08f716c8");
    int checkObjB(const char *name, const void *a) __asm__("FUN_08f71568");
    int checkObjC(const char *name, const void *a) __asm__("FUN_08f71888");
};

class CBSSMessage {
public:
    CBSSMessage(CSGBluetoothApi *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGBluetoothApi {
public:
    int Call_BSS_GAP_SupportedServicesGet(int a) __asm__("FUN_08482354");
    int Call_BSS_GAP_DatabaseDelete(int a) __asm__("FUN_084824c0");
    int Call_BSS_GAP_DatabaseStore(int a) __asm__("FUN_0848254c");
    int Call_BSS_GAP_ConnectionHistoryGet(int a) __asm__("FUN_08482694");
    int Call_BSS_GAP_Close(int a) __asm__("FUN_08482720");
    int Call_BSS_GAP_Open(int a) __asm__("FUN_084827ac");
    int Call_BSS_GAP_SendHCICommand(const CHBString &a, int b) __asm__("FUN_08482298");
    int Call_BSS_GAP_ServiceListGet(const CHBString &a, int b) __asm__("FUN_084825d8");
    int Call_BSS_GAP_EnabledServicesSet(const int &a, const int &b, int c) __asm__("FUN_084831fc");
    int Call_BSS_GAP_ConnectionHistoryEntryRemove(const CHBString &a, const CHBString &b, int c) __asm__("FUN_084823e0");

private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, CBSSMessage *msg) __asm__("FUN_08f735c8");
};

#endif

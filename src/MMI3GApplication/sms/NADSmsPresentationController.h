#ifndef NADSMSPRESENTATIONCONTROLLER_H
#define NADSMSPRESENTATIONCONTROLLER_H

#pragma interface

#include "CSmsPresentationController.h"

class CConsoleCommand;
class CConsoleArg;

void getArgString(CConsoleCommand *command, CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");
void getArgInt(CConsoleCommand *command, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");

struct CSmsStorageInfo {
    int m_storage;
    unsigned short m_used;
    unsigned short m_size;
};

class CSmsStorageInfoList {
public:
    const CSmsStorageInfo &operator[](int i) const __asm__("FUN_0883446c");
    int count() const { return m_count; }

private:
    int m_count;
};

class CSmsPublishedList {
public:
    const CSmsEntry &operator[](int i) const __asm__("FUN_08960e30");
    int count() const { return m_count; }

private:
    int m_count;
};

struct CBluetoothServiceRequest {
    CHBString m_name;
    CHBString m_address;
    int m_service;
};

class CBluetoothServiceAcceptor {
public:
    int accept(const CBluetoothServiceRequest &request) __asm__("FUN_09133010");

private:
    int m_data[4];
};

class CBluetoothServiceClient {
public:
    int connect(const CHBString &address, const int &service) __asm__("FUN_0895f12c");
    int disconnect(const CHBString &address, const int &service) __asm__("FUN_0895f170");
    int respond(const CHBString &address, const int &service, bool accepted) __asm__("FUN_0895f1b4");

private:
    int m_data[12];
};

class NADSmsPresentationController {
public:
    static NADSmsPresentationController *instance() __asm__("FUN_0895f7d8");
    int sendText(const CHBString &number, const CHBString &text, const int &storage) __asm__("FUN_0895f01c");
    int storeText(const CHBString &number, const CHBString &text, const int &storage) __asm__("FUN_0895f064");

    void updateIndication(const int &indication) __asm__("FUN_0895f414");
    void updateStorages(const CSmsStorageInfoList &storages) __asm__("FUN_08960ca0");
    void updateEntries(const CSmsPublishedList &entries) __asm__("FUN_08960e68");
    void responseReadMessage(const int &error, const CSmsMessage &message) __asm__("FUN_0895f818");
    void responseStatusReport(const int &error, const CSmsStatusReport &report) __asm__("FUN_0895f8c0");
    void entryChanged(const int &change, const int &storage, const int &index, const int &status, const CHBString &data,
                      const CHBString &name) __asm__("FUN_0895fda8");
    void responseList(const int &error, const CSmsItemList &items) __asm__("FUN_08960b80");
    void responseConnect(const CHBString &address, const CHBString &name, const int &service,
                         const int &result) __asm__("FUN_0895fff4");
    void responseDisconnect(const CHBString &address, const int &service, const int &result) __asm__("FUN_08960074");
    void serviceRequested(const CBluetoothServiceRequest &request) __asm__("FUN_0896013c");

    CBluetoothServiceClient &bluetooth() { return m_bluetooth; }

private:
    int m_0[14];
    CBluetoothServiceClient m_bluetooth;
    CBluetoothServiceAcceptor m_acceptor;
};

#endif

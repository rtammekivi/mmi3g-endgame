/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CSGNavSdsNotificationnwEj=0x0807e738 _ZN21CSGNavSdsNotificationC1ERKiij=0x08dd0ef0 */
#include "CSPHNavSDSCtrl.h"

class CNavSdsStringList {
public:
    CNavSdsStringList &operator=(const CNavSdsStringList &other) __asm__("FUN_080b1208");

private:
    int m_data[4];
};

struct SNavStopover {
    int isEqual(const SNavStopover &other) const __asm__("FUN_08dce548");

    int m_currentDestinationIndex;
    int m_finalDestinationIndex;
};

struct SSGNavSdsValues {
    int m_callResult;
    int m_selectionLevel;
    int m_routeCriterion;
    SNavStopover m_stopoverStatus;
    int m_destinationCount;
    CNavLocation m_currentLD;
    int m_pad56;
    CNavSdsStringList m_fileTypes;
    CNavSdsStringList m_languages;
    int m_fileSize;
    CHBString m_inputType;
    CHBString m_fileName;
    int m_destinationResult;
    int m_destinationStatus;
    CHBString m_destinationType;
    CHBString m_destinationValue;
    int m_fileStatus;
    CHBString m_fileType;
    int m_fileCriterion;
    int m_pad132[4];
};

class CSGNavSdsNotification {
public:
    CSGNavSdsNotification(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    SSGNavSdsValues &values() { return m_values; }

private:
    char m_pad0[56];
    SSGNavSdsValues m_values;
};

class CSGNavSdsClient {
public:
    const int &address() const { return m_address; }

private:
    int m_0[2];
    int m_address;
};

class CSGNavSdsClientList {
public:
    CSGNavSdsClient &at(int index) __asm__("FUN_08060c80");

private:
    int m_data[5];
};

class CSGNavSdsStub {
public:
    void postFile(const CHBString &fileName, const int &status, const CHBString &fileType, const int &criterion) __asm__("FUN_08dceee0");
    void postDestination(const int &status, const CHBString &type, const CHBString &value) __asm__("FUN_08dcefac");
    void postFileInfo(const CNavSdsStringList &fileTypes, const CNavSdsStringList &languages, const int &size, const CHBString &inputType) __asm__("FUN_08dcf1c8");
    const int &getCallResult() const { return m_callResult; }
    const int &getSelectionLevel() const { return m_selectionLevel; }
    const int &getRouteCriterion() const { return m_routeCriterion; }
    const SNavStopover &getStopoverStatus() const { return m_stopoverStatus; }
    const int &getDestinationCount() const { return m_destinationCount; }
    const CNavLocation &getCurrentLD() const { return m_currentLD; }
    void setStopoverStatus(const SNavStopover &status) __asm__("FUN_08dcf63c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSGNavSdsNotification *message) __asm__("FUN_0806f404");
    void notify(unsigned id) __asm__("FUN_08dcf3bc");
    CSGNavSdsNotification *createAttribute(const CSGNavSdsClient &client) __asm__("FUN_08dceb88");
    void sendAttribute(int client, CSGNavSdsNotification *message) __asm__("FUN_0806ed8c");

    char m_pad0[16];
    CSGNavSdsClientList m_clients;
    char m_pad36[72];
    int m_callResult;
    int m_selectionLevel;
    int m_routeCriterion;
    SNavStopover m_stopoverStatus;
    int m_destinationCount;
    CNavLocation m_currentLD;
    int m_callResultState;
    int m_selectionLevelState;
    int m_routeCriterionState;
    int m_stopoverStatusState;
    int m_destinationCountState;
    int m_currentLDState;
};

void CSGNavSdsStub::postFile(const CHBString &fileName, const int &status, const CHBString &fileType, const int &criterion)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).address();
        CSGNavSdsNotification *message = new CSGNavSdsNotification(address, 0x200, 0x80000000);
        SSGNavSdsValues &values = message->values();
        values.m_fileName = fileName;
        values.m_fileStatus = status;
        values.m_fileType = fileType;
        values.m_fileCriterion = criterion;
        send(client, message);
    }
}

void CSGNavSdsStub::postDestination(const int &status, const CHBString &type, const CHBString &value)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).address();
        CSGNavSdsNotification *message = new CSGNavSdsNotification(address, 0x200, 0x80000002);
        SSGNavSdsValues &values = message->values();
        values.m_destinationStatus = status;
        values.m_destinationType = type;
        values.m_destinationValue = value;
        send(client, message);
    }
}

void CSGNavSdsStub::postFileInfo(const CNavSdsStringList &fileTypes, const CNavSdsStringList &languages, const int &size, const CHBString &inputType)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).address();
        CSGNavSdsNotification *message = new CSGNavSdsNotification(address, 0x200, 0x80000005);
        SSGNavSdsValues &values = message->values();
        values.m_fileTypes = fileTypes;
        values.m_languages = languages;
        values.m_fileSize = size;
        values.m_inputType = inputType;
        send(client, message);
    }
}

void CSGNavSdsStub::setStopoverStatus(const SNavStopover &status)
{
    if (m_stopoverStatusState == 2 && m_stopoverStatus.isEqual(status))
        return;
    m_stopoverStatus = status;
    notify(0xc0000003);
}

void CSGNavSdsStub::notify(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_callResultState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavSdsNotification *message = createAttribute(m_clients.at(client));
            message->values().m_callResult = getCallResult();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000001:
        m_selectionLevelState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavSdsNotification *message = createAttribute(m_clients.at(client));
            message->values().m_selectionLevel = getSelectionLevel();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000002:
        m_routeCriterionState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavSdsNotification *message = createAttribute(m_clients.at(client));
            message->values().m_routeCriterion = getRouteCriterion();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000003:
        m_stopoverStatusState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavSdsNotification *message = createAttribute(m_clients.at(client));
            message->values().m_stopoverStatus = getStopoverStatus();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000004:
        m_destinationCountState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavSdsNotification *message = createAttribute(m_clients.at(client));
            message->values().m_destinationCount = getDestinationCount();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000005:
        m_currentLDState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavSdsNotification *message = createAttribute(m_clients.at(client));
            message->values().m_currentLD = getCurrentLD();
            sendAttribute(client, message);
        }
        break;
    }
}

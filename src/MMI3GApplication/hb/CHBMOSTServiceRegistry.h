#ifndef CHBMOSTSERVICEREGISTRY_H
#define CHBMOSTSERVICEREGISTRY_H

#pragma interface

#include "CHBMOSTServiceEntry.h"

typedef __SIZE_TYPE__ size_t;
void *operator new[](size_t size);

class CHBByteList {
public:
    CHBByteList();
    CHBByteList(const CHBByteList &other);
    ~CHBByteList();
    CHBByteList &operator=(const CHBByteList &other) __asm__("FUN_08086194");

    int count() const { return m_count; }
    unsigned char &at(int index) __asm__("FUN_08085ef4");
    const unsigned char &operator[](int index) const __asm__("FUN_08085ec0");
    void resize(int count, const unsigned char &value) __asm__("FUN_08066840");
    void insertAt(int index, int count, const unsigned char *values) __asm__("FUN_080669f4");

    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

struct CHBByteOrder {
    int compare(const unsigned char &a, const unsigned char &b) const
    {
        if (a > b)
            return -1;
        return a < b;
    }
};

class CHBSortedByteList : public CHBByteList {
public:
    CHBSortedByteList(int allowDuplicates) __asm__("FUN_08085a00");
    CHBSortedByteList(const CHBSortedByteList &other);
    ~CHBSortedByteList();

    int find(const unsigned char &value) const __asm__("FUN_08086128");
    bool insert(const unsigned char &value) __asm__("FUN_080861d4");

    int m_allowDuplicates;
    CHBByteOrder m_order;
};

struct CHBMOSTNodeState {
    unsigned short m_0;
    unsigned char m_nodeId;
};

struct CHBMOSTNodeStateOrder {
    int compare(const CHBMOSTNodeState &a, const CHBMOSTNodeState &b) const __asm__("FUN_08085ac4");
};

class CHBMOSTNodeStateList {
public:
    int count() const { return m_count; }
    CHBMOSTNodeState &at(int index) __asm__("FUN_08086518");

private:
    int m_count;
};

class CHBMOSTFBlockKeyList {
public:
    int count() const { return m_count; }
    const unsigned short &at(int index) const __asm__("FUN_080860a8");

private:
    int m_count;
};

struct CHBTimerMessage {
    char m_0[20];
    int m_id;
};

struct CHBMOSTInstanceChange {
    CHBMOSTInstanceChange();
    ~CHBMOSTInstanceChange();

    CHBMOSTServiceAddress m_address;
    unsigned char m_instance;
};

class CHBMOSTServiceNotifier {
public:
    virtual ~CHBMOSTServiceNotifier();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void changeInstance(const CHBMOSTInstanceChange &change);
    void notify(int id) __asm__("FUN_08060f24");
};

class CHBMOSTServiceConfiguration {
public:
    virtual ~CHBMOSTServiceConfiguration();
    virtual int isNetworkMaster();
    virtual int maximumRetries();
    virtual int retryInterval();
};

struct CHBMOSTServiceChanges {
    CHBMOSTServiceAddressList *added() { return &m_added; }
    CHBMOSTServiceAddressList *removed() { return &m_removed; }

    char m_0[28];
    CHBMOSTServiceAddressList m_added;
    CHBMOSTServiceAddressList m_removed;
};

struct CHBMOSTVerification {
    CHBSortedByteList *readyNodes() { return &m_readyNodes; }
    CHBMOSTServiceAddressList *verified() { return &m_verified; }
    CHBMOSTServiceAddressList *dropped() { return &m_dropped; }

    int m_nodesReady;
    CHBSortedByteList m_readyNodes;
    CHBMOSTServiceAddressList m_verified;
    CHBMOSTServiceAddressList m_dropped;
};

class CHBMOSTServiceData : public CHBMOSTServiceNotifier {
public:
    CHBMOSTServiceChanges *changes() { return &m_156; }
    CHBMOSTVerification *verification() { return &m_248; }

    char m_4[104];
    CHBMOSTServiceAddressList m_108;
    char m_140[16];
    CHBMOSTServiceChanges m_156;
    CHBMOSTVerification m_248;
    CHBMOSTServiceAddressList m_340;
    CHBMOSTServiceAddressList m_372;
    CHBSortedByteList m_404;
    CHBMOSTNodeStateList m_428;
};

class CHBMOSTServiceRegistry : public CHBTimerListener {
public:
    CHBMOSTServiceRegistry(CHBMOSTServiceConfiguration *configuration, CHBMOSTServiceData *data);

    void printRegistry(CHBMOSTServiceAddressList &registry, const int &state) __asm__("FUN_08085ce8");
    void removeNode(const unsigned char &nodeId) __asm__("FUN_080871a8");
    void removeContext(const unsigned short &contextId, const int &scope) __asm__("FUN_080872ac");
    void setNodePower(int nodeId, int power) __asm__("FUN_080873c4");
    void setContextPower(const unsigned short &contextId, int power) __asm__("FUN_0808748c");
    void resumeNode(const unsigned char &nodeId) __asm__("FUN_08087530");
    void onInstanceChanged(const CHBMOSTServiceAddress &address, unsigned char instance) __asm__("FUN_080875b8");

    void removeServices(const CHBMOSTServiceAddressList &addresses, const int &incomplete) __asm__("FUN_08087820");
    void addServices(CHBMOSTServiceAddressList &services, int suspended) __asm__("FUN_08087940");
    void replaceServices(const CHBMOSTFBlockKeyList &fblockKeys, int contextId, int deviceId, int state, int suspended)
        __asm__("FUN_08087bc4");
    void handleTimer(CHBTimerMessage *message) __asm__("FUN_08087dc0");

private:
    void stopTimer(CHBMOSTServiceEntry &entry) __asm__("FUN_08085670");
    bool isReassigning(int deviceId) __asm__("FUN_08085e5c");
    int findTimer(int id) const __asm__("FUN_08085f60");
    unsigned char countInstance(unsigned char instance, CHBMOSTServiceEntryRefList &entries) __asm__("FUN_08085fbc");
    unsigned char freeInstance(CHBMOSTServiceEntryRefList &entries) __asm__("FUN_08086028");
    void unassignedFBlocks(CHBByteList &fblocks) __asm__("FUN_08086240");
    void entriesOfKey(unsigned short key, CHBMOSTServiceEntryList &entries) __asm__("FUN_08086468");
    void entriesOfFBlock(unsigned char fblock, CHBMOSTServiceEntryRefList &entries) __asm__("FUN_08086dc0");
    bool updateReadyNodes() __asm__("FUN_0808652c");
    void onTimeout(CHBMOSTServiceEntry &entry) __asm__("FUN_080869f8");
    void purge() __asm__("FUN_08086b30");
    void updateLists() __asm__("FUN_08086b90");
    void update(int force) __asm__("FUN_08086e24");

    int m_changed;
    CHBMOSTServiceAddressList *m_available;
    CHBMOSTServiceAddressList *m_registered;
    CHBMOSTServiceEntryList m_entries;
    CHBSortedByteList *m_pendingFBlocks;
    CHBMOSTServiceAddressList *m_added;
    CHBMOSTServiceAddressList *m_removed;
    CHBSortedByteList *m_readyNodes;
    int *m_nodesReady;
    CHBMOSTServiceAddressList *m_verified;
    CHBMOSTServiceAddressList *m_dropped;
    CHBMOSTServiceAddressList *m_pending;
    CHBMOSTNodeStateList *m_nodes;
    CHBMOSTServiceData *m_data;
    CHBMOSTServiceConfiguration *m_configuration;
};

int hbNodeIdOfDevice(unsigned short deviceId) __asm__("FUN_0808aff0");

#endif

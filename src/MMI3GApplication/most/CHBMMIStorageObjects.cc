/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN18CHBMMIStorageEntryC1Eiitti=0x0805ea68 _ZTV20CHBMMIStorageFactory=0x093d2b44 _ZN20CHBMMIStorageFactoryC1Ev=0x0805f320 */
#pragma interface

int hbStorageVersion() __asm__("FUN_0805ea14");

class CHBMMIStorageFactory;

struct CHBObjectType {
    int m_id[4];
    CHBMMIStorageFactory *m_factory;
};

struct CHBObjectTypeNode {
    const CHBObjectType *type() const { return m_type; }

    CHBObjectType *m_type;
    CHBObjectTypeNode *m_next;
};

extern CHBObjectType storageType __asm__("d_09a31240");
extern CHBObjectTypeNode *objectTypes __asm__("d_09a3123c");

class CHBMMIStorageFactory {
public:
    CHBMMIStorageFactory();
    virtual ~CHBMMIStorageFactory();

private:
    CHBObjectTypeNode *m_node;
};

CHBMMIStorageFactory::CHBMMIStorageFactory()
{
    m_node = new CHBObjectTypeNode();
    m_node->m_type = &storageType;
    m_node->m_type->m_factory = this;
    m_node->m_next = objectTypes;
    objectTypes = m_node;
}

class CHBMMIStorageEntry {
public:
    CHBMMIStorageEntry(int type, int count, unsigned short id, unsigned short flags, int value);

private:
    int m_0[4];
};

class CHBMMIStorageEntryList {
public:
    void insert(CHBMMIStorageEntry *const &entry) __asm__("FUN_0805f580");
    void append(CHBMMIStorageEntry *entry) { insert(entry); }

private:
    int m_0[4];
};

struct CHBMMIStorageLayout {
    int m_ready;
    int m_version;
    int m_8[4];
    CHBMMIStorageEntryList m_entries;
};

extern CHBMMIStorageLayout storageLayout __asm__("d_09a6ae5c");

CHBMMIStorageLayout *hbStorageLayout() __asm__("FUN_0805f59c");
CHBMMIStorageLayout *hbStorageLayout()
{
    if (!storageLayout.m_ready) {
        storageLayout.m_version = hbStorageVersion();
        storageLayout.m_ready = 1;
        storageLayout.m_entries.append(new CHBMMIStorageEntry(16, 1, 2, 0x101, 0x10000));
        storageLayout.m_entries.append(new CHBMMIStorageEntry(24, 1, 1, 0, 0x10001));
    }
    return &storageLayout;
}

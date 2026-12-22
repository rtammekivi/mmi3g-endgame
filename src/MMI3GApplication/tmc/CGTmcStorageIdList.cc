/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

class CTmcSource {
public:
    virtual ~CTmcSource();
    virtual void erased(int storageId, CHBString path);
    virtual void inserted(int storageId, CHBString path);
};

class CTmcIdArray {
public:
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_080d3950");

private:
    int m_count;
    int m_data[3];
};

class CTmcStorageChange {
public:
    enum { INSERT, REMOVE, UPDATE };

    int type() const __asm__("FUN_080f8418");
    int count() const __asm__("FUN_080f8428");
    int storageId(int index) const __asm__("FUN_080f8598");

private:
    int m_type;
    CTmcIdArray m_storageIds;
};

class CGTmcStorageIdList {
public:
    int count() const __asm__("FUN_080f8448");
    CTmcStorageChange &operator[](int index) __asm__("FUN_080f8584");
    void updateUsecounts(CTmcSource *source, int insert, CHBString &path) __asm__("FUN_080f85c0");
};

extern const char s_insert[] __asm__("s_093e73d8");
extern const char s_update[] __asm__("s_093e7410");

int CTmcStorageChange::storageId(int index) const
{
    if (index >= m_storageIds.count())
        return 0;
    return m_storageIds[index];
}

void CGTmcStorageIdList::updateUsecounts(CTmcSource *source, int insert, CHBString &path)
{
    for (int i = 0; i < count(); i++) {
        CTmcStorageChange &change = (*this)[i];
        switch (change.type()) {
        case CTmcStorageChange::INSERT:
            for (int j = 0; j < change.count(); j++) {
                int storageId = change.storageId(j);
                path = path + s_insert;
                if (source) {
                    insert ? source->inserted(storageId, path) : source->erased(storageId, path);
                }
            }
            break;
        case CTmcStorageChange::UPDATE:
            if (change.count() == 2) {
                int storageId = change.storageId(1);
                path = path + s_update;
                if (source) {
                    insert ? source->inserted(storageId, path) : source->erased(storageId, path);
                }
            }
            break;
        }
    }
}

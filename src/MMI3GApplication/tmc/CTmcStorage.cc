/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV11CTmcStorage=0x0955c05c _ZN11CTmcStorageC1Eii=0x08558f0c _ZN11CTmcStorageD1Ev=0x0855a704 _ZN11CTmcStorageD0Ev=0x0855a668 _ZN11CTmcStorage6insertERKii=0x0855ab88 _ZN11CTmcStorage5itemsEiiR13CTmcEntryListi=0x0855a4b4 _ZN11CTmcStorage7collectER11CTmcMessageR13CTmcEntryListi=0x0855a3b8 _ZN11CTmcStorage5eraseEi=0x0855a14c _ZN11CTmcStorage4findEi=0x08559f90 _ZN11CTmcStorage6updateEi=0x08559e5c _ZN11CTmcStorage5clearEv=0x0855a544 _ZN11CTmcStorage10positionOfEiRi=0x08559bc4 _ZN11CTmcStorage4dumpER13CHBStringList=0x0855accc _ZN11CTmcStorage4fillEiiR13CTmcEventInfo=0x08559b20 _ZN15CTmcStorageBaseC2Ev=0x080d45b8 _ZN15CTmcStorageBaseD2Ev=0x080d45d4 _ZN7CTmcKeyC1EP10CTmcSourcei=0x08d64c04 _ZN7CTmcKeyC1Eii=0x08d64bcc _ZN7CTmcKeyD1Ev=0x08d64b80 _ZN13CTmcStorageIdC1Eii=0x080f8fb8 _ZN13CTmcStorageIdD1Ev=0x080f8ff4 _ZN14CTmcIndexEntryC1Eiii=0x080fa584 _ZN14CTmcIndexEntryD1Ev=0x080fa5f8 _ZN11CTmcMessageC1EP10CTmcSourceiii=0x080f817c _ZN11CTmcMessageD1Ev=0x080d45aa _ZN13CTmcListEntryC1EiiP10CTmcSourcei=0x080f8000 _ZN11CTmcKeyListC1Ei=0x08558ed0 _ZN11CTmcKeyListD1Ev=0x08558ef4 _ZN17CTmcStorageIdListC1Ei=0x080d613c _ZN17CTmcStorageIdListD1Ev=0x080d8e14 _ZN13CTmcIndexListC1Ei=0x080d6160 _ZN13CTmcIndexListD1Ev=0x080d8dbc _ZN12CTmcFreeListC1Ei=0x080728b0 _ZN12CTmcFreeListD1Ev=0x080728e0 _ZN7CTmcLogC1Ev=0x080fa68c _ZN7CTmcLogD1Ev=0x080fa69a */
#include "CTmcStorage.h"

extern const char s_noStorageId[] __asm__("s_0955c100");
extern const char s_noIndex[] __asm__("s_0955c128");
extern const char s_noKey[] __asm__("s_0955c150");
extern const char s_eraseNoStorageId[] __asm__("s_0955c174");
extern const char s_keyAt[] __asm__("s_0955c1a8");
extern const char s_eraseNoMessage[] __asm__("s_0955c1c4");
extern const char s_erased[] __asm__("s_0955c200");
extern const char s_reuseIndex[] __asm__("s_0955c20c");
extern const char s_inserted[] __asm__("s_0955c240");
extern const char s_notInserted[] __asm__("s_0955c24c");
extern const char s_keyContent[] __asm__("s_0955c260");
extern const char s_keyLine[] __asm__("s_0955c278");
extern const char s_storageIdNotInserted[] __asm__("s_0955c294");
extern const char s_storageIdContent[] __asm__("s_0955c2d8");
extern const char s_storageIdLine[] __asm__("s_0955c2f4");
extern const char s_dumpLine[] __asm__("s_0955c310");

CTmcStorage::CTmcStorage(int indexed, int mode) : m_keys(0), m_storageIds(0), m_indexList(0), m_free(0)
{
    m_source = 0;
    m_position = -1;
    m_mode = mode;
    if (indexed) {
        m_storageIds = new CTmcStorageIdList(0);
        m_indexList = new CTmcIndexList(100);
        m_free = new CTmcFreeList(100);
    }
}

int CTmcStorage::fill(int storageId, int context, CTmcEventInfo &info)
{
    for (int i = 0; i < m_keys.count(); i++) {
        CTmcKey *key = m_keys.at(i);
        if (storageId == key->storageId()) {
            info.setPosition(key->position());
            info.setPriority(key->priority());
            info.setState(key->state(context));
            return 1;
        }
    }
    return 0;
}

int CTmcStorage::positionOf(int messageId, int &position)
{
    for (int i = 0; i < m_keys.count(); i++) {
        if (m_keys.at(i)->messageId() == messageId) {
            position = i;
            return 1;
        }
    }
    return 0;
}

int operator<(const CTmcKey &a, const CTmcKey &b) __asm__("FUN_08d64c84");

inline int operator>(const CTmcKey &a, const CTmcKey &b)
{
    return b < a;
}

void CTmcStorage::sort()
{
    for (int i = 1; i < m_keys.count(); i++) {
        CTmcKeyList &keys = m_keys;
        if (*keys.at(i) > *keys.at(i - 1)) {
            int j = i;
            do {
                int previous = j - 1;
                CTmcKey *key = keys.slot(previous);
                keys.slot(previous) = keys.slot(j);
                keys.slot(j) = key;
                j = previous;
            } while (j > 0 && *m_keys.at(j) > *m_keys.at(j - 1));
        }
    }
}

int CTmcStorage::update(int context)
{
    if (!m_indexList || !m_free || !m_storageIds)
        return 0;
    int changed = 0;
    for (int i = 0; i < m_keys.count(); i++) {
        CTmcKey *key = m_keys.at(i);
        if (key->update(context, m_mode)) {
            changed = 1;
            m_indexList->at(key->index()).setKey(key->key());
        }
    }
    if (changed) {
        sort();
        return 1;
    }
    return 0;
}

int CTmcStorage::find(int storageId)
{
    int position;
    if (m_indexList) {
        if (!m_storageIds)
            return -1;
        int found = m_storageIds->find(CTmcStorageId(storageId, 0));
        if (found == -1) {
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_noStorageId, storageId);
                m_log.write(text);
            }
            return -2;
        }
        found = m_storageIds->at(found)->index();
        if (found == -1 || found >= m_indexList->count()) {
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_noIndex, storageId);
                m_log.write(text);
            }
            return -3;
        }
        position = m_keys.find(CTmcKey(m_indexList->at(found).key(), m_indexList->at(found).messageId()));
        if (position == -1) {
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_noKey, storageId);
                m_log.write(text);
            }
        }
    } else {
        position = m_keys.find(CTmcKey(m_source, storageId));
    }
    return position;
}

bool CTmcStorage::erase(int position)
{
    if (!m_source)
        return false;
    CTmcKey *key = m_keys.at(position);
    m_source->erased(key->storageId(), key->toString());
    if (m_indexList && m_storageIds && m_free) {
        CTmcIndexEntry &entry = m_indexList->at(key->index());
        int found = m_storageIds->find(CTmcStorageId(entry.storageId(), 0));
        if (found < 0) {
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_eraseNoStorageId, entry.toString().c_str());
                m_log.write(text);
                text.format(s_keyAt, position, key->toString().c_str());
                m_log.write(text);
            }
            return false;
        }
        delete m_storageIds->at(found);
        m_storageIds->erase(found, found);
        int index = m_keys.find(CTmcKey(entry.key(), entry.messageId()));
        if (index < 0) {
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_eraseNoMessage, entry.messageId(), entry.key());
                m_log.write(text);
            }
            return false;
        }
        m_free->append(key->index());
    }
    if (m_log.isEnabled()) {
        CHBString text;
        text.format(s_erased, key->toString().c_str());
        m_log.write(text);
    }
    delete key;
    m_keys.erase(position, position);
    return true;
}

void CTmcStorage::collect(CTmcMessage &current, CTmcEntryList &result, int context)
{
    for (int i = 0; i < m_keys.count(); i++) {
        CTmcKey *key = m_keys.at(i);
        CTmcMessage message(m_source, key->messageId(), key->storageId(), key->state(context));
        if (!current.isValid()) {
            current = message;
            continue;
        }
        if (message.differs(current)) {
            result.append(current);
            current = message;
        } else {
            current.add(0);
        }
    }
}

void CTmcStorage::items(int first, int count, CTmcEntryList &result, int context)
{
    for (int i = first; i < first + count; i++) {
        if (i >= m_keys.count())
            break;
        CTmcKey *key = m_keys.at(i);
        result.append(CTmcListEntry(key->messageId(), key->storageId(), m_source, context));
    }
}

void CTmcStorage::clear()
{
    int i = 0;
    if (m_source) {
        for (; i < m_keys.count(); i++) {
            const int &storageId = m_keys.at(i)->storageId();
            CHBString text = m_keys.at(i)->toString();
            m_source->erased(storageId, text);
        }
    }
    for (i = 0; i < m_keys.count(); i++)
        delete m_keys.at(i);
    m_keys.resize(0);
    if (m_storageIds) {
        for (i = 0; i < m_storageIds->count(); i++)
            delete m_storageIds->at(i);
        m_storageIds->resize(0);
    }
    if (m_indexList)
        m_indexList->clear();
    if (m_free)
        m_free->resize(0);
}

CTmcStorage::~CTmcStorage()
{
    clear();
    delete m_free;
    delete m_indexList;
    delete m_storageIds;
    m_source = 0;
}

int CTmcStorage::insertIndexed(const int &storageId, int context)
{
    if (!m_source)
        return 0;
    int inserted = 0;
    if (!m_free || !m_indexList || !m_storageIds)
        return 0;
    int index = -1;
    if (m_free->count()) {
        index = m_free->first();
        m_free->removeFirst();
    }
    CTmcKey *key = new CTmcKey(m_source, storageId);
    key->update(context, m_mode);
    if (index != -1) {
        if (m_log.isEnabled()) {
            CHBString text;
            text.format(s_reuseIndex, index, m_indexList->at(index).storageId(), storageId);
            m_log.write(text);
        }
        m_indexList->at(index) = CTmcIndexEntry(storageId, key->messageId(), key->key());
    } else {
        index = m_indexList->count();
        m_indexList->append(CTmcIndexEntry(storageId, key->messageId(), key->key()));
    }
    key->setIndex(index);
    CTmcStorageId *id = new CTmcStorageId(storageId, index);
    if (m_storageIds->insert(id)) {
        if (m_keys.insert(key)) {
            inserted = 1;
            m_source->inserted(storageId, key->toString());
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_inserted, key->toString().c_str());
                m_log.write(text);
            }
        } else {
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_notInserted, key->toString().c_str());
                m_log.write(text);
                text.format(s_keyContent);
                m_log.write(text);
                for (int i = 0; i < m_keys.count(); i++) {
                    const int &messageId = m_keys.at(i)->messageId();
                    text.format(s_keyLine, messageId, m_keys.at(i)->key());
                    m_log.write(text);
                }
            }
            delete key;
            m_indexList->erase(index, index);
            int found = m_storageIds->find(CTmcStorageId(storageId, index));
            if (found != -1) {
                delete m_storageIds->at(found);
                m_storageIds->erase(found, found);
            }
        }
    } else {
        delete id;
        if (m_log.isEnabled()) {
            CHBString text;
            text.format(s_storageIdNotInserted, storageId, m_indexList->count());
            m_log.write(text);
            text.format(s_storageIdContent);
            m_log.write(text);
            for (int i = 0; i < m_storageIds->count(); i++) {
                int id = m_storageIds->at(i)->storageId();
                text.format(s_storageIdLine, id, m_storageIds->at(i)->index());
                m_log.write(text);
            }
        }
    }
    return inserted;
}

int CTmcStorage::insert(const int &storageId, int context)
{
    int inserted = 0;
    if (m_indexList) {
        inserted = insertIndexed(storageId, context);
    } else {
        CTmcKey *key = new CTmcKey(m_source, storageId);
        key->update(context, m_mode);
        if (m_keys.insert(key)) {
            m_source->inserted(storageId, key->toString());
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_inserted, key->toString().c_str());
                m_log.write(text);
            }
            inserted = 1;
        } else {
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_notInserted, key->toString().c_str());
                m_log.write(text);
            }
            delete key;
        }
    }
    return inserted;
}

void CTmcStorage::dump(CHBStringList &lines)
{
    for (int i = 0; i < m_keys.count(); i++) {
        CHBString text;
        text.format(s_dumpLine, m_keys.at(i)->toString().c_str());
        lines.append(text);
    }
}

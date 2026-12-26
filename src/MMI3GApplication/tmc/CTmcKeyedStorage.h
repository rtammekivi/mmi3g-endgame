#ifndef CTMCKEYEDSTORAGE_H
#define CTMCKEYEDSTORAGE_H

#pragma interface

#include "CTmcStorage.h"

class CTmcSharedMemory;

class CTmcOrderedKey {
public:
    CTmcOrderedKey(CTmcSource *source, int storageId);
    virtual ~CTmcOrderedKey();
    virtual int state(int context) __asm__("FUN_080faef8");
    virtual int isOnRoute() __asm__("FUN_080faddc");
    virtual int update(int context, int mode);
    virtual int position();
    virtual int priority();
    virtual int index();
    virtual int key();
    virtual CHBString name();
    virtual CHBString values();
    const int &storageId() const __asm__("FUN_080d465c");
    const int &messageId() const __asm__("FUN_080d466e");
    void setIndex(int index) __asm__("FUN_080d4680");
    CHBString toString() __asm__("FUN_080fae7c");

protected:
    int m_storageId;
    unsigned m_messageId;
    const CTmcSharedMemory *m_memory;
    int m_index;
};

class CTmcReferencePoint {
public:
    int m_x;
    int m_y;
    short m_8;
    unsigned short m_code;
};

class CTmcRouteKey : public CTmcOrderedKey {
public:
    CTmcRouteKey(CTmcSource *source, int storageId);
    CTmcRouteKey(int key, int messageId);
    virtual ~CTmcRouteKey();
    int operator>(const CTmcRouteKey &other) const { return other < *this; }
    int operator<(const CTmcRouteKey &other) const __asm__("FUN_080fa8ec");

private:
    int m_key;
};

class CTmcRadiusKey : public CTmcOrderedKey {
public:
    CTmcRadiusKey(CTmcSource *source, int storageId);
    CTmcRadiusKey(int key, int messageId);
    virtual ~CTmcRadiusKey();
    virtual int update(int context, int mode) __asm__("FUN_080faa98");
    int operator>(const CTmcRadiusKey &other) const { return other < *this; }
    int operator<(const CTmcRadiusKey &other) const __asm__("FUN_080fac04");

private:
    int m_distance;
    int m_direction;
    int m_isOnRoute;
    int m_32;
    CTmcReferencePoint m_reference;
    int m_routePosition;
};

class CTmcAreaKey : public CTmcOrderedKey {
public:
    CTmcAreaKey(CTmcSource *source, int storageId);
    CTmcAreaKey(int key, int messageId);
    virtual ~CTmcAreaKey();
    int operator>(const CTmcAreaKey &other) const { return other < *this; }
    int operator<(const CTmcAreaKey &other) const __asm__("FUN_080fae0c");
};

template <class Key> class CTmcOrderedKeyList {
public:
    CTmcOrderedKeyList(int ordered);
    ~CTmcOrderedKeyList();
    int count() const { return m_count; }
    Key *&slot(int i);
    Key *const &at(int i) const;
    int find(const Key &key) const;
    int insert(Key *key);
    void erase(int first, int last);
    void resize(int count, Key *const &value = 0);

private:
    int m_count;
    int m_capacity;
    Key **m_data;
    int m_growth;
    int m_ordered;
    int m_reserved;
};

template <> CTmcRouteKey *&CTmcOrderedKeyList<CTmcRouteKey>::slot(int i) __asm__("FUN_0805f3e4");
template <> CTmcRouteKey *const &CTmcOrderedKeyList<CTmcRouteKey>::at(int i) const __asm__("FUN_0807193c");
template <> void CTmcOrderedKeyList<CTmcRouteKey>::erase(int first, int last) __asm__("FUN_080772e0");
template <> void CTmcOrderedKeyList<CTmcRouteKey>::resize(int count, CTmcRouteKey *const &value) __asm__("FUN_080774b0");

template <> CTmcRadiusKey *&CTmcOrderedKeyList<CTmcRadiusKey>::slot(int i) __asm__("FUN_0805f3e4");
template <> CTmcRadiusKey *const &CTmcOrderedKeyList<CTmcRadiusKey>::at(int i) const __asm__("FUN_0807193c");
template <> void CTmcOrderedKeyList<CTmcRadiusKey>::erase(int first, int last) __asm__("FUN_080772e0");
template <> void CTmcOrderedKeyList<CTmcRadiusKey>::resize(int count, CTmcRadiusKey *const &value) __asm__("FUN_080774b0");

template <> CTmcAreaKey *&CTmcOrderedKeyList<CTmcAreaKey>::slot(int i) __asm__("FUN_0805f3e4");
template <> CTmcAreaKey *const &CTmcOrderedKeyList<CTmcAreaKey>::at(int i) const __asm__("FUN_0807193c");
template <> void CTmcOrderedKeyList<CTmcAreaKey>::erase(int first, int last) __asm__("FUN_080772e0");
template <> void CTmcOrderedKeyList<CTmcAreaKey>::resize(int count, CTmcAreaKey *const &value) __asm__("FUN_080774b0");

template <class Key> class CTmcKeyedStorage : public CTmcStorageBase {
public:
    CTmcKeyedStorage(int indexed, int mode);
    virtual ~CTmcKeyedStorage();
    virtual int count();
    virtual int insertAll(const CTmcIdList &storageIds, int context);
    virtual int insert(const int &storageId, int context);
    virtual void items(int first, int count, CTmcEntryList &result, int context);
    virtual void collect(CTmcMessage &current, CTmcEntryList &result, int context);
    virtual int retainAll(CTmcIdList &storageIds);
    virtual int eraseAll(const CTmcIdList &storageIds);
    virtual int eraseId(const int &storageId);
    virtual int storageIdAt(int position);
    virtual bool erase(int position);
    virtual int find(int storageId);
    virtual int update(int context);
    virtual void clear();
    virtual int position();
    virtual void setSource(CTmcSource *source, int position);
    virtual int stateAt(int position);
    virtual int positionOf(int messageId, int &position);
    virtual void dump(CHBStringList &lines);
    virtual int fill(int storageId, int context, CTmcEventInfo &info);
    void sort();

private:
    int insertIndexed(const int &storageId, int context);

    CTmcSource *m_source;
    int m_position;
    int m_mode;
    CTmcOrderedKeyList<Key> m_keys;
    CTmcStorageIdList *m_storageIds;
    CTmcIndexList *m_indexList;
    CTmcFreeList *m_free;
    CTmcLog m_log;
};

extern const char s_noStorageId[] __asm__("s_093e3510");
extern const char s_noIndex[] __asm__("s_093e3538");
extern const char s_noKey[] __asm__("s_093e3560");
extern const char s_eraseNoStorageId[] __asm__("s_093e3584");
extern const char s_keyAt[] __asm__("s_093e35b8");
extern const char s_eraseNoMessage[] __asm__("s_093e35d4");
extern const char s_erased[] __asm__("s_093e3610");
extern const char s_reuseIndex[] __asm__("s_093e361c");
extern const char s_inserted[] __asm__("s_093e3650");
extern const char s_notInserted[] __asm__("s_093e365c");
extern const char s_keyContent[] __asm__("s_093e3670");
extern const char s_keyLine[] __asm__("s_093e3688");
extern const char s_storageIdNotInserted[] __asm__("s_093e36a4");
extern const char s_storageIdContent[] __asm__("s_093e36e8");
extern const char s_storageIdLine[] __asm__("s_093e3704");
extern const char s_dumpLine[] __asm__("s_093e3198");

template <class Key> CTmcKeyedStorage<Key>::CTmcKeyedStorage(int indexed, int mode) : m_keys(0), m_storageIds(0), m_indexList(0), m_free(0)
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

template <class Key> int CTmcKeyedStorage<Key>::fill(int storageId, int context, CTmcEventInfo &info)
{
    for (int i = 0; i < m_keys.count(); i++) {
        Key *key = m_keys.at(i);
        if (storageId == key->storageId()) {
            info.setPosition(key->position());
            info.setPriority(key->priority());
            info.setState(key->state(context));
            return 1;
        }
    }
    return 0;
}

template <class Key> int CTmcKeyedStorage<Key>::positionOf(int messageId, int &position)
{
    for (int i = 0; i < m_keys.count(); i++) {
        if (m_keys.at(i)->messageId() == messageId) {
            position = i;
            return 1;
        }
    }
    return 0;
}

template <class Key> void CTmcKeyedStorage<Key>::sort()
{
    for (int i = 1; i < m_keys.count(); i++) {
        CTmcOrderedKeyList<Key> &keys = m_keys;
        if (*keys.at(i) > *keys.at(i - 1)) {
            int j = i;
            do {
                int previous = j - 1;
                Key *key = keys.slot(previous);
                keys.slot(previous) = keys.slot(j);
                keys.slot(j) = key;
                j = previous;
            } while (j > 0 && *m_keys.at(j) > *m_keys.at(j - 1));
        }
    }
}

template <class Key> int CTmcKeyedStorage<Key>::update(int context)
{
    if (!m_indexList || !m_free || !m_storageIds)
        return 0;
    int changed = 0;
    for (int i = 0; i < m_keys.count(); i++) {
        Key *key = m_keys.at(i);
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

template <class Key> int CTmcKeyedStorage<Key>::find(int storageId)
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
        position = m_keys.find(Key(m_indexList->at(found).key(), m_indexList->at(found).messageId()));
        if (position == -1) {
            if (m_log.isEnabled()) {
                CHBString text;
                text.format(s_noKey, storageId);
                m_log.write(text);
            }
        }
    } else {
        position = m_keys.find(Key(m_source, storageId));
    }
    return position;
}

template <class Key> bool CTmcKeyedStorage<Key>::erase(int position)
{
    if (!m_source)
        return false;
    CTmcOrderedKeyList<Key> &keys = m_keys;
    Key *key = keys.at(position);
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
        int index = m_keys.find(Key(entry.key(), entry.messageId()));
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

template <class Key> void CTmcKeyedStorage<Key>::collect(CTmcMessage &current, CTmcEntryList &result, int context)
{
    for (int i = 0; i < m_keys.count(); i++) {
        Key *key = m_keys.at(i);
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

template <class Key> void CTmcKeyedStorage<Key>::items(int first, int count, CTmcEntryList &result, int context)
{
    for (int i = first; i < first + count; i++) {
        if (i >= m_keys.count())
            break;
        Key *key = m_keys.at(i);
        result.append(CTmcListEntry(key->messageId(), key->storageId(), m_source, context));
    }
}

template <class Key> void CTmcKeyedStorage<Key>::clear()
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

template <class Key> CTmcKeyedStorage<Key>::~CTmcKeyedStorage()
{
    clear();
    delete m_free;
    delete m_indexList;
    delete m_storageIds;
    m_source = 0;
}

template <class Key> int CTmcKeyedStorage<Key>::insertIndexed(const int &storageId, int context)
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
    Key *key = new Key(m_source, storageId);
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

template <class Key> int CTmcKeyedStorage<Key>::insert(const int &storageId, int context)
{
    int inserted = 0;
    if (m_indexList) {
        inserted = insertIndexed(storageId, context);
    } else {
        Key *key = new Key(m_source, storageId);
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

template <class Key> void CTmcKeyedStorage<Key>::dump(CHBStringList &lines)
{
    for (int i = 0; i < m_keys.count(); i++) {
        CHBString text;
        text.format(s_dumpLine, m_keys.at(i)->toString().c_str());
        lines.append(text);
    }
}

#endif

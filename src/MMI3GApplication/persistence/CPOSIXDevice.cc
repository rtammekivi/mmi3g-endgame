/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZnwjRK9nothrow_t=0x0807e74c memmove=0x0804929c memcpy=0x08049910 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPOSIXDevice.h"

struct nothrow_t {
};

extern const nothrow_t nothrow __asm__("d_093d5930");
extern "C" void *memmove(void *, const void *, unsigned);
extern "C" void *memcpy(void *, const void *, unsigned);
void *operator new(unsigned size, const nothrow_t &);
void operator delete(void *);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbSetErrno(int error) __asm__("FUN_08080a1c");
int MsgError(int receiveId, int error) __asm__("FUN_08048de8");
extern const char sFile[] __asm__("s_0954b208");
extern const char sRootPath[] __asm__("s_0954b21c");
extern const char sSeparator[] __asm__("s_0954b220");

typedef int (*CompareRequests)(const CPOSIXRequestKey *, const CPOSIXRequestKey *);

int compareRequests(const CPOSIXRequestKey *a, const CPOSIXRequestKey *b) __asm__("FUN_08518212");
int searchRequests(const CPOSIXRequest *requests, int count, const CPOSIXRequestKey *key, CompareRequests compare)
    __asm__("FUN_0851827e");

int compareRequests(const CPOSIXRequestKey *a, const CPOSIXRequestKey *b)
{
    int order = 1;
    if (a->m_message > b->m_message) {
        order = -1;
    } else if (a->m_message == b->m_message) {
        if (a->m_receiver.m_parts.m_receiveId > b->m_receiver.m_parts.m_receiveId) {
            order = -1;
        } else if (a->m_receiver.m_parts.m_receiveId == b->m_receiver.m_parts.m_receiveId) {
            if (a->m_receiver.m_parts.m_offset > b->m_receiver.m_parts.m_offset)
                order = -1;
            else if (a->m_receiver.m_parts.m_offset == b->m_receiver.m_parts.m_offset)
                order = 0;
        }
    }
    return order;
}

int searchRequests(const CPOSIXRequest *requests, int count, const CPOSIXRequestKey *key, CompareRequests compare)
{
    int first = 0;
    while (count > 0) {
        int next = count / 2;
        int middle = first + next;
        if (compare(&requests[middle].m_key, key) > 0) {
            ++next;
            count -= next;
            first += next;
            next = count;
        }
        count = next;
    }
    return first;
}

unsigned CPOSIXDevice::findIndex(const CPOSIXRequestKey &key) const
{
    const CPOSIXRequest *requests = m_requests.at(0);
    unsigned count = m_requests.count();
    unsigned index = count;
    if (requests) {
        int found = searchRequests(requests, count, &key, compareRequests);
        int valid = found >= 0 && found < count;
        if (valid)
            index = found;
    }
    return index;
}

CPOSIXRequest *CPOSIXDevice::findRequest(const CPOSIXMessageId &id, int &result, unsigned &index) const
{
    result = -2;
    CPOSIXRequestKey key;
    key.m_message = id.m_message;
    key.m_receiver.m_id = id.m_receiver.m_id;
    index = findIndex(key);
    CPOSIXRequest *found = 0;
    CPOSIXRequest *request = m_requests.at(index);
    if ((!request || request->m_key.m_message != id.m_message) && index)
        request = m_requests.at(index - 1);
    if (request && request->m_key.m_message == id.m_message) {
        result = -1;
        if (request->m_key.m_receiver.m_id == id.m_receiver.m_id) {
            result = -4;
            found = request;
            if (request->isReady())
                result = 0;
        }
    }
    if (found
        && (found->m_key.m_message != id.m_message || found->m_key.m_receiver.m_id != id.m_receiver.m_id))
        hbAssertFailed(1675, sFile);
    return found;
}

void CPOSIXRequestList::remove(unsigned index)
{
    if (m_items && index < m_items->m_count) {
        memmove(&m_items->m_data[index], &m_items->m_data[index + 1],
                (m_items->m_count - index) * sizeof(CPOSIXRequest) - sizeof(CPOSIXRequest));
        --m_items->m_count;
        if (m_items->m_capacity > 1 && m_items->m_capacity > m_items->m_count * 2) {
            Items *items = (Items *)operator new(m_items->m_capacity / 2 * sizeof(CPOSIXRequest) + 8, nothrow);
            if (items) {
                items->m_capacity = m_items->m_capacity / 2;
                items->m_count = m_items->m_count;
                memcpy(items->m_data, m_items->m_data, items->m_count * sizeof(CPOSIXRequest));
                operator delete(m_items);
                m_items = items;
            }
        }
    }
}

int CPOSIXDevice::replyError(const CPOSIXMessageId &id, int error)
{
    unsigned index = 0;
    int result = 0;
    m_mutex.lock();
    int status = 0;
    CPOSIXRequest *request = findRequest(id, result, index);
    if (request) {
        if (result != -4) {
            if (result)
                hbAssertFailed(1187, sFile);
            status = MsgError(request->m_key.m_receiver.m_parts.m_receiveId, error);
            if (status)
                result = -3;
        }
        operator delete(request->m_buffer);
        m_requests.remove(index);
    }
    m_mutex.unlock();
    hbSetErrno(-status);
    return result;
}

CPOSIXNode *CPOSIXDevice::createDirectory(const char *name, CPOSIXNode *parent, int mode)
{
    CHBString path(parent ? parent->m_path : sRootPath);
    if (path.length())
        path += sSeparator;
    path += name;
    return m_interface.createNode(&m_interface.m_mount, parent ? parent : &m_interface.m_mount.m_root, name,
                                  path.c_str(), mode);
}

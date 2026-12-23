/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Iqnx/include -fno-omit-frame-pointer */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x080550b4 _ZTV14CHBPOSIXDevice=0x0807dae0 _ZN14CHBPOSIXDeviceC1EPKcjP17CHBDeviceListenerS1_=0x080708f0 _ZN14CHBPOSIXDeviceD1Ev=0x0806f324 _ZN14CHBPOSIXDeviceD0Ev=0x0806f3d0 _ZN16CHBEventReceiverC2Ev=0x0804dd9c _ZN16CHBEventReceiverD2Ev=0x0804ddcc _ZN8CHBMutexC1Ev=0x080583ac _ZN8CHBMutexD1Ev=0x080583c4 _ZN17CHBPOSIXInterfaceC1EPKcjPK17CHBPOSIXFunctionsP14CHBPOSIXDevice=0x08070c84 _ZN17CHBPOSIXInterfaceD1Ev=0x08070c54 _ZN14CHBDeviceEventC1EiiRK18CHBDeviceEventData=0x080732e0 */
#include "CHBPOSIXDevice.h"
#include <errno.h>
#include <devctl.h>
#include <sys/neutrino.h>

namespace std {
struct nothrow_t {};
}
void *operator new(unsigned size, const std::nothrow_t &) throw();
inline void *operator new(unsigned, void *p) throw() { return p; }

extern "C" void *memset(void *p, int value, unsigned size);
extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memmove(void *to, const void *from, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbLog(int channel, int level, const char *format, ...) __asm__("FUN_08058ce8");
void hbSetErrno(int error) __asm__("FUN_08057360");
int hbCancelThread(unsigned short id) __asm__("FUN_08059ea8");
void registerReceiver(CHBPOSIXDevice *device) __asm__("FUN_080733f4");
void unregisterReceiver(CHBPOSIXDevice *device) __asm__("FUN_08073410");
unsigned short startDeviceThread(CHBPOSIXInterface *const &interface, const char *name) __asm__("FUN_080708c8");
int compareRequests(const CHBPOSIXRequest &a, const CHBPOSIXRequestKey &b) __asm__("FUN_0806f088");
int lowerBound(const CHBPOSIXRequest *items, int count, const CHBPOSIXRequestKey &key, CHBPOSIXRequestCompare compare) __asm__("FUN_0806f0f4");

extern const std::nothrow_t noThrow __asm__("d_08077040");
extern const char sourceFile[] __asm__("s_0807db0c");
extern const char msgUnblockFailed[] __asm__("s_0807db20");
extern int deviceCount __asm__("d_0807fca0");
extern CHBMutex deviceCountMutex __asm__("d_08080d00");

enum {
    REQUEST_REMOVED = -4,
    REQUEST_FAILED = -3,
    REQUEST_UNKNOWN_DEVICE = -2,
    REQUEST_UNKNOWN = -1
};

inline int isWithin(int index, unsigned count)
{
    return index >= 0 && index < count;
}

inline int isMissing(const void *a, const void *b)
{
    return !a || !b;
}

inline int isPresent(const void *a, const void *b)
{
    return a && b;
}

int lowerBound(const CHBPOSIXRequest *items, int count, const CHBPOSIXRequestKey &key, CHBPOSIXRequestCompare compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(items[first + half], key) > 0) {
            ++rest;
            first += rest;
            count -= rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

unsigned CHBPOSIXDevice::indexOf(const CHBPOSIXRequestKey &key)
{
    const CHBPOSIXRequest *items = m_requests.at(0);
    unsigned count = m_requests.count();
    unsigned result = count;
    if (items) {
        int index = lowerBound(items, count, key, compareRequests);
        if (isWithin(index, count))
            result = index;
    }
    return result;
}

int CHBPOSIXDevice::notify(resmgr_context_t *ctp, io_notify_t *msg, CHBPOSIXOcb *ocb)
{
    int result = 0;
    if (!ocb || isMissing(ocb->m_ocb.attr, msg))
        hbAssertFailed(680, sourceFile);
    else {
        CHBPOSIXAttr *attr = ocb->m_ocb.attr;
        if (!attr->m_device)
            hbAssertFailed(683, sourceFile);
        else {
            CHBDeviceEventData data;
            memset(&data, 0, sizeof data);
            data.m_request.m_argument = 0;
            if (msg->i.flags & _NOTIFY_COND_INPUT)
                data.m_request.m_argument |= 1;
            if (msg->i.flags & _NOTIFY_COND_OUTPUT)
                data.m_request.m_argument |= 2;
            if (msg->i.flags == _NOTIFY_COND_OBAND)
                data.m_request.m_argument |= 4;
            result = ENOMEM;
            CHBDeviceEvent *event = new (noThrow) CHBDeviceEvent(attr->m_device->m_deviceId, CHBDeviceEvent::NOTIFY, data);
            if (event) {
                attr->m_device->m_mutex.lock();
                result = iofunc_notify(ctp, msg, attr->m_notify, 0, 0, 0);
                attr->m_device->m_mutex.unlock();
                if (result == -1) {
                    event->send();
                    event = 0;
                }
            }
            delete event;
        }
    }
    return result;
}

CHBPOSIXDevice::~CHBPOSIXDevice()
{
    unregisterReceiver(this);
    hbCancelThread(m_threadId);
    for (unsigned i = 0; i < m_requests.count(); ++i) {
        CHBPOSIXRequest *request = m_requests.at(i);
        if (!request)
            hbAssertFailed(774, sourceFile);
        else
            ::operator delete(request->m_eventMemory);
    }
    m_listener = 0;
}

CHBPOSIXRequest *CHBPOSIXDevice::find(const CHBDeviceRequestId &id, int *status, unsigned *index)
{
    *status = REQUEST_UNKNOWN_DEVICE;
    CHBPOSIXRequestKey key;
    key.m_handle = id.m_handle;
    key.m_message = id.m_message;
    CHBPOSIXRequest *result = 0;
    *index = indexOf(key);
    CHBPOSIXRequest *request = m_requests.at(*index);
    if (!request || request->m_handle != id.m_handle) {
        if (*index)
            request = m_requests.at(*index - 1);
    }
    if (request && request->m_handle == id.m_handle) {
        *status = REQUEST_UNKNOWN;
        if (request->m_message.m_value == id.m_message.m_value) {
            *status = REQUEST_REMOVED;
            result = request;
            if (result->isOpen())
                *status = 0;
        }
    }
    if (result && (result->m_handle != id.m_handle || result->m_message.m_value != id.m_message.m_value))
        hbAssertFailed(1343, sourceFile);
    return result;
}

void CHBPOSIXDevice::notify(const int &events)
{
    m_mutex.lock();
    if (events & 1)
        m_interface.triggerNotify(0);
    if (events & 2)
        m_interface.triggerNotify(1);
    if (events & 4)
        m_interface.triggerNotify(2);
    m_mutex.unlock();
}

void CHBPOSIXRequestList::remove(unsigned index)
{
    if (m_block && index < m_block->m_count) {
        memmove(&m_block->m_items[index], &m_block->m_items[index + 1], (m_block->m_count - index - 1) * sizeof(CHBPOSIXRequest));
        --m_block->m_count;
        if (m_block->m_capacity > 1 && m_block->m_capacity > m_block->m_count * 2) {
            Block *block = (Block *)operator new(m_block->m_capacity / 2 * sizeof(CHBPOSIXRequest) + 8, noThrow);
            if (block) {
                block->m_capacity = m_block->m_capacity / 2;
                block->m_count = m_block->m_count;
                memcpy(block->m_items, m_block->m_items, block->m_count * sizeof(CHBPOSIXRequest));
                ::operator delete(m_block);
                m_block = block;
            }
        }
    }
}

int CHBPOSIXDevice::reply(const CHBDeviceRequestId &id, const void *data, unsigned size, int result)
{
    int status = 0;
    unsigned index = 0;
    int error = 0;
    m_mutex.lock();
    CHBPOSIXRequest *request = find(id, &status, &index);
    if (request) {
        if (status != REQUEST_REMOVED) {
            status = REQUEST_FAILED;
            unsigned length = request->m_readSize - request->m_readOffset;
            if (length > size)
                length = size;
            struct _io_devctl_reply header;
            memset(&header, 0, sizeof header);
            header.ret_val = result;
            header.nbytes = request->m_readOffset + length;
            if (request->m_readOffset == 0) {
                iov_t parts[2] = {{&header, sizeof header}, {(void *)data, size}};
                error = MsgReplyv_r(request->m_message.m_rcvid, 0, parts, 2);
            } else {
                error = MsgWrite_r(request->m_message.m_rcvid, data, length, request->m_readOffset + request->m_offset + sizeof header);
                if (error >= 0) {
                    int replied = MsgWrite_r(request->m_message.m_rcvid, &header, sizeof header, request->m_offset);
                    if (replied >= 0)
                        replied = MsgReply_r(request->m_message.m_rcvid, 0, 0, 0);
                    if (replied < 0)
                        error = replied;
                }
            }
            if (error >= 0) {
                m_interface.updateTime(request->m_writeOffset != 0, request->m_readOffset + length != 0);
                status = error;
            }
        }
        ::operator delete(request->m_eventMemory);
        m_requests.remove(index);
    }
    m_mutex.unlock();
    hbSetErrno(-error);
    return status;
}

int CHBPOSIXDevice::replyError(const CHBDeviceRequestId &id, int code)
{
    unsigned index = 0;
    int status = 0;
    int error = 0;
    m_mutex.lock();
    CHBPOSIXRequest *request = find(id, &status, &index);
    if (request) {
        if (status != REQUEST_REMOVED) {
            if (status != 0)
                hbAssertFailed(925, sourceFile);
            error = MsgError_r(request->m_message.m_rcvid, code);
            if (error != 0)
                status = REQUEST_FAILED;
        }
        ::operator delete(request->m_eventMemory);
        m_requests.remove(index);
    }
    m_mutex.unlock();
    hbSetErrno(-error);
    return status;
}

void CHBPOSIXDevice::onEvent(CHBDeviceEvent *event)
{
    if (event->m_deviceId != m_deviceId)
        return;
    switch (event->m_kind) {
    case CHBDeviceEvent::OPENED:
        m_listener->onOpen(this, event->m_data.m_handle);
        break;
    case CHBDeviceEvent::CLOSED: {
        m_listener->onClose(this, event->m_data.m_handle);
        m_mutex.lock();
        unsigned index = firstOf(event->m_data.m_handle);
        CHBPOSIXRequest *request = m_requests.at(index);
        if (index == m_requests.count() || !request || request->m_handle != event->m_data.m_handle
            || request->m_message.m_rcvid || request->m_message.m_number || request->isOpen())
            hbAssertFailed(830, sourceFile);
        while (request && request->m_handle == event->m_data.m_handle) {
            if (request->isOpen())
                hbAssertFailed(835, sourceFile);
            m_requests.remove(index);
            request = m_requests.at(index);
        }
        m_mutex.unlock();
        break;
    }
    case CHBDeviceEvent::READ:
        m_listener->onRead(this, event->m_data.m_request.m_id, event->m_data.m_request.m_argument);
        break;
    case CHBDeviceEvent::WRITE:
        m_listener->onWrite(this, event->m_data.m_request.m_id, event->m_data.m_request.m_argument);
        break;
    case CHBDeviceEvent::DEVCTL:
        m_listener->onDevctl(this, event->m_data.m_request.m_id, event->m_data.m_request.m_argument);
        break;
    case CHBDeviceEvent::UNBLOCKED:
        m_listener->onUnblock(this, event->m_data.m_request.m_id);
        if (replyError(event->m_data.m_request.m_id, EINTR) == REQUEST_FAILED)
            hbLog(0, 2, msgUnblockFailed);
        break;
    case CHBDeviceEvent::NOTIFY:
        m_listener->onNotify(this, event->m_data.m_request.m_argument);
        break;
    }
}

int CHBPOSIXRequestList::insert(const CHBPOSIXRequest &request, unsigned index)
{
    int result = 0;
    if (m_block) {
        if (index > m_block->m_count)
            index = m_block->m_count;
        if (m_block->m_count == m_block->m_capacity) {
            unsigned capacity = m_block->m_count * 2;
            Block *block = (Block *)operator new(capacity * sizeof(CHBPOSIXRequest) + 8, noThrow);
            if (!block) {
                capacity = m_block->m_count + 1;
                block = (Block *)operator new(capacity * sizeof(CHBPOSIXRequest) + 8, noThrow);
            }
            if (block) {
                block->m_capacity = capacity;
                block->m_count = m_block->m_count + 1;
                memcpy(block->m_items, m_block->m_items, index * sizeof(CHBPOSIXRequest));
                Block *to = (Block *)((CHBPOSIXRequest *)block + index);
                const Block *from = (const Block *)((const CHBPOSIXRequest *)m_block + index);
                memcpy(&to->m_items[1], from->m_items, (m_block->m_count - index) * sizeof(CHBPOSIXRequest));
                memcpy(to->m_items, &request, sizeof(CHBPOSIXRequest));
                ::operator delete(m_block);
                m_block = block;
                result = 1;
            }
        } else {
            memmove(&m_block->m_items[index + 1], &m_block->m_items[index], (m_block->m_count - index) * sizeof(CHBPOSIXRequest));
            memcpy(&m_block->m_items[index], &request, sizeof(CHBPOSIXRequest));
            ++m_block->m_count;
            result = 1;
        }
    } else {
        unsigned capacity = 4;
        m_block = (Block *)operator new(capacity * sizeof(CHBPOSIXRequest) + 8, noThrow);
        if (!m_block) {
            capacity = 1;
            m_block = (Block *)operator new(capacity * sizeof(CHBPOSIXRequest) + 8, noThrow);
        }
        if (m_block) {
            m_block->m_count = 1;
            m_block->m_capacity = capacity;
            memcpy(m_block->m_items, &request, sizeof(CHBPOSIXRequest));
            result = 1;
        }
    }
    return result;
}

int CHBPOSIXDevice::writeData(const CHBDeviceRequestId &id, const void *data, unsigned size)
{
    int status = 0;
    unsigned index = 0;
    int error = 0;
    m_mutex.lock();
    CHBPOSIXRequest *request = find(id, &status, &index);
    if (request) {
        if (status != REQUEST_REMOVED) {
            status = REQUEST_FAILED;
            CHBPOSIXRequest changed = *request;
            unsigned length = changed.m_readSize - changed.m_readOffset;
            if (length > size)
                length = size;
            int offset = request->m_offset;
            if (request->m_kind == CHBPOSIXRequest::DEVCTL)
                offset += sizeof(struct _io_devctl_reply);
            error = MsgWrite_r(request->m_message.m_rcvid, data, length, request->m_readOffset + offset);
            if (error >= 0) {
                status = error;
                changed.m_readOffset += error;
                if (!m_requests.replace(changed, index))
                    hbAssertFailed(980, sourceFile);
            }
        }
    }
    m_mutex.unlock();
    hbSetErrno(-error);
    return status;
}

int CHBPOSIXDevice::readData(const CHBDeviceRequestId &id, void *data, unsigned size)
{
    int status = REQUEST_UNKNOWN_DEVICE;
    int error = 0;
    unsigned index = 0;
    m_mutex.lock();
    CHBPOSIXRequest *request = find(id, &status, &index);
    if (request) {
        if (status != REQUEST_REMOVED) {
            status = REQUEST_FAILED;
            CHBPOSIXRequest changed = *request;
            unsigned length = changed.m_writeSize - changed.m_writeOffset;
            if (length > size)
                length = size;
            error = MsgRead_r(request->m_message.m_rcvid, data, length, request->m_writeOffset + request->m_offset + sizeof(io_devctl_t));
            if (error >= 0) {
                status = error;
                changed.m_writeOffset += error;
                if (!m_requests.replace(changed, index))
                    hbAssertFailed(1020, sourceFile);
            }
        }
    }
    m_mutex.unlock();
    hbSetErrno(-error);
    return status;
}

int CHBPOSIXDevice::unblocked(unsigned handle, int rcvid)
{
    CHBDeviceEvent *event = 0;
    if (!rcvid)
        hbAssertFailed(609, sourceFile);
    m_mutex.lock();
    CHBPOSIXRequestKey key;
    key.m_handle = handle;
    key.m_message.m_rcvid = rcvid;
    key.m_message.m_number = 0;
    unsigned index = indexOf(key);
    CHBPOSIXRequest *request = m_requests.at(index);
    if (request && request->m_handle == handle && request->m_message.m_rcvid == rcvid && request->isWaiting()) {
        CHBPOSIXRequest changed = *request;
        if (!changed.m_eventMemory)
            hbAssertFailed(621, sourceFile);
        else {
            CHBDeviceEventData data;
            data.m_request.m_id.m_handle = changed.m_handle;
            data.m_request.m_id.m_message = request->m_message;
            event = new (changed.m_eventMemory) CHBDeviceEvent(m_deviceId, CHBDeviceEvent::UNBLOCKED, data);
            changed.m_flags |= CHBPOSIXRequest::UNBLOCKED;
        }
        changed.m_eventMemory = 0;
        if (!m_requests.replace(changed, index))
            hbAssertFailed(631, sourceFile);
    }
    m_mutex.unlock();
    if (event)
        event->send();
    return 0;
}

int CHBPOSIXDevice::unblock(resmgr_context_t *ctp, io_pulse_t *msg, CHBPOSIXOcb *ocb)
{
    int result = iofunc_unblock_default(ctp, msg, &ocb->m_ocb);
    if (result == _RESMGR_DEFAULT) {
        if (isMissing(ocb, msg) || !ocb->m_ocb.attr)
            hbAssertFailed(653, sourceFile);
        else {
            CHBPOSIXAttr *attr = ocb->m_ocb.attr;
            if (!attr->m_device)
                hbAssertFailed(657, sourceFile);
            else {
                result = attr->m_device->unblocked(ocb->m_handle, msg->value.sival_int);
                if (result == 0)
                    result = _RESMGR_NOREPLY;
            }
        }
    }
    return result;
}

void CHBPOSIXDevice::closed(unsigned handle)
{
    CHBDeviceEvent *event = 0;
    m_mutex.lock();
    unsigned index = firstOf(handle);
    CHBPOSIXRequest *request = m_requests.at(index);
    if (request && request->m_handle == handle && request->m_eventMemory) {
        if (request->m_message.m_rcvid || request->m_message.m_number)
            hbAssertFailed(251, sourceFile);
        CHBPOSIXRequest changed = *request;
        CHBDeviceEventData data;
        data.m_handle = handle;
        event = new (changed.m_eventMemory) CHBDeviceEvent(m_deviceId, CHBDeviceEvent::CLOSED, data);
        changed.m_eventMemory = 0;
        changed.m_flags |= CHBPOSIXRequest::CLOSED;
        if (!m_requests.replace(changed, index))
            hbAssertFailed(259, sourceFile);
        ++index;
        request = m_requests.at(index);
        while (request && request->m_handle == handle) {
            changed = *request;
            changed.m_flags |= CHBPOSIXRequest::CLOSED;
            if (!m_requests.replace(changed, index))
                hbAssertFailed(268, sourceFile);
            ++index;
            request = m_requests.at(index);
        }
    }
    m_mutex.unlock();
    if (event)
        event->send();
}

int CHBPOSIXDevice::close(resmgr_context_t *ctp, void *reserved, CHBPOSIXOcb *ocb)
{
    if (!ocb || !ocb->m_ocb.attr)
        hbAssertFailed(291, sourceFile);
    else {
        CHBPOSIXAttr *attr = ocb->m_ocb.attr;
        if (!attr->m_device)
            hbAssertFailed(294, sourceFile);
        else {
            attr->m_device->closed(ocb->m_handle);
            attr->m_device->m_mutex.lock();
            iofunc_notify_remove(ctp, attr->m_notify);
            attr->m_device->m_mutex.unlock();
        }
    }
    return iofunc_close_ocb_default(ctp, reserved, &ocb->m_ocb);
}

int CHBPOSIXDevice::addDevctl(CHBPOSIXRequest &request)
{
    int result = ENOMEM;
    void *memory = operator new(sizeof(CHBDeviceEvent), noThrow);
    CHBDeviceEventData data;
    data.m_request.m_id.m_handle = request.m_handle;
    data.m_request.m_id.m_message = request.m_message;
    data.m_request.m_writeSize = request.m_writeSize;
    data.m_request.m_readSize = request.m_readSize;
    data.m_request.m_argument = request.m_command;
    CHBDeviceEvent *event = new (noThrow) CHBDeviceEvent(m_deviceId, CHBDeviceEvent::DEVCTL, data);
    if (isPresent(memory, event)) {
        request.m_eventMemory = memory;
        m_mutex.lock();
        unsigned index = indexOf(request);
        if (m_requests.insert(request, index)) {
            result = 0;
            if (++m_requestNumber == 0)
                hbAssertFailed(534, sourceFile);
        }
        m_mutex.unlock();
        if (result == 0) {
            event->send();
            memory = 0;
            event = 0;
        }
    }
    delete event;
    ::operator delete(memory);
    return result;
}

int CHBPOSIXDevice::devctl(resmgr_context_t *ctp, io_devctl_t *msg, CHBPOSIXOcb *ocb)
{
    int result = iofunc_devctl_default(ctp, msg, &ocb->m_ocb);
    if (result == _RESMGR_DEFAULT) {
        if (isMissing(ocb, msg) || isMissing(ocb->m_ocb.attr, ctp))
            hbAssertFailed(561, sourceFile);
        else {
            CHBPOSIXAttr *attr = ocb->m_ocb.attr;
            if (!attr->m_device)
                hbAssertFailed(565, sourceFile);
            else {
                CHBPOSIXRequest request;
                request.m_handle = ocb->m_handle;
                request.m_message.m_number = attr->m_device->m_requestNumber;
                request.m_message.m_rcvid = ctp->rcvid;
                request.m_writeSize = 0;
                request.m_readSize = 0;
                if (msg->i.dcmd & _POSIX_DEVDIR_FROM)
                    request.m_readSize = msg->i.nbytes;
                if (msg->i.dcmd & _POSIX_DEVDIR_TO)
                    request.m_writeSize = msg->i.nbytes;
                request.m_readOffset = 0;
                request.m_writeOffset = 0;
                request.m_eventMemory = 0;
                request.m_flags = 0;
                request.m_kind = CHBPOSIXRequest::DEVCTL;
                request.m_command = msg->i.dcmd;
                request.m_offset = ctp->offset;
                result = attr->m_device->addDevctl(request);
                if (result == 0)
                    result = _RESMGR_NOREPLY;
            }
        }
    }
    return result;
}

int CHBPOSIXDevice::addWrite(CHBPOSIXRequest &request)
{
    int result = ENOMEM;
    void *memory = operator new(sizeof(CHBDeviceEvent), noThrow);
    CHBDeviceEventData data;
    data.m_request.m_id.m_handle = request.m_handle;
    data.m_request.m_id.m_message = request.m_message;
    data.m_request.m_argument = request.m_writeSize;
    CHBDeviceEvent *event = new (noThrow) CHBDeviceEvent(m_deviceId, CHBDeviceEvent::WRITE, data);
    if (isPresent(memory, event)) {
        request.m_eventMemory = memory;
        m_mutex.lock();
        unsigned index = indexOf(request);
        if (m_requests.insert(request, index)) {
            result = 0;
            if (++m_requestNumber == 0)
                hbAssertFailed(437, sourceFile);
        }
        m_mutex.unlock();
        if (result == 0) {
            event->send();
            memory = 0;
            event = 0;
        }
    }
    delete event;
    ::operator delete(memory);
    return result;
}

int CHBPOSIXDevice::write(resmgr_context_t *ctp, io_write_t *msg, CHBPOSIXOcb *ocb)
{
    int result = iofunc_write_verify(ctp, msg, &ocb->m_ocb, 0);
    if (result == 0) {
        if (isMissing(ctp, ocb) || !msg || !ocb->m_ocb.attr)
            hbAssertFailed(463, sourceFile);
        else if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
            result = ENOSYS;
        else {
            CHBPOSIXAttr *attr = ocb->m_ocb.attr;
            if (!attr->m_device)
                hbAssertFailed(473, sourceFile);
            else {
                CHBPOSIXRequest request;
                request.m_handle = ocb->m_handle;
                request.m_message.m_number = attr->m_device->m_requestNumber;
                request.m_message.m_rcvid = ctp->rcvid;
                request.m_readSize = 0;
                request.m_readOffset = 0;
                request.m_writeSize = msg->i.nbytes;
                request.m_writeOffset = 0;
                request.m_eventMemory = 0;
                request.m_flags = 0;
                request.m_kind = CHBPOSIXRequest::WRITE;
                request.m_offset = ctp->offset;
                result = attr->m_device->addWrite(request);
                if (result == 0)
                    result = _RESMGR_NOREPLY;
            }
        }
    }
    return result;
}

int CHBPOSIXDevice::addRead(CHBPOSIXRequest &request)
{
    int result = ENOMEM;
    void *memory = operator new(sizeof(CHBDeviceEvent), noThrow);
    CHBDeviceEventData data;
    data.m_request.m_id.m_handle = request.m_handle;
    data.m_request.m_id.m_message = request.m_message;
    data.m_request.m_argument = request.m_readSize;
    CHBDeviceEvent *event = new (noThrow) CHBDeviceEvent(m_deviceId, CHBDeviceEvent::READ, data);
    if (isPresent(memory, event)) {
        request.m_eventMemory = memory;
        m_mutex.lock();
        unsigned index = indexOf(request);
        if (m_requests.insert(request, index)) {
            result = 0;
            if (++m_requestNumber == 0)
                hbAssertFailed(338, sourceFile);
        }
        m_mutex.unlock();
        if (result == 0) {
            event->send();
            memory = 0;
            event = 0;
        }
    }
    delete event;
    ::operator delete(memory);
    return result;
}

int CHBPOSIXDevice::read(resmgr_context_t *ctp, io_read_t *msg, CHBPOSIXOcb *ocb)
{
    int result = iofunc_read_verify(ctp, msg, &ocb->m_ocb, 0);
    if (result == 0) {
        if (isMissing(ctp, ocb) || !msg || !ocb->m_ocb.attr)
            hbAssertFailed(367, sourceFile);
        else if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
            result = ENOSYS;
        else {
            CHBPOSIXAttr *attr = ocb->m_ocb.attr;
            if (!attr->m_device)
                hbAssertFailed(378, sourceFile);
            else {
                CHBPOSIXRequest request;
                request.m_handle = ocb->m_handle;
                request.m_message.m_number = attr->m_device->m_requestNumber;
                request.m_message.m_rcvid = ctp->rcvid;
                request.m_readSize = msg->i.nbytes;
                request.m_writeSize = 0;
                request.m_readOffset = 0;
                request.m_writeOffset = 0;
                request.m_eventMemory = 0;
                request.m_flags = 0;
                request.m_kind = CHBPOSIXRequest::READ;
                request.m_offset = ctp->offset;
                result = attr->m_device->addRead(request);
                if (result == 0)
                    result = _RESMGR_NOREPLY;
            }
        }
    }
    return result;
}

int CHBPOSIXDevice::opened(unsigned handle)
{
    int result = ENOMEM;
    CHBDeviceEventData data;
    data.m_handle = handle;
    CHBDeviceEvent *event = new (noThrow) CHBDeviceEvent(m_deviceId, CHBDeviceEvent::OPENED, data);
    void *memory = operator new(sizeof(CHBDeviceEvent), noThrow);
    if (isPresent(event, memory)) {
        CHBPOSIXRequest request;
        memset(&request, 0, sizeof request);
        request.m_handle = handle;
        request.m_message.m_rcvid = 0;
        request.m_message.m_number = 0;
        request.m_eventMemory = memory;
        request.m_flags = 0;
        request.m_kind = CHBPOSIXRequest::OPEN;
        m_mutex.lock();
        unsigned index = indexOf(request);
        result = m_requests.insert(request, index) ? 0 : ENOMEM;
        m_mutex.unlock();
        if (result == 0) {
            event->send();
            memory = 0;
            event = 0;
        }
    }
    delete event;
    ::operator delete(memory);
    return result;
}

int CHBPOSIXDevice::open(resmgr_context_t *ctp, io_open_t *msg, CHBPOSIXAttr *attr, void *extra)
{
    int result = iofunc_open_default(ctp, msg, &attr->m_attr, extra);
    if (result == 0) {
        if (!attr)
            hbAssertFailed(210, sourceFile);
        else if (!attr->m_device)
            hbAssertFailed(215, sourceFile);
        else {
            result = attr->m_device->opened(attr->m_nextHandle);
            if (result == 0)
                ++attr->m_nextHandle;
        }
    }
    return result;
}

CHBPOSIXDevice::CHBPOSIXDevice(const char *path, unsigned mode, CHBDeviceListener *listener, const char *name)
    : m_threadId(32767), m_deviceId(0), m_listener(listener), m_requestNumber(0), m_interface(path, mode & 0777, &s_functions, this)
{
    deviceCountMutex.lock();
    m_deviceId = deviceCount++;
    deviceCountMutex.unlock();
    if (m_deviceId == -1)
        hbAssertFailed(748, sourceFile);
    CHBPOSIXInterface *interface = &m_interface;
    m_threadId = startDeviceThread(interface, name);
    registerReceiver(this);
}

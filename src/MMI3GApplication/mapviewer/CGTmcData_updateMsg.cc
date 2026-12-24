/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CGTmcChangeQueueC1Ev=0x0934973c _ZN16CGTmcChangeQueueD1Ev=0x09349a78 _ZN14CGTmcNewChangeC1Eiii=0x09349572 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGTmcData.h"
#include "CHBString.h"
#include "CHBTrace.h"

class CTmcMessageIdUpdate {
public:
    enum { Insert, Delete, Update };

    int type() const __asm__("FUN_080f8418");
    int count() const __asm__("FUN_080f8428");
    int id(int index) const __asm__("FUN_080f8598");
};

class CTmcMessageIdUpdates {
public:
    int count() const __asm__("FUN_080f8448");
    const CTmcMessageIdUpdate &operator[](int index) const __asm__("FUN_080f8538");
};

struct CGTmcNewChange : public CGTmcChange {
    CGTmcNewChange(int id, int storage, int kind);
};

struct CGTmcChangeQueue : public CGTmcChangeList {
    CGTmcChangeQueue();
    ~CGTmcChangeQueue();
    void insert(int index, int n, const CGTmcChange *changes) __asm__("FUN_0934ad4c");
    void append(const CGTmcChange &change) { insert(count(), 1, &change); }

    int m_capacity;
    CGTmcChange *m_data;
    CGTmcChange m_default;
};

extern const CHBTraceInfo traceUpdateMsg __asm__("d_09d8ac98");
extern const char textInsert[] __asm__("s_09a13e34");
extern const char textUpdate[] __asm__("s_09a13e54");
extern const char textDelete[] __asm__("s_09a13e74");
extern const char clientName[] __asm__("s_09a139f4");

void CGTmcData::updateMsg(const CTmcMessageIdUpdates &updates)
{
    CHBTrace trace(&traceUpdateMsg);
    if (!m_observer || !m_storage)
        return;
    CGTmcChangeQueue changes;
    for (int i = 0; i < updates.count(); i++) {
        const CTmcMessageIdUpdate &update = updates[i];
        switch (update.type()) {
        case CTmcMessageIdUpdate::Insert:
            trace.info(textInsert);
            for (int j = 0; j < update.count(); j++) {
                int storage = update.id(j);
                int id = m_storage->messageId(storage);
                if (storage) {
                    CGTmcNewChange change(id, storage, 0);
                    changes.append(change);
                    m_storage->use(storage, clientName);
                }
            }
            break;
        case CTmcMessageIdUpdate::Update: {
            trace.info(textUpdate);
            int storage = update.id(1);
            int id = m_storage->messageId(storage);
            if (storage) {
                CGTmcNewChange change(id, storage, 2);
                changes.append(change);
                m_storage->use(storage, clientName);
            }
            break;
        }
        case CTmcMessageIdUpdate::Delete:
            trace.info(textDelete);
            for (int j = 0; j < update.count(); j++) {
                int storage = update.id(j);
                int id = m_storage->messageId(storage);
                if (storage) {
                    CGTmcNewChange change(id, storage, 1);
                    changes.append(change);
                }
            }
            break;
        }
    }
    queueChanges(changes);
}

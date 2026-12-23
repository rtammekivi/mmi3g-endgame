/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZTV10CIOSObject=0x0992f938 _ZN10CIOSObjectC2EiPKcS1_S1_=0x08f5956c _ZN10CIOSObjectD0Ev=0x08f59228 _ZN10CIOSObjectD1Ev=0x08f59278 _ZN10CIOSObjectD2Ev=0x08f592c0 _ZTV6TList2=0x0992f9bc _ZN6TList2D1Ev=0x08f59208 _ZN6TList2D0Ev=0x08f59308 _ZN6TList2C1EP10CIOSObjectRKiS3_=0x08f59548 _ZN6CValueC1EPKc=0x08f533f0 _ZN6CValueC1El=0x08f535d0 _ZN6CValueC1Ev=0x08f53860 _ZN6CValueD1Ev=0x08f51b00 _ZdlPv=0x0807e414 memcpy=0x08049910 */
#include "CIOSObject.h"
#include "ndrTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");
void hbFree(void *memory) __asm__("FUN_0805e7a0");

extern CIOSClassName iosObjectName __asm__("d_09d768b0");
extern CIOSObject errorObject __asm__("d_09d76830");
extern const char sUnknownName[] __asm__("s_0992fa10");
extern const char sAddFailed[] __asm__("s_0992fac0");
extern const char sRejected[] __asm__("s_0992fa74");
extern const char sSelfListener[] __asm__("s_0992fb00");
extern const char sGrowFailed[] __asm__("s_0992fa48");
extern CValue emptyValue __asm__("d_09d767c4");

const char *CIOSObject::className()
{
    const char *n = iosObjectName.m_name;
    if (n == 0)
        n = sUnknownName;
    return n;
}

int CIOSObject::addListener(CIOSObject *l, int argument)
{
    int ret = 1;
    if (this != l) {
        if (l->acceptListener(this)) {
            int r = m_listeners.add(l->id(), l, argument);
            if ((r < 0 && r != -5) != 0) {
                ndrTraceError(sAddFailed);
                ret = 0;
            }
        } else {
            ndrTraceStandard(sRejected);
            ret = 0;
        }
    } else {
        ndrTraceError(sSelfListener);
        ret = 0;
    }
    return ret;
}

int TList2::find(CIOSObject *object)
{
    int i;
    for (i = 0; i < m_capacity; i++) {
        if (m_entries[i].key == -3)
            break;
        if (m_entries[i].object == object)
            return i;
    }
    return -4;
}

int TList2::removeChecked(int i)
{
    if (i < 0 || i >= m_count)
        return -1;
    removeAt(i);
    return i;
}

void CIOSObject::removeListener(CIOSObject *l)
{
    int i;
    while ((i = m_listeners.find(l)) >= 0)
        m_listeners.removeChecked(i);
}

CIOSObject *TList2::objectAt(int i)
{
    if (i < 0 || i >= m_count)
        return m_invalid;
    return m_entries[i].object;
}

int TList2::argumentAt(int i)
{
    if (i < 0 || i >= m_count)
        return -3;
    return m_entries[i].argument;
}

void CIOSObject::notifyListeners()
{
    if (m_changed == 0)
        return;
    int i = 0;
    while (i < m_listeners.count()) {
        CIOSObject *o = m_listeners.objectAt(i);
        o->notify(this, m_listeners.argumentAt(i++));
    }
    m_changed = 0;
}

void CIOSObject::notifyListeners(CIOSObject *source, int argument)
{
    int i;
    if (m_changed == 0)
        return;
    for (i = 0; i < m_listeners.count(); i++) {
        int a = m_listeners.argumentAt(i);
        int m = argument == a || a == -1;
        if (m)
            m_listeners.objectAt(i)->notify(source, argument);
    }
    m_changed = 0;
}

CValue &CIOSObject::changedValue(int id)
{
    return m_changed ? m_value : emptyValue;
}

int CIOSObject::setMode(unsigned mode)
{
    if (mode > 2)
        return 0;
    m_mode = mode;
    return 1;
}

int CIOSObject::assign(const CValue &v, int mode)
{
    if (m_mode == mode) {
        if ((m_changed = reconstruct(v)) != 0)
            m_value = v;
    }
    return m_changed;
}

void TList2::clear()
{
    if (m_entries != 0) {
        hbFree(m_entries);
        m_entries = 0;
    }
    m_count = 0;
    m_capacity = 0;
}

TList2::~TList2()
{
    clear();
}

CIOSObject::~CIOSObject()
{
}

int TList2::find(int key, CIOSObject *object, int argument)
{
    int i;
    for (i = 0; i < m_capacity; i++) {
        if (m_entries[i].key == -3)
            break;
        if (m_entries[i].key == key && m_entries[i].object == object && m_entries[i].argument == argument)
            return i;
    }
    return -4;
}

int TList2::grow(const int &by)
{
    int n = m_capacity + by;
    CIOSListEntry *p = (CIOSListEntry *)hbRealloc(m_entries, n * sizeof(CIOSListEntry));
    if (p == 0) {
        ndrTraceCritical(sGrowFailed);
        return -1;
    }
    m_entries = p;
    for (int i = m_capacity; i < n; i++)
        m_entries[i].key = -3;
    int old = m_capacity;
    m_capacity = n;
    return old;
}

int TList2::add(int key, CIOSObject *object, int argument)
{
    if (find(key, object, argument) != -4)
        return -5;
    int i = freeIndex();
    if (i == -2) {
        i = grow(m_growth);
        if (i < 0)
            return -1;
    }
    CIOSListEntry entry(key, argument, object);
    memcpy(&m_entries[i], &entry, sizeof entry);
    m_count++;
    return i;
}

void TList2::init(const int &initial, const int &grow)
{
    m_growth = grow;
    m_capacity = 0;
    m_count = 0;
    m_entries = 0;
    this->grow(initial);
}

TList2::TList2(CIOSObject *invalid, const int &initial, const int &grow)
{
    m_invalid = invalid;
    init(initial, grow);
}

CIOSObject::CIOSObject(int id, const char *name, const char *b, const char *c)
    : m_listeners(&errorObject, 10, 5), m_id(id), m_name(name), m_unit(b), m_description(c)
{
    m_mode = 1;
    m_changed = 0;
}

int TList2::remove(int key, CIOSObject *object, int argument)
{
    int i = find(key, object, argument);
    if (i == -4)
        return -4;
    removeAt(i);
    return i;
}

int TList2::replace(CIOSObject *object, int argument)
{
    int i;
    for (i = 0; i < m_capacity; i++) {
        if (m_entries[i].key == -3)
            break;
        if (m_entries[i].object == object) {
            setObjectAt(i, (CIOSObject *)argument);
            return i;
        }
    }
    return -4;
}

int TList2::replace(int key, CIOSObject *object, int argument)
{
    int i = find(key, object, -1);
    if (i == -4)
        return -4;
    setObjectAt(i, (CIOSObject *)argument);
    return i;
}

int TList2::keyAt(int i)
{
    if (i < 0 || i >= m_count)
        return -3;
    return m_entries[i].key;
}

void TList2::removeAt(int index)
{
    if (index < m_count - 1) {
        CIOSListEntry entry(m_entries[m_count - 1].key, m_entries[m_count - 1].argument, m_entries[m_count - 1].object);
        memcpy(&m_entries[index], &entry, sizeof entry);
        m_entries[m_count - 1].key = -3;
        m_count--;
    } else {
        m_entries[index].key = -3;
        m_count--;
    }
}

void TList2::setObjectAt(int index, CIOSObject *object)
{
    CIOSListEntry entry(m_entries[index].key, m_entries[index].argument, object);
    memcpy(&m_entries[index], &entry, sizeof entry);
}

int TList2::findKey(int key)
{
    int i;
    for (i = 0; i < m_capacity; i++) {
        if (m_entries[i].key == -3)
            break;
        if (m_entries[i].key == key)
            return i;
    }
    return -4;
}

CIOSObject *TList2::objectOfKey(int key)
{
    if (key < 0)
        return m_invalid;
    for (int i = 0; i < m_capacity; i++) {
        if (m_entries[i].key == key)
            return m_entries[i].object;
    }
    return m_invalid;
}

int TList2::removeAll(CIOSObject *object, int argument)
{
    int removed = 0;
    for (int i = m_count - 1; i >= 0; i--) {
        if (argument != -1) {
            if (m_entries[i].object == object && m_entries[i].argument == argument) {
                removeAt(i);
                removed++;
            }
        } else if (m_entries[i].object == object) {
            removeAt(i);
            removed++;
        }
    }
    return removed;
}

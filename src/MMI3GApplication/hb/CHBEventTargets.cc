/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CHBEventTargetC1Ev=0x08076d84 _ZN14CHBEventTargetC1EiPv=0x08076d98 _ZN14CHBEventTargetC1Ei=0x08076daa _Z10hbListCopyI14CHBEventTargetEvPT_PKS1_i=0x08077038 _ZN7CHBListI14CHBEventTargetE6insertEiiPKS0_=0x08077098 _ZN7CHBListI14CHBEventTargetE6removeEii=0x08077340 */
#include "CHBList.h"

void *operator new[](__SIZE_TYPE__ size) throw();
void operator delete[](void *p);
void hbSetCurrentComponent(const int &id) __asm__("FUN_08075598");

struct CHBEventTarget {
    CHBEventTarget();
    CHBEventTarget(int event);
    CHBEventTarget(int event, void *target);
    bool operator==(const CHBEventTarget &other) const __asm__("FUN_08076dbe");

    int m_event;
    void *m_target;
};

template void CHBList<CHBEventTarget>::insert(int index, int n, const CHBEventTarget *values);
template <> void CHBList<CHBEventTarget>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}

class CHBTargetList {
public:
    void resize(int count, void *const &fill) __asm__("FUN_080774b0");
    void insert(void *const &target) __asm__("FUN_0805f580");
    void append(void *target) { insert(target); }
    void *&at(int i) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CHBEventTargets {
public:
    bool add(int event, void *target) __asm__("FUN_08077244");
    bool remove(int event, void *target) __asm__("FUN_080773ac");
    void targets(int event, CHBTargetList &targets) const __asm__("FUN_0807751c");
    void dispatch(void *event, int id, void (*handler)(void *, void *), void *target) __asm__("FUN_080775d8");

private:
    int find(const CHBEventTarget &target) const __asm__("FUN_08076fa8");
    CHBEventTarget &at(int i) const __asm__("FUN_08076f30");
    int insert(const CHBEventTarget &target) __asm__("FUN_080771d0");
    void erase(int first, int last) __asm__("FUN_08077340");

    int m_count;
    int m_4[6];
    CHBTargetList m_active;
};

bool CHBEventTargets::add(int event, void *target)
{
    bool exists = false;
    CHBEventTarget entry(event, target);
    int i = find(entry);
    if (i >= 0) {
        int count = m_count;
        int current;
        while (i < count && !exists && entry == at(current = i)) {
            i++;
            exists = entry.m_target == at(current).m_target;
        }
    }
    if (!exists)
        insert(entry);
    return !exists;
}

bool CHBEventTargets::remove(int event, void *target)
{
    bool removed = false;
    CHBEventTarget entry(event);
    int i = find(entry);
    if (i != -1) {
        int count = m_count;
        while (i < count) {
            CHBEventTarget &other = at(i);
            if (!(other == entry))
                break;
            if (other.m_target == target) {
                erase(i, i);
                removed = true;
                break;
            }
            i++;
        }
    }
    return removed;
}

void CHBEventTargets::targets(int event, CHBTargetList &targets) const
{
    targets.resize(0, 0);
    CHBEventTarget entry(event);
    int i = find(entry);
    if (i != -1) {
        targets.append(at(i).m_target);
        i++;
        int count = m_count;
        while (i < count) {
            if (!(at(i) == entry))
                break;
            targets.append(at(i).m_target);
            i++;
        }
    }
}

void CHBEventTargets::dispatch(void *event, int id, void (*handler)(void *, void *), void *target)
{
    if (handler) {
        if (target) {
            hbSetCurrentComponent(((int *)target)[2]);
            handler(event, target);
        } else {
            targets(id, m_active);
            int i;
            while ((i = m_active.count() - 1) >= 0) {
                void *active = m_active.at(i);
                m_active.remove(i, i);
                hbSetCurrentComponent(((int *)active)[2]);
                handler(event, active);
            }
        }
    }
}

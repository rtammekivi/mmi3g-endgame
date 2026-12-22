/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSignPosts.h"

struct CListenerOwner;

struct CListener {
    virtual void v0();
    virtual void v1();
    virtual void notify(CListenerOwner *owner);
};

struct CListenerList {
    int m_methods;
    CListener *m_items[20];
    unsigned int m_count;
};

struct CListenerOwner {
    int m_0;
    CListenerList m_listeners;
};

CListener **listenerAt(CListenerList *list, unsigned int index) __asm__("FUN_082c1c34");
unsigned int listenerCount(CListenerList *list) __asm__("FUN_082c1bc8");
int findListener(CListenerList *list, CListener **listener, void *compare, int start) __asm__("FUN_082c1d30");
int compareListeners(CListener **left, CListener **right) __asm__("FUN_082c1a0c");

void removeListenerAt(CListenerList *list, unsigned int index) __asm__("FUN_082c1b8c");
void notifyListeners(CListenerOwner *owner) __asm__("FUN_082c1c4c");
int removeListener(CListenerOwner *owner, CListener *listener) __asm__("FUN_082c1d8c");

void removeListenerAt(CListenerList *list, unsigned int index)
{
    if (index < list->m_count) {
        for (unsigned int i = index; i + 1 < 20; i++)
            list->m_items[i] = list->m_items[i + 1];
        list->m_count--;
    }
}

void notifyListeners(CListenerOwner *owner)
{
    for (unsigned int i = 0; i < listenerCount(&owner->m_listeners); i++)
        (*listenerAt(&owner->m_listeners, i))->notify(owner);
}

int removeListener(CListenerOwner *owner, CListener *listener)
{
    int index = findListener(&owner->m_listeners, &listener, (void *)compareListeners, 0);
    if (index >= 0) {
        removeListenerAt(&owner->m_listeners, index);
        return 1;
    }
    return 0;
}

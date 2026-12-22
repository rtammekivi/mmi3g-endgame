#ifndef CADBVIEW_H
#define CADBVIEW_H

#include "CAddressbookQueries.h"

#pragma interface

class CADBViewListener {
public:
    virtual void viewWindow(int &cta, const int &error, const CAddressbookListEntries &entries);
    virtual void v1();
    virtual void viewSize(int &cta, const int &error, const int &size);
};

class CADBView : public CHBDmsSqlClientListener {
public:
    CADBView(CADBViewListener *listener, const int &cta);
    virtual ~CADBView();
    virtual void requestStartView(const EViewType &viewType, const int &windowSize) __asm__("FUN_08886cb4");
    virtual void requestViewWindow(const long long &id, const int &movement) __asm__("FUN_08886a60");
    virtual void requestViewSize() __asm__("FUN_088867b8");

private:
    void viewSizeChanged() __asm__("FUN_08886324");
    void windowViewChanged() __asm__("FUN_08886498");
    void viewLastIdxChanged() __asm__("FUN_088868fc");
    void requestWindow(const int &current, const int &offset, const int &count) __asm__("FUN_08886848");

    CHBDmsSqlClient *m_dms;
    CADBViewListener *m_listener;
    int m_cta;
    CAddressbookQueries m_viewQueries;
    CAddressbookQueries m_countQueries;
    CAddressbookQueries m_lastEntryQueries;
    EViewType m_viewType;
    int m_movement;
    unsigned m_position;
    CHBDmsSqlView *m_countView;
    CHBDmsSqlView *m_windowView;
    CHBDmsSqlView *m_lastEntryView;
    int m_124;
    int m_windowSize;
    CAddressbookListEntry m_entry;
    CAddressbookListEntries m_window;
    int m_busy;
    int m_220;
};

#endif

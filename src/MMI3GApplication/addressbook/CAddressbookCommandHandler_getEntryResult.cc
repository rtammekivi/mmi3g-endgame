/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CAddressbookEntry.h"

class CAddressbookCommand;

class CAddressbookEntryList {
public:
    void append(const CAddressbookEntry &entry) __asm__("FUN_08884410");

private:
    int m_0[87];
};

class CAddressbookPresCtrl {
public:
    enum EEntryRequest {
        ENTRY_REQUEST_NONE,
        ENTRY_REQUEST_SINGLE,
        ENTRY_REQUEST_LIST = 3
    };

    void finalizeGetEntryResult(const int &error, const CAddressbookEntry &entry) __asm__("FUN_0887a9a8");
    void requestNextEntry() __asm__("FUN_0887ea0c");

    int m_0[103];
    int m_entryRequest;
    int m_416[35];
    CAddressbookEntry m_entry;
    CAddressbookEntryList m_entries;
};

class CAddressbookCommandHandler {
public:
    virtual ~CAddressbookCommandHandler();
    void responseGetEntry(unsigned error) __asm__("FUN_0888442c");

private:
    CAddressbookCommand *m_commands[8];
    CAddressbookPresCtrl *m_presCtrl;
};

void CAddressbookCommandHandler::responseGetEntry(unsigned error)
{
    if (m_presCtrl->m_entryRequest == CAddressbookPresCtrl::ENTRY_REQUEST_SINGLE) {
        m_presCtrl->m_entryRequest = CAddressbookPresCtrl::ENTRY_REQUEST_NONE;
        m_presCtrl->finalizeGetEntryResult(error, m_presCtrl->m_entry);
    } else if (m_presCtrl->m_entryRequest == CAddressbookPresCtrl::ENTRY_REQUEST_LIST) {
        m_presCtrl->m_entries.append(m_presCtrl->m_entry);
        m_presCtrl->requestNextEntry();
    }
}

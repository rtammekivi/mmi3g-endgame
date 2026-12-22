/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CSymbolTableC1Ev=0x082bd404 _ZN14CSymbolMessageC1Ev=0x082ba998 */
#include "rgTrace.h"

struct SLaneSymbol {
    int m_id;
    char m_kind;
    char m_direction;
};

class CLaneSymbols {
public:
    unsigned int count() const __asm__("FUN_082bd464");
    const SLaneSymbol *at(unsigned int index) const __asm__("FUN_082bd438");

    int m_0[172];
};

class CSymbolTable {
public:
    CSymbolTable();

    short m_id;
    char m_count;
    SLaneSymbol m_entries[85];
};

class CSymbolMessage {
public:
    CSymbolMessage();

    char m_data[544];
};

struct CSpeechServer;
struct CMessageBox;

struct SManeuverSymbols {
    void sendKinds() const __asm__("FUN_082bd478");
    void sendSymbols() const __asm__("FUN_082bdef8");

    int m_0;
    CLaneSymbols m_symbols;
    short m_id;
};

int laneOf(const SLaneSymbol *symbol) __asm__("FUN_082bd108");
char laneKind(const SLaneSymbol *symbol) __asm__("FUN_082bd118");
char laneDirection(const SLaneSymbol *symbol) __asm__("FUN_082bd12c");
CSpeechServer *speechServer() __asm__("FUN_082d1540");
int describeKinds(CSpeechServer *server, CSymbolMessage *message, const CSymbolTable *table) __asm__("FUN_082d174c");
int describeSymbols(CSpeechServer *server, CSymbolMessage *message, const CSymbolTable *table) __asm__("FUN_082d1708");
CMessageBox *messageBox() __asm__("FUN_08f358f8");
int showMessage(CMessageBox *box, const CSymbolMessage *message, STraceChannel *channel) __asm__("FUN_08f35964");

void SManeuverSymbols::sendKinds() const
{
    CSymbolTable table;
    table.m_id = m_id;
    table.m_count = m_symbols.count();
    for (unsigned int i = 0; i < m_symbols.count(); i++) {
        table.m_entries[i].m_id = laneOf(m_symbols.at(i));
        table.m_entries[i].m_kind = laneKind(m_symbols.at(i));
        table.m_entries[i].m_direction = laneDirection(m_symbols.at(i));
    }
    CSymbolMessage message;
    if (!describeKinds(speechServer(), &message, &table))
        showMessage(messageBox(), &message, &traceInfo);
}

void SManeuverSymbols::sendSymbols() const
{
    CSymbolTable table;
    table.m_id = m_id;
    table.m_count = m_symbols.count();
    for (unsigned int i = 0; i < m_symbols.count(); i++) {
        table.m_entries[i].m_id = m_symbols.at(i)->m_id;
        table.m_entries[i].m_kind = m_symbols.at(i)->m_kind;
        table.m_entries[i].m_direction = m_symbols.at(i)->m_direction;
    }
    CSymbolMessage message;
    if (!describeSymbols(speechServer(), &message, &table))
        showMessage(messageBox(), &message, &traceInfo);
}

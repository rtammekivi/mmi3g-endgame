/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBParameterArrayC1ERKS_=0x080994dc _ZN17CHBParameterArrayD1Ev=0x08099528 */
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

struct CArrayWindow {
    unsigned short m_functionId;
    int m_receiver;
    unsigned short m_tag;
    unsigned short m_size;
};

class CHBFunctionPropMotherArrayMap {
public:
    int canCreateSTATUSMessage(CArrayWindow *window) __asm__("FUN_0923ead0");

private:
    int indexOf(unsigned short tag) __asm__("FUN_080a19b0");
    unsigned short tagAt(int index) __asm__("FUN_080a18a0");

    int m_0[105];
    CHBParameterRecords m_records;
    CHBSelectedParameters m_changed;
    unsigned short m_changedTag;
    unsigned char m_changedPosition;
};

extern const CHBTraceInfo traceCanCreateStatus __asm__("d_09d83620");

int CHBFunctionPropMotherArrayMap::canCreateSTATUSMessage(CArrayWindow *window)
{
    CHBTrace trace(&traceCanCreateStatus);
    int canCreate = 0;
    int changedParameters = 0;
    int changedRecords = 0;
    int columns = 0;
    if (window) {
        int first = indexOf(window->m_tag);
        if (first != -1) {
            int end = first + window->m_size < m_records.count() ? first + window->m_size : m_records.count();
            for (int row = first; row < end; row++) {
                int isRecordChanged = 1;
                CHBParameterArray parameters = m_records[row].parameters();
                columns = parameters.count() - 1;
                for (int column = 1; column < parameters.count(); column++) {
                    CHBParameter *parameter = parameters[column];
                    if (m_changed.indexOf(parameter) != -1) {
                        changedParameters++;
                        m_changedPosition = column + 1;
                        m_changedTag = tagAt(row);
                    } else {
                        isRecordChanged = 0;
                    }
                }
                if (isRecordChanged)
                    changedRecords++;
            }
            if (changedRecords || changedParameters) {
                if (changedRecords == 1 && changedParameters == columns) {
                    m_changedPosition = 0;
                    canCreate = 1;
                } else if (changedRecords == 1 && changedParameters == 1) {
                    canCreate = 1;
                } else {
                    canCreate = 1;
                    m_changedTag = 0;
                    m_changedPosition = 0;
                }
            }
        }
    }
    return canCreate;
}

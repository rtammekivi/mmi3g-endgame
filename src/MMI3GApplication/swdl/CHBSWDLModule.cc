/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CHBSWDLDataObject;

extern const CHBTraceInfo traceGetDataObject __asm__("d_09d7779c");

class CHBSWDLDataObjectList {
public:
    CHBSWDLDataObject *&at(int index) __asm__("FUN_08f9dc88");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CHBSWDLDataObject **m_data;
    CHBSWDLDataObject *m_default;
};

class CHBSWDLModule {
public:
    CHBSWDLDataObject *getDataObject(int index) __asm__("FUN_08f9dcbc");

private:
    int m_0[5];
    CHBSWDLDataObjectList m_dataObjects;
};

CHBSWDLDataObject *CHBSWDLModule::getDataObject(int index)
{
    CHBTrace trace(&traceGetDataObject);
    CHBSWDLDataObject *object = 0;
    if (index < m_dataObjects.count())
        object = m_dataObjects.at(index);
    return object;
}

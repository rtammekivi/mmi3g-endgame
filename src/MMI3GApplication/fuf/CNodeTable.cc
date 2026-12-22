/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN10CPathStateD1Ev=0x08e6f5ac _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPatternPathListD1Ev=0x08e6f604 _ZN11CPatternKeyD1Ev=0x08111b6c _ZN17CPatternTableBaseD2Ev=0x08e66f08 _ZTV16CPatternKeyTable=0x0986de90 _ZN16CPatternKeyTableD1Ev=0x08e67070 _ZdlPv=0x0807e414 _ZN12CBranchStateD1Ev=0x08e6e4c0 _ZN13CPatternPathsC1EPv=0x08e6f65c _ZN13CPatternPathsD1Ev=0x08e6f6f4 _ZN14CPatternCursorC1EPv=0x08e6f994 _ZN14CPatternCursorD1Ev=0x08e6f554 _ZN16CFeatureNodeBaseC2Ev=0x08e62ea0 _ZN16CFeatureNodeBaseD2Ev=0x08e62be0 _ZTV10CGraphNode=0x0986e4f4 _ZN10CGraphNodeC1Ev=0x08e6f9b8 _ZN10CGraphNodeD0Ev=0x08e6f78c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefD1Ev=0x08e5a73c */
#include "CNodeTable.h"

CPatternKeyTable::~CPatternKeyTable()
{
    for (int position = first(); position; position = next(position))
        delete (*this)[position];
}

CGraphNode::CGraphNode() : m_paths(this), m_state(0), m_40(0), m_cursor(this), m_68(0), m_value(0)
{
}

CGraphNode::~CGraphNode()
{
    delete m_state;
}

CPatternPaths::~CPatternPaths()
{
    CHBTrace trace(&patternPathTrace);
    delete m_state;
    while (m_list.count()) {
        delete m_list.getLast().m_state;
        m_list.removeLast();
    }
}

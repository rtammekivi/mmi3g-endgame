/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CGNavDevFunctionIteratorC1EPK26CGNavDevFuncIDRoutingTable=0x08da18fc _ZN21CGNavDevStateMachinesC1Ev=0x08da1934 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN28CGNavDevStateMachineIteratorC1EP20CGNavDevStateMachinePK26CGNavDevFuncIDRoutingTable=0x08da1ab8 */
#include "CGNavDevFuncIDRoutingTable.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f8b4");
extern const char entryFormat[] __asm__("s_0984cd48");

const char *mostFunctionName(int function) __asm__("FUN_08d883f8");

class CGNavDevEvent {
public:
    unsigned short functionId() const { return m_functionId; }

private:
    char m_0[26];
    unsigned short m_functionId;
};

CGNavDevFunctionIterator CGNavDevFuncIDRoutingTable::functions() const
{
    return CGNavDevFunctionIterator(this);
}

CGNavDevStateMachines::CGNavDevStateMachines() : m_count(0), m_position(0)
{
    for (int i = 0; i < 20; i++)
        m_stateMachines[i] = 0;
}

CGNavDevStateMachineIterator CGNavDevFuncIDRoutingTable::functionsOf(CGNavDevStateMachine *stateMachine) const
{
    return CGNavDevStateMachineIterator(stateMachine, this);
}

bool CGNavDevFuncIDRoutingTable::isRouted(unsigned short functionId, CGNavDevStateMachine *stateMachine) const
{
    CHBTrace trace(&traceInfo);
    CGNavDevStateMachineIterator iterator = functionsOf(stateMachine);
    while (iterator.hasNext()) {
        if (stateMachine && trace.isEnabled(64))
            trace.debug(entryFormat, mostFunctionName(iterator.functionId()), stateMachine->name().c_str());
        if (iterator.functionId() == functionId)
            return true;
        iterator.next();
    }
    return false;
}

void CGNavDevFunctionIterator::next()
{
    unsigned short functionId = m_table->m_routes[m_index].m_functionId;
    for (m_index++; m_index < m_table->m_routes.count(); m_index++) {
        if (m_table->m_routes[m_index].m_functionId != functionId)
            break;
    }
}

bool CGNavDevFunctionIterator::hasNext() const
{
    int i = m_index;
    unsigned short functionId = i > 0 ? m_table->m_routes[i].m_functionId : 0;
    for (i++; i < m_table->m_routes.count(); i++) {
        if (m_table->m_routes[i].m_functionId != functionId)
            return true;
    }
    return false;
}

bool CGNavDevFuncIDRoutingTable::isRouted(unsigned short functionId) const
{
    CGNavDevFunctionIterator iterator = functions();
    while (iterator.hasNext()) {
        if (iterator.functionId() == functionId)
            return true;
        iterator.next();
    }
    return false;
}

bool CGNavDevFuncIDRoutingTable::isNew(unsigned short functionId, CGNavDevStateMachine *stateMachine) const
{
    int i = find(functionId);
    while (i >= 0) {
        int count = m_routes.count();
        if (m_routes[i].m_stateMachine == stateMachine)
            return false;
        i += m_routes.count() == count;
        if (i >= m_routes.count() || m_routes[i].m_functionId != functionId)
            break;
    }
    return true;
}

short CGNavDevFuncIDRoutingTable::count(unsigned short functionId) const
{
    int result = 0;
    int i = find(functionId);
    while (i >= 0) {
        int count = m_routes.count();
        if (m_routes[i].m_stateMachine)
            result++;
        i += m_routes.count() == count;
        if (i >= m_routes.count() || m_routes[i].m_functionId != functionId)
            break;
    }
    return result;
}

CGNavDevStateMachines CGNavDevFuncIDRoutingTable::take(const CGNavDevEvent &event)
{
    CGNavDevStateMachines result;
    unsigned short functionId = event.functionId();
    int i = find(functionId);
    while (i >= 0) {
        int count = m_routes.count();
        CGNavDevRoute &route = m_routes[i];
        result.append(route.m_stateMachine);
        if (route.m_flags & ONE_SHOT)
            m_routes.remove(i, i);
        i += m_routes.count() == count;
        if (i >= m_routes.count() || m_routes[i].m_functionId != functionId)
            break;
    }
    return result;
}

bool CGNavDevFuncIDRoutingTable::remove(unsigned short functionId, CGNavDevStateMachine *stateMachine)
{
    for (int i = 0; i < m_routes.count(); i++) {
        CGNavDevRoute &route = m_routes[i];
        if (route.m_stateMachine == stateMachine && route.m_functionId == functionId) {
            m_routes.remove(i, i);
            return true;
        }
    }
    return false;
}

void CGNavDevFuncIDRoutingTable::removeAll(CGNavDevStateMachine *stateMachine)
{
    int i = 0;
    while (i < m_routes.count()) {
        if (m_routes[i].m_stateMachine == stateMachine)
            m_routes.remove(i, i);
        else
            i++;
    }
}

void CGNavDevFuncIDRoutingTable::add(unsigned short functionId, CGNavDevStateMachine *stateMachine, unsigned short flags)
{
    insert(CGNavDevRoute(functionId, stateMachine, flags));
}

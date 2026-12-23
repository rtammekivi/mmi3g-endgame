/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CNavCommandQueueI9CSGNavAppE17setInsertPositionEi=0x08daea44 _ZN16CNavCommandQueueI9CSGNavAppE10deactivateEi=0x08dae9f8 _ZN16CNavCommandQueueI9CSGNavAppE10onFinishedEi=0x08daead0 _ZN16CNavCommandQueueI9CSGNavAppE5startEv=0x08daeb88 _ZN16CNavCommandQueueI9CSGNavAppE3addEP11CNavCommand=0x08daec90 _ZN16CNavCommandQueueI9CSGNavAppE10addPendingEP11CNavCommand=0x08daed0c _ZN16CNavCommandQueueI9CSGNavAppE8activateEi=0x08dae9a8 _ZN16CNavCommandQueueI9CSGNavAppE12startParentsEi=0x08dae9c6 _ZN16CNavCommandQueueI12CSGNavClientE17setInsertPositionEi=0x08dc7b5c _ZN16CNavCommandQueueI12CSGNavClientE10deactivateEi=0x08dc8eb8 _ZN16CNavCommandQueueI12CSGNavClientE10onFinishedEi=0x08dc8f4c _ZN16CNavCommandQueueI12CSGNavClientE5startEv=0x08dc9004 _ZN16CNavCommandQueueI12CSGNavClientE3addEP11CNavCommand=0x08dc90ec _ZN16CNavCommandQueueI12CSGNavClientE10addPendingEP11CNavCommand=0x08dc9168 _ZN16CNavCommandQueueI12CSGNavClientE8activateEi=0x08dc8e68 _ZN16CNavCommandQueueI12CSGNavClientE12startParentsEi=0x08dc8e86 _ZN7CHBListIP11CNavCommandEixEi=0x0805f3e4 _ZN7CHBListIP11CNavCommandE6appendERKS1_=0x0805f580 _ZN7CHBListIP11CNavCommandE6removeEii=0x080772e0 */
#include "CNavCommandQueue.h"

class CSGNavApp;
class CSGNavClient;

template <class Client> void CNavCommandQueue<Client>::setInsertPosition(int position)
{
    if (position < m_commands.count())
        m_position = position;
}

template <class Client> void CNavCommandQueue<Client>::deactivate(int root)
{
    if (root == m_root)
        return;
    m_isActive = 0;
    if (m_parent)
        m_parent->deactivate(root);
}

template <class Client> void CNavCommandQueue<Client>::onFinished(int id)
{
    if (!m_commands.count())
        return;
    if (id != m_commands[0]->id())
        return;
    if (m_timer.m_listener && m_timer.isRunning())
        m_timer.m_listener->onTimer(0);
    m_timer.stop();
    m_commands.remove(0, 0);
    m_isRunning = 0;
    if (!start() && m_parent) {
        m_parent->activate(m_root);
        m_parent->startParents(m_root);
    }
}

template <class Client> int CNavCommandQueue<Client>::start()
{
    if (m_commands.count() <= 0)
        return 0;
    m_isRunning = 1;
    if (!m_commands[0]->m_isPending) {
        m_commands[0]->execute();
        m_commands.remove(0, 0);
        m_isRunning = 0;
        if (m_commands.count() > 0) {
            m_isRunning = start();
        } else {
            m_isRunning = 0;
            if (m_parent) {
                m_parent->activate(m_root);
                m_parent->startParents(m_root);
            }
        }
    } else {
        if (m_commands[0]->timeout())
            m_timer.start(m_commands[0]->timeout(), 1);
        m_commands[0]->execute();
    }
    return m_isRunning;
}

template <class Client> void CNavCommandQueue<Client>::add(CNavCommand *command)
{
    command->m_isPending = 0;
    if (m_isActive && !m_isRunning) {
        command->execute();
        m_isRunning = 0;
        return;
    }
    if (m_position > 0)
        insert(m_commands, m_position, command);
    else
        m_commands.append(static_cast<CNavCommand *>(command));
    if (m_parent)
        m_parent->deactivate(m_root);
}

template <class Client> void CNavCommandQueue<Client>::addPending(CNavCommand *command)
{
    command->m_isPending = 1;
    if (m_position > 0)
        insert(m_commands, m_position, command);
    else
        m_commands.append(static_cast<CNavCommand *>(command));
    if (m_isActive) {
        if (m_parent)
            m_parent->deactivate(m_root);
        if (!m_isRunning) {
            m_isRunning = 1;
            if (command->timeout())
                m_timer.start(command->timeout(), 1);
            command->execute();
        }
    }
}

template void CNavCommandQueue<CSGNavApp>::setInsertPosition(int position);
template void CNavCommandQueue<CSGNavApp>::deactivate(int root);
template void CNavCommandQueue<CSGNavApp>::onFinished(int id);
template int CNavCommandQueue<CSGNavApp>::start();
template void CNavCommandQueue<CSGNavApp>::add(CNavCommand *command);
template void CNavCommandQueue<CSGNavApp>::addPending(CNavCommand *command);
template void CNavCommandQueue<CSGNavClient>::setInsertPosition(int position);
template void CNavCommandQueue<CSGNavClient>::deactivate(int root);
template void CNavCommandQueue<CSGNavClient>::onFinished(int id);
template int CNavCommandQueue<CSGNavClient>::start();
template void CNavCommandQueue<CSGNavClient>::add(CNavCommand *command);
template void CNavCommandQueue<CSGNavClient>::addPending(CNavCommand *command);

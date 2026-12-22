/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLISM.h"

extern const char s_detailGetacmdRelease[] __asm__("s_0984b0c8");
extern const char s_callQueued[] __asm__("s_0984b0e4");
extern const char s_noRequestsToHandleInQ[] __asm__("s_0984b0f4");
extern const char s_valueSpellcmdRelease[] __asm__("s_0984b110");
extern const char s_transformGetcmdRelease[] __asm__("s_0984b12c");
extern const char s_valueCountcmdRelease[] __asm__("s_0984b148");
extern const char s_valueListcmdRelease[] __asm__("s_0984b164");
extern const char s_selectionCriteriacmdRelease[] __asm__("s_0984b248");
extern const CHBTraceInfo traceNavigationTopicLI __asm__("d_09d0f830");

void CGNavDevLISM::processDetailGetRelease()
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_detailGetacmdRelease);
    if (m_detailQueue.count() > 0) {
        if (!m_detailGet.m_isActive) {
            const CGNavDevDetailGet &command = m_detailQueue[0];
            m_detailGet = command;
            if (trace.isEnabled(64))
                trace.debug(s_callQueued, m_detailGet.toString().c_str());
            m_detailQueue.remove(0, 0);
            controller()->enqueueCommand(m_detailGet, 0);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_noRequestsToHandleInQ);
    }
}

void CGNavDevLISM::processValueSpellGetRelease()
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_valueSpellcmdRelease);
    if (m_spellQueue.count() > 0) {
        if (!m_valueSpellGet.m_isActive) {
            const CGNavDevValueSpellGet &command = m_spellQueue[0];
            m_valueSpellGet = command;
            if (trace.isEnabled(64))
                trace.debug(s_callQueued, m_valueSpellGet.toString().c_str());
            m_spellQueue.remove(0, 0);
            controller()->enqueueCommand(m_valueSpellGet, 1);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_noRequestsToHandleInQ);
    }
}

void CGNavDevLISM::processTransformGetRelease()
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_transformGetcmdRelease);
    if (m_transformQueue.count() > 0) {
        if (!m_transformGet.m_isActive) {
            const CGNavDevTransformGet &command = m_transformQueue[0];
            m_transformGet = command;
            if (trace.isEnabled(64))
                trace.debug(s_callQueued, m_transformGet.toString().c_str());
            m_transformQueue.remove(0, 0);
            controller()->enqueueCommand(m_transformGet, 0);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_noRequestsToHandleInQ);
    }
}

void CGNavDevLISM::processValueCountGetRelease()
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_valueCountcmdRelease);
    if (m_countQueue.count() > 0) {
        if (!m_valueCountGet.m_isActive) {
            const CGNavDevValueCountGet &command = m_countQueue[0];
            m_valueCountGet = command;
            if (trace.isEnabled(64))
                trace.debug(s_callQueued, m_valueCountGet.toString().c_str());
            m_countQueue.remove(0, 0);
            controller()->enqueueCommand(m_valueCountGet, 0);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_noRequestsToHandleInQ);
    }
}

void CGNavDevLISM::processValueListGetRelease()
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_valueListcmdRelease);
    if (m_listQueue.count() > 0) {
        if (!m_valueListGet.m_isActive) {
            const CGNavDevValueListGet &command = m_listQueue[0];
            m_valueListGet = command;
            if (trace.isEnabled(64))
                trace.debug(s_callQueued, m_valueListGet.toString().c_str());
            m_listQueue.remove(0, 0);
            controller()->enqueueCommand(m_valueListGet, 0);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_noRequestsToHandleInQ);
    }
}

void CGNavDevLISM::processSelectionCriteriaGetRelease()
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_selectionCriteriacmdRelease);
    if (m_criteriaQueue.count() > 0) {
        if (!m_selectionCriteriaGet.m_isActive) {
            const CGNavDevSelectionCriteriaGet &command = m_criteriaQueue[0];
            m_selectionCriteriaGet = command;
            if (trace.isEnabled(64))
                trace.debug(s_callQueued, m_selectionCriteriaGet.toString().c_str());
            m_criteriaQueue.remove(0, 0);
            controller()->enqueueCommand(m_selectionCriteriaGet, 0);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_noRequestsToHandleInQ);
    }
}

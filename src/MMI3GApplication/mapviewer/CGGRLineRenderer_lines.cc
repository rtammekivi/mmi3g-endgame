/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c  _ZN16CGGRLineRenderer10drawJointsI14CGGRLineWalkerEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArray=0x092cb824 _ZN16CGGRLineRenderer10drawJointsI15CGGRPointWalkerEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArray=0x092cb978 _ZN16CGGRLineRenderer7addLineI14CGGRLineWalkerLi0ELi1EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cbaec _ZN16CGGRLineRenderer7addLineI14CGGRLineWalkerLi1ELi1EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cbec4 _ZN16CGGRLineRenderer7addLineI14CGGRLineWalkerLi2ELi1EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cc570 _ZN16CGGRLineRenderer7addLineI15CGGRPointWalkerLi0ELi1EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cbcc8 _ZN16CGGRLineRenderer7addLineI15CGGRPointWalkerLi1ELi1EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cc240 _ZN16CGGRLineRenderer7addLineI15CGGRPointWalkerLi2ELi1EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cc784 _ZN16CGGRLineRenderer7addLineI14CGGRLineWalkerLi0ELi0EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cc9b0 _ZN16CGGRLineRenderer7addLineI14CGGRLineWalkerLi1ELi0EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092ccfe8 _ZN16CGGRLineRenderer7addLineI14CGGRLineWalkerLi2ELi0EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cd8ec _ZN16CGGRLineRenderer7addLineI15CGGRPointWalkerLi0ELi0EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cccc0 _ZN16CGGRLineRenderer7addLineI15CGGRPointWalkerLi1ELi0EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cd498 _ZN16CGGRLineRenderer7addLineI15CGGRPointWalkerLi2ELi0EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cdbfc _ZN16CGGRLineRenderer8drawLineI14CGGRLineWalkerLi0EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092ccbc4 _ZN16CGGRLineRenderer8drawLineI14CGGRLineWalkerLi1EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cd39c _ZN16CGGRLineRenderer8drawLineI14CGGRLineWalkerLi2EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cdb00 _ZN16CGGRLineRenderer8drawLineI15CGGRPointWalkerLi0EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cceec _ZN16CGGRLineRenderer8drawLineI15CGGRPointWalkerLi1EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cd7f0 _ZN16CGGRLineRenderer8drawLineI15CGGRPointWalkerLi2EEEvRK14SGGRLinePointsRK15SGGRDrawContextRT_R15CGGRVertexArraySB_=0x092cde28 __fpscr_values=0x09a61230 */
#include "CGGRLineRenderer.h"

extern const char fileCGGRLineRenderer[] __asm__("s_09a06b30");

template <class Walker, int Kind, int IsShort>
void CGGRLineRenderer::addLine(const SGGRLinePoints &line, const SGGRDrawContext &context, Walker &walker, CGGRVertexArray &vertices, CGGRVertexArray &joints)
{
    CGGRValue position(0);
    CGGRValue limit(8192.0f / context.lineScale());
    CGGRValue direction(1);
    if (context.isCollected()) {
        CGGRValue previousX;
        CGGRValue previousY;
        CGGRValue x;
        CGGRValue y;
        x = walker.startX();
        y = walker.startY();
        do {
            previousX = x;
            previousY = y;
            x = walker.x();
            y = walker.y();
            addVertex<Kind, IsShort>(vertices, previousX, previousY, position);
            if (Kind == eVertexStart) {
                CGGRValue step(direction * walker.length());
                if ((position + step >= limit || position + step <= -limit) != 0) {
                    direction = -direction;
                    step = -step;
                }
                position = position + step;
            }
            addVertex<Kind, IsShort>(vertices, x, y, position);
            addTriangle(previousX, previousY, x, y, context, joints);
            addTriangle(x, y, previousX, previousY, context, joints);
        } while (walker.next());
    } else {
        m_count = line.m_count;
        reserve();
        m_next = m_begin;
        CGGRValue x;
        CGGRValue y;
        x = walker.startX();
        y = walker.startY();
        if (Kind == eVertexStart && !IsShort)
            addPoint(x, y, CGGRValue(0), CGGRValue(0));
        else
            addVertex<Kind, IsShort>(x, y, position);
        do {
            if (walker.isAdded()) {
                m_count++;
                reserve();
            }
            endOf(walker, x, y);
            if (Kind == eVertexStart) {
                CGGRValue step(direction * walker.length());
                if ((position + step >= limit || position + step <= -limit) != 0) {
                    direction = -direction;
                    step = -step;
                }
                position = position + step;
            }
            addVertex<Kind, IsShort>(x, y, position);
        } while (walker.next());
    }
}

template <class Walker, int Kind>
void CGGRLineRenderer::drawLine(const SGGRLinePoints &line, const SGGRDrawContext &context, Walker &walker, CGGRVertexArray &vertices, CGGRVertexArray &joints)
{
    if (line.m_count < 2)
        hbAssertFailed(896, fileCGGRLineRenderer);
    if (context.m_graphics->hasShortVertices())
        addLine<Walker, Kind, 1>(line, context, walker, vertices, joints);
    else
        addLine<Walker, Kind, 0>(line, context, walker, vertices, joints);
    if (context.isDrawn()) {
        drawVertices(context);
        walker.restart();
        if (context.m_capWidth > 2 && context.m_graphics->m_hasJoints)
            drawJoints(line, context, walker, joints);
    }
}

template <class Walker>
void CGGRLineRenderer::drawJoints(const SGGRLinePoints &line, const SGGRDrawContext &context, Walker &walker, CGGRVertexArray &joints)
{
    if (context.m_capWidth > 1 && !(context.m_flags & 24)) {
        int count = (line.m_count - 1) * 6;
        if (!(context.m_features & 6)) {
            m_count = count;
            reserve();
            m_next = m_begin;
        }
        CGGRValue x;
        CGGRValue y;
        CGGRValue previousX;
        CGGRValue previousY;
        x = walker.startX();
        y = walker.startY();
        do {
            previousX = x;
            previousY = y;
            x = walker.x();
            y = walker.y();
            if (walker.isAdded()) {
                m_count += 6;
                reserve();
            }
            addTriangle(x, y, previousX, previousY, context, joints);
            addTriangle(previousX, previousY, x, y, context, joints);
        } while (walker.next());
        if (!(context.m_features & 6)) {
            int components = context.m_textureKind + 2;
            int vertices = (m_next - m_begin) / components;
            setPointers(components * 4, m_begin, context);
            context.m_graphics->draw(4, 0, vertices);
        }
    }
}

template void CGGRLineRenderer::drawJoints<CGGRLineWalker>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &);
template void CGGRLineRenderer::drawJoints<CGGRPointWalker>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRLineWalker, eVertexPlain, 1>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRLineWalker, eVertexPlain, 0>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::drawLine<CGGRLineWalker, eVertexPlain>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRPointWalker, eVertexPlain, 1>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRPointWalker, eVertexPlain, 0>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::drawLine<CGGRPointWalker, eVertexPlain>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRLineWalker, eVertexStart, 1>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRLineWalker, eVertexStart, 0>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::drawLine<CGGRLineWalker, eVertexStart>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRPointWalker, eVertexStart, 1>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRPointWalker, eVertexStart, 0>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::drawLine<CGGRPointWalker, eVertexStart>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRLineWalker, eVertexTextured, 1>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRLineWalker, eVertexTextured, 0>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::drawLine<CGGRLineWalker, eVertexTextured>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRLineWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRPointWalker, eVertexTextured, 1>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::addLine<CGGRPointWalker, eVertexTextured, 0>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);
template void CGGRLineRenderer::drawLine<CGGRPointWalker, eVertexTextured>(const SGGRLinePoints &, const SGGRDrawContext &, CGGRPointWalker &, CGGRVertexArray &, CGGRVertexArray &);

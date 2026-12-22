/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const char s_textCommand[] __asm__("s_094236a0");
extern const char s_lineCommand[] __asm__("s_094236bc");
extern const char s_dotCommand[] __asm__("s_094236f4");

struct CPlotPoint {
    long m_x;
    long m_y;
};

class CPlotCommand {
public:
    void drawText(const CPlotPoint &point, const char *text, int colour) __asm__("FUN_08229a0c");
    void drawDot(const CPlotPoint &point, unsigned long size, int colour) __asm__("FUN_08229a5c");
    void drawLine(const CPlotPoint &start, const CPlotPoint &end, int colour) __asm__("FUN_08229aac");
    const char *getColourName(int colour) __asm__("FUN_0822997c");

private:
    int m_enabled;
    const CNavTraceChannel *m_channel;
};

void CPlotCommand::drawText(const CPlotPoint &point, const char *text, int colour)
{
    if (!m_enabled)
        return;
    navTrace(*m_channel, s_textCommand, point.m_x, point.m_y, getColourName(colour), text);
}

void CPlotCommand::drawDot(const CPlotPoint &point, unsigned long size, int colour)
{
    if (!m_enabled)
        return;
    navTrace(*m_channel, s_dotCommand, point.m_x, point.m_y, getColourName(colour), size);
}

void CPlotCommand::drawLine(const CPlotPoint &start, const CPlotPoint &end, int colour)
{
    if (!m_enabled)
        return;
    navTrace(*m_channel, s_lineCommand, start.m_x, start.m_y, end.m_x, end.m_y, getColourName(colour));
}

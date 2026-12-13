/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBTrace.h"
#include "CHBString.h"

class CDataDisplayProxy {
public:
    void setStyle(const int &style) __asm__("FUN_091721cc");
    void showFrame(const int &id) __asm__("FUN_09172164");
    void hideFrame(const int &id) __asm__("FUN_09172198");
    void drawStatusLine(const CHBString &text, const int &cell) __asm__("FUN_09172348");
    void drawTextInList(const CHBString &text, const int &line, bool highlighted) __asm__("FUN_091723e0");
    void drawCursor(const int &line, bool cursor, bool up, bool down) __asm__("FUN_09172440");
    void drawPhoneBar(const CHBString &bars) __asm__("FUN_09172490");
};

struct CConsoleCommand;
struct CConsoleArg;

extern CDataDisplayProxy *g_ddProxy __asm__("d_09a5028c");
int ddProxyValid() __asm__("FUN_088bd8d4");
void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");
void getArgString(CConsoleCommand *cmd, CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");

extern const char s_pointerValid[] __asm__("s_0969995c");
extern const char s_noProxy[] __asm__("s_0969989c");
extern const char s_wrongLine[] __asm__("s_096999fc");

extern const char s_wrongFrame[] __asm__("s_09699970");

extern const char s_showFrame[] __asm__("s_0969994c");
extern const CHBTraceInfo tiShowFrame __asm__("d_09d00dd0");
extern CConsoleCommand cmdShowFrame __asm__("d_09d00c3c");
extern CConsoleArg argShowFrame __asm__("d_09d00c2c");
int ddShowFrame() __asm__("FUN_088bdbac");

int ddShowFrame()
{
    CHBTrace trace(&tiShowFrame);
    trace.info(s_showFrame);
    if (ddProxyValid() == 1) {
        trace.info(s_pointerValid);
        int id = 0;
        getArgInt(&cmdShowFrame, &argShowFrame, &id);
        switch (id) {
        case 1:
            g_ddProxy->showFrame(1);
            break;
        case 2:
            g_ddProxy->showFrame(2);
            break;
        case 3:
            g_ddProxy->showFrame(3);
            break;
        default:
            trace.info(s_wrongFrame, id);
            break;
        }
    } else {
        trace.info(s_noProxy);
    }
    return 0;
}

extern const char s_hideFrame[] __asm__("s_09699988");
extern const CHBTraceInfo tiHideFrame __asm__("d_09d00dc4");
extern CConsoleCommand cmdHideFrame __asm__("d_09d00c10");
extern CConsoleArg argHideFrame __asm__("d_09d00c00");
int ddHideFrame() __asm__("FUN_088bdc98");

int ddHideFrame()
{
    CHBTrace trace(&tiHideFrame);
    trace.info(s_hideFrame);
    if (ddProxyValid() == 1) {
        trace.info(s_pointerValid);
        int id = 0;
        getArgInt(&cmdHideFrame, &argHideFrame, &id);
        switch (id) {
        case 1:
            g_ddProxy->hideFrame(1);
            break;
        case 2:
            g_ddProxy->hideFrame(2);
            break;
        case 3:
            g_ddProxy->hideFrame(3);
            break;
        default:
            trace.info(s_wrongFrame, id);
            break;
        }
    } else {
        trace.info(s_noProxy);
    }
    return 0;
}

extern const char s_drawStatusLine[] __asm__("s_096999ac");
extern const char s_wrongCell[] __asm__("s_096999c0");
extern const CHBTraceInfo tiDrawStatusLine __asm__("d_09d00da0");
extern CConsoleCommand cmdDrawStatusLine __asm__("d_09d00b8c");
extern CConsoleArg argDrawStatusLineText __asm__("d_09d00b7c");
extern CConsoleArg argDrawStatusLineCell __asm__("d_09d00b6c");
int ddDrawStatusLine() __asm__("FUN_088bde1c");

int ddDrawStatusLine()
{
    CHBTrace trace(&tiDrawStatusLine);
    trace.info(s_drawStatusLine);
    if (ddProxyValid() == 1) {
        trace.info(s_pointerValid);
        CHBString text;
        int cell = 0;
        getArgString(&cmdDrawStatusLine, &argDrawStatusLineText, &text);
        getArgInt(&cmdDrawStatusLine, &argDrawStatusLineCell, &cell);
        switch (cell) {
        case 1:
            g_ddProxy->drawStatusLine(text, 1);
            break;
        case 2:
            g_ddProxy->drawStatusLine(text, 2);
            break;
        default:
            trace.info(s_wrongCell, cell);
            break;
        }
    } else {
        trace.info(s_noProxy);
    }
    return 0;
}

extern const char s_drawTextInList[] __asm__("s_096999e8");
extern const CHBTraceInfo tiDrawTextInList __asm__("d_09d00d88");
extern CConsoleCommand cmdDrawTextInList __asm__("d_09d00b24");
extern CConsoleArg argDrawTextInListText __asm__("d_09d00b14");
extern CConsoleArg argDrawTextInListLine __asm__("d_09d00b04");
extern CConsoleArg argDrawTextInListHighlighted __asm__("d_09d00af4");
int ddDrawTextInList() __asm__("FUN_088bdfc0");

int ddDrawTextInList()
{
    CHBTrace trace(&tiDrawTextInList);
    trace.info(s_drawTextInList);
    if (ddProxyValid() == 1) {
        trace.info(s_pointerValid);
        CHBString text;
        int line = 0;
        int highlighted = 0;
        getArgString(&cmdDrawTextInList, &argDrawTextInListText, &text);
        getArgInt(&cmdDrawTextInList, &argDrawTextInListLine, &line);
        getArgInt(&cmdDrawTextInList, &argDrawTextInListHighlighted, &highlighted);
        bool hl = false;
        if (highlighted != 0)
            hl = true;
        switch (line) {
        case 1:
            g_ddProxy->drawTextInList(text, 1, hl);
            break;
        case 2:
            g_ddProxy->drawTextInList(text, 2, hl);
            break;
        case 3:
            g_ddProxy->drawTextInList(text, 3, hl);
            break;
        case 4:
            g_ddProxy->drawTextInList(text, 4, hl);
            break;
        default:
            trace.info(s_wrongLine, line);
            break;
        }
    } else {
        trace.info(s_noProxy);
    }
    return 0;
}

extern const char s_drawCursor[] __asm__("s_09699a10");
extern const CHBTraceInfo tiDrawCursor __asm__("d_09d00d7c");
extern CConsoleCommand cmdDrawCursor __asm__("d_09d00ad8");
extern CConsoleArg argDrawCursorLine __asm__("d_09d00ac8");
extern CConsoleArg argDrawCursorShow __asm__("d_09d00ab8");
extern CConsoleArg argDrawCursorUp __asm__("d_09d00aa8");
extern CConsoleArg argDrawCursorDown __asm__("d_09d00a98");
int ddDrawCursor() __asm__("FUN_088be10c");

int ddDrawCursor()
{
    CHBTrace trace(&tiDrawCursor);
    trace.info(s_drawCursor);
    if (ddProxyValid() == 1) {
        trace.info(s_pointerValid);
        int line = 0;
        int showCursor = 0;
        int showUp = 0;
        int showDown = 0;
        getArgInt(&cmdDrawCursor, &argDrawCursorLine, &line);
        getArgInt(&cmdDrawCursor, &argDrawCursorShow, &showCursor);
        getArgInt(&cmdDrawCursor, &argDrawCursorUp, &showUp);
        getArgInt(&cmdDrawCursor, &argDrawCursorDown, &showDown);
        bool cursor = false;
        bool up = false;
        bool down = false;
        if (showCursor != 0)
            cursor = true;
        if (showUp != 0)
            up = true;
        if (showDown != 0)
            down = true;
        switch (line) {
        case 1:
            g_ddProxy->drawCursor(1, cursor, up, down);
            break;
        case 2:
            g_ddProxy->drawCursor(2, cursor, up, down);
            break;
        case 3:
            g_ddProxy->drawCursor(3, cursor, up, down);
            break;
        case 4:
            g_ddProxy->drawCursor(4, cursor, up, down);
            break;
        default:
            trace.info(s_wrongLine, line);
            break;
        }
    } else {
        trace.info(s_noProxy);
    }
    return 0;
}

extern const char s_drawPhoneBar[] __asm__("s_09699a20");
extern const char s_pointerInvalid[] __asm__("s_09699a34");
extern const char s_empty[] __asm__("s_096997b8");
extern const char phoneBarGlyphs[] __asm__("s_09698fb8");
extern const CHBTraceInfo tiDrawPhoneBar __asm__("d_09d00d70");
extern CConsoleCommand cmdDrawPhoneBar __asm__("d_09d00a7c");
extern CConsoleArg argDrawPhoneBarBars __asm__("d_09d00a6c");
int ddDrawPhoneBar() __asm__("FUN_088be270");

int ddDrawPhoneBar()
{
    CHBTrace trace(&tiDrawPhoneBar);
    trace.info(s_drawPhoneBar);
    if (ddProxyValid() == 1) {
        trace.info(s_pointerValid);
        int bars = 0;
        getArgInt(&cmdDrawPhoneBar, &argDrawPhoneBarBars, &bars);
        char glyph[4];
        if (bars < 0) {
            CHBString text(s_empty);
            g_ddProxy->drawPhoneBar(text);
        } else if ((unsigned)bars < 6) {
            for (unsigned char i = 0; i < 3; i++)
                glyph[i] = phoneBarGlyphs[bars * 3 + i];
            glyph[3] = 0;
            CHBString text(glyph);
            g_ddProxy->drawPhoneBar(text);
        }
    } else {
        trace.info(s_pointerInvalid);
    }
    return 0;
}

extern const char s_setStyle[] __asm__("s_09699a4c");
extern const char s_wrongStyle[] __asm__("s_09699a5c");
extern const CHBTraceInfo tiSetStyle __asm__("d_09d00d64");
extern CConsoleCommand cmdSetStyle __asm__("d_09d00a50");
extern CConsoleArg argSetStyleStyle __asm__("d_09d00a40");
int ddSetStyle() __asm__("FUN_088be380");

int ddSetStyle()
{
    CHBTrace trace(&tiSetStyle);
    trace.info(s_setStyle);
    if (ddProxyValid() == 1) {
        trace.info(s_pointerValid);
        int style = 0;
        getArgInt(&cmdSetStyle, &argSetStyleStyle, &style);
        switch (style) {
        case 1:
            g_ddProxy->setStyle(1);
            break;
        case 2:
            g_ddProxy->setStyle(2);
            break;
        case 3:
            g_ddProxy->setStyle(3);
            break;
        case 4:
            g_ddProxy->setStyle(4);
            break;
        case 5:
            g_ddProxy->setStyle(5);
            break;
        case 6:
            g_ddProxy->setStyle(6);
            break;
        default:
            trace.info(s_wrongStyle, style);
            break;
        }
    } else {
        trace.info(s_noProxy);
    }
    return 0;
}

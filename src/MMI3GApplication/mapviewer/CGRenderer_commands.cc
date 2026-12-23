/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */

class CParameterInfo;
class CRequestInfo;
class CResultInfo;

void requestArgument(const CRequestInfo *request, const CParameterInfo *parameter, int *value) __asm__("FUN_0807c07c");
void setRequestResult(const CRequestInfo *request, const CResultInfo *result, int value) __asm__("FUN_0807c330");

extern CRequestInfo requestInfoMapViewerRendererSetHighlight __asm__("d_09d8a560");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightR __asm__("d_09d8a550");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightG __asm__("d_09d8a540");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightB __asm__("d_09d8a530");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightA __asm__("d_09d8a520");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightS0 __asm__("d_09d8a510");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightS1 __asm__("d_09d8a500");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldR __asm__("d_09d8a4f8");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldG __asm__("d_09d8a4f0");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldB __asm__("d_09d8a4e8");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldA __asm__("d_09d8a4e0");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldS0 __asm__("d_09d8a4d8");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldS1 __asm__("d_09d8a4d0");

extern int highlightRed __asm__("d_09a5f6a4");
extern int highlightGreen __asm__("d_09a5f6a0");
extern int highlightBlue __asm__("d_09a5f69c");
extern int highlightAlpha __asm__("d_09a5f698");
extern int highlightFrom __asm__("d_09a5f694");
extern int highlightTo __asm__("d_09a5f690");

int handleMapViewerRendererSetHighlight() __asm__("FUN_0931bb8c");

int handleMapViewerRendererSetHighlight()
{
    int red;
    int green;
    int blue;
    int alpha;
    int from;
    int to;
    requestArgument(&requestInfoMapViewerRendererSetHighlight, &parameterInfoMapViewerRendererSetHighlightR, &red);
    requestArgument(&requestInfoMapViewerRendererSetHighlight, &parameterInfoMapViewerRendererSetHighlightG, &green);
    requestArgument(&requestInfoMapViewerRendererSetHighlight, &parameterInfoMapViewerRendererSetHighlightB, &blue);
    requestArgument(&requestInfoMapViewerRendererSetHighlight, &parameterInfoMapViewerRendererSetHighlightA, &alpha);
    requestArgument(&requestInfoMapViewerRendererSetHighlight, &parameterInfoMapViewerRendererSetHighlightS0, &from);
    requestArgument(&requestInfoMapViewerRendererSetHighlight, &parameterInfoMapViewerRendererSetHighlightS1, &to);
    setRequestResult(&requestInfoMapViewerRendererSetHighlight, &resultInfoMapViewerRendererSetHighlightOldR, highlightRed);
    setRequestResult(&requestInfoMapViewerRendererSetHighlight, &resultInfoMapViewerRendererSetHighlightOldG, highlightGreen);
    setRequestResult(&requestInfoMapViewerRendererSetHighlight, &resultInfoMapViewerRendererSetHighlightOldB, highlightBlue);
    setRequestResult(&requestInfoMapViewerRendererSetHighlight, &resultInfoMapViewerRendererSetHighlightOldA, highlightAlpha);
    setRequestResult(&requestInfoMapViewerRendererSetHighlight, &resultInfoMapViewerRendererSetHighlightOldS0, highlightFrom);
    setRequestResult(&requestInfoMapViewerRendererSetHighlight, &resultInfoMapViewerRendererSetHighlightOldS1, highlightTo);
    highlightRed = red;
    highlightGreen = green;
    highlightBlue = blue;
    highlightAlpha = alpha;
    highlightFrom = from;
    highlightTo = to;
    return 0;
}

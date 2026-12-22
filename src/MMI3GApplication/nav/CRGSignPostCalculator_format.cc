/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: _ZN16CSignPostWayTextC1Ei=0x082c2638 _ZN16CSignPostWayTextD1Ev=0x0828c6e4 */
struct CRGSignPostCalculator;

class CSignPostWayText {
public:
    CSignPostWayText(int kind);
    ~CSignPostWayText();
    int m_0[67];
};


extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char spSignpostFormatIsNewDetectedAtVidLu[] __asm__("s_09467684");
extern const char spSignpostFormatIsOldDetectedAtVidLu[] __asm__("s_094676b4");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int isWayListEmpty(void *ways) __asm__("FUN_082c38bc");
void initWayRecord(void *record) __asm__("FUN_0828a580");
unsigned int *wayAt(void *ways, unsigned int index) __asm__("FUN_082947a8");
int isSignPostText(const void *text) __asm__("FUN_0828c704");
int readWayText(CSignPostWayText *text, unsigned int way, int (*isWanted)(const void *text)) __asm__("FUN_082c26d0");
int isTextEmpty(CSignPostWayText *text) __asm__("FUN_082c38ec");
int parseSignPosts(CRGSignPostCalculator *self, unsigned int way) __asm__("FUN_082c422c");
int wayCount(void *ways) __asm__("FUN_082c38d8");
void clearWayText(CSignPostWayText *text) __asm__("FUN_082c2520");

int signPostFormat(CRGSignPostCalculator *self, void *ways) __asm__("FUN_082c3908");

int signPostFormat(CRGSignPostCalculator *self, void *ways)
{
    int format = 0;
    if (!isWayListEmpty(ways)) {
        int record[56];
        initWayRecord(record);
        CSignPostWayText text(2);
        unsigned int way = *wayAt(ways, 0) & 0xffff7ffe;
        if (readWayText(&text, way, isSignPostText) && !isTextEmpty(&text) && parseSignPosts(self, way)) {
            rgTrace(s_infoTrace, spSignpostFormatIsNewDetectedAtVidLu, way);
            return 2;
        }
        for (int i = wayCount(ways) - 1; i > 0; i--) {
            way = *wayAt(ways, i) & 0xffff7ffe;
            clearWayText(&text);
            if (readWayText(&text, way, isSignPostText) && !isTextEmpty(&text) && !parseSignPosts(self, way)) {
                rgTrace(s_infoTrace, spSignpostFormatIsOldDetectedAtVidLu, way);
                format = 1;
                break;
            }
        }
    }
    return format;
}

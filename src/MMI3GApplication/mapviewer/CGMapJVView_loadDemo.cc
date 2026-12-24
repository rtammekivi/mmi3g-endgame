/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: fopen=0x0804b778 fclose=0x0804b98c rewind=0x0804c700 fgetc=0x0804bf04 feof=0x08049be8 strstr=0x0804ae2c sscanf=0x0804b4d8 sprintf=0x0804bf58 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN10CGManeuverC1Ev=0x08d572c4 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CGIZTextBufferC1EP4FILE=0x08d57330 _ZN14CGIZTextBufferD1Ev=0x08d578a4 _ZN13CGMapJVSymbolC1Ev=0x0833fb94 _ZN13CGMapJVSymbolD1Ev=0x0833fb48 _ZN20CGManeuverAppearanceC1Ev=0x08340e70 _ZN20CGManeuverAppearanceD1Ev=0x08052a70 _ZN9CHBStringC1EPKj=0x080784cc _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CGSignPostTextC1EiRK9CHBString=0x08340b54 _ZN7CHBListI11CGMapJVSignE6resizeEiRKS0_=0x080c2658 _ZN7CHBListI11CGMapJVSignE6insertEiiPKS0_=0x080c2700 _ZN7CHBListI11CGMapJVSignEixEi=0x080c10d0 _ZN7CHBListI10CGLaneDataEC1Ev=0x080c1658 _ZN7CHBListI10CGLaneDataED1Ev=0x080bbe80 _Z17appendPresetLanesP7CHBListI10CGLaneDataEi=0x08d06278 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#define CHBSTRING_UNICODE_CTOR
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMapJVView.h"
#include "CGMapLaneRecommendation.h"

typedef __SIZE_TYPE__ size_t;
struct FILE;
extern "C" {
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *file);
void rewind(FILE *file);
int fgetc(FILE *file);
int feof(FILE *file);
char *strstr(const char *text, const char *pattern);
int sscanf(const char *text, const char *format, ...);
int sprintf(char *text, const char *format, ...);
}
void *operator new[](size_t size) throw();

class CMostPayload {
public:
    CMostPayload();
    ~CMostPayload();

private:
    int m_0[6];
};

struct CGSignPostText {
    CGSignPostText(int type, const CHBString &text);

    int m_type;
    CHBString m_text;
};

class CGIZTextBuffer {
public:
    CGIZTextBuffer(FILE *file);
    ~CGIZTextBuffer();
    int read(CGManeuverTile *tile, CGManeuver *maneuvers, CMostPayload *payload, CGMapJVSymbol *symbol, int *maneuver,
             int unused) const __asm__("FUN_08d57424");

private:
    char *m_text;
    int m_id;
};

template <> void CHBList<CGMapJVSign>::insert(int index, int n, const CGMapJVSign *values);
template <> void CHBList<CGMapJVSign>::resize(int n, const CGMapJVSign &fill);
template <> CGMapJVSign &CHBList<CGMapJVSign>::operator[](int i);
template <> CHBList<CGLaneData>::CHBList();
template <> CHBList<CGLaneData>::~CHBList();

void plotTile(const CGManeuverTile *tile, FILE *file, int isAppended) __asm__("FUN_08d57f54");

extern CHBString plotFolder __asm__("d_09a6c614");
extern int isPlotEnabled __asm__("d_09a318f8");
extern int hasLanes __asm__("d_09a31904");
extern int laneRow __asm__("d_09a31908");
extern const char s_readMode[] __asm__("s_093e17f0");
extern const char s_signPost[] __asm__("s_093e17f4");
extern const char s_signPostHeader[] __asm__("s_093e1800");
extern const char s_newLine[] __asm__("s_093e1810");
extern const char s_signPostText[] __asm__("s_093e1814");
extern const char s_plotName[] __asm__("s_093e1820");
extern const char s_writeMode[] __asm__("s_093e1828");

enum { ManeuverAmount = 10, SignPostAmount = 2, TextSize = 100, AllManeuvers = -1 };

static inline void readSignPosts(FILE *file, int wantedManeuver, CGManeuverAppearance *signPosts,
                                 unsigned char signPostAmount)
{
    if ((file && signPosts) != 0) {
        for (int i = signPostAmount - 1; i >= 0; i--)
            signPosts[i] = CGManeuverAppearance();
        rewind(file);
        unsigned size = 0;
        while (!feof(file)) {
            fgetc(file);
            size++;
        }
        char *text = new char[size];
        if (text) {
            rewind(file);
            for (unsigned i = 0; i < size; i++)
                text[i] = fgetc(file);
            text[size - 1] = 0;
            const char *position = strstr(text, s_signPost);
            unsigned char index = 0;
            while ((position && index < signPostAmount) != 0) {
                int amount = 0;
                int maneuver = 0;
                sscanf(position, s_signPostHeader, &maneuver, &amount);
                {
                    CGManeuverAppearance signPost;
                    if (wantedManeuver == AllManeuvers || wantedManeuver == maneuver)
                        signPosts[index] = signPost;
                }
                position = strstr(position, s_newLine);
                while (position && --amount >= 0) {
                    int type = 0;
                    char name[TextSize];
                    unsigned characters[TextSize];
                    position++;
                    sscanf(position, s_signPostText, &type, name);
                    position = strstr(position, s_newLine);
                    int i;
                    for (i = 0; name[i]; i++)
                        characters[i] = (unsigned char)name[i];
                    characters[i] = 0;
                    signPosts[index].append(CGSignPostText(type, CHBString(characters)));
                }
                if (position)
                    position = strstr(position, s_signPost);
                index++;
            }
        }
        delete[] text;
    }
}

static inline void replaceSigns(CHBList<CGMapJVSign> &signs, const CGManeuverAppearance &signPost)
{
    signs.resize(0, CGMapJVSign());
    CGMapJVSign sign;
    sign.m_maneuver = signPost.m_maneuver;
    signs.insert(signs.count(), 1, &sign);
    signs[signs.count() - 1].m_appearance = signPost;
}

void CGMapJVView::loadDemo(const CHBString &name)
{
    FILE *file = fopen(name.c_str(), s_readMode);
    CGManeuver maneuvers[ManeuverAmount];
    CMostPayload payload;
    if (file) {
        CGIZTextBuffer buffer(file);
        CGMapJVSymbol symbol;
        int maneuver = 0;
        const int amount = buffer.read(&m_tiles[0], maneuvers, &payload, &symbol, &maneuver, 0);
        m_tiles[0].classifyNodes();
        for (int i = SceneAmount - 1; i >= 0; i--)
            m_scenes[i].clear();
        readSignPosts(file, AllManeuvers, m_actualAppearances, SignPostAmount);
        fclose(file);
        if (m_actualAppearances[0].count() > 0) {
            if (maneuver == 0)
                maneuver = m_tiles[0].maneuver(0);
            m_actualAppearances[0].m_maneuver = maneuver;
            replaceSigns(m_signs, m_actualAppearances[0]);
        }
        CHBList<CGLaneData> lanes;
        if (hasLanes) {
            appendPresetLanes(&lanes, laneRow);
            laneRow++;
        }
        hasLanes ^= 1;
        if (m_renderer)
            m_renderer->setLanes(lanes);
        if (isPlotEnabled) {
            char plotName[TextSize];
            {
                CHBString path(plotFolder);
                path += name;
                sprintf(plotName, s_plotName, path.c_str());
            }
            file = fopen(plotName, s_writeMode);
            if (file) {
                plotTile(&m_tiles[0], file, 0);
                fclose(file);
            }
        }
        if (amount) {
            createJunctions();
            selectManeuver(m_tiles[0].m_maneuvers[0]);
        }
    }
}

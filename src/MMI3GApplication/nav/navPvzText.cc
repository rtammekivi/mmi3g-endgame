/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8SPvzPartC1Ev=0x082ce0fc _ZN8SPvzFormC1Ev=0x082ccd64 */
struct SSpeechText;
struct SManeuverSpeech;
struct SPvzPart {
    SPvzPart();
    int m_road;
    char m_text[152];
};
struct SPvzForm {
    SPvzForm();
    char m_0[152];
};
struct SPvzSource;
struct SPvzMethods {
    void *m_0[14];
    void (*m_read)(SPvzSource *self, SPvzPart *parts, int *count);
};
struct SPvzSource {
    const SPvzMethods *m_methods;
    int m_isLast;
};

extern const char emptyText[] __asm__("s_09469028");
extern const char pvz[] __asm__("s_0946906c");
extern const char pvz2[] __asm__("s_09469074");
extern const char pnz[] __asm__("s_0946907c");

int setText(SSpeechText *text, const char *value) __asm__("FUN_082cd150");
int addText(SSpeechText *text, const char *value) __asm__("FUN_082cde98");
const char *formText(const void *form) __asm__("FUN_082ccc94");
void setRoad(SManeuverSpeech *speech, int isLast, int road) __asm__("FUN_082d0348");
void readForm(SManeuverSpeech *speech, SPvzForm *form) __asm__("FUN_082d0370");
int isEmpty(const SManeuverSpeech *speech) __asm__("FUN_082cdfd2");

void speakPvz(SPvzSource *self, SSpeechText *text, SManeuverSpeech *speech) __asm__("FUN_082cec0c");

void speakPvz(SPvzSource *self, SSpeechText *text, SManeuverSpeech *speech)
{
    SPvzPart parts[3];
    SPvzForm form;
    int count;
    self->m_methods->m_read(self, parts, &count);
    if (count > 0) {
        int last = parts[0].m_road != -1;
        setText(text, pvz);
        for (int i = 0; i < count; i++) {
            int isRoad = parts[i].m_road != -1;
            if (isRoad != last)
                addText(text, pvz2);
            if (parts[i].m_text[0])
                addText(text, formText(parts[i].m_text));
            if (isRoad == 1) {
                setRoad(speech, i == count - 1 && self->m_isLast, parts[i].m_road);
                readForm(speech, &form);
                if (parts[i].m_text[0])
                    addText(text, pvz2);
                addText(text, formText(&form));
                if (!isEmpty(speech))
                    addText(text, pnz);
            }
            last = isRoad;
        }
        addText(text, pnz);
    } else {
        setText(text, emptyText);
    }
}

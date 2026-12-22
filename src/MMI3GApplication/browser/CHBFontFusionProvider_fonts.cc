/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _Znwj=0x0807e738 Delete_InputStream=0x080496fc DeleteT2K=0x0804a2e8 FF_Delete_sfntClass=0x0804c524 tsi_DeleteMemhandler=0x08049504 FF_CM_Flush=0x08049aec _LSin=0x0804c32c tsi_NewMemhandler=0x0804c690 New_InputStream3=0x0804af44 FF_FontTypeFromStream=0x0804a010 FF_New_sfntClass=0x08048c98 NewT2K=0x0804b0b0 T2K_SetNameString=0x0804a924 T2K_NewTransformation=0x0804b8c8 tsi_SHAPET_BOLD_GLYPH=0x0804b2e0 tsi_SHAPET_BOLD_METRICS=0x0804cfdc memset=0x0804b7cc */
#include "CHBFontFusionProvider.h"

extern const char s_file[] __asm__("s_094f2050");
extern const char s_wrongId[] __asm__("s_094f2170");
extern const char s_nullFont[] __asm__("s_094f230c");
extern const char s_nullData[] __asm__("s_094f232c");
extern const char s_scalerError[] __asm__("s_094f2354");
extern const char s_classError[] __asm__("s_094f2378");
extern const char s_streamError[] __asm__("s_094f23a4");
extern const char s_flushError[] __asm__("s_094f23d0");
extern const char s_allocationError[] __asm__("s_094f23f4");
extern const char s_loadError[] __asm__("s_094f2418");
extern const char s_memoryError[] __asm__("s_094f2440");
extern const char s_newStreamError[] __asm__("s_094f2468");
extern const char s_typeError[] __asm__("s_094f2490");
extern const char s_newClassError[] __asm__("s_094f24bc");
extern const char s_newScalerError[] __asm__("s_094f24e4");
extern const char s_nameError[] __asm__("s_094f2504");
extern const char s_transformError[] __asm__("s_094f252c");
extern const char s_deleteScaler[] __asm__("s_094f2558");
extern const char s_deleteClass[] __asm__("s_094f2578");
extern const char s_deleteStream[] __asm__("s_094f25a0");

extern const CHBTraceInfo traceFont __asm__("d_09cd9aec");


void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *clearMemory(void *memory, int value, unsigned size) __asm__("memset");

struct FontStyle {
    void (*m_shapeGlyph)();
    void (*m_shapeMetrics)();
    int m_parameters[4];
};

struct FontMatrix {
    int m_t00;
    int m_t01;
    int m_t10;
    int m_t11;
};

extern "C" {
void DeleteT2K(void *scaler, int *error);
void FF_Delete_sfntClass(void *font, int *error);
void Delete_InputStream(void *stream, int *error);
void tsi_DeleteMemhandler(void *memory);
void FF_CM_Flush(void *cache, int *error);
void *tsi_NewMemhandler(int *error);
void *New_InputStream3(void *memory, void *data, unsigned size, int *error);
int FF_FontTypeFromStream(void *stream, int *error);
void *FF_New_sfntClass(void *memory, short type, int logicalFont, void *stream, void *parameter, FontStyle *style,
                       int *error);
FontScaler *NewT2K(void *memory, void *font, int *error);
void T2K_SetNameString(FontScaler *scaler, unsigned short language, unsigned short name, int *error);
void T2K_NewTransformation(FontScaler *scaler, int hinting, int xResolution, int yResolution, FontMatrix *matrix,
                           int embolden, int *error);
void tsi_SHAPET_BOLD_GLYPH();
void tsi_SHAPET_BOLD_METRICS();
double _LSin(double angle, int quadrant);
}

static inline int isZero(unsigned value)
{
    return value == 0;
}

int CHBFontFusionProvider::deleteFont(CHBFont *font)
{
    CHBTrace trace(&traceFont);
    int result = 1;
    if (!font) {
        trace.error(s_nullFont);
        return 0;
    }
    CHBFontData *data = font->m_data;
    if (!data) {
        trace.error(s_nullData);
        return 0;
    }
    CFontNumberList &ids = m_ids;
    int fontId = data->m_id;
    int index = ids.indexOf(fontId);
    if (index == -1) {
        trace.error(s_wrongId);
        return 0;
    }
    if (m_scalers[index]) {
        DeleteT2K(m_scalers[index], &m_error);
        if (m_error)
            trace.warning(s_scalerError, m_error);
        m_scalers.remove(index, index);
    }
    if (m_fontClasses[index]) {
        FF_Delete_sfntClass(m_fontClasses[index], &m_error);
        if (m_error)
            trace.warning(s_classError, m_error);
        m_fontClasses.remove(index, index);
    }
    if (m_streams[index]) {
        Delete_InputStream(m_streams[index], &m_error);
        if (m_error)
            trace.warning(s_streamError, m_error);
        m_streams.remove(index, index);
    }
    if (m_memoryHandlers[index]) {
        tsi_DeleteMemhandler(m_memoryHandlers[index]);
        m_memoryHandlers.remove(index, index);
    }
    ids.remove(index, index);
    int reference = data->m_reference;
    if (m_references[reference]) {
        m_references[reference]--;
        m_manager->files()->release(fileName(reference));
    }
    delete data;
    font->m_data = 0;
    FF_CM_Flush(m_cache, &m_error);
    if (m_error) {
        result = 0;
        trace.warning(s_flushError);
    }
    return result;
}

int CHBFontFusionProvider::createFont(CHBString fileName, CHBFont *font)
{
    CHBTrace trace(&traceFont);
    if (!font) {
        hbAssertFailed(170, s_file);
        return 0;
    }
    FontScaler *scaler = 0;
    void *fontClass = 0;
    void *stream = 0;
    void *memory = 0;
    CHBFontData *data;
    void *file = 0;
    int index = -1;
    FontStyle style;
    FontMatrix matrix;
    clearMemory(&style, 0, sizeof(style));
    data = new CHBFontData;
    if (!data) {
        trace.warning(s_allocationError);
        goto failed;
    }
    {
        clearMemory(data, 0, sizeof(CHBFontData));
        font->m_data = data;
        {
            index = m_fileNames.indexOf(fileName);
            if (index == -1) {
                m_fileNames.append(fileName);
                m_references.add(0);
                index = m_fileNames.count() - 1;
            }
            m_references[index]++;
            file = m_manager->files()->load(fileName);
            unsigned size = m_manager->files()->size(fileName);
            if (isZero(size) | isZero((unsigned)file)) {
                trace.error(s_loadError);
                goto failed;
            }
            if ((font->m_style & 1) != 0) {
                style.m_shapeGlyph = tsi_SHAPET_BOLD_GLYPH;
                style.m_shapeMetrics = tsi_SHAPET_BOLD_METRICS;
                style.m_parameters[0] = 0x14000;
            } else {
                style.m_shapeGlyph = 0;
                style.m_shapeMetrics = 0;
            }
            matrix.m_t00 = font->m_size << 16;
            if ((font->m_style & 2) != 0)
                matrix.m_t01 = (int)(_LSin(-10.0, 0) * 65536.0 * font->m_size);
            else
                matrix.m_t01 = 0;
            matrix.m_t10 = 0;
            matrix.m_t11 = font->m_size << 16;
            memory = tsi_NewMemhandler(&m_error);
            if (m_error) {
                trace.error(s_memoryError, m_error);
                goto failed;
            }
            stream = New_InputStream3(memory, file, size, &m_error);
            if (m_error) {
                trace.error(s_newStreamError, m_error);
                goto failed;
            }
            int type = FF_FontTypeFromStream(stream, &m_error);
            if (m_error) {
                trace.error(s_typeError, m_error);
                goto failed;
            }
            fontClass = FF_New_sfntClass(memory, type, index, stream, 0, &style, &m_error);
            if (m_error) {
                trace.error(s_newClassError, m_error);
                goto failed;
            }
            scaler = NewT2K(memory, fontClass, &m_error);
            if (m_error) {
                trace.error(s_newScalerError, m_error);
                goto failed;
            }
            scaler->m_font->m_platform = 3;
            scaler->m_font->m_encoding = 1;
            T2K_SetNameString(scaler, 1033, 4, &m_error);
            if (m_error) {
                trace.error(s_nameError, m_error);
                goto failed;
            }
            T2K_NewTransformation(scaler, 1, 72, 72, &matrix, 1, &m_error);
            if (m_error) {
                trace.error(s_transformError, m_error);
                goto failed;
            }
        }
    }
    if (0) {
    failed:
        if (data)
            delete data;
        font->m_data = 0;
        if (index != -1) {
            if (file)
                m_manager->files()->release(fileName);
            if (m_references[index])
                m_references[index]--;
        }
        if (scaler) {
            DeleteT2K(scaler, &m_error);
            if (m_error)
                trace.warning(s_deleteScaler, m_error);
        }
        if (fontClass) {
            FF_Delete_sfntClass(fontClass, &m_error);
            if (m_error)
                trace.warning(s_deleteClass, m_error);
        }
        if (stream) {
            Delete_InputStream(stream, &m_error);
            if (m_error)
                trace.warning(s_deleteStream, m_error);
        }
        if (memory)
            tsi_DeleteMemhandler(memory);
        return 0;
    }
    if (!data)
        hbAssertFailed(398, s_file);
    else {
        int id = ++m_nextId;
        data->m_id = id;
        data->m_reference = index;
        m_ids.add(id);
    }
    m_memoryHandlers.add(memory);
    m_streams.add(stream);
    m_fontClasses.add(fontClass);
    m_scalers.add(scaler);
    m_scaler = scaler;
    return 1;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230  sscanf=0x0804b4d8 strchr=0x0804ce00 _Z10hbListCopyI13CGCameraEntryEvPT_PKS1_i=0x08d1242c _ZdaPv=0x0807e79c _ZN18CGCameraParametersC1Ev=0x08d314ec _ZN7CHBListI13CGCameraEntryE6insertEiiPKS0_=0x08d124c4 _ZN7CHBListI13CGCameraEntryE6removeEii=0x08d12714 _Znaj=0x0807e760 _Z10upperBoundPK13CGCameraEntryiRS0_21CGCompareCameraScales=0x08d120b8 _ZN13CGCameraTableC2Ei=0x08d12150 _ZN21CGCameraConfiguration4readERK12CGByteBuffer=0x08d12800 _ZN21CGCameraConfigurationC1Ev=0x08d126a4 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringD2Ev=0x08077774 _ZNK21CGCameraConfiguration4findEi=0x08d122c0 _ZNK21CGCameraConfiguration5writeER12CGOutputFile=0x08d12338 _ZN12CGCameraTextC1EPKci=0x08078018 */
#include "CGCameraConfiguration.h"
#include "CHBString.h"

extern "C" {
int sscanf(const char *text, const char *format, ...);
char *strchr(const char *text, int character);
}

class CGOutputStream {
public:
    virtual ~CGOutputStream();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual int write(const void *data, int size);
};

class CGOutputFile {
public:
    CGOutputStream &stream() { return m_stream; }

private:
    int m_handle;
    CGOutputStream m_stream;
};

class CGByteBuffer {
public:
    const char *data() const __asm__("FUN_0807d964");
    unsigned available() const { return m_end > m_position ? m_end - m_position : 0; }

private:
    int m_0[4];
    unsigned m_end;
    unsigned m_position;
};

class CGCameraText : public CHBString {
public:
    CGCameraText(const char *text, int length) __asm__("FUN_08078018");
};

extern const char s_09830980[] __asm__("s_09830980");
extern const char s_098309bc[] __asm__("s_098309bc");


int upperBound(const CGCameraEntry *entries, int count, const CGCameraEntry &entry,
                      CGCompareCameraScales compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (!isScaleGreater(entries[first + half], entry)) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

inline const char *lineEnd(const char *line)
{
    return strchr(line, 10);
}

CGCameraConfiguration::CGCameraConfiguration() : CGCameraTable(0)
{
    CGCameraEntry entry(0);
    entry.m_parameters.m_values[0] = 40;
    entry.m_parameters.m_values[1] = 50;
    entry.m_parameters.m_values[2] = 100;
    entry.m_parameters.m_values[3] = 960;
    insertSorted(entry);
}

const CGCameraParameters &CGCameraConfiguration::find(int scale) const
{
    CGCameraEntry entry(scale);
    int index = indexAfter(entry) - 1;
    if (index < 0)
        return (*this)[0].m_parameters;
    return (*this)[index].m_parameters;
}

void CGCameraConfiguration::write(CGOutputFile &file) const
{
    for (int i = 0; i < m_count; i++) {
        CHBString text;
        const CGCameraParameters &parameters = (*this)[i].m_parameters;
        const CGCameraEntry &entry = (*this)[i];
        if (text.format(s_09830980, entry.m_scale, parameters.m_values[0], parameters.m_values[1],
                        parameters.m_values[2], parameters.m_values[3], parameters.m_values[4]))
            file.stream().write(text.c_str(), text.length());
    }
}

void CGCameraConfiguration::read(const CGByteBuffer &buffer)
{
    CGCameraText text(buffer.data(), buffer.available());
    CGCameraParameters parameters;
    int scale = 0;
    parameters.m_values[0] = 0;
    parameters.m_values[1] = 0;
    parameters.m_values[2] = 0;
    parameters.m_values[3] = 0;
    const char *line = text.c_str();
    int count = sscanf(line, s_098309bc, &scale, &parameters.m_values[0], &parameters.m_values[1],
                       &parameters.m_values[2], &parameters.m_values[3], &parameters.m_values[4]);
    line = lineEnd(line);
    while (line) {
        if (count > 0)
            add(scale, parameters);
        if (line++) {
            count = sscanf(line, s_098309bc, &scale, &parameters.m_values[0], &parameters.m_values[1],
                           &parameters.m_values[2], &parameters.m_values[3], &parameters.m_values[4]);
            line = lineEnd(line);
        }
    }
}

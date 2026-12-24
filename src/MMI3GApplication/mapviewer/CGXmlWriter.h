#ifndef CGXMLWRITER_H
#define CGXMLWRITER_H

#include "CHBString.h"

class CGXmlPosition {
public:
    double x() const { return m_x; }
    double y() const { return m_y; }

private:
    double m_x;
    double m_y;
};

struct CGXmlCity {
    double m_x;
    double m_y;
    char m_name[20];
};

struct CGXmlViewNames {
    const char *m_names[3];
};

struct CGXmlScales {
    double m_scales[9];
};

class CGXmlWriter {
public:
    const char *viewName() const __asm__("FUN_09359220");
    static double round(double value, int digits) __asm__("FUN_09359260");
    void setCityName(const char *name) __asm__("FUN_093592c4");
    void findCity(const CGXmlPosition &position) __asm__("FUN_0935931c");
    void write(const char *text) __asm__("FUN_0935941c");
    void writeDatabaseSettings() __asm__("FUN_0935976c");
    void end(int isFinished) __asm__("FUN_0935980c");
    void writeParagraph(const char *text) __asm__("FUN_093598d4");
    void writeZoomSummary(int steps, float seconds, float framesPerSecond) __asm__("FUN_09359aa8");
    void writeScale(float scale, float milliseconds) __asm__("FUN_09359bf0");
    void writeFrames(int zoomLevel, unsigned drawJobs, float seconds, float framesPerSecond) __asm__("FUN_09359d14");
    void writeListItem(const char *text) __asm__("FUN_09359e9c");
    void setEnabled(int isEnabled, const CHBString &directory) __asm__("FUN_0935a12c");
    int makeFileNames(const char *test, char *xmlName, char *textName) const __asm__("FUN_0935a17c");
    int reopen(const char *test) __asm__("FUN_0935a258");
    int begin(const char *test, const char *title, const char *position) __asm__("FUN_0935a440");
    int isDirectoryWritable(const char *directory) __asm__("FUN_0935a320");

private:
    void writeText(const char *text)
    {
        if (((m_textFile != 0) & (text != 0)) != 0)
            fprintf(m_textFile, text);
    }

    FILE *m_file;
    FILE *m_textFile;
    CHBString m_cityName;
    CGXmlCity m_cities[8];
    int m_300;
    CHBString m_directory;
    int m_isEnabled;
    int m_number;
    int m_viewType;
    int m_descriptor;
    int m_mode;
    FILE *m_settingsFile;
    char m_xmlName[255];
    char m_textName[255];
};

#endif

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c sprintf=0x0804bf58 fopen=0x0804b778 fprintf=0x0804a7f0 fclose=0x0804b98c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVView.h"
#include "CHBTrace.h"

struct FILE;
extern "C" {
int sprintf(char *text, const char *format, ...);
FILE *fopen(const char *name, const char *mode);
int fprintf(FILE *file, const char *format, ...);
int fclose(FILE *file);
}

extern const CHBTraceInfo traceWrite __asm__("d_09d0f308");
extern const char s_dataName[] __asm__("s_09839bec");
extern const char s_dataPath[] __asm__("s_09839bf4");
extern const char s_buffer[] __asm__("s_09839bfc");
extern const char s_writeMode[] __asm__("s_09839c08");
extern const char s_flagAmount[] __asm__("s_09839c0c");
extern const char s_flag[] __asm__("s_09839c18");
extern const char s_plotName[] __asm__("s_09839c28");
extern const char s_plotPath[] __asm__("s_09839c30");
extern const char s_corner[] __asm__("s_09839c3c");

void writeManeuvers(const CGManeuverRequests *maneuvers, int maneuver, FILE *file, int amount) __asm__("FUN_08d56f94");
void writeTileData(const CGTileData *data, FILE *file) __asm__("FUN_08d56084");
void plotTile(const CGManeuverTile *tile, FILE *file, int isAppended) __asm__("FUN_08d57f54");
int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

enum { COORDINATES_MERCATOR = 3, COORDINATES_WGS84 = 5, NAME_SIZE = 20 };

struct CGPlotPosition {
    int m_longitude;
    int m_latitude;
    int m_height;
};

void CGMapJVIntersections::write(int maneuver, const CGTileData *data, const CHBString &directory, int hasPositions,
                                 const CGManeuverFlag *flags, unsigned char flagAmount)
{
    CHBTrace trace(&traceWrite);
    char name[NAME_SIZE];
    if (directory.isEmpty())
        sprintf(name, s_dataName, maneuver);
    else
        sprintf(name, s_dataPath, directory.c_str(), maneuver);
    trace.info(s_buffer, name);
    const CGManeuverTile *tile = tileOf(maneuver);
    if (tile) {
        if (data) {
            FILE *file = fopen(name, s_writeMode);
            if (file) {
                writeManeuvers(&m_requests, maneuver, file, tile->m_maneuverAmount);
                writeTileData(data, file);
                const int hasFlags = flags && flagAmount;
                if (hasFlags) {
                    fprintf(file, s_flagAmount, flagAmount);
                    for (unsigned char i = 0; i < flagAmount; i++)
                        fprintf(file, s_flag, flags[i].m_0, flags[i].m_4, flags[i].m_8, flags[i].m_c);
                }
                fclose(file);
            }
        }
        if (directory.isEmpty())
            sprintf(name, s_plotName, maneuver);
        else
            sprintf(name, s_plotPath, directory.c_str(), maneuver);
        FILE *file = fopen(name, s_writeMode);
        if (file) {
            if (hasPositions) {
                for (int i = 3; i >= 0; i--) {
                    CGPlotPosition position;
                    convertPosition(COORDINATES_WGS84, m_positions[i].latitude(), m_positions[i].longitude(), COORDINATES_MERCATOR, &position.m_longitude,
                                    &position.m_latitude);
                    fprintf(file, s_corner, position.m_longitude, position.m_latitude);
                }
            }
            plotTile(tile, file, 0);
            fclose(file);
        }
    }
}

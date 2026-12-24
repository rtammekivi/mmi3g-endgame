/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CGMeshIndexC1ERK14CGMeshPositioni=0x09352406 */
#include "CGInterleavedSoarTerrain.h"
#include "CGSoarTerrainProxy.h"
#include "CHBTrace.h"

extern const char textNoLevel[] __asm__("s_09a14dc4");
extern const CHBTraceInfo traceGetError __asm__("d_09d8ade8");

float CGInterleavedSoarTerrain::getError(const CGSoarCoordinate &position, const CGMeshIndex &index)
{
    CHBTrace trace(&traceGetError);
    unsigned short count = 0;
    if (m_proxy->getLevelCount(count))
        return -1.0f;
    int column = index.x();
    int row = index.y();
    const int level = index.level();
    if (level < count) {
        unsigned short error00 = 0xffff;
        unsigned short error01 = 0xffff;
        unsigned short error10 = 0xffff;
        unsigned short error11 = 0xffff;
        float x = position.m_x - 0.5f;
        float y = position.m_y - 0.5f;
        if (x < 0.0f) {
            --column;
            x += 1.0f;
        }
        if (y < 0.0f) {
            --row;
            y += 1.0f;
        }
        const float left = 1.0f - x;
        const float bottom = 1.0f - y;
        int isFound = 0;
        float weights = 0.0f;
        float sum = 0.0f;
        const int isInside0 = column >= 0 && row >= 0;
        if (isInside0) {
            const int hasError0 = getHeight(error00, CGMeshIndex(CGMeshPosition(column, row), level)) && error00 != 0xffff;
            if (hasError0) {
                isFound = 1;
                const float weight = left * bottom;
                weights += weight;
                sum += error00 * weight;
            }
        }
        const int isInside1 = column + 1 >= 0 && row >= 0;
        if (isInside1) {
            const int hasError1 = getHeight(error10, CGMeshIndex(CGMeshPosition(column + 1, row), level)) && error10 != 0xffff;
            if (hasError1) {
                isFound = 1;
                const float weight = x * bottom;
                weights += weight;
                sum += error10 * weight;
            }
        }
        const int isInside2 = column >= 0 && row + 1 >= 0;
        if (isInside2) {
            const int hasError2 = getHeight(error01, CGMeshIndex(CGMeshPosition(column, row + 1), level)) && error01 != 0xffff;
            if (hasError2) {
                isFound = 1;
                const float weight = left * y;
                weights += weight;
                sum += error01 * weight;
            }
        }
        if (column + 1 >= 0 && row + 1 >= 0) {
            const int hasError3 = getHeight(error11, CGMeshIndex(CGMeshPosition(column + 1, row + 1), level)) && error11 != 0xffff;
            if (hasError3) {
                isFound = 1;
                const float weight = x * y;
                weights += weight;
                sum += error11 * weight;
            }
        }
        if (isFound)
            return sum / weights;
        return -1.0f;
    }
    trace.error(textNoLevel);
    return -1.0f;
}

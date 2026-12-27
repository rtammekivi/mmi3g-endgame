/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN10CG3DMatrixC2Ev=0x093c6644 */
#include "CG3DMatrix.h"

extern float groundPlane[4] __asm__("d_09a5f318");

class CGRotationMatrixZ : public CG3DMatrix {
public:
    CGRotationMatrixZ(float angle) { setRotationZ(angle); }
};

void placeShadows(const float *light, float yaw, float pitch) __asm__("FUN_092acea0");

void placeShadows(const float *light, float yaw, float pitch)
{
    if (light) {
        CG3DVector3D direction(light[0], light[1], light[2]);
        direction.normalize();
        CGRotationMatrixZ matrix(yaw / 57.295776f);
        CG3DVector3D rotated = matrix * direction;
        groundPlane[0] = rotated.x();
        groundPlane[1] = rotated.y();
        groundPlane[2] = rotated.z();
        groundPlane[3] = 0;
    }
}

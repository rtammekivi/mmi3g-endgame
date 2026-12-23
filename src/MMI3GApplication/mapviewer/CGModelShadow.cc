/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */
class CGModelShadow {
public:
    void setMatrix(float *matrix, const float *plane, const float *light) __asm__("FUN_092ac49c");
};

void CGModelShadow::setMatrix(float *matrix, const float *plane, const float *light)
{
    if (((matrix != 0) & (plane != 0)) == 0)
        return;
    if (!light)
        return;
    {
        float distance = light[0] * plane[0] + light[1] * plane[1] + light[2] * plane[2] + light[3] * plane[3];
        matrix[0] = distance - plane[0] * light[0];
        matrix[4] = 0 - plane[0] * light[1];
        matrix[8] = 0 - plane[0] * light[2];
        matrix[12] = 0 - plane[0] * light[3];
        matrix[1] = 0 - plane[1] * light[0];
        matrix[5] = distance - plane[1] * light[1];
        matrix[9] = 0 - plane[1] * light[2];
        matrix[13] = 0 - plane[1] * light[3];
        matrix[2] = 0 - plane[2] * light[0];
        matrix[6] = 0 - plane[2] * light[1];
        matrix[10] = distance - plane[2] * light[2];
        matrix[14] = 0 - plane[2] * light[3];
        matrix[3] = 0 - plane[3] * light[0];
        matrix[7] = 0 - plane[3] * light[1];
        matrix[11] = 0 - plane[3] * light[2];
        matrix[15] = distance - plane[3] * light[3];
    }
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */
class CG3DModelObject;
class CGModelDistances;

const float &modelDistance(const CGModelDistances *distances, CG3DModelObject *object) __asm__("FUN_092a9bcc");

class CG3DModelSorter {
public:
    void sort(int from, int to, CG3DModelObject **objects, const CGModelDistances *distances) __asm__("FUN_092a9c04");
};

void CG3DModelSorter::sort(int from, int to, CG3DModelObject **objects, const CGModelDistances *distances)
{
    if (!objects)
        return;
    if (from < to) {
        float middle = modelDistance(distances, objects[(from + to) / 2]);
        int i = from;
        int j = to;
        do {
            while (modelDistance(distances, objects[i]) < middle)
                i++;
            while (modelDistance(distances, objects[j]) > middle)
                j--;
            if (i <= j) {
                CG3DModelObject *object = objects[i];
                objects[i] = objects[j];
                objects[j] = object;
                i++;
                j--;
            }
        } while (i <= j);
        sort(from, j, objects, distances);
        sort(i, to, objects, distances);
    }
}

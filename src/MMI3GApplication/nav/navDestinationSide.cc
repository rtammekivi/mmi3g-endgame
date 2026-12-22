/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN6SPointC1ERKS_=0x082c30bc _ZN6SPointC1Ev=0x082c30d4 */
struct SPoint {
    SPoint();
    SPoint(const SPoint &other);
    int m_x;
    int m_y;
    int m_8;
};

struct SRouteTarget {
    int m_kind;
    short m_leftCount;
    short m_rightCount;
    char m_8[20];
    SPoint m_point;
};

struct CRGDestination {
    SRouteTarget *m_target;
    int m_side;
};

struct SPlace {
    int m_x;
    int m_y;
    int m_8;
};

struct SPointList {
    int m_count;
    SPlace m_points[1];
};


extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char destinationsideUnknown[] __asm__("s_0946883c");
extern const char destinationsideIsLeft[] __asm__("s_09468854");
extern const char destinationsideIsRight[] __asm__("s_0946886c");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
void resetSide(CRGDestination *self) __asm__("FUN_082cbfc8");
int nameIndex(SRouteTarget *target, int id) __asm__("FUN_0829c108");
void *currentRoute() __asm__("FUN_0829908c");
int destinationPoint(void *route, SPoint *point) __asm__("FUN_08297434");
int isPointValid(const SPoint *point) __asm__("FUN_082cbe8e");

void swapPoints(SPointList *self, int first, int second) __asm__("FUN_082cbe1c");
void findDestinationSide(CRGDestination *self, int id) __asm__("FUN_082cbfdc");
int findDestinationPoint(CRGDestination *self, SPoint *result) __asm__("FUN_082cc0e8");

void swapPoints(SPointList *self, int first, int second)
{
    if (first != second) {
        SPlace point = self->m_points[first];
        self->m_points[first] = self->m_points[second];
        self->m_points[second] = point;
    }
}

void findDestinationSide(CRGDestination *self, int id)
{
    resetSide(self);
    if (id) {
        int index = nameIndex(self->m_target, id);
        if (index >= 0) {
            if (index < self->m_target->m_leftCount)
                self->m_side = 1;
            else if (index < self->m_target->m_leftCount + self->m_target->m_rightCount)
                self->m_side = 2;
            if (~id & 1) {
                if (self->m_side == 1)
                    self->m_side = 2;
                else if (self->m_side == 2)
                    self->m_side = 1;
            }
        }
    }
    if (self->m_side == 0)
        rgTrace(s_infoTrace, destinationsideUnknown);
    else if (self->m_side == 1)
        rgTrace(s_infoTrace, destinationsideIsLeft);
    else if (self->m_side == 2)
        rgTrace(s_infoTrace, destinationsideIsRight);
}

int findDestinationPoint(CRGDestination *self, SPoint *result)
{
    SPoint point;
    if (!result)
        return 0;
    if (self->m_target->m_kind == 4 && !destinationPoint(currentRoute(), &point) && isPointValid(&point)) {
        *result = point;
        return 1;
    }
    point = SPoint(self->m_target->m_point);
    if (isPointValid(&point)) {
        *result = point;
        return 1;
    }
    return 0;
}

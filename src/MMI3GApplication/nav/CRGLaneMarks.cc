/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SLane {
    int m_way;
    unsigned char m_direction;
    unsigned char m_index;
};
struct SLaneChoice {
    char m_0[2384];
    char m_lanes[240];
    int m_direction;
    char m_nextLanes[240];
    int m_nextDirection;
};
struct CRGLaneMarks {
    int m_first;
    int m_last;
    char m_marks[20];
    char m_nextMarks[20];
};

void *lanesOf(void *way) __asm__("FUN_082e72de");
int laneCount(void *lanes) __asm__("FUN_08286a0c");
const unsigned int *laneAt(void *lanes, int index) __asm__("FUN_0828672a");
void *setAt(SLaneChoice *choice, int index) __asm__("FUN_082e74ac");
void *listOf(void *set) __asm__("FUN_082e72cc");
unsigned int listCount(void *list) __asm__("FUN_082bc3f0");
const SLane *listLane(void *list, int index) __asm__("FUN_082bc3c4");
unsigned char *markAt(void *marks, int index) __asm__("FUN_082ef82e");
int isListUsed(void *list) __asm__("FUN_082e8b58");
int isSetUsed(void *set) __asm__("FUN_082e8b74");
void countWay(void *set, int way, int *count) __asm__("FUN_082bc474");
void findWay(void *set, int way, int *count, int *index) __asm__("FUN_082bc404");
int laneWay(const SLane *lane) __asm__("FUN_082bc1dc");

void markLastLanes(CRGLaneMarks *self, SLaneChoice *choice) __asm__("FUN_082efe00");
void markFirstLanes(CRGLaneMarks *const self, SLaneChoice *const choice) __asm__("FUN_082efff4");

void markLastLanes(CRGLaneMarks *self, SLaneChoice *choice)
{
    self->m_last = -1;
    for (int i = laneCount(lanesOf(choice->m_lanes)) - 1; i >= 0; i--) {
        if ((*laneAt(lanesOf(choice->m_lanes), i) & 0xc0000) == 0x80000)
            continue;
        if (listCount(listOf(setAt(choice, i))) == 1) {
            self->m_last = i;
            break;
        }
    }
    int shown = -1;
    if (self->m_last < 0 && laneCount(lanesOf(choice->m_lanes)) == 1) {
        self->m_last = 0;
        shown = 0;
    }
    for (int i = self->m_last; i < laneCount(lanesOf(choice->m_lanes)) && i >= 0; i++) {
        if ((*laneAt(lanesOf(choice->m_lanes), i) & 0xc0000) == 0x80000)
            continue;
        void *set = setAt(choice, i);
        if (listCount(listOf(set)) == 1) {
            shown = listLane(listOf(set), 0)->m_index;
            *markAt(self->m_marks, i) = *markAt(self->m_nextMarks, shown);
        } else {
            if (isListUsed(listOf(set)))
                break;
            if (listCount(listOf(set)) > 1) {
                for (unsigned int j = 0; j < listCount(listOf(set)); j++) {
                    if (listLane(listOf(set), j)->m_index == shown + 1) {
                        *markAt(self->m_marks, i) = *markAt(self->m_nextMarks, listLane(listOf(set), j)->m_index);
                        break;
                    }
                }
                break;
            }
        }
    }
}
void markFirstLanes(CRGLaneMarks *const self, SLaneChoice *const choice)
{
    int found;
    self->m_first = -1;
    found = 0;
    for (unsigned int i = 0; i < (unsigned int)laneCount(lanesOf(choice->m_lanes)); i++) {
        countWay(setAt(choice, i), choice->m_nextDirection, &found);
        if (found == 1) {
            self->m_first = i;
            break;
        }
    }
    int shown = -1;
    if (self->m_first < 0 && laneCount(lanesOf(choice->m_lanes)) == 1) {
        self->m_first = 0;
        shown = 0;
    }
    for (int i = self->m_first; i >= 0; i--) {
        int count = 0;
        int index = 0;
        void *set = setAt(choice, i);
        if (isSetUsed(set))
            break;
        findWay(set, choice->m_nextDirection, &count, &index);
        if (count == 1) {
            shown = listLane(listOf(set), index)->m_index;
            *markAt(self->m_marks, i) = *markAt(self->m_nextMarks, shown);
        } else if (listCount(listOf(set)) > 1) {
            for (unsigned int j = 0; j < listCount(listOf(set)); j++) {
                if (listLane(listOf(set), j)->m_index == shown - 1) {
                    *markAt(self->m_marks, i) = *markAt(self->m_nextMarks, listLane(listOf(set), j)->m_index);
                    break;
                }
            }
            if (i == 0)
                break;
            shown = listLane(listOf(set), 0)->m_index;
        }
    }
}

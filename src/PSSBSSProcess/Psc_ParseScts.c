/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscScts {
    int sec;
    int min;
    int hour;
    int day;
    int month;
    int year;
    int zone;
};

int Psc_ParseScts(const char *s, struct PscScts *t) __asm__("FUN_081809b8");

int Psc_ParseScts(const char *s, struct PscScts *t)
{
    int ret = 0;
    int i = 0;

    t->day = 0;
    t->hour = 0;
    t->min = 0;
    t->month = 0;
    t->sec = 0;
    t->year = 0;
    t->zone = 0;
    for (i = 0; i < 20; i++, s++) {
        if (*s >= '0' && *s <= '9') {
            if (i < 2) {
                t->year = t->year + *s - '0';
                if (i < 1)
                    t->year *= 10;
            } else if (i >= 3 && i < 5) {
                t->month = t->month + *s - '0';
                if (i < 4)
                    t->month *= 10;
            } else if (i >= 6 && i < 8) {
                t->day = t->day + *s - '0';
                if (i < 7)
                    t->day *= 10;
            } else if (i >= 9 && i < 11) {
                t->hour = t->hour + *s - '0';
                if (i < 10)
                    t->hour *= 10;
            } else if (i >= 12 && i < 14) {
                t->min = t->min + *s - '0';
                if (i < 13)
                    t->min *= 10;
            } else if (i >= 15 && i < 17) {
                t->sec = t->sec + *s - '0';
                if (i < 16)
                    t->sec *= 10;
            } else if (i >= 18 && i < 20) {
                t->zone = t->zone + *s - '0';
                if (i < 19)
                    t->zone *= 10;
            }
        }
    }
    return ret;
}

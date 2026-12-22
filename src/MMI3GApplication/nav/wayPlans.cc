/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CRouteOptionC1EP8SProfile=0x0829b108 _ZN12CRouteOptionD1Ev=0x0829b0ec */
struct SRouteWay;
struct SProfile;

class CRouteOption {
public:
    CRouteOption(SProfile *profile);
    ~CRouteOption();

    int m_0[7];
};

struct SWayPlan;

extern int isPlanPending __asm__("d_09a32e74");
extern int planIndex __asm__("d_09a32e70");
extern SWayPlan wayPlan __asm__("d_09cb8018");
extern int planResult __asm__("d_09cb7e68");

unsigned int readPlan(unsigned char index, int *kind) __asm__("FUN_081fcdec");
SRouteWay *routeWay(int kind) __asm__("FUN_08ecfe04");
void calculateWay(SRouteWay *way) __asm__("FUN_08ecc7cc");
int wayFlags(SRouteWay *way) __asm__("FUN_08ecd79c");
void *currentProfile() __asm__("FUN_0829b208");
SProfile *profileData(void *profile) __asm__("FUN_0829b24c");
void describePlan(const int *flags, const CRouteOption *option, SWayPlan *plan) __asm__("FUN_082b2d14");
int startPlan(int distance, SWayPlan *plan, int isFirst) __asm__("FUN_082b2efc");
void updatePlans(int distance) __asm__("FUN_082b30c0");

void updatePlans(int distance)
{
    if (isPlanPending) {
        if (distance <= 0)
            return;
        unsigned int count;
        int isFound;
        do {
            int kind;
            isFound = 0;
            count = readPlan(planIndex, &kind);
            if (count <= 1) {
                calculateWay(routeWay(kind));
                int flags = wayFlags(routeWay(kind));
                if (flags & 1) {
                    isFound = 1;
                    {
                        CRouteOption option(profileData(currentProfile()));
                        describePlan(&flags, &option, &wayPlan);
                    }
                    planIndex++;
                }
            }
        } while (!count);
        if (count == 1) {
            if (isFound) {
                planResult = startPlan(distance, &wayPlan, 1);
                isPlanPending = 0;
                planIndex = 0;
            }
        }
    }
}

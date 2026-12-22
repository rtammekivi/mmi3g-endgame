/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c memcpy=0x08049910 */

struct CWeightPair {
    short m_first;
    short m_second;
};

struct CLevelWeight {
    CWeightPair m_pairs[2];
};

extern int isWeightFixed __asm__("d_09c43e70");
extern short needsState __asm__("d_09c43e60");
extern char speedMode __asm__("d_09c43f45");
extern char tollMode __asm__("d_09c43f47");
extern char ferryMode __asm__("d_09c43f4a");
extern char isLowestExcluded __asm__("d_09c43e77");
extern int routeLength __asm__("d_09c43e84");
extern int scoutPenalty __asm__("d_09c43f64");
extern short isThirdDoubled __asm__("d_09c4b968");
extern CLevelWeight levelWeights[6] __asm__("d_09c452fc");
extern int freeCosts[6] __asm__("d_09c4532c");
extern int roadCosts[6] __asm__("d_09c45344");
extern const int levelLengths[5] __asm__("d_094276d8");
extern const CLevelWeight defaultWeights[6] __asm__("d_094276a8");
extern const CLevelWeight neighbourWeights[3] __asm__("d_09427690");
extern const CLevelWeight wideWeights[6] __asm__("d_09427660");
extern const int defaultShares[6] __asm__("d_09427648");
extern const int minimumShares[6] __asm__("d_09427630");
extern int wideCosts[6] __asm__("d_09a32b74");
extern int narrowCosts[6] __asm__("d_09a32b8c");
extern int lowestCost __asm__("d_09a32b70");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

int hasScoutOption(int option) __asm__("FUN_0823bdd8");

void scoutLevelCosts() __asm__("FUN_0823fdc4");
void scoutLevelCosts()
{
    int level = 5;
    int i;
    if (isWeightFixed)
        needsState = 1;
    else if (hasScoutOption(2))
        needsState = speedMode == 1 || speedMode == 2 || tollMode == 1 || ferryMode == 1;
    else
        needsState = 0;
    for (i = 0; i < 5; i++) {
        if (levelLengths[i] > routeLength) {
            level = i;
            break;
        }
    }
    for (i = 0; i < 6; i++)
        levelWeights[i] = defaultWeights[i];
    if (isThirdDoubled) {
        levelWeights[3].m_pairs[0].m_first *= 2;
        levelWeights[3].m_pairs[0].m_second *= 2;
        levelWeights[3].m_pairs[1].m_first *= 2;
        levelWeights[3].m_pairs[1].m_second *= 2;
    }
    int levels[3];
    levels[0] = level > 0 ? level - 1 : 0;
    levels[1] = level;
    levels[2] = level < 5 ? level + 1 : 5;
    for (int k = 0; k < 3; k++) {
        levelWeights[levels[k]].m_pairs[0].m_first += neighbourWeights[k].m_pairs[0].m_first;
        levelWeights[levels[k]].m_pairs[0].m_second += neighbourWeights[k].m_pairs[0].m_second;
        levelWeights[levels[k]].m_pairs[1].m_first += neighbourWeights[k].m_pairs[1].m_first;
        levelWeights[levels[k]].m_pairs[1].m_second += neighbourWeights[k].m_pairs[1].m_second;
    }
    for (i = 0; i < 6; i++) {
        levelWeights[i].m_pairs[0].m_first = scoutPenalty > 156 ? wideWeights[i].m_pairs[0].m_first : levelWeights[i].m_pairs[0].m_first;
        levelWeights[i].m_pairs[0].m_second = scoutPenalty > 156 ? wideWeights[i].m_pairs[0].m_second : levelWeights[i].m_pairs[0].m_second;
        levelWeights[i].m_pairs[1].m_first = scoutPenalty > 156 ? wideWeights[i].m_pairs[1].m_first : levelWeights[i].m_pairs[1].m_first;
        levelWeights[i].m_pairs[1].m_second = scoutPenalty > 156 ? wideWeights[i].m_pairs[1].m_second : levelWeights[i].m_pairs[1].m_second;
    }
    if (level < 2)
        level = 2;
    for (i = 0; i < 6; i++) {
        int cost = scoutPenalty > 156 ? wideCosts[i] : narrowCosts[i];
        int share = defaultShares[i];
        int other = 0;
        if (areBoth(isLowestExcluded != 0, i == 0))
            cost += lowestCost;
        if (i == level - 1)
            other = ((180 - share) >> 1) + share;
        else if (i == level)
            other = 180;
        else if (i > level)
            other = (i - level) * 76 / (5 - level) + 180;
        if (other > share)
            share = other;
        if (share < minimumShares[i] && scoutPenalty > 156)
            share = minimumShares[i];
        roadCosts[i] = cost * share >> 8;
        freeCosts[i] = cost * (256 - share) >> 8;
    }
}




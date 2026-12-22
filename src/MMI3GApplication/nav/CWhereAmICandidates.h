#ifndef CWHEREAMICANDIDATES_H
#define CWHEREAMICANDIDATES_H

struct SCandidate {
    unsigned m_segment;
    int m_4[3];
    unsigned m_attributes;
    int m_20[8];
    short m_heading;
    char m_direction;
    unsigned char m_55;
};

struct SCandidateList {
    enum { eMaximum = 30 };

    int m_0[3];
    SCandidate m_current;
    short m_count;
    SCandidate m_candidates[eMaximum];
};

class CWhereAmICandidates {
public:
    void remove(SCandidateList *list, int index) __asm__("FUN_0820edb8");
    void removeTurned(int reference, SCandidateList *list) __asm__("FUN_0820ee18");
    void removeDeadEnds(int reference, SCandidateList *list) __asm__("FUN_0820f060");
};

int isTurnAllowed(unsigned from, int direction, unsigned to) __asm__("FUN_0820ee80");
int isConnected(const SCandidate *from, const SCandidate *to, int mode) __asm__("FUN_0820ef28");
int isDeadEnd(const SCandidate *candidate) __asm__("FUN_0820efc8");

#endif

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SFieldPosition {
    short m_x;
    short m_y;
};

struct SOrderedField {
    int m_placement;
    const SFieldPosition *m_position;
    void *m_field;
};

struct SMatch {
    int m_distance;
    int m_rank;
    int m_order;
};

int compareFields(const SOrderedField *left, const SOrderedField *right) __asm__("FUN_082c3884");
int compareMatches(const SMatch *left, const SMatch *right) __asm__("FUN_082c3abc");

int compareFields(const SOrderedField *left, const SOrderedField *right)
{
    if (left->m_placement != right->m_placement)
        return left->m_placement - right->m_placement;
    if (left->m_position->m_y != right->m_position->m_y)
        return left->m_position->m_y - right->m_position->m_y;
    return left->m_position->m_x - right->m_position->m_x;
}

int compareMatches(const SMatch *left, const SMatch *right)
{
    if (left->m_rank < 0 || right->m_rank < 0)
        return left->m_distance - right->m_distance;
    if (left->m_rank == right->m_rank)
        return left->m_order - right->m_order;
    return left->m_rank - right->m_rank;
}

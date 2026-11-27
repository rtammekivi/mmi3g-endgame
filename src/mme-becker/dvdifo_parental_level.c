#include <stdint.h>

struct dvdifo_level {
    uint64_t key __attribute__((packed, aligned(4)));
    uint64_t value __attribute__((packed, aligned(4)));
};

uint64_t dvdifo_parental_level(uint64_t i)
{
    struct dvdifo_level tab[9] = {
        { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 2 }, { 4, 3 },
        { 5, 4 }, { 6, 4 }, { 7, 5 }, { 8, 6 },
    };

    if (i <= 8)
        return tab[i].value;
    return 0;
}

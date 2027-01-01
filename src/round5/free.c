/* 06098EDE: the two pairs of bodies of a large one are given back */
#include "collide.h"
typedef struct { char unknown_00[108]; Body *first[2], *second[2]; } Paired;

void free_06098EDE(Paired *t)
{
    free_bodies_of(2, t->second);
    free_bodies_of(2, t->first);
}

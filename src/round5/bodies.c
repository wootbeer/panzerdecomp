/* the bodies of the fifth episode's large ones, each hung on another */
#include "collide.h"
typedef struct { Body *body[1]; } HungPart;
typedef struct { char unknown_00[108]; HungPart second[2], first[2]; } Paired;

void begin_06098E6C(Paired *t)
{
    new_bodies(2, t->first);
    new_bodies(2, t->second);
    t->first[0].body[0]->place.group = 2;
    add_child(0, t->first[0].body[0]);
    t->second[0].body[0]->place.group = 2;
    add_child(0, t->second[0].body[0]);
    add_child(t->first[0].body[0], t->first[1].body[0]);
    add_child(t->second[0].body[0], t->second[1].body[0]);
}

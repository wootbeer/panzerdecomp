/* 0609BB64, 0609E0B0: what two of the large ones shoot: a moving picture that flies straight on */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawn.h"
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { TASK Task *parent; Flight flight; long unknown_2c[8], path[6], from[3], unknown_70[2], age; Body body; } Bomb;
typedef struct { TASK Task *parent; long shape, unknown_18, at[3], speed[3]; } Left;
extern long ram_0607FB84[], ram_060BCFBC[8], ram_060C1E64[8];
void step_0601BCC8(Left *t);
void transform_0601F2BC(long *v, long *to, Matrix *m);

#define BOMB step_0609BB64
#define PICTURES ram_060BCFBC
#include "bomb.inc"
#undef BOMB
#undef PICTURES

#define BOMB step_0609E0B0
#define PICTURES ram_060C1E64
#include "bomb.inc"

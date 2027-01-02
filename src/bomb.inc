/* A shot that flies straight on, a moving picture that looks at the camera; what it leaves when it is hit goes on with its speed.
   BOMB is the routine's name, PICTURES its eight pictures. Two kinds of large ones in the fifth episode have it, each in its own file. */
void BOMB(Bomb *t)
{
    Flight *f = &t->flight;
    Matrix *m = top_matrix;
    long seen[3];
    Seen on_screen;

    switch (t->step) {
    case 0:
        t->path[0] = t->from[0];
        t->path[1] = t->from[1];
        t->path[2] = t->from[2];
        t->age = 0;
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->step++;
    case 1:
        if (t->age > 200) t->routine = 0;
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Left *p = (Left *)add_task(t, step_0601BCC8);

                p->shape = 0x233ff8;
                p->at[0] = t->path[3];
                p->at[1] = t->path[4];
                p->at[2] = t->path[5];
                p->speed[0] = f->speed[0];
                p->speed[1] = f->speed[1];
                p->speed[2] = f->speed[2];
            }
            t->routine = 0;
        }
        if (t->path[1] <= 0) t->routine = 0;
        if ((t->path[2] - ram_0607FB70[2]) * (f->speed[2] - ram_0607FB84[0]) > 0) t->age += 5;
        t->path[3] = t->path[0] + f->speed[0];
        t->path[4] = t->path[1] + f->speed[1];
        t->path[5] = t->path[2] + f->speed[2];
        t->path[0] = t->path[3];
        t->path[1] = t->path[4];
        t->path[2] = t->path[5];
        transform_0601F2BC(t->path + 3, seen, m);
        if (t->routine) {
            add_to_layer(&t->body, seen);
            HARMS(&t->body, 0, 17, f->speed)
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, seen, 512);
        }
        if (see_point(seen, &on_screen)) {
            DRAW_AT(seen, on_screen, PICTURES[t->age & 7], 0x6c0, 512)
        }
        t->age++;
        break;
    }
}

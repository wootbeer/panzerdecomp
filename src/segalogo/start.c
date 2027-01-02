/* 06090000: which of the three Sega logos is shown */
typedef struct Task Task;
typedef void (*TaskRoutine)(Task *t);
extern long logo_a, logo_b;
Task *add_task(Task *parent, TaskRoutine routine);
void step_0609004C(Task *t);
void step_06090630(Task *t);
void step_06090C14(Task *t);

void start_06090000(Task *t)
{
    if (logo_a) add_task(t, step_06090630);
    else if (logo_b) add_task(t, step_06090C14);
    else add_task(t, step_0609004C);
}

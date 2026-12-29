/* 06031FD4: the list of tasks. A task is 512 bytes: a routine called once a frame, and room for what it works on. */
#include "task.h"

typedef struct {
    Task *free;
    Task *last;         /* the one before the task that is running */
    Task *current;      /* the one that a new task goes behind */
    Task root;
} Tasks;
extern Tasks tasks;

void free_memory(void *p);

void init_tasks(void)
{
    Tasks *q = &tasks;
    Task *t = &tasks.root, **p;
    int n;

    t->routine = 0;
    t->next = 0;
    t->memory = 0;
    p = (Task **)q;
    n = 255;
    while (n != 0) {
        t++;
        *p = t;
        p = &t->next;
        n--;
    }
    *p = 0;
}

/* behind the tasks that the running one has made */
Task *add_task(Task *parent, TaskRoutine routine)
{
    Tasks *q = &tasks;
    Task *t = q->free, *before;
    long *p;
    int n;

    if (t) {
        n = 128;
        q->free = t->next;
        p = (long *)t;
        while (n--) *p++ = 0;
        before = q->current;
        t->next = before->next;
        before->next = t;
        q->current = t;
        t->routine = routine;
        t->parent = parent;
        t->memory = 0;
        t->level = parent->level + 1;
        return t;
    }
    return &q->root;
}

/* before the one that is running */
Task *add_task_before(Task *parent, TaskRoutine routine)
{
    Tasks *q = &tasks;
    Task *t = q->free, *before;
    long *p;
    int n;

    if (t) {
        n = 128;
        q->free = t->next;
        p = (long *)t;
        while (n--) *p++ = 0;
        before = q->last;
        t->next = before->next;
        before->next = t;
        q->last = t;
        t->routine = routine;
        t->parent = parent;
        t->memory = 0;
        t->level = parent->level + 1;
        return t;
    }
    return &q->root;
}

/* so many of the same; each is told its number */
int add_tasks(Task *parent, TaskRoutine routine, int n)
{
    Task *t;
    int i = 0;

    while (n-- && (t = add_task(parent, routine)) != &tasks.root) {
        t->number = i;
        i++;
    }
    return i;
}

int add_task_list(Task *parent, TaskRoutine *list)
{
    TaskRoutine routine;
    int i = 0;

    while ((routine = *list++) && add_task(parent, routine) != &tasks.root) i++;
    return i;
}

void end_tasks_below(unsigned char level)
{
    Task *t = &tasks.root;

    while ((t = t->next) != 0) {
        if (t->level > level) t->routine = 0;
    }
}

void run_tasks(void)
{
    Tasks *q = &tasks;
    Task *t = &q->root;
    TaskRoutine routine;
    void **p, **next;

    q->last = t;
    while ((t = t->next) != 0) {
        if ((routine = t->routine) != 0) {
            q->current = t;
            routine(t);
            q->last = t;
        }
        else {
            p = t->memory;
            while (p) {
                next = *p;
                free_memory(p);
                p = next;
            }
            q->last->next = t->next;
            t->next = q->free;
            q->free = t;
            t = q->last;
        }
    }
}

void add_first_tasks(TaskRoutine *list)
{
    Tasks *q = &tasks;
    Task *free = q->free, *last = &q->root, *t;
    TaskRoutine routine;
    long *p;
    int n;

    while ((routine = *list++) != 0) {
        t = free;
        free = free->next;
        p = (long *)t;
        n = 128;
        while (n--) *p++ = 0;
        t->next = last->next;
        last->next = t;
        last = t;
        t->routine = routine;
        t->memory = 0;
        t->level = 0;
    }
    q->free = free;
}

typedef struct Task Task;
typedef void (*TaskRoutine)(Task *);

struct Task {
    TaskRoutine routine;        /* 0: the task is over */
    Task *next;
    void *memory;               /* what it asked for: given back when it's over */
    short unknown_0c;
    char number;
    unsigned char level;        /* one more than its parent's */
    Task *parent;
    char data[512 - 20];
};

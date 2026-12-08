#ifndef TU_00197AB0_H
#define TU_00197AB0_H

/* tu_00197AB0 (the script conditions, batch 133): what other C units call.
   T197Node (0x12) is defined in tu_00197AB0.c; callers with their own byte view cast. */
typedef struct T197Node T197Node;

/* evaluate the condition tree at n into the nodes' result bytes; returns the number of
   nodes it took (mode 0 = test, 1 = keep a result already set, 2 = re-test latched kinds) */
int func_0019A470(T197Node *n, int mode);

#endif

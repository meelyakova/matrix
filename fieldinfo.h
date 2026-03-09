#ifndef FIELDINFO_H
#define FIELDINFO_H

#include <stddef.h>

typedef struct
{
    size_t size;

    void (*add)(void *a, void *b, void *result);
    void (*mul)(void *a, void *b, void *result);
    void (*scalar_mul)(void *a, void *b, void *result);
    void (*print)(void *a);
} FieldInfo;

const FieldInfo *GetIntFieldInfo();
const FieldInfo *GetDoubleFieldInfo();

#endif

#ifndef RAG_H
#define RAG_H

#include "image.h"

typedef struct RAG *RAG;

extern RAG create_RAG(image, int, int);

extern double RAG_give_closet_region(RAG, int*, int*);

extern void RAG_merge_region(RAG, int, int);

extern int RAG_give_size(RAG);
#endif 
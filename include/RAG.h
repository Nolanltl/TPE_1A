#ifndef RAG_H
#define RAG_H

#include "image.h"

typedef struct cellule *cellule;
typedef struct moments *moments;
typedef struct RAG *RAG;

struct moments
{
    int M0;
    double M1[3];
    double M2[3];
};

struct cellule
{
    int block;
    cellule next;
};

struct RAG
{
    int size;
    int n_grid;
    int m_grid;
    image img;
    moments m;
    int *father;
    cellule *neighbors;
};

extern RAG create_RAG(image, int, int);

extern double RAG_give_closest_region(RAG, int *, int *);

extern void RAG_merge_region(RAG, int, int);

extern void RAG_give_mean_color(RAG, int, int *);

extern void RAG_normalize_parents(RAG);

#endif
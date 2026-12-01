#include "RAG.h"
#include "moment.h"
#include <stdlib.h>

struct moments {
    int M0;
    double M1[3];
    double M2[3];
};

typedef struct cellule *cellule;
typedef struct moments *moments;

struct cellule {
    int block;
    cellule next;
};

struct RAG {
    int size;
    image img;
    moments m;
    int *father;
    cellule *neighbors;
};

RAG create_RAG(image img, int n, int m) {
    RAG rag = malloc(sizeof(struct RAG));
    int p;
    cellule c;

    rag->size = n * m;
    rag->img = img;
    rag->m = malloc(rag->size * sizeof(struct moments));
    rag->father = malloc(rag->size * sizeof(int));
    rag->neighbors = malloc(rag->size * sizeof(cellule));

    for (p = 0; p < rag->size; p++) {
        give_moments(img, p, n, m, &rag->m[p].M0, rag->m[p].M1, rag->m[p].M2);
        rag->father[p] = p;
        rag->neighbors[p] = NULL;

        if (p / n < m - 1) {
            c = malloc(sizeof(struct cellule));
            c->block = p + n;
            c->next = rag->neighbors[p];
            rag->neighbors[p] = c;
        }
        if (p % n < n - 1) {
            c = malloc(sizeof(struct cellule));
            c->block = p + 1;
            c->next = rag->neighbors[p];
            rag->neighbors[p] = c;
        }
    }
    return rag;
}


double RAG_give_closet_region(RAG rag,int*a,int*b)
{
    int size = rag->size;
    int 
    for(int i=0;i<size;i++)
    {
        while(rag->father[i] ==i)
            i = rag->father[i];
    }

}
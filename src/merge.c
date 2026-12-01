#include "RAG.h"
#include "merge.h"
#include <stdlib.h>

void perform_merge(RAG rag, double seuil)
// entree : RAG rag, double seuil
// merge jusqu'à ce que la valeur de fusion minimale soit supérieure à seuil
{
    int best_i, best_j;
    double min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);
    while (min_augmentation >= 0 && min_augmentation < seuil)
    {
        RAG_merge_region(rag, best_i, best_j);
        min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);
    }
}

void perform_merge_autre_seuil(RAG rag, int K)
// entree : RAG rag, int K
// merge jusqu'à ce qu'il ne reste plus que K régions
{
    int best_i, best_j;
    int regions = RAG_give_size(rag);
    double min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);

    while (min_augmentation >= 0 && regions > K)
    {
        RAG_merge_region(rag, best_i, best_j);
        regions--;
        min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);
    }
}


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
    RAG_normalize_parents(rag);
}

void perform_merge_1(RAG rag, double x)
// entree : RAG rag, double x
// merge jusqu'à ce que la valeur de fusion minimale soit supérieure à x fois l'augmentation minimale initiale
{
    int best_i, best_j;
    double min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);
    double seuil = x * min_augmentation;
    while (min_augmentation >= 0 && min_augmentation < seuil)
    {
        RAG_merge_region(rag, best_i, best_j);
        min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);
    }
    RAG_normalize_parents(rag);
}

void perform_merge_autre_seuil(RAG rag, int K)
// entree : RAG rag, int K
// merge jusqu'à ce qu'il ne reste plus que K régions
{
    int best_i, best_j;
    int regions = rag->size;
    double min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);

    while (min_augmentation >= 0 && regions > K)
    {
        RAG_merge_region(rag, best_i, best_j);
        regions--;
        min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);
    }
}

image create_output_image(RAG rag)
{
    int L = image_give_largeur(rag->img);
    int H = image_give_hauteur(rag->img);

    image img_out = FAIRE_image();

    image_initialize(img_out, image_give_dim(rag->img), L, H);

    int (*tab_mean)[3] = malloc(rag->size * sizeof(*tab_mean));
    for (int i = 0; i < rag->size; i++)
    {
        int root = i;
        while (rag->father[root] != root)
            root = rag->father[root];

        for (int k = 0; k < 3; k++)
        {
            tab_mean[i][k] = rag->m[root].M0 > 0
                                ? (int)(rag->m[root].M1[k] / rag->m[root].M0)
                                : 0;
        }
    }

    image_debut(img_out);
    for (int y = 0; y < H; y++)
    {
        int block_row = (int)((long)y * rag->m_grid / H);
        for (int x = 0; x < L; x++)
        {
            int block_column = (int)((long)x * rag->n_grid / L);
            int block = block_row * rag->n_grid + block_column;
            image_ecrire_pixel(img_out, tab_mean[block]);
            image_pixel_suivant(img_out);
        }
    }

    free(tab_mean);
    return img_out;
}

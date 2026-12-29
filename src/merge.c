#include "RAG.h"
#include "merge.h"
#include <stdlib.h>

void perform_merge_0(RAG rag, double seuil)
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

void perform_merge_1(RAG rag, double x)
// entree : RAG rag, double seuil
// merge jusqu'à ce que la valeur de fusion minimale soit supérieure à seuil
{
    int best_i, best_j;
    double min_augmentation = RAG_give_closest_region(rag, &best_i, &best_j);
    double seuil = x * min_augmentation;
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
    int dim = image_give_dim(rag->img);
    int L = image_give_largeur(rag->img);
    int H = image_give_hauteur(rag->img);

    image img_out = FAIRE_image();

    image_initialize(img_out, 3, L, H);

    int *tab_mean = malloc(sizeof(int *) * rag->size);
    for (int i = rag->size; i >= 0; i--)
    {
        if (rag->father[i] != i)
        {
            tab_mean[i] = tab_mean[rag->father[i]];
        }
        else
        {
            RAG_give_mean_color(rag, i, tab_mean[i]);
        }
    }

    for (int i = 0; i < H;i++){
        for (int j = 0; j < L;j++){
            
            // image_ecrire_pixel(image, int *);
            // image_pixel_suivant()
        }
    }
}

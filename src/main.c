#include "RAG.h"
#include "merge.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc , char **argv)
{
    image img;
    image output;
    RAG rag;
    int blocks_per_row, blocks_per_column;
    double threshold;

    if (argc != 5)
    {
        fprintf(stderr, "Usage : %s <image> <blocs_par_ligne> <blocs_par_colonne> <seuil>\n",
                argv[0]);
        return 1;
    }

    blocks_per_row = atoi(argv[2]);
    blocks_per_column = atoi(argv[3]);
    threshold = atof(argv[4]);

    img = FAIRE_image();

    if (image_charger(img, argv[1]) != 0)
    {
        fprintf(stderr, "Impossible de charger %s\n", argv[1]);
        return 1;
    }
    if (blocks_per_row < 1 || blocks_per_row > image_give_largeur(img) ||
        blocks_per_column < 1 || blocks_per_column > image_give_hauteur(img))
    {
        fprintf(stderr, "Nombre de blocs invalide\n");
        return 1;
    }

    rag = create_RAG(img, blocks_per_row, blocks_per_column);
    perform_merge(rag, threshold);
    output = create_output_image(rag);
    image_to_stream(output, stdout);

    return 0;
}

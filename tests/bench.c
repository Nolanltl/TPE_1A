#include "image.h"
#include "RAG.h"
#include "merge.h"
#include <stdio.h>
#include <time.h>

/* usage : bench image.ppm
   affiche : m, nombre de blocks, temps de la fusion complète (secondes) */
int main(int argc, char **argv)
{
    image img = FAIRE_image();
    if (argc != 2 || image_charger(img, argv[1]) != 0)
    {
        fprintf(stderr, "usage : %s image.ppm\n", argv[0]);
        return 1;
    }
    int L = image_give_largeur(img);
    int H = image_give_hauteur(img);

    for (int m = 10; m <= 100 && m <= H; m += 10)
    {
        int n = L * m / H; /* blocks à peu près carrés */
        RAG rag = create_RAG(img, n, m);

        clock_t debut = clock();
        perform_merge_autre_seuil(rag, 1); /* n*m - 1 fusions */
        clock_t fin = clock();

        printf("%d %d %f\n", m, n * m, (double)(fin - debut) / CLOCKS_PER_SEC);
        fflush(stdout);
    }
    return 0;
}
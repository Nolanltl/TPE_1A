#include "../PROJET_FONDEMENTS/MODULE_IMAGE/include/image.h"

void give_moments(image img, int p, int n, int m, int *M0, double *M1, double *M2)
// entree : image img, int p, n, m, int *M0, double *M1, double *M2
// calcule les moments M0, M1 et M2 du bloc p de l'image
{
    int L = image_give_largeur(img);
    int H = image_give_hauteur(img);
    int dim = image_give_dim(img);

    int bi = p / n;
    int bj = p % n;

    int x0 = (int)((long)bj * L / n);
    int x1 = (int)((long)(bj + 1) * L / n);
    int y0 = (int)((long)bi * H / m);
    int y1 = (int)((long)(bi + 1) * H / m);

    int i, j, k;
    int *pix;

    *M0 = 0;
    for (k = 0; k < 3; k++)
    {
        M1[k] = 0.0;
        M2[k] = 0.0;
    }

    for (i = y0; i < y1; i++)
        for (j = x0; j < x1; j++)
        {
            pix = image_get_pixel(img, i, j);
            (*M0)++;
            for (k = 0; k < dim; k++)
            {
                M1[k] += pix[k];
                M2[k] += (double)pix[k] * pix[k];
            }
        }
}

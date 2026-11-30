#include <stdio.h>
#include <PROJET_FONDEMENTS/MODULE_IMAGE/include/image.h>

void give_moment(image img, int i,int n,int m, int *M0, double*M1,double*M2)
{   
    // entrer : 
    // Calculer les moments d'ordre 0, 1 et 2 pour le bloc d'image correspondant à l'indice i dans une grille de n colonnes et m lignes.

    
    int largeur_im = image_give_largeur(img);
    int hauteur_im = image_give_hauteur(img);
    Point p;

    int largeur_bloc = largeur_im/n;
    int hauteur_bloc = hauteur_im/m;

    for (int y = 0; y < hauteur_bloc; y++) {
        for (int x = 0; x < largeur_bloc; x++) {
            int pixel_x = x + (i % n) * largeur_bloc;
            int pixel_y = y + (i / n) * hauteur_bloc;

                }
            }
        }
    }
}
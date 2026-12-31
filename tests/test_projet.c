#include "image.h"
#include "moment.h"
#include <math.h>
#include <stdio.h>

#include "../src/RAG.c"
#include "merge.h"


#ifndef IMAGES_DIR
#define IMAGES_DIR "PROJET_FONDEMENTS/IMAGES"
#endif

static int nb_echecs = 0;

static void verifie(const char *nom, double obtenu, double attendu) {
    if (fabs(obtenu - attendu) > 1e-9) {
        printf("ECHEC %s : obtenu %.0f, attendu %.0f\n", nom, obtenu, attendu);
        nb_echecs++;
    }
}


static void test_moments_gris(void) {
    image img = FAIRE_image();
    int tab[1], k, M0;
    double M1[3], M2[3];

    image_initialize(img, 1, 4, 4);
    image_debut(img);
    for (k = 0; k < 16; k++) {
        tab[0] = k;
        image_ecrire_pixel(img, tab);
        image_pixel_suivant(img);
    }

    give_moments(img, 0, 2, 2, &M0, M1, M2); 
    verifie("gris b0 M0", M0, 4);
    verifie("gris b0 M1", M1[0], 10);
    verifie("gris b0 M2", M2[0], 42);

    give_moments(img, 1, 2, 2, &M0, M1, M2); 
    verifie("gris b1 M1", M1[0], 18);
    verifie("gris b1 M2", M2[0], 98);

    give_moments(img, 3, 2, 2, &M0, M1, M2); 
    verifie("gris b3 M1", M1[0], 50);
    verifie("gris b3 M2", M2[0], 642);

    DEFAIRE_image(img);
}

static void test_moments_couleur(void) {
    image img = FAIRE_image();
    int tab[3], k, M0;
    double M1[3], M2[3];

    image_initialize(img, 3, 2, 2);
    image_debut(img);
    for (k = 0; k < 4; k++) {
        tab[0] = k;
        tab[1] = 2 * k;
        tab[2] = 3 * k;
        image_ecrire_pixel(img, tab);
        image_pixel_suivant(img);
    }

    give_moments(img, 0, 1, 1, &M0, M1, M2);
    verifie("couleur M0", M0, 4);
    verifie("couleur M1 R", M1[0], 6);
    verifie("couleur M1 G", M1[1], 12);
    verifie("couleur M1 B", M1[2], 18);
    verifie("couleur M2 R", M2[0], 14);
    verifie("couleur M2 G", M2[1], 56);
    verifie("couleur M2 B", M2[2], 126);

    DEFAIRE_image(img);
}


static void test_image(const char *nom, int n, int m) {
    char chemin[256];
    char etiq[300];
    image img = FAIRE_image();
    int L, H, dim, p, i, j, k, M0, tot0 = 0, attendu_par_block;
    double M1[3], M2[3];
    double s1[3] = {0, 0, 0}, s2[3] = {0, 0, 0};
    double t1[3] = {0, 0, 0}, t2[3] = {0, 0, 0};
    int *pix;

    snprintf(chemin, sizeof chemin, "%s/%s", IMAGES_DIR, nom);
    if (image_charger(img, chemin) < 0) {
        printf("ECHEC chargement de %s\n", chemin);
        nb_echecs++;
        return;
    }

    L = image_give_largeur(img);
    H = image_give_hauteur(img);
    dim = image_give_dim(img);
    attendu_par_block = (L % n == 0 && H % m == 0) ? (L / n) * (H / m) : -1;

    for (p = 0; p < n * m; p++) {
        give_moments(img, p, n, m, &M0, M1, M2);
        tot0 += M0;
        for (k = 0; k < dim; k++) {
            s1[k] += M1[k];
            s2[k] += M2[k];
        }
        if (attendu_par_block >= 0 && M0 != attendu_par_block) {
            printf("ECHEC %s %dx%d : block %d contient %d pixels (attendu %d)\n", nom, n, m, p, M0,
                attendu_par_block);
            nb_echecs++;
        }
    }

    for (i = 0; i < H; i++)
        for (j = 0; j < L; j++) {
            pix = image_get_pixel(img, i, j);
            for (k = 0; k < dim; k++) {
                t1[k] += pix[k];
                t2[k] += (double)pix[k] * pix[k];
            }
        }

    snprintf(etiq, sizeof etiq, "%s %dx%d M0 total", nom, n, m);
    verifie(etiq, tot0, (double)L * H);
    for (k = 0; k < dim; k++) {
        snprintf(etiq, sizeof etiq, "%s %dx%d M1[%d] total", nom, n, m, k);
        verifie(etiq, s1[k], t1[k]);
        snprintf(etiq, sizeof etiq, "%s %dx%d M2[%d] total", nom, n, m, k);
        verifie(etiq, s2[k], t2[k]);
    }

    DEFAIRE_image(img);
}


static int liste_egale(cellule c, const int *att, int nb) {
    int i;
    for (i = 0; i < nb; i++) {
        if (c == NULL || c->block != att[i])
            return 0;
        c = c->next;
    }
    return c == NULL;
}

static void verifie_liste(const char *nom, RAG rag, int p, const int *att, int nb) {
    if (!liste_egale(rag->neighbors[p], att, nb)) {
        printf("ECHEC %s : liste de voisins du block %d incorrecte\n", nom, p);
        nb_echecs++;
    }
}


static void test_create_RAG(void) {
    image img = FAIRE_image();
    RAG rag;
    int n = 6, m = 5, k, p, nb_cellules = 0, tab[1];
    cellule c;
    static const int v0[] = {1, 6}, v5[] = {11}, v20[] = {21, 26};
    static const int v24[] = {25}, v26[] = {27};

    image_initialize(img, 1, 12, 10);
    image_debut(img);
    for (k = 0; k < 120; k++) {
        tab[0] = 7;
        image_ecrire_pixel(img, tab);
        image_pixel_suivant(img);
    }

    rag = create_RAG(img, n, m);
    verifie("RAG size", rag->size, 30);

    for (p = 0; p < rag->size; p++) {
        verifie("RAG father[p]==p", rag->father[p], p);
        verifie("RAG M0", rag->m[p].M0, 4);
        verifie("RAG M1", rag->m[p].M1[0], 28);
        verifie("RAG M2", rag->m[p].M2[0], 196);
        for (c = rag->neighbors[p]; c != NULL; c = c->next) {
            nb_cellules++;
            if (c->block <= p || (c->next != NULL && c->next->block <= c->block)) {
                printf("ECHEC RAG : liste du block %d non strictement croissante\n", p);
                nb_echecs++;
            }
        }
    }
    verifie("RAG nombre total d'adjacences", nb_cellules, 2 * n * m - n - m);

    verifie_liste("RAG b0 (coin haut gauche)", rag, 0, v0, 2);
    verifie_liste("RAG b5 (derniere colonne)", rag, 5, v5, 1);
    verifie_liste("RAG b20 (interieur)", rag, 20, v20, 2);
    verifie_liste("RAG b24 (derniere ligne)", rag, 24, v24, 1);
    verifie_liste("RAG b26 (derniere ligne)", rag, 26, v26, 1);
    verifie_liste("RAG b29 (dernier block)", rag, 29, NULL, 0);
}

static void test_closest_region_repair(void)
{
    image img = FAIRE_image();
    int vals[4] = {10, 12, 100, 200}, i, a, b;
    double c;
    RAG r;

    image_initialize(img, 1, 4, 1);
    image_debut(img);
    for (i = 0; i < 4; i++)
    {
        image_ecrire_pixel(img, &vals[i]);
        image_pixel_suivant(img);
    }

    r = create_RAG(img, 4, 1);
    RAG_merge_region(r, 1, 2);
    c = RAG_give_closest_region(r, &a, &b);

    assert(a == 0 && b == 2);            /* 1 a été remplacé par son père 2 */
    assert(r->neighbors[0]->block == 2); /* la liste de 0 a été réparée */
    assert(c > 1410.6 && c < 1410.7);    /* 1*2/3 * (10-56)^2 */
}

static void test_create_output_image(void)
{
    image img = FAIRE_image();
    int pixels[6] = {20, 30, 40, 200, 210, 220};
    image output;
    int *pixel;
    RAG rag;

    image_initialize(img, 3, 2, 1);
    image_debut(img);
    for (int i = 0; i < 2; i++)
    {
        image_ecrire_pixel(img, &pixels[i * 3]);
        image_pixel_suivant(img);
    }

    rag = create_RAG(img, 2, 1);
    RAG_merge_region(rag, 0, 1);
    output = create_output_image(rag);

    pixel = image_get_pixel(output, 0, 0);
    verifie("output mean red pixel 0", pixel[0], 110);
    verifie("output mean green pixel 0", pixel[1], 120);
    verifie("output mean blue pixel 0", pixel[2], 130);
    pixel = image_get_pixel(output, 0, 1);
    verifie("output mean red pixel 1", pixel[0], 110);
    verifie("output mean green pixel 1", pixel[1], 120);
    verifie("output mean blue pixel 1", pixel[2], 130);
}

int main(void) {
    static const char *images[] = {"3stone.ppm", "anemone.ppm", "fille.ppm",    "fleurs.ppm",
                                "house.ppm",  "lenna.ppm",   "papillon.ppm", "zelda.ppm"};
    static const int grilles[][2] = {{1, 1}, {4, 4}, {7, 5}, {16, 16}};
    size_t a, g;

    test_moments_gris();
    test_moments_couleur();
    test_create_RAG();
    test_closest_region_repair();
    test_create_output_image();

    for (a = 0; a < sizeof images / sizeof images[0]; a++)
        for (g = 0; g < sizeof grilles / sizeof grilles[0]; g++)
            test_image(images[a], grilles[g][0], grilles[g][1]);

    if (nb_echecs == 0)
        printf("Tous les tests passent.\n");
    else
        printf("%d echec(s).\n", nb_echecs);
    return nb_echecs != 0;
}

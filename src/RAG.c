#include "RAG.h"
#include "moment.h"
#include <stdlib.h>

RAG create_RAG(image img, int n, int m)
// entree : image img, int n, m
// sortie : RAG rag
// initialise un RAG à partir d'une image et d'une grille n*m
{
    RAG rag = malloc(sizeof(struct RAG));
    int p;
    cellule c;
    // initialisation des champs du RAG
    rag->size = n * m;
    rag->n_grid = n;
    rag->m_grid = m;
    rag->img = img;
    rag->m = malloc(rag->size * sizeof(struct moments));
    rag->father = malloc(rag->size * sizeof(int));
    rag->neighbors = malloc(rag->size * sizeof(cellule));

    // initialisation des moments et des voisins pour chaque bloc
    for (p = 0; p < rag->size; p++)
    {
        give_moments(img, p, n, m, &rag->m[p].M0, rag->m[p].M1, rag->m[p].M2);
        rag->father[p] = p;
        rag->neighbors[p] = NULL;

        if (p / n < m - 1)
        {
            c = malloc(sizeof(struct cellule));
            c->block = p + n;
            c->next = rag->neighbors[p];
            rag->neighbors[p] = c;
        }
        if (p % n < n - 1)
        {
            c = malloc(sizeof(struct cellule));
            c->block = p + 1;
            c->next = rag->neighbors[p];
            rag->neighbors[p] = c;
        }
    }
    return rag;
}

static double val_fussion(RAG r, int i, int j, int dim)
// entree : RAG r, int i, j, dim
// sortie : double val
// calcule la valeur de fusion entre les régions i et j du RAG r
{
    double d = 0.0, mi, mj, a, b;
    int k;

    for (k = 0; k < dim; k++)
    {
        mi = r->m[i].M1[k] / r->m[i].M0;
        mj = r->m[j].M1[k] / r->m[j].M0;
        d += (mi - mj) * (mi - mj);
    }
    a = (double)r->m[i].M0;
    b = (double)r->m[j].M0;
    return a * b / (a + b) * d;
}

double RAG_give_closest_region(RAG r, int *best_i, int *best_j)
// entree : RAG r, int *best_i, *best_j
// sortie : double min_augmentation
// calcule la valeur de fusion minimale entre les régions du RAG r et retourne les indices
// des deux régions correspondantes dans best_i et best_j
{
    double min_augmentation = -1;

    *best_i = -1;
    *best_j = -1;
    for (int i = 0; i < r->size; i++)
    {
        if (r->father[i] == i)
        {
            for (cellule c = r->neighbors[i]; c != NULL; c = c->next)
            // Pour tout les voisins de i, on calcule la valeur de fusion et on garde la plus petite
            {

                int root = c->block;
                while (r->father[root] != root)
                    root = r->father[root];
                c->block = root;

                if (root == i)
                    continue;

                double augmentation = val_fussion(r, i, c->block, image_give_dim(r->img));
                if (min_augmentation == -1 || augmentation < min_augmentation)
                {
                    min_augmentation = augmentation;
                    *best_i = i;
                    *best_j = c->block;
                }
            }
        }
    }
    // On remet les indices dans l'ordre croissant
    if (*best_i > *best_j)
    {
        int tmp = *best_i;
        *best_i = *best_j;
        *best_j = tmp;
    }
    return min_augmentation;
}

static void add_voisin(cellule *head, int v)
// entree : cellule *head, int v
// ajoute un voisin v à la liste des voisins pointée par head en gardant la liste triée
{
    /*ajout d'un voisin à la liste des voisins en restant triée*/
    cellule n;

    while (*head != NULL && (*head)->block < v)
        head = &(*head)->next;

    if (*head != NULL && (*head)->block == v) /* déjà présent */
        return;

    n = malloc(sizeof(*n));
    n->block = v;
    n->next = *head;
    *head = n;
}

void RAG_merge_region(RAG rag, int i, int j)
// entree : RAG rag, int i, j
// fusionne les régions i et j du RAG rag en modifiant les moments, le tableau father et la liste des voisins
{
    // Modification des moments
    rag->m[j].M0 += rag->m[i].M0;
    for (int k = 0; k < 3; k++)
    {
        rag->m[j].M1[k] += rag->m[i].M1[k];
        rag->m[j].M2[k] += rag->m[i].M2[k];
    }
    // Modification du tableau father
    rag->father[i] = j;

    // Modification de la liste des voisins
    cellule c = rag->neighbors[i];
    while (c != NULL)
    {
        cellule next = c->next;
        if (c->block != j && c->block != i)
            add_voisin(&rag->neighbors[j], c->block);
        free(c);
        c = next;
    }
    rag->neighbors[i] = NULL;
}

void RAG_normalize(RAG rag)
// entree : RAG rag
// normalise le tableau father du RAG rag pour que chaque région pointe directement vers sa racine
{
    for (int i = rag->size - 1; i >= 0; i--)
    {
        rag->father[i] = rag->father[rag->father[i]];
    }
}

void mean_color_block(RAG rag, int p, int *red, int *green, int *blue)
{
    int L = image_give_largeur(rag->img); // en pixel
    int H = image_give_hauteur(rag->img); // en pixel

    int nb_pixel = 0;
    int sum_red = 0;
    int sum_green = 0;
    int sum_blue = 0;

    int bi = p / rag->n_grid;
    int bj = p % rag->n_grid;

    int x0 = (int)((long)bj * L / rag->n_grid);
    int x1 = (int)((long)(bj + 1) * L / rag->n_grid);
    int y0 = (int)((long)bi * H / rag->m_grid);
    int y1 = (int)((long)(bi + 1) * H / (rag->m_grid));

    int i, j;
    int *pix;

    for (i = y0; i < y1; i++)
        for (j = x0; j < x1; j++)
        {
            pix = image_get_pixel(rag->img, i, j);
            sum_red += pix[0];
            sum_green += pix[1];
            sum_blue += pix[2];
            nb_pixel++;
        }

    if (nb_pixel != 0)
    {
        *red = sum_red / nb_pixel;
        *green = sum_green / nb_pixel;
        *blue = sum_blue / nb_pixel;
    }
}

void RAG_give_mean_color(RAG rag, int p, int *mean_color)
{
    int parent = rag->father[p];
    int nombre_block = 0;

    mean_color[0] = 0;
    mean_color[1] = 0;
    mean_color[2] = 0;

    for (int i = 0; i < rag->size; i++)
    {
        if (rag->father[i] == parent)
        {
            int mean_red = 0;
            int mean_green = 0;
            int mean_blue = 0;

            mean_color_block(rag, i, &mean_red, &mean_green, &mean_blue);
            nombre_block++;
            mean_color[0] += mean_red;
            mean_color[1] += mean_green;
            mean_color[2] += mean_blue;
        }
    }
    mean_color[0] = mean_color[0] / nombre_block;
    mean_color[1] = mean_color[1] / nombre_block;
    mean_color[2] = mean_color[2] / nombre_block;
}

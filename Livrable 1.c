#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

// structure pour stocker les infos d'un drone
struct Drone {
    int id;
    float x, y, z;
    float rayon; // distance par rapport au centre
};

// fonction pour trier les drones du plus proche au plus loin
int comparer_distance(const void *a, const void *b) {
    struct Drone *d1 = (struct Drone *)a;
    struct Drone *d2 = (struct Drone *)b;
    if (d1->rayon < d2->rayon) return -1;
    if (d1->rayon > d2->rayon) return 1;
    return 0;
}

int main() {
    int n = 10000;
    float limite = 20.0f; // ecart maximum autorise

    // 1. allocation de la memoire
    struct Drone *tab = malloc(n * sizeof(struct Drone));
    if (tab == NULL) return 1;

    // 2. initialisation des drones
    for (int i = 0; i < n; i++) {
        struct Drone *d = (tab + i);
        d->id = i + 1;
        d->x = (float)(rand() % 5000);
        d->y = (float)(rand() % 5000);
        d->z = (float)(rand() % 5000);

        // calcul de la distance par rapport au point (0,0,0)
        float dx = d->x, dy = d->y, dz = d->z;
        d->rayon = sqrtf(dx*dx + dy*dy + dz*dz);
    }

    // 3. tri du tableau par rayon
    qsort(tab, n, sizeof(struct Drone), comparer_distance);

    float d_min = FLT_MAX;
    int id1 = -1, id2 = -1;

    // 4.  verification des collisions
    for (int i = 0; i < n; i++) {
        struct Drone *a = (tab + i);

        for (int j = i + 1; j < n; j++) {
            struct Drone *b = (tab + j);

            // si l'écart de rayon est > limite il faut arreter car la liste est trieer
            if (b->rayon - a->rayon > limite) {
                break;
            }

            // calcul de la distance 3d réelle
            float dx = a->x - b->x;
            float dy = a->y - b->y;
            float dz = a->z - b->z;
            float dist = sqrtf(dx*dx + dy*dy + dz*dz);

            // mise a jour si on trouve plus proche
            if (dist < d_min) {
                d_min = dist;
                id1 = a->id;
                id2 = b->id;
            }
        }
    }

    printf("Plus proche : Drone %d et %d (Dist: %.2f m)\n", id1, id2, d_min);

    free(tab);
    return 0;
}

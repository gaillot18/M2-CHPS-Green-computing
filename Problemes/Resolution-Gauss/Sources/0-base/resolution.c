# include <stdlib.h>
# include <string.h>
# include <math.h>
# include <stdio.h>

# define IDX(i, j, pas) ((i) * (pas) + (j))



void preconditionner(int n, float *A, float *b){

    for (int i = 0 ; i < n ; i ++){
        float val_max;
        val_max = fabs(A[IDX(i, 0, n)]);
        for (int j = 1 ; j < n ; j ++){
            float comparateur;
            comparateur = fabs(A[IDX(i, j, n)]);
            if (comparateur > val_max){
                val_max = comparateur;
            }
        }
        for (int j = 0 ; j < n ; j ++){
            A[IDX(i, j, n)] /= val_max;
        }
        b[i] /= val_max;
    }

}



// Permutations des lignes pour maximiser le pivot
static inline __attribute__((always_inline)) void permuter_lignes_colonnes(int d, int n, float *A, float *b){


    // Déclaration des variables
    int idx_max;
    float val_max;
    float *A_ligne_tmp;
    float tmp;


    // Allocations de la mémoire et initialisations
    idx_max = d;
    val_max = fabs(A[IDX(d, d, n)]);
    A_ligne_tmp = (float*)malloc(n * sizeof(float));


    // Recherche du pivot maximal dans la sous-matrice restante
    for (int i = d + 1 ; i < n ; i ++){
        float comparateur;
        comparateur = fabs(A[IDX(i, d, n)]);
            if (comparateur > val_max){
                val_max = comparateur;
                idx_max = i;
            }
        }


    // Permutation des lignes
    if (idx_max != d){
        memcpy(A_ligne_tmp, &A[IDX(d, 0, n)], n * sizeof(float));
        memcpy(&A[IDX(d, 0, n)], &A[IDX(idx_max, 0, n)], n * sizeof(float));
        memcpy(&A[IDX(idx_max, 0, n)], A_ligne_tmp, n * sizeof(float));
        tmp = b[d];
        b[d] = b[idx_max];
        b[idx_max] = tmp;
    }


    // Libérations de la mémoire
    free(A_ligne_tmp);


}



// Résolution un système triangulaire supérieur
float *resoudre_systeme_triangulaire_superieur(float *A, float *b, int n){

    float *x;

    x = (float *)malloc(n * sizeof(float));

    x[n - 1] = b[n - 1] / A[IDX(n - 1, n - 1, n)];
    for (int i = n - 2 ; i >= 0 ; i --){
        x[i] = b[i];
        for (int j = i + 1 ; j < n ; j ++){
            x[i] -= A[IDX(i, j, n)] * x[j];
        }
        x[i] /= A[IDX(i, i, n)];
    }

    return x;

}



// Résolution Ax = b avec la méthode de Gauss
float *resoudre_gauss(float *A, float *b, int n){


    // Déclaration des variables
    float *A_copie;
    float *b_copie;
    float *x;


    // Copies et permutations pour éviter de modifier A et b
    A_copie = (float *)malloc(n * n * sizeof(float));
    b_copie = (float *)malloc(n * sizeof(float));
    memcpy(A_copie, A, n * n * sizeof(float));
    memcpy(b_copie, b, n * sizeof(float));


    // Construction de la partie triangulaire supérieure
    for (int d = 0 ; d < n - 1 ; d ++){
        for (int i = d + 1 ; i < n ; i ++){
            float pivot = A[IDX(i, d, n)] / A[IDX(d, d, n)];
            for (int j = d ; j < n ; j ++){
                A[IDX(i, j, n)] -= pivot * A[IDX(d, j, n)];
            }
            b[i] -= pivot * b[d];
        } 
    }


    // Résolution du système triangulaire par remontée
    x = resoudre_systeme_triangulaire_superieur(A, b, n);


    // Copies et libérations de la mémoire
    memcpy(A, A_copie, n * n * sizeof(float));
    memcpy(b, b_copie, n * sizeof(float));
    free(A_copie);
    free(b_copie);


    return x;

}
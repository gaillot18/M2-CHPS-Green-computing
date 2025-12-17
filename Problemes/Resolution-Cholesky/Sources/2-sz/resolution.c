# include <stdlib.h>
# include <string.h>
# include <math.h>

# include "../../../../Compression-sz/Librairies/1.hpp"

# define IDX(i, j, pas) ((i) * (pas) + (j))



// Transposition une matrice triangulaire inférieure
float *transposer_matrice_triangulaire_inferieure(float *A, int n){

    float *A_T;

    A_T = (float *)calloc(n * n, sizeof(float));

    for (int i = 0 ; i < n ; i ++){
        for (int j = i ; j < n ; j ++){
            A_T[IDX(i, j, n)] = A[IDX(j, i, n)];
        }
    }

    return A_T;

}



// Résolution d'un système triangulaire inférieur
float *resoudre_systeme_triangulaire_inferieur(float *A, float *b, int n){

    float *x;

    x = (float *)malloc(n * sizeof(float));

    x[0] = b[0] / A[IDX(0, 0, n)];
    for (int i = 1 ; i < n ; i ++){
        x[i] = b[i];
        for (int j = 0 ; j < i ; j ++){
            x[i] -= A[IDX(i, j, n)] * x[j];
        }
        x[i] /= A[IDX(i, i, n)];
    }

    return x;

}



// Résolution d'un système triangulaire supérieur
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



// Résolution de Ax = b avec la méthode de la factorisation de Cholesky
float *resoudre_cholesky(unsigned char *A_comp, float *b, int n, double tolerance, size_t taille_A_comp){


    // Déclaration des variables
    float *A;
    float *b_copie;
    float *L;
    float *L_T;
    float *y;
    float *x;


    // Décompression (globale) de A_comp dans A
    A = decompresser_matrice(n, 0, tolerance, A_comp, taille_A_comp);


    // Copies et permutations pour éviter de modifier b
    b_copie = (float *)malloc(n * sizeof(float));
    memcpy(b_copie, b, n * sizeof(float));


    // Allocation des variables
    L = (float *)calloc(n * n, sizeof(float));


    // Construction de L (triangulaire inférieure) et L^T (triangulaire supérieure)
    for (int j = 0 ; j < n ; j ++){

        // Partie diagonale
        float accumulateur = A[IDX(j, j, n)];
        for (int k = 0 ; k < j ; k ++){
            accumulateur -= pow(L[IDX(j, k, n)], 2);
        }
        L[IDX(j, j, n)] = sqrt(accumulateur);

        // Partie triangulaire inférieure stricte
        for (int i = j + 1 ; i < n ; i ++){
            double accumulateur = A[IDX(i, j, n)];
            for (int k = 0 ; k < j ; k ++){
                accumulateur -= L[IDX(i, k, n)] * L[IDX(j, k, n)];
            }
            L[IDX(i, j, n)] = accumulateur / L[IDX(j, j, n)];
        }

    }
    L_T = transposer_matrice_triangulaire_inferieure(L, n);


    // Résolution du système Ly = b par descente et de L^Tx = y par remontée
    y = resoudre_systeme_triangulaire_inferieur(L, b, n);
    x = resoudre_systeme_triangulaire_superieur(L_T, y, n);


    // Copie et libérations de la mémoire
    memcpy(b, b_copie, n * sizeof(float));
    free(A);
    free(b_copie);


    // Retour
    return x;


}
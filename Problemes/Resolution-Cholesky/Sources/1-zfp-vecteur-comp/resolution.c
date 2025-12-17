# include <stdlib.h>
# include <string.h>
# include <math.h>

# include "../../../../Compression-zfp/Librairies/1.hpp"

# include "zfp.h"

# define IDX(i, j, pas) ((i) * (pas) + (j))



// Transposition d'une matrice triangulaire inférieure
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
void resoudre_cholesky(void *A_comp, void *b_comp, int n, int rate, int taille_A_comp, int taille_b_comp, void **ptr_x_comp, int *ptr_taille_x_comp){


    // Déclaration des variables
    float *A;
    float *b;
    float *L;
    float *L_T;
    float *y;
    float *x;
    void *x_comp;
    int taille_x_comp;


    // Décompression (globale) de A_comp dans A
    A = decompresser_matrice(n, 0, rate, A_comp, taille_A_comp);
    b = decompresser_vecteur(n, 0, rate, b_comp, taille_b_comp);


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


    // Compression (globale) de x dans x_comp
    compresser_vecteur(n, 0, rate, x, &x_comp, &taille_x_comp);


    // Retour
    *ptr_x_comp = x_comp;
    *ptr_taille_x_comp = taille_x_comp;


    // Libérations de la mémoire
    free(A);
    free(b);
    free(x);
    free(L);
    free(L_T);
    free(y);


}
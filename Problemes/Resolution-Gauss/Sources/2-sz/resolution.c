# include <stdlib.h>
# include <string.h>
# include <math.h>
# include <stdio.h>

# include "../../../../Compression-sz/Librairies/1.hpp"

# define IDX(i, j, pas) ((i) * (pas) + (j))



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



// Résolution de Ax = b avec la méthode de Gauss
float *resoudre_gauss(unsigned char *A_comp, float *b, int n, double tolerance, size_t taille_A_comp){

    
    // Déclaration des variables
    float *A;
    float *b_copie;
    float *x;


    // Copies et permutations pour éviter de modifier b
    b_copie = (float *)malloc(n * sizeof(float));
    memcpy(b_copie, b, n * sizeof(float));


    // Décompression (globale) de A_comp dans A
    A = decompresser_matrice(n, 0, tolerance, A_comp, taille_A_comp);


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


    // Copie et libérations de la mémoire
    memcpy(b, b_copie, n * sizeof(float));
    free(A);
    free(b_copie);


    // Retour
    return x;


}
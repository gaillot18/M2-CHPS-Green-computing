# include <stdlib.h>
# include <string.h>
# include <math.h>

# include "../../../../Compression-zfp/Librairies/1.hpp"

# include "zfp.h"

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
void resoudre_gauss(void *A_comp, void *b_comp, int n, double rate, int taille_A_comp, int taille_b_comp, void **ptr_x_comp, int *ptr_taille_x_comp){

    
    // Déclaration des variables
    float *A;
    float *b;
    float *x;
    void *x_comp;
    int taille_x_comp;


    // Décompression (globale) de A_comp dans A
    A = decompresser_matrice(n, 0, rate, A_comp, taille_A_comp);
    b = decompresser_vecteur(n, 0, rate, b_comp, taille_b_comp);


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


    // Compression (globale) de x dans x_comp
    compresser_vecteur(n, 0, rate, x, &x_comp, &taille_x_comp);


    // Retour
    *ptr_x_comp = x_comp;
    *ptr_taille_x_comp = taille_x_comp;


    // Libérations de la mémoire
    free(A);
    free(b);
    free(x);


}
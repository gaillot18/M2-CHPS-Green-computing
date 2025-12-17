# include <stdlib.h>
# include <string.h>
# include <math.h>

# include "../../../../Compression-sz/Librairies/1.hpp"

# define IDX(i, j, pas) ((i) * (pas) + (j))



// Calcul du produit de deux matrices carrés compressées dans un flux de bits
void calculer_produit_matrices(void *A_comp, void *B_comp, int n, double tolerance, size_t taille_A_comp, size_t taille_B_comp, unsigned char **ptr_C_comp, size_t *ptr_taille_C_comp){


    // Déclaration des variables
    unsigned char *C_comp;
    float *A;
    float *B;
    float *C;
    size_t taille_C_comp;


    C = (float *)malloc(n * n * sizeof(float));

    
    A = decompresser_matrice(n, 0, tolerance, A_comp, taille_A_comp);
    B = decompresser_matrice(n, 0, tolerance, B_comp, taille_B_comp);

    for (int i = 0 ; i < n ; i ++){
        for (int j = 0 ; j < n ; j ++){
            float accumulateur = 0.0;
            for (int k = 0 ; k < n ; k ++){
                accumulateur += A[IDX(i, k, n)] * B[IDX(k, j, n)];
            }
            C[IDX(i, j, n)] = accumulateur;
        }
    }

    compresser_matrice(n, 0, tolerance, C, &C_comp, &taille_C_comp);


    // Retour
    *ptr_C_comp = C_comp;
    *ptr_taille_C_comp = taille_C_comp;

    
    // Libérations de la mémoire
    free(A);
    free(B);
    free(C);

    
}
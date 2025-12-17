# include <stdlib.h>
# include <string.h>
# include <math.h>

# define IDX(i, j, pas) ((i) * (pas) + (j))
# define T_i 4
# define T_j 4
# define T_k 4



// Calcul du produit de deux matrices carrés (version naïve)
float *calculer_produit_matrices(float *A, float *B, int n){

    float *C;

    C = (float *)malloc(n * n * sizeof(float));

    for (int i = 0 ; i < n ; i ++){
        for (int j = 0 ; j < n ; j ++){
            float accumulateur = 0.0;
            for (int k = 0 ; k < n ; k ++){
                accumulateur += A[IDX(i, k, n)] * B[IDX(k, j, n)];
            }
            C[IDX(i, j, n)] = accumulateur;
        }
    }

    return C;

}
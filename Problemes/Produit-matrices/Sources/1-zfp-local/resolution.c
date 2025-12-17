# include <stdlib.h>
# include <string.h>
# include <math.h>

# include "../../../../Compression-zfp/Librairies/1.hpp"

# define IDX(i, j, pas) ((i) * (pas) + (j))



// Calcul du résultat partiel d'un bloc du résultat
static inline __attribute__((always_inline)) float *calculer_produit_matrices_bloc(float *A, float *B, int n){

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



// Calcul du produit de deux matrices carrés compressées
void *calculer_produit_matrices(void *A_comp, void *B_comp, int n, double rate){


    // Déclaration des variables
    int nb_blocs;
    int taille_C_comp;
    void *C_comp;


    nb_blocs = n / 4;
    taille_C_comp = (nb_blocs * nb_blocs * 16 * rate + 7) / 8;
    C_comp = malloc(taille_C_comp);

    for (int i_bloc = 0 ; i_bloc < nb_blocs ; i_bloc ++){
        for (int j_bloc = 0 ; j_bloc < nb_blocs ; j_bloc ++){

            float *C_bloc;
            // Initialisation du bloc résultat non compressé à zéro
            C_bloc = (float *)calloc(4 * 4, sizeof(float));

            for (int k_bloc = 0 ; k_bloc < nb_blocs ; k_bloc ++){

                // Décompression des blocs et calcule d'une somme partielle d'un bloc résultat
                float *A_bloc;
                float *B_bloc;
                float *C_bloc_accumulateur;
                A_bloc = decompresser_matrice_bloc(n, rate, A_comp, i_bloc, k_bloc);
                B_bloc = decompresser_matrice_bloc(n, rate, B_comp, k_bloc, j_bloc);
                C_bloc_accumulateur = calculer_produit_matrices_bloc(A_bloc, B_bloc, 4);
                free(A_bloc);
                free(B_bloc);

                // Ajout de la somme partielle à la somme globale
                for (int i = 0 ; i < 4 * 4 ; i ++){
                    C_bloc[i] += C_bloc_accumulateur[i];
                }

                free(C_bloc_accumulateur);
            }

            // Compression du bloc résultat
            compresser_matrice_bloc(n, rate, C_bloc, i_bloc, j_bloc, C_comp);
            free(C_bloc);
        }
    }

    return C_comp;

}
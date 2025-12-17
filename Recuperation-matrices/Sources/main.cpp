# include <iostream>
# include <iomanip>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>

# include "../../Fonctions-communes/Librairies/1.hpp"



int main(int argc, char **argv){


    // Déclaration des variables
    int probleme;
    const char *nom_fichier_entree_A;
    const char *nom_fichier_entree_B;
    float *A;
    float *B;
    float *b;
    float *x;
    const char *nom_fichier_sortie_A;
    const char *nom_fichier_sortie_B;
    const char *nom_fichier_sortie_b;
    int nb_lignes;
    int nb_colonnes;
    int n;
    

    // ...
    probleme = atoi(argv[1]);
    nb_lignes = atoi(argv[2]);
    nb_colonnes = atoi(argv[3]);
    n = atoi(argv[4]);

    if (probleme == 1){ // Produit de matrices
        nom_fichier_entree_A = argv[5];
        A = lire_donnee(nom_fichier_entree_A, nb_lignes, nb_colonnes, n);
        nom_fichier_sortie_A = argv[7];
        ecrire_matrice(nom_fichier_sortie_A, A, n);

        nom_fichier_entree_B = argv[6];
        B = lire_donnee(nom_fichier_entree_B, nb_lignes, nb_colonnes, n);
        nom_fichier_sortie_B = argv[8];
        ecrire_matrice(nom_fichier_sortie_B, B, n);

        free(A);
        free(B);
    }

    else if (probleme == 2){ // Résolution avec la méthode de Gauss
        nom_fichier_entree_A = argv[5];
        A = lire_donnee(nom_fichier_entree_A, nb_lignes, nb_colonnes, n);
        construire_matrice_diagonale_strictement_dominante(n, 0.1, A);
        nom_fichier_sortie_A = argv[6];
        ecrire_matrice(nom_fichier_sortie_A, A, n);

        x = (float *)malloc(n * sizeof(float));
        for (int i = 0 ; i < n ; i ++){
            x[i] = 1.0;
        }
        b = calculer_produit_matrice_vecteur(A, x, n);
        nom_fichier_sortie_b = argv[7];
        ecrire_vecteur(nom_fichier_sortie_b, b, n);

        free(A);
        free(x);
        free(b);
    }

    else if (probleme == 3){ // Résolution avec la méthode de la factorisation de Cholesky
        nom_fichier_entree_A = argv[5];
        A = lire_donnee(nom_fichier_entree_A, nb_lignes, nb_colonnes, n);
        construire_matrice_symetrique(n, A);
        construire_matrice_diagonale_strictement_dominante(n, 0.1, A);
        nom_fichier_sortie_A = argv[6];
        ecrire_matrice(nom_fichier_sortie_A, A, n);

        x = (float *)malloc(n * sizeof(float));
        for (int i = 0 ; i < n ; i ++){
            x[i] = 1.0;
        }
        b = calculer_produit_matrice_vecteur(A, x, n);
        nom_fichier_sortie_b = argv[7];
        ecrire_vecteur(nom_fichier_sortie_b, b, n);
        
        free(A);
        free(x);
        free(b);
    }


    return 0;

}
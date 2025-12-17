# include <iostream>
# include <iomanip>
# include <stdlib.h>

# include "../../Fonctions-communes/Librairies/1.hpp"
# include "../Librairies/1.hpp"

# define TEST 0


int main(int argc, char **argv){


    // Déclaration des variables
    const char *nom_fichier_entree_A;
    const char *nom_fichier_entree_b;
    int n;
    int mode;
    double parametre_mode;
    float *A;
    float *b;
    float *x;
    void *A_comp;
    void *b_comp;
    int taille_A_comp;
    int taille_b_comp;
    const char *nom_fichier_sortie_A_comp;
    const char *nom_fichier_sortie_b_comp;

    // Test unitaire
    # if (TEST == 1)
    n = 16;
    mode = 0;
    parametre_mode = 4;
    test_unitaire(n, mode, parametre_mode, "Resultats/test-unitaire-A_comp.bin", "Resultats/test-unitaire-b_comp.bin");

    
    //
    # else
    if (argc == 6){ // Compression que de A
        nom_fichier_entree_A = argv[1];
        n = atoi(argv[2]);
        mode = atoi(argv[3]);
        parametre_mode = atof(argv[4]);
        A = lire_matrice(nom_fichier_entree_A, n);
        compresser_matrice(n, mode, parametre_mode, A, &A_comp, &taille_A_comp);
        nom_fichier_sortie_A_comp = argv[5];
        ecrire_tableau_compresse(nom_fichier_sortie_A_comp, A_comp, taille_A_comp);
        free(A);
        free(A_comp);
    }

    else if (argc == 8){ // Compression de A et b
        nom_fichier_entree_A = argv[1];
        nom_fichier_entree_b = argv[2];
        n = atoi(argv[3]);
        mode = atoi(argv[4]);
        parametre_mode = atof(argv[5]);
        A = lire_matrice(nom_fichier_entree_A, n);
        b = lire_vecteur(nom_fichier_entree_b, n);
        compresser_matrice(n, mode, parametre_mode, A, &A_comp, &taille_A_comp);
        compresser_vecteur(n, mode, parametre_mode, b, &b_comp, &taille_b_comp);
        nom_fichier_sortie_A_comp = argv[6];
        ecrire_tableau_compresse(nom_fichier_sortie_A_comp, A_comp, taille_A_comp);
        nom_fichier_sortie_b_comp = argv[7];
        ecrire_tableau_compresse(nom_fichier_sortie_b_comp, b_comp, taille_b_comp);
        free(A);
        free(b);
        free(A_comp);
        free(b_comp);
    }
    # endif


}
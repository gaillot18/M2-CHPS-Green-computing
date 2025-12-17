# include <iostream>
# include <iomanip>
# include <stdlib.h>

# include "../../Fonctions-communes/Librairies/1.hpp"
# include "../Librairies/1.hpp"

# define TEST 0


int main(int argc, char **argv){


    // Déclaration des variables
    const char *nom_fichier_entree_A;
    int n;
    int mode;
    double parametre_mode;
    float *A;
    float *x;
    unsigned char *A_comp;
    size_t taille_A_comp;
    const char *nom_fichier_sortie_A_comp;

    // Test unitaire
    # if (TEST == 1)
    n = 8;
    mode = 0;
    parametre_mode = 1;
    test_unitaire(n, mode, parametre_mode, "Resultats/test-unitaire-A_comp.bin");

    
    //
    # else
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
    # endif

}
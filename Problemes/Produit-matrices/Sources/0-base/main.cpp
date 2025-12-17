# include <iostream>
# include <iomanip>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>

# include "../../../../Fonctions-communes/Librairies/1.hpp"
# include "../../Librairies/0-base.hpp"

# ifndef TEST
# define TEST 0
# endif

# ifndef MESURE_ENERGIE
# define MESURE_ENERGIE 0
# endif



int main(int argc, char **argv){


    // Démarrage
    std::cout << "——————————————————————————————————————————————————" << std::endl;
    std::cout << "0-base" << std::endl;
    # if (TEST == 1)
    test_unitaire();
    # endif


    // Déclaration des variables
    const char *nom_fichier_entree_A;
    const char *nom_fichier_entree_B;
    int n;
    float *A;
    float *B;
    float *C;
    struct timeval temps_debut;
    struct timeval temps_fin;
    double temps_execution;
    int taille_totale;
    const char *nom_fichier_sortie_C;
    double resultats[3];
    const char *nom_fichier_resultats;
    const char *entete;
    

    // Allocation et initialisation des données
    gettimeofday(&temps_debut, NULL);
    nom_fichier_entree_A = argv[1];
    nom_fichier_entree_B = argv[2];
    n = atoi(argv[3]);
    A = lire_matrice(nom_fichier_entree_A, n);
    B = lire_matrice(nom_fichier_entree_B, n);


    // Appel de la fonction de résolution
    C = calculer_produit_matrices(A, B, n);


    // Écriture des résultats du calcul dans un fichier
    nom_fichier_sortie_C = argv[4];
    ecrire_matrice(nom_fichier_sortie_C, C, n);
    # if (MESURE_ENERGIE == 1)
    free(A);
    free(B);
    free(C);
    return 0;
    # endif


    // Calcul et affichage des résultats de performances dans le terminal
    gettimeofday(&temps_fin, NULL);
    temps_execution = (temps_fin.tv_sec - temps_debut.tv_sec) + (temps_fin.tv_usec - temps_debut.tv_usec) / (double)1000000;
    taille_totale = 3 * n * n * sizeof(float);
    
    std::cout << std::fixed << std::setprecision(0) << "n = " << n << std::endl;
    std::cout << std::fixed << std::setprecision(0) << "taille_totale = " << taille_totale << std::endl;
    std::cout << std::fixed << std::setprecision(2) << "temps_execution = " << temps_execution << std::endl;


    // Écriture des résultats de performances dans un fichier
    resultats[0] = (double)n;
    resultats[1] = (double)taille_totale;
    resultats[2] = temps_execution;
    nom_fichier_resultats = argv[5];
    entete = "n,taille_totale,temps_execution";
    ecrire_resultats(resultats, entete, 3, nom_fichier_resultats);


    // Libérations de la mémoire
    free(A);
    free(B);
    free(C);
    

    return 0;

}

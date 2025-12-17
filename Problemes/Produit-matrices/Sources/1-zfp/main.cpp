# include <iostream>
# include <iomanip>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <stdint.h>

# include "../../../../Fonctions-communes/Librairies/1.hpp"
# include "../../../../Compression-zfp/Librairies/1.hpp"
# include "../../Librairies/1-zfp.hpp"

# ifndef MESURE_ENERGIE
# define MESURE_ENERGIE 0
# endif



int main(int argc, char **argv){


    // Démarrage
    std::cout << "——————————————————————————————————————————————————" << std::endl;
    std::cout << "1-zfp" << std::endl;


    // Déclaration des variables
    const char *nom_fichier_entree_C_exact;
    const char *nom_fichier_entree_A_comp;
    const char *nom_fichier_entree_B_comp;
    const char *nom_fichier_sortie_C_comp;
    int n;
    int rate;
    float *C_exact;
    void *A_comp;
    void *B_comp;
    void *C_comp;
    int taille_A_comp;
    int taille_B_comp;
    int taille_C_comp;
    float *C_decomp;
    struct timeval temps_debut;
    struct timeval temps_fin;
    double temps_execution;
    int taille_totale;
    int taille_compressee;
    double erreur_L2_relative;
    double erreur_infty;
    double resultats[7];
    const char *nom_fichier_resultats;
    const char *entete;
    

    // Allocation et initialisation des données
    gettimeofday(&temps_debut, NULL);
    nom_fichier_entree_C_exact = argv[1];
    n = atoi(argv[4]);
    taille_compressee = 0;

    nom_fichier_entree_A_comp = argv[2];
    lire_tableau_compresse(nom_fichier_entree_A_comp, &A_comp, &taille_A_comp);
    taille_compressee += taille_A_comp;

    nom_fichier_entree_B_comp = argv[3];
    lire_tableau_compresse(nom_fichier_entree_B_comp, &B_comp, &taille_B_comp);
    taille_compressee += taille_B_comp;
    
    rate = atof(argv[5]);


    // Appel de la fonction de résolution
    calculer_produit_matrices(A_comp, B_comp, n, rate, taille_A_comp, taille_B_comp, &C_comp, &taille_C_comp);


    // Écriture des résultats du calcul dans un fichier
    nom_fichier_sortie_C_comp = argv[6];
    ecrire_tableau_compresse(nom_fichier_sortie_C_comp, C_comp, taille_C_comp);
    # if (MESURE_ENERGIE == 1)
    free(A_comp);
    free(B_comp);
    free(C_comp);
    return 0;
    # endif


    // Calcul et affichage des résultats de performances dans le terminal
    gettimeofday(&temps_fin, NULL);
    nom_fichier_entree_C_exact = argv[1];
    C_exact = lire_matrice(nom_fichier_entree_C_exact, n);
    temps_execution = (temps_fin.tv_sec - temps_debut.tv_sec) + (temps_fin.tv_usec - temps_debut.tv_usec) / (double)1000000;
    taille_totale = 3 * n * n * sizeof(float);
    C_decomp = decompresser_matrice(n, 0, rate, C_comp, taille_C_comp);
    taille_compressee += taille_C_comp;
    erreur_L2_relative = calculer_norme_L2_diff(C_exact, C_decomp, n * n) / calculer_norme_L2(C_exact, n * n);
    erreur_infty = calculer_norme_infty_diff(C_exact, C_decomp, n * n);
    
    std::cout << std::fixed << std::setprecision(0) << "n = " << n << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "rate = " << rate << std::endl;
    std::cout << std::fixed << std::setprecision(0) << "taille_totale = " << taille_totale << std::endl;
    std::cout << std::fixed << std::setprecision(0) << "taille_compressee = " << taille_compressee << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "erreur_L2_relative = " << erreur_L2_relative << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "erreur_infty = " << erreur_infty << std::endl;
    std::cout << std::fixed << std::setprecision(2) << "temps_execution = " << temps_execution << std::endl;


    // Écriture des résultats de performances dans un fichier
    resultats[0] = (double)n;
    resultats[1] = (double)rate;
    resultats[2] = (double)taille_totale;
    resultats[3] = (double)taille_compressee;
    resultats[4] = erreur_L2_relative;
    resultats[5] = erreur_infty;
    resultats[6] = temps_execution;
    nom_fichier_resultats = argv[7];
    entete = "n,rate,taille_totale,taille_compressee,erreur_L2_relative,erreur_infty,temps_execution";
    ecrire_resultats(resultats, entete, 7, nom_fichier_resultats);


    // Libérations de la mémoire
    free(A_comp);
    free(B_comp);
    free(C_comp);
    free(C_decomp);
    free(C_exact);
    

    return 0;

}

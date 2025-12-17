# include <iostream>
# include <iomanip>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>

# include "../../../../Fonctions-communes/Librairies/1.hpp"
# include "../../../../Compression-sz/Librairies/1.hpp"
# include "../../Librairies/2-sz.hpp"

# ifndef MESURE_ENERGIE
# define MESURE_ENERGIE 0
# endif



int main(int argc, char **argv){


    // Démarrage
    # if (MESURE_ENERGIE == 0)
    std::cout << "——————————————————————————————————————————————————" << std::endl;
    std::cout << "2-sz" << std::endl;
    # endif


    // Déclaration des variables
    const char *nom_fichier_entree_A_comp;
    const char *nom_fichier_entree_b;
    const char *nom_fichier_sortie_x;
    int n;
    double tolerance;
    unsigned char *A_comp;
    float *b;
    float *x;
    size_t taille_A_comp;
    size_t taille_b;
    size_t taille_x;
    float *x_exact;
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
    n = atoi(argv[3]);
    taille_compressee = 0.0;
    nom_fichier_entree_A_comp = argv[1];
    lire_tableau_compresse(nom_fichier_entree_A_comp, &A_comp, &taille_A_comp);
    taille_compressee += taille_A_comp;
    nom_fichier_entree_b = argv[2];
    b = lire_vecteur(nom_fichier_entree_b, n);
    taille_b = n * sizeof(float);
    taille_compressee += taille_b;
    tolerance = atof(argv[4]);

    
    // Appel de la fonction de résolution
    x = resoudre_gauss(A_comp, b, n, tolerance, taille_A_comp);


    // Écriture des résultats du calcul dans un fichier
    nom_fichier_sortie_x = argv[5];
    ecrire_vecteur(nom_fichier_sortie_x, x, n);
    # if (MESURE_ENERGIE == 1)
    free(A_comp);
    free(b);
    free(x);
    return 0;
    # endif


    // Calcul et affichage des résultats de performances dans le terminal
    gettimeofday(&temps_fin, NULL);
    temps_execution = (temps_fin.tv_sec - temps_debut.tv_sec) + (temps_fin.tv_usec - temps_debut.tv_usec) / (double)1000000;
    taille_totale = n * n * sizeof(float) + 2 * n * sizeof(float);
    taille_x = n * sizeof(float);
    taille_compressee += taille_x;
    x_exact = (float *)malloc(n * sizeof(float));
    for (int i = 0 ; i < n ; i ++){
        x_exact[i] = 1.0;
    }
    erreur_L2_relative = calculer_norme_L2_diff(x_exact, x, n) / calculer_norme_L2(x_exact, n);
    erreur_infty = calculer_norme_infty_diff(x_exact, x, n);

    std::cout << std::fixed << std::setprecision(0) << "n = " << n << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "tolerance = " << tolerance << std::endl;
    std::cout << std::fixed << std::setprecision(0) << "taille_totale = " << taille_totale << std::endl;
    std::cout << std::fixed << std::setprecision(0) << "taille_compressee = " << taille_compressee << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "erreur_L2_relative = " << erreur_L2_relative << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "erreur_infty = " << erreur_infty << std::endl;
    std::cout << std::fixed << std::setprecision(2) << "temps_execution = " << temps_execution << std::endl;


    // Écriture des résultats de performances dans un fichier
    resultats[0] = (double)n;
    resultats[1] = tolerance;
    resultats[2] = (double)taille_totale;
    resultats[3] = (double)taille_compressee;
    resultats[4] = erreur_L2_relative;
    resultats[5] = erreur_infty;
    resultats[6] = temps_execution;
    nom_fichier_resultats = argv[6];
    entete = "n,tolerance,taille_totale,taille_compressee,erreur_L2_relative,erreur_infty,temps_execution";
    ecrire_resultats(resultats, entete, 7, nom_fichier_resultats);


    // Libérations de la mémoire
    free(A_comp);
    free(b);
    free(x_exact);
    

    return 0;

}

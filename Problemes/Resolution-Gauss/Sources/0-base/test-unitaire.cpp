# include <iostream>
# include <iomanip>
# include <stdlib.h>
# include <string.h>

# include "../../../../Fonctions-communes/Librairies/1.hpp"
# include "../../Librairies/0-base.hpp"



void test_unitaire(){

    
    // Démarrage
    std::cout << "——————————————————————————————" << std::endl;
    std::cout << "Test unitaire : Resolution-Gauss - 0-base" << std::endl;


    // Déclaration des variables
    int n;
    float *A;
    float *b;
    float *x_exact;
    float *x;
    float erreur_L2_relative;
    float erreur_infty;
    

    // Allocation et initialisation des données
    n = 3;
    A = (float *)malloc(n * n * sizeof(float));
    A[0] = 4.0; A[1] = 2.0; A[2] = -2.0;
    A[3] = 2.0; A[4] = 10.0; A[5] = 4.0;
    A[6] = -2.0; A[7] = 4.0; A[8] = 9.0;
    x_exact = (float *)malloc(n * sizeof(float));
    for (int i = 0 ; i < n ; i ++){
        x_exact[i] = 1.0;
    }
    b = calculer_produit_matrice_vecteur(A, x_exact, n);

    
    // Affichages des données
    std::cout << "A =" << std::endl;
    afficher_matrice(A, 0, n, 0, n, n);
    std::cout << "b =" << std::endl;
    afficher_vecteur(b, 0, n);


    // Appels des fonctions et affichage des résultats
    std::cout << "\nRésultats :" << std::endl;
    x = resoudre_gauss(A, b, n);
    std::cout << "\nRésolution du système avec la méthode du pivot de Gauss:" << std::endl;
    std::cout << "x =" << std::endl;
    afficher_vecteur(x, 0, n);
    erreur_L2_relative = calculer_norme_L2_diff(x_exact, x, n) / calculer_norme_L2(x_exact, n);
    erreur_infty = calculer_norme_infty_diff(x_exact, x, n);
    std::cout << std::fixed << std::setprecision(8) << "erreur_L2_relative = " << erreur_L2_relative << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "erreur_infty = " << erreur_infty << std::endl;
    std::cout << "——————————————————————————————" << std::endl;


    // Libérations de la mémoire
    free(A);
    free(b);
    free(x);
    

}
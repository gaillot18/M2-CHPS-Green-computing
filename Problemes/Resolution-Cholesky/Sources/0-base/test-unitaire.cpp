# include <iostream>
# include <stdlib.h>
# include <string.h>

# include "../../../../Fonctions-communes/Librairies/1.hpp"
# include "../../Librairies/0-base.hpp"



void test_unitaire(){

    
    // Démarrage
    std::cout << "——————————————————————————————" << std::endl;
    std::cout << "Test unitaire : Resolution-Cholesky - 0-base" << std::endl;


    // Déclaration des variables
    int n;
    float *A;
    float *b;
    float *x;
    

    // Allocation et initialisation des données
    n = 3;
    A = (float *)malloc(n * n * sizeof(float));
    A[0] = 4.0; A[1] = 2.0; A[2] = -2.0;
    A[3] = 2.0; A[4] = 10.0; A[5] = 4.0;
    A[6] = -2.0; A[7] = 4.0; A[8] = 9.0;
    b = initialiser_vecteur_un(n);

    
    // Affichages des données
    std::cout << "A =" << std::endl;
    afficher_matrice(A, 0, n, 0, n, n);
    std::cout << "b =" << std::endl;
    afficher_vecteur(b, 0, n);


    // Appels des fonctions et affichage des résultats
    std::cout << "\nRésultats :" << std::endl;
    x = resoudre_cholesky(A, b, n);
    std::cout << "\nRésolution du système avec la méthode de la factorisation de Cholesky :" << std::endl;
    afficher_vecteur(x, 0, n);
    std::cout << "——————————————————————————————" << std::endl;


    // Libérations de la mémoire
    free(A);
    free(b);
    free(x);
    

}
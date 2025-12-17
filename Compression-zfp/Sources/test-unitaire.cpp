# include <iostream>
# include <iomanip>
# include <stdlib.h>
# include <math.h>

# include "../../Fonctions-communes/Librairies/1.hpp"
# include "../Librairies/1.hpp"

# define IDX(i, j, pas) ((i) * (pas) + (j))



void test_unitaire(int n, int mode, double parametre_mode, const char *nom_fichier_A_comp, const char *nom_fichier_b_comp){

    
    // Démarrage
    std::cout << "——————————————————————————————————————————————————" << std::endl;
    std::cout << "Tests unitaires : Compression-zfp" << std::endl;


    // Déclaration des variables
    float *A;
    float *b;
    void *A_comp;
    void *b_comp;
    float *A_decomp;
    float *b_decomp;
    int taille_A;
    int taille_A_comp;
    int taille_b;
    int taille_b_comp;
    double facteur_compression;
    double erreur_L2_relative;
    double erreur_infty;


    // —————————————————————————————————————————————————— //


    // Test 1 : compression d'une matrice
    std::cout << "——————————————————————————————" << std::endl;
    std::cout << "Test 1 : Compression d'une matrice" << std::endl;

    A = (float *)malloc(n * n * sizeof(float));
    for (int i = 0 ; i < n * n ; i ++){
        A[i] = i; // Génération d'une matrice simple
    }

    taille_A = n * n * sizeof(float);
    compresser_matrice(n, mode, parametre_mode, A, &A_comp, &taille_A_comp);
    ecrire_tableau_compresse(nom_fichier_A_comp, A_comp, taille_A_comp);


    // —————————————————————————————————————————————————— //


    // Test 2 : décompression d'une matrice
    std::cout << "——————————————————————————————" << std::endl;
    std::cout << "Test 2 : Décompression d'une matrice" << std::endl;

    lire_tableau_compresse(nom_fichier_A_comp, &A_comp, &taille_A_comp);
    A_decomp = decompresser_matrice(n, mode, parametre_mode, A_comp, taille_A_comp);



    // —————————————————————————————————————————————————— //


    // Test 3 : calcul des erreurs après compression et décompression d'une matrice (sur les résultats des tests 1 et 2)
    std::cout << "——————————————————————————————" << std::endl;
    std::cout << "Test 3 : Calcul des erreurs pour un vecteur" << std::endl;
    facteur_compression = (double)taille_A / (double)taille_A_comp;
    erreur_L2_relative = calculer_norme_L2_diff(A, A_decomp, n * n) / calculer_norme_L2(A, n * n);
    erreur_infty = calculer_norme_infty_diff(A, A_decomp, n * n);

    std::cout << "mode = " << mode << std::endl;
    std::cout << std::fixed << std::setprecision(2) << "parametre_mode = " << parametre_mode << std::endl;
    std::cout << "A =" << std::endl;
    afficher_matrice(A, 0, n, 0, n, n);
    std::cout << "taille_initiale = " << taille_A << std::endl;

    std::cout << "\nRésultats :" << std::endl;
    std::cout << "taille_A_comp = " << taille_A_comp << std::endl;
    std::cout << "facteur_compression = " << facteur_compression << std::endl;
    std::cout << "A_decomp = " << std::endl;
    afficher_matrice(A_decomp, 0, n, 0, n, n);
    std::cout << std::fixed << std::setprecision(8) << "norme_L2_relative = " << erreur_L2_relative << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "norme_infty = " << erreur_infty << std::endl;

    free(A);
    free(A_comp);
    free(A_decomp);


    // —————————————————————————————————————————————————— //


    // Test 4 : compression d'un vecteur
    std::cout << "——————————————————————————————" << std::endl;
    std::cout << "Test 4 : Compression d'un vecteur" << std::endl;

    // Génération d'un vecteur simple
    b = (float *)malloc(n * sizeof(float));
    for (int i = 0 ; i < n ; i ++){
        b[i] = i;
    }

    taille_b = n * sizeof(float);
    compresser_vecteur(n, mode, parametre_mode, b, &b_comp, &taille_b_comp);
    ecrire_tableau_compresse(nom_fichier_b_comp, b_comp, taille_b_comp);


    // —————————————————————————————————————————————————— //


    // Test 5 : décompression d'un vecteur
    std::cout << "——————————————————————————————" << std::endl;
    std::cout << "Test 5 : Décompression d'un vecteur" << std::endl;

    lire_tableau_compresse(nom_fichier_b_comp, &b_comp, &taille_b_comp);
    b_decomp = decompresser_vecteur(n, mode, parametre_mode, b_comp, taille_b_comp);


    // —————————————————————————————————————————————————— //


    // Test 6 : calcul des erreurs après compression et décompression d'un vecteur (sur les résultats des tests 4 et 5)
    std::cout << "——————————————————————————————" << std::endl;
    std::cout << "Test 6 : Calcul des erreurs pour une matrice" << std::endl;
    facteur_compression = (double)taille_b / (double)taille_b_comp;
    erreur_L2_relative = calculer_norme_L2_diff(b, b_decomp, n) / calculer_norme_L2(b, n);
    erreur_infty = calculer_norme_infty_diff(b, b_decomp, n);

    std::cout << "mode = " << mode << std::endl;
    std::cout << std::fixed << std::setprecision(2) <<"parametre_mode = " << parametre_mode << std::endl;
    std::cout << "b =" << std::endl;
    afficher_vecteur(b, 0, n);
    std::cout << "taille_b = " << taille_b << std::endl;

    std::cout << "\nRésultats :" << std::endl;
    std::cout << "taille_b_comp = " << taille_b_comp << std::endl;
    std::cout << "facteur_compression = " << facteur_compression << std::endl;
    std::cout << "b_decomp = " << std::endl;
    afficher_vecteur(b_decomp, 0, n);
    std::cout << std::fixed << std::setprecision(8) << "norme_L2_relative = " << erreur_L2_relative << std::endl;
    std::cout << std::fixed << std::setprecision(8) << "norme_infty = " << erreur_infty << std::endl;

    free(b);
    free(b_comp);
    free(b_decomp);


    std::cout << "——————————————————————————————————————————————————" << std::endl;


}
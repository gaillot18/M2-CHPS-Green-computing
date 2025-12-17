# include <iostream>
# include <iomanip>
# include <stdlib.h>



// Afficher une matrice (ou une partie d'une matrice)
void afficher_matrice(float *u, int nx_min, int nx_max, int ny_min, int ny_max, int pas){

    for (int i = nx_min ; i < nx_max ; i ++){
        for (int j = ny_min ; j < ny_max ; j ++){
            std::cout << std::fixed << std::setprecision(8) << u[i * pas + j] << " ";
        }
        std::cout << std::endl;
    }

}



// Afficher un vecteur (ou une partie d'un vecteur)
void afficher_vecteur(float *u, int n_min, int n_max){

    for (int i = n_min ; i < n_max ; i ++){
        std::cout << std::fixed << std::setprecision(3) << u[i] << " ";
    }
    std::cout << std::endl;

}
# include <stdlib.h>
# include <math.h>
# include <time.h>

# define IDX(i, j, n) ((i) * (n) + (j))



// Allouer et initaliser une vecteur de flottants remplis de 1.0
float *initialiser_vecteur_un(int n){

    float *u = (float *)malloc(n * sizeof(float));
    for (int i = 0 ; i < n ; i ++){
        u[i] = 1.0;
    }

    return u;
    
}



// Allouer et initaliser une matrice aléatoire de flottants entre 0.0 et 1.0
float *initialiser_matrice_aleatoire(int n){

    srand(time(NULL));
    float *u = (float *)malloc(n * n * sizeof(int));
    for (int i = 0 ; i < n * n ; i ++){
        u[i] = (float)rand() / (float)RAND_MAX;
    }

    return u;

}



// Calculer le produit d'une matrice et un vecteur
float *calculer_produit_matrice_vecteur(float *A, float *x, int n){

    float *b;
    
    b = (float *)malloc(n * sizeof(float));

    for (int i = 0 ; i < n ; i ++){
        float accumulateur = 0.0;
        for (int j = 0 ; j < n ; j ++){
            accumulateur += A[IDX(i, j, n)] * x[j];
        }
        b[i] = accumulateur;
    }

    return b;

}



// Rendre une matrice à diagonale strictement dominante
void construire_matrice_diagonale_strictement_dominante(int n, int epsilon, float *A){

    for (int i = 0 ; i < n ; i ++){
        float somme_hors_diagonale;
        float diagonale;
        somme_hors_diagonale = 0.0;
        diagonale = A[IDX(i, i, n)];
        for (int j = 0 ; j < n ; j ++){
            if (i != j){
                somme_hors_diagonale += A[IDX(i, j, n)];
            }
        }
        if (somme_hors_diagonale >= diagonale){
            diagonale += (somme_hors_diagonale - diagonale) + epsilon; // epsilon > 0 pour avoir la stricte dominance
            A[IDX(i, i, n)] = diagonale;
        }
    }

}



// Rendre une matrice symétrique
void construire_matrice_symetrique(int n, float *A){

    for (int i = 0 ; i < n ; i ++){
        for (int j = 0 ; j < i ; j ++){
            A[IDX(i, j, n)] = A[IDX(j, i, n)];
        }
    }

}



// Construire une matrice de coefficients aléatoires avec une graine choisie
float *construire_vecteur_aleatoire(int n, float val_min, float val_max, unsigned int graine){

    float *u;

    if (graine == 0){
        graine = (unsigned int)time(NULL);
    }
    srand(graine);

    u = (float *)malloc(n * sizeof(float));
    for (int i = 0 ; i < n ; i ++){
        u[i] = val_min + ((float)rand() / RAND_MAX) * (val_max - val_min);
    }

    return u;

}



// Norme L2 de la différence de deux vecteurs
double calculer_norme_L2_diff(float *u, float *v, int n){

    double res = 0;

    for (int i = 0 ; i < n ; i ++){
        double diff = u[i] - v[i];
        res += diff * diff;
    }
    
    res = sqrt(res);

    return res;

}



// Norme infinie de la différence de deux vecteurs
double calculer_norme_infty_diff(float *u, float *v, int n){

    double res = 0;

    for (int i = 0 ; i < n ; i ++){
        double diff = fabs(u[i] - v[i]);
        if (diff > res){
            res = diff;
        }
    }

    return res;

}



// Norme L2 d'un vecteur
double calculer_norme_L2(float *u, int n){

    double res = 0;

    for (int i = 0 ; i < n ; i ++){
        res += u[i] * u[i];
    }
    
    res = sqrt(res);

    return res;

}



// Norme infinie d'un vecteur
double calculer_norme_infty(float *u, int n){

    double res = 0;

    for (int i = 0 ; i < n ; i ++){
        if (u[i] > res){
            res = u[i];
        }
    }

    return res;

}
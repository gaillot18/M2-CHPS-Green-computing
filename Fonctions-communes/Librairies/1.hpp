# ifdef __cplusplus
extern "C"{
# endif



// ../Sources/calcul-matriciel.c
float *initialiser_vecteur_un(int n);
float *initialiser_matrice_aleatoire(int n);
void construire_matrice_diagonale_strictement_dominante(int n, int epsilon, float *A);
void construire_matrice_symetrique(int n, float *A);
float *construire_vecteur_aleatoire(int n, float val_min, float val_max, unsigned int graine);
float *calculer_produit_matrice_vecteur(float *A, float *x, int n);
double calculer_norme_L2_diff(float *u, float *v, int n);
double calculer_norme_infty_diff(float *u, float *v, int n);
double calculer_norme_L2(float *u, int n);
double calculer_norme_infty(float *u, int n);



// ../Sources/entree-sortie.c
float *lire_donnee(const char *nom_fichier, int nb_lignes, int nb_colonnes, int n);
float *lire_matrice(const char *nom_fichier, int n);
float *lire_vecteur(const char *nom_fichier, int n);
void ecrire_vecteur(const char *nom_fichier, float *u, int n);
void ecrire_resultats(double *resultats, const char *entete, int n, const char *nom_fichier);
void ecrire_matrice(const char *nom_fichier, float *u, int n);
int lire_taille(const char *nom_fichier);
void ecrire_taille(const char *nom_fichier, int taille);



# ifdef __cplusplus
}
# endif
# ifdef __cplusplus



// ../Sources/affichage.cpp
void afficher_matrice(float *u, int nx_min, int nx_max, int ny_min, int ny_max, int pas);
void afficher_vecteur(float *u, int n_min, int n_max);



# endif
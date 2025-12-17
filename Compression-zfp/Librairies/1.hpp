# ifdef __cplusplus
extern "C"{
# endif



// ../Sources/compression.c
void ecrire_tableau_compresse(const char *nom_fichier, void *t_comp, int taille_t_comp);
void compresser_matrice(int n, int mode, double parametre_mode, float *A, void **ptr_A_comp, int *ptr_taille_A_comp);
void compresser_vecteur(int n, int mode, double parametre_mode, float *b, void **ptr_b_comp, int *ptr_taille_b_comp);
void compresser_matrice_bloc(int n, double rate, float *A_bloc, int i_bloc, int j_bloc, void *A_bloc_comp);


// ../Sources/decompression.c
void lire_tableau_compresse(const char *nom_fichier, void **ptr_t_comp, int *ptr_taille_t_comp);
float *decompresser_matrice(int n, int mode, double parametre_mode, void *A_comp, int taille_A_comp);
float *decompresser_vecteur(int n, int mode, double parametre_mode, void *b_comp, int taille);
float *decompresser_matrice_bloc(int n, double rate, void *A_bloc_comp, int i_bloc, int j_bloc);



# ifdef __cplusplus
}
# endif
# ifdef __cplusplus


// ../Sources/test-unitaire.cpp
void test_unitaire(int n, int mode, double parametre_mode, const char *nom_fichier_A_comp, const char *nom_fichier_b_comp);



# endif
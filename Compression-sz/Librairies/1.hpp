# ifdef __cplusplus
extern "C"{
# endif



// ../Sources/compression.c
void ecrire_tableau_compresse(const char *nom_fichier, unsigned char *t_comp, size_t taille_t_comp);
void compresser_matrice(int n, int mode, double parametre_mode, float *A, unsigned char **ptr_A_comp, size_t *ptr_taille_A_comp);


// ../Sources/decompression.c
void lire_tableau_compresse(const char *nom_fichier, unsigned char **ptr_t_comp, size_t *ptr_taille_t_comp);
float *decompresser_matrice(int n, int mode, double parametre_mode, unsigned char *A_comp, size_t taille_A_comp);



# ifdef __cplusplus
}
# endif
# ifdef __cplusplus


// ../Sources/test-unitaire.cpp
void test_unitaire(int n, int mode, double parametre_mode, const char *nom_fichier_A_comp, const char *nom_fichier_b_comp);



# endif
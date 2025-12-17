# include <stdio.h>
# include <stdlib.h>
# include <stdint.h>

# include <sz.h>



// Lire un tableau compressé depuis un fichier
void lire_tableau_compresse(const char *nom_fichier, unsigned char **ptr_t_comp, size_t *ptr_taille_t_comp){

    FILE *descripteur;
    size_t taille_t_comp;
    unsigned char *t_comp;

    descripteur = fopen(nom_fichier, "rb");
    fseek(descripteur, 0, SEEK_END);
    taille_t_comp = ftell(descripteur);
    fseek(descripteur, 0, SEEK_SET);
    t_comp = (unsigned char *)malloc(taille_t_comp);
    fread(t_comp, 1, taille_t_comp, descripteur);
    fclose(descripteur);

    *ptr_taille_t_comp = taille_t_comp;
    *ptr_t_comp = t_comp;

}



// Decompresser une matrice
float *decompresser_matrice(int n, int mode, double parametre_mode, unsigned char *A_comp, size_t taille_A_comp){

    float *A_decomp;

    A_decomp = (float *)SZ_decompress(SZ_FLOAT, A_comp, taille_A_comp, 0, 0, 0, n, n);

    return A_decomp;
    
}
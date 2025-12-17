# include <stdio.h>
# include <stdlib.h>
# include <stdint.h>

# include <sz.h>



// Ecrire un tableau compressé dans un fichier
void ecrire_tableau_compresse(const char *nom_fichier, unsigned char *t_comp, size_t taille_t_comp){

    FILE *descripteur;

    descripteur = fopen(nom_fichier, "wb");
    fwrite(t_comp, 1, taille_t_comp, descripteur);
    fclose(descripteur);

}



// Compresser une matrice
void compresser_matrice(int n, int mode, double parametre_mode, float *A, unsigned char **ptr_A_comp, size_t *ptr_taille_A_comp){

    unsigned char *A_comp;
    SZ_Init(NULL);

    if (mode == 0){
        mode = ABS;
    }
    else if (mode == 1){
        mode = REL;
    }

    A_comp = SZ_compress_args(SZ_FLOAT, A, ptr_taille_A_comp, mode, parametre_mode, 0.0, 0.0, 0, 0, 0, n, n);

    *ptr_A_comp = A_comp;
    SZ_Finalize();

}
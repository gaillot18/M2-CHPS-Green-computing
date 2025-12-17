# include <stdio.h>
# include <stdlib.h>
# include <stdint.h>

# include "zfp.h"



// Ecrire un tableau compressé dans un fichier
void ecrire_tableau_compresse(const char *nom_fichier, void *t_comp, int taille_t_comp){

    FILE *descripteur;

    descripteur = fopen(nom_fichier, "wb");
    fwrite(t_comp, 1, taille_t_comp, descripteur);
    fclose(descripteur);

}



// Compresser une matrice
void compresser_matrice(int n, int mode, double parametre_mode, float *A, void **ptr_A_comp, int *ptr_taille_A_comp){


    // Déclaration des variables
    zfp_type type;
    zfp_field *field_A;
    zfp_stream *zfp;
    int taille_A_comp;
    void *A_comp;
    bitstream *stream;


    // Description des tableaux A et v à zfp
    type = zfp_type_float;
    field_A = zfp_field_2d(&(A[0]), type, n, n);


    // Création de l'objet zfp qui contient les informations de compression
    zfp = zfp_stream_open(NULL);


    // Définition du mode de compression
    if (mode == 0){
        zfp_stream_set_rate(zfp, parametre_mode, type, 2, 0);
    }
    else if (mode == 1){
        zfp_stream_set_precision(zfp, parametre_mode);
    }
    else if (mode == 2){
        zfp_stream_set_accuracy(zfp, parametre_mode);
    }


    // Allocation de l'espace pour stocker le tableau compressé A_comp
    taille_A_comp = zfp_stream_maximum_size(zfp, field_A);
    A_comp = malloc(taille_A_comp);


    // Association du flux de bits
    stream = stream_open(A_comp, taille_A_comp);
    zfp_stream_set_bit_stream(zfp, stream);


    // Compression de A dans A_comp
    taille_A_comp = zfp_compress(zfp, field_A);
    *ptr_A_comp = A_comp;
    *ptr_taille_A_comp = taille_A_comp;


    // Libération de la mémoire
    zfp_field_free(field_A);
    zfp_stream_close(zfp);
    stream_close(stream);


}



// Compresser un vecteur
void compresser_vecteur(int n, int mode, double parametre_mode, float *b, void **ptr_b_comp, int *ptr_taille_b_comp){


    // Déclaration des variables
    zfp_type type;
    zfp_field *field_b;
    zfp_stream *zfp;
    int taille_b_comp;
    void *b_comp;
    bitstream *stream;


    // Description des tableaux b et v à zfp
    type = zfp_type_float;
    field_b = zfp_field_1d(&(b[0]), type, n);


    // Création de l'objet zfp qui contient les informations de compression
    zfp = zfp_stream_open(NULL);


    // Définition du mode de compression
    if (mode == 0){
        zfp_stream_set_rate(zfp, (int)parametre_mode, type, 1, 0);
    }
    else if (mode == 1){
        zfp_stream_set_precision(zfp, parametre_mode);
    }
    else if (mode == 2){
        zfp_stream_set_accuracy(zfp, parametre_mode);
    }


    // Allocation de l'espace pour stocker le tableau compressé b_comp
    taille_b_comp = zfp_stream_maximum_size(zfp, field_b);
    b_comp = malloc(taille_b_comp);


    // Association du flux de bits
    stream = stream_open(b_comp, taille_b_comp);
    zfp_stream_set_bit_stream(zfp, stream);


    // Compression de b dans b_comp
    taille_b_comp = zfp_compress(zfp, field_b);
    *ptr_b_comp = b_comp;
    *ptr_taille_b_comp = taille_b_comp;


    // Libération de la mémoire
    zfp_field_free(field_b);
    zfp_stream_close(zfp);
    stream_close(stream);


}



// Compresser un bloc d'une matrice
void compresser_matrice_bloc(int n, double rate, float *A_bloc, int i_bloc, int j_bloc, void *A_bloc_comp){


    // Déclaration des variables
    zfp_type type;
    zfp_field *field;
    zfp_stream *zfp;
    int nb_blocs;
    int nb_bits_par_bloc;
    int offset;
    bitstream *stream;


    // Description du bloc à compresser
    type = zfp_type_float;
    field = zfp_field_2d(A_bloc, type, 4, 4);


    // Création du flux ZFP et configuration du taux constant
    zfp = zfp_stream_open(NULL);
    zfp_stream_set_rate(zfp, rate, type, 2, 0);


    // Calcul du nombre de blocs par dimension et de la taille d’un bloc en bits
    nb_blocs = n / 4;
    nb_bits_par_bloc = 4 * 4 * rate;
    offset = (i_bloc * nb_blocs + j_bloc) * nb_bits_par_bloc / 8;


    // Associer le flux de bits au bloc correspondant dans le buffer global A_bloc_comp
    stream = stream_open((unsigned char*)A_bloc_comp + offset, nb_bits_par_bloc / 8);
    zfp_stream_set_bit_stream(zfp, stream);
    zfp_stream_rewind(zfp);


    // Compression du bloc
    zfp_compress(zfp, field);


    // Libération de la mémoire
    zfp_field_free(field);
    zfp_stream_close(zfp);
    stream_close(stream);


}
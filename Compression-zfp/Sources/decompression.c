# include <stdio.h>
# include <stdlib.h>
# include <stdint.h>

# include "zfp.h"



// Lire un tableau compressé depuis un fichier
void lire_tableau_compresse(const char *nom_fichier, void **ptr_t_comp, int *ptr_taille_t_comp){

    FILE *descripteur;
    int taille_t_comp;
    void *t_comp;

    descripteur = fopen(nom_fichier, "rb");
    fseek(descripteur, 0, SEEK_END);
    taille_t_comp = ftell(descripteur);
    fseek(descripteur, 0, SEEK_SET);
    t_comp = malloc(taille_t_comp);
    fread(t_comp, 1, taille_t_comp, descripteur);
    fclose(descripteur);

    *ptr_t_comp = t_comp;
    *ptr_taille_t_comp = taille_t_comp;

}



// Décompresser une matrice
float *decompresser_matrice(int n, int mode, double parametre_mode, void *A_comp, int taille_A_comp){


    // Déclaration des variables
    zfp_type type;
    zfp_field *field_v;
    zfp_stream *zfp;
    void *A_decomp;
    bitstream *stream;

    
    A_decomp = (float*)malloc(n * n * sizeof(float));
    type = zfp_type_float;
    field_v = zfp_field_2d(A_decomp, type, n, n);
    zfp = zfp_stream_open(NULL);


    // Passage du mode utilisé lors de la compression
    if (mode == 0){
        double rate = parametre_mode;
        zfp_stream_set_rate(zfp, rate, type, 2, 0);
    }
    else if (mode == 1){
        double precision = parametre_mode;
        zfp_stream_set_precision(zfp, precision);
    }
    else if (mode == 2){
        double tolerance = parametre_mode;
        zfp_stream_set_accuracy(zfp, tolerance);
    }


    // Association du flux de bits
    stream = stream_open(A_comp, taille_A_comp);
    stream_rewind(stream);
    zfp_stream_set_bit_stream(zfp, stream);


    // Décompression
    zfp_decompress(zfp, field_v);


    // Libérations de la mémoire
    zfp_field_free(field_v);
    zfp_stream_close(zfp);
    stream_close(stream);

    
    return A_decomp;

}



// Décompresser un vecteur
float *decompresser_vecteur(int n, int mode, double parametre_mode, void *b_comp, int taille){


    // Déclaration des variables
    zfp_type type;
    zfp_field *field_v;
    zfp_stream *zfp;
    void *b_decomp;
    bitstream *stream;

    
    b_decomp = (float*)malloc(n * n * sizeof(float));
    type = zfp_type_float;
    field_v = zfp_field_1d(b_decomp, type, n);
    zfp = zfp_stream_open(NULL);


    // Passage du mode utilisé lors de la compression
    if (mode == 0){
        double rate = parametre_mode;
        zfp_stream_set_rate(zfp, rate, type, 1, 0);
    }
    else if (mode == 1){
        double precision = parametre_mode;
        zfp_stream_set_precision(zfp, precision);
    }
    else if (mode == 2){
        double tolerance = parametre_mode;
        zfp_stream_set_accuracy(zfp, tolerance);
    }


    // Association du flux de bits
    stream = stream_open(b_comp, taille);
    stream_rewind(stream);
    zfp_stream_set_bit_stream(zfp, stream);


    // Décompression
    zfp_decompress(zfp, field_v);


    // Libérations de la mémoire
    zfp_field_free(field_v);
    zfp_stream_close(zfp);
    stream_close(stream);

    
    return b_decomp;

}



// Décompresser un bloc d'une matrice
void *decompresser_matrice_bloc(int n, double rate, void *A_bloc_comp, int i_bloc, int j_bloc){


    // Déclaration des variables
    zfp_type type;
    zfp_field *field;
    zfp_stream *zfp;
    void *A_bloc_decomp;
    int nb_blocs;
    int nb_bits_par_bloc;
    int offset;
    bitstream *stream;

    
    A_bloc_decomp = (float *)malloc(4 * 4 * sizeof(float));
    type = zfp_type_float;
    field = zfp_field_2d(A_bloc_decomp, type, 4, 4);
    zfp = zfp_stream_open(NULL);
    zfp_stream_set_rate(zfp, rate, type, 2, 0);

    nb_blocs = n / 4;
    nb_bits_par_bloc = 4 * 4 * rate;
    offset = (i_bloc * nb_blocs + j_bloc) * nb_bits_par_bloc / 8;

    stream = stream_open((unsigned char*)A_bloc_comp + offset, nb_bits_par_bloc / 8);
    zfp_stream_set_bit_stream(zfp, stream);
    zfp_stream_rewind(zfp);

    zfp_decompress(zfp, field);

    zfp_field_free(field);
    zfp_stream_close(zfp);
    stream_close(stream);


    return A_bloc_decomp;


}
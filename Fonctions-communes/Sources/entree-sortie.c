# include <stdio.h>
# include <stdlib.h>

# define IDX(i, j, pas) ((i) * (pas) + (j))



// Lire une matrice de taille nb_lignes * nb_colonnes depuis un fichier bin et le stocker dans u de taille n * n
float *lire_donnee(const char *nom_fichier, int nb_lignes, int nb_colonnes, int n){

    FILE *descripteur;
    float *u_rectangle;
    float *u;

    u_rectangle = (float *)malloc(nb_lignes * nb_colonnes * sizeof(float));
    descripteur = fopen(nom_fichier, "rb");
    fread(u_rectangle, sizeof(float), nb_lignes * nb_colonnes, descripteur);
    fclose(descripteur);

    // Conversion en tableau de taille carré en prenant la partie "haut gauche"
    u = (float *)malloc(n * n * sizeof(float));
    for (int i = 0 ; i < n ; i ++){
        for (int j = 0 ; j < n ; j ++){
            u[IDX(i, j, n)] = u_rectangle[IDX(i, j, nb_colonnes)];
        }
    }
    free(u_rectangle);

    return u;

}



// Lire une matrice carré depuis un fichier
float *lire_matrice(const char *nom_fichier, int n){

    FILE *descripteur;
    float *u;
    
    u = (float *)malloc(n * n * sizeof(float));
    descripteur = fopen(nom_fichier, "rb");
    fread(u, sizeof(float), n * n, descripteur);
    fclose(descripteur);

    return u;

}



// Lire un vecteur depuis un fichier
float *lire_vecteur(const char *nom_fichier, int n){

    FILE *descripteur;
    float *u;
    
    u = (float *)malloc(n * sizeof(float));
    descripteur = fopen(nom_fichier, "rb");
    fread(u, sizeof(float), n, descripteur);
    fclose(descripteur);

    return u;

}



// Ecrire une matrice de taille nb_lignes * nb_colonnes dans un fichier
void ecrire_matrice(const char *nom_fichier, float *u, int n){

    FILE *descripteur;
    
    descripteur = fopen(nom_fichier, "wb");
    fwrite(u, sizeof(float), n * n, descripteur);
    fclose(descripteur);

}



// Ecrire un vecteur dans un fichier
void ecrire_vecteur(const char *nom_fichier, float *u, int n){

    FILE *descripteur;
    
    descripteur = fopen(nom_fichier, "wb");
    fwrite(u, sizeof(float), n, descripteur);
    fclose(descripteur);

}



// Ecrire les résultats de performance dans un fichier csv
void ecrire_resultats(double *resultats, const char *entete, int n, const char *nom_fichier){

    FILE *descripteur;
    long taille;

    descripteur = fopen(nom_fichier, "a+");

    // Écriture de l'entête si le fichier est vide
    fseek(descripteur, 0, SEEK_END);
    taille = ftell(descripteur);
    if (taille == 0) {
        fprintf(descripteur, "%s\n", entete);
    }

    // Écriture les résultats
    for (int i = 0 ; i < n ; i ++){
        fprintf(descripteur, "%.10f", resultats[i]);
        if (i < n - 1)
            fprintf(descripteur, ",");
    }
    fprintf(descripteur, "\n");

    fclose(descripteur);

}



// Lire une taille depuis un fichier (inutilisé)
int lire_taille(const char *nom_fichier){

    FILE *descripteur;
    int taille;
    
    descripteur = fopen(nom_fichier, "rb");
    fread(&taille, sizeof(int), 1, descripteur);
    fclose(descripteur);

    return taille;

}



// Ecrire une taille dans un fichier (inutilisé)
void ecrire_taille(const char *nom_fichier, int taille){

    FILE *descripteur;
    
    descripteur = fopen(nom_fichier, "wb");
    fwrite(&taille, sizeof(int), 1, descripteur);
    fclose(descripteur);

}
import numpy as np

# Script de test pour voir si on arrive à avoir un modèle de type temps(n) = C \cdot \alpha^n
# La complexité des 3 problèmes est O(n^3) donc on devrait avoir vers alpha = 3

def modeliser(fichier_entree_resultats : str, colonne_x : int, colonne_y : int):
    
    tableau = np.loadtxt(fichier_entree_resultats, delimiter = ",", skiprows = 1)
    
    x = tableau[:, colonne_x]
    y = tableau[:, colonne_y]
    
    alpha, log_C = np.polyfit(np.log(x), np.log(y), 1)
    C = np.exp(log_C)
    
    return alpha, C


# Problème 1
print("Produit-matrices :")
alpha, C = modeliser("./Produit-matrices/0-base.csv", 0, 2)
print("0-base :", "alpha =", alpha, "C =", C)
alpha, C = modeliser("./Produit-matrices/1-zfp.csv", 0, 6)
print("1-zfp :", "alpha =", alpha, "C =", C)
alpha, C = modeliser("./Produit-matrices/1-zfp-local.csv", 0, 6)
print("1-zfp-local :", "alpha =", alpha, "C =", C)
alpha, C = modeliser("./Produit-matrices/2-sz.csv", 0, 6)
print("2-sz :", "alpha =", alpha, "C =", C)


# Problème 2
print("Resolution-Gauss :")
alpha, C = modeliser("./Resolution-Gauss/0-base.csv", 0, 4)
print("0-base :", "alpha =", alpha, "C =", C)
alpha, C = modeliser("./Resolution-Gauss/1-zfp.csv", 0, 6)
print("1-zfp :", "alpha =", alpha, "C =", C)
alpha, C = modeliser("./Resolution-Gauss/2-sz.csv", 0, 6)
print("2-sz :", "alpha =", alpha, "C =", C)


# Problème 3
print("Resolution-Cholesky :")
alpha, C = modeliser("./Resolution-Cholesky/0-base.csv", 0, 4)
print("0-base :", "alpha =", alpha, "C =", C)
alpha, C = modeliser("./Resolution-Cholesky/1-zfp.csv", 0, 6)
print("1-zfp :", "alpha =", alpha, "C =", C)
alpha, C = modeliser("./Resolution-Cholesky/2-sz.csv", 0, 6)
print("2-sz :", "alpha =", alpha, "C =", C)
import numpy as np

def csv_vers_tikz(fichier_entree_resultats : str, colonne_x : int, colonne_y : int, fichier_sortie_tikz) -> str:

    with open(fichier_entree_resultats, "r", encoding = "utf-8") as f:
        lignes = f.readlines()

    lignes = lignes[1:]

    resultats = []
    for ligne in lignes:
        ligne = ligne.strip().split(",")
        resultats.append([float(x) for x in ligne])
    resultats = np.array(resultats)

    res = ""
    res += "\\addplot[\n"
    res += "    color=cyan,\n"
    res += "    mark=diamond,\n"
    res += "    dashed,\n"
    res += "    thick\n"
    res += "] coordinates {\n"

    for i in range(len(resultats)):
        res += f"    ({resultats[i][colonne_x]}, {resultats[i][colonne_y]})\n"

    res += "};\n"
    res += "\\addlegendentry{...}"
    
    with open(fichier_sortie_tikz, "w", encoding = "utf-8") as f:
        f.write(res)

    return res


problemes = ["Produit-matrices", "Resolution-Gauss", "Resolution-Cholesky"]

for probleme in problemes:
    
    if probleme == "Produit-matrices":
        versions = ["0-base", "1-zfp", "1-zfp-local", "2-sz"]
    else:
        versions = ["0-base", "1-zfp", "1-zfp-vecteur-comp", "2-sz"]
        
    # temps_execution en fonction de n
    if probleme == "Produit-matrices":
        csv_vers_tikz("./" + probleme + "/" + versions[0] + ".csv", 0, 2, "./" + probleme + "/temps_execution-fonction-n-" + versions[0] + ".txt")
    else:
        csv_vers_tikz("./" + probleme + "/" + versions[0] + ".csv", 0, 4, "./" + probleme + "/temps_execution-fonction-n-" + versions[0] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[1] + ".csv", 0, 6, "./" + probleme + "/temps_execution-fonction-n-" + versions[1] + ".txt")
    if probleme == "Produit-matrices":
        csv_vers_tikz("./" + probleme + "/" + versions[2] + ".csv", 0, 6, "./" + probleme + "/temps_execution-fonction-n-" + versions[2] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[3] + ".csv", 0, 6, "./" + probleme + "/temps_execution-fonction-n-" + versions[3] + ".txt")

    # erreur_L2_relative en fonction de n
    if probleme != "Produit-matrices":
        csv_vers_tikz("./" + probleme + "/" + versions[0] + ".csv", 0, 2, "./" + probleme + "/erreur_L2_relative-fonction-n-" + versions[0] + ".txt")
    else:
        csv_vers_tikz("./" + probleme + "/" + versions[2] + ".csv", 0, 4, "./" + probleme + "/erreur_L2_relative-fonction-n-" + versions[2] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[1] + ".csv", 0, 4, "./" + probleme + "/erreur_L2_relative-fonction-n-" + versions[1] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[3] + ".csv", 0, 4, "./" + probleme + "/erreur_L2_relative-fonction-n-" + versions[3] + ".txt")

    # consommation_energie en fonction de n
    if probleme == "Produit-matrices":
        csv_vers_tikz("./" + probleme + "/" + versions[0] + ".csv", 0, 3, "./" + probleme + "/consommation_energie-fonction-n-" + versions[0] + ".txt")
        csv_vers_tikz("./" + probleme + "/" + versions[2] + ".csv", 0, 7, "./" + probleme + "/consommation_energie-fonction-n-" + versions[2] + ".txt")
    else:
        csv_vers_tikz("./" + probleme + "/" + versions[0] + ".csv", 0, 5, "./" + probleme + "/consommation_energie-fonction-n-" + versions[0] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[1] + ".csv", 0, 7, "./" + probleme + "/consommation_energie-fonction-n-" + versions[1] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[3] + ".csv", 0, 7, "./" + probleme + "/consommation_energie-fonction-n-" + versions[3] + ".txt")

    # taille_totale ou taille_compressee en fonction de n
    if probleme == "Produit-matrices":
        csv_vers_tikz("./" + probleme + "/" + versions[2] + ".csv", 0, 3, "./" + probleme + "/taille_compressee-fonction-n-" + versions[2] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[0] + ".csv", 0, 1, "./" + probleme + "/taille_totale-fonction-n-" + versions[0] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[1] + ".csv", 0, 3, "./" + probleme + "/taille_compressee-fonction-n-" + versions[1] + ".txt")
    csv_vers_tikz("./" + probleme + "/" + versions[3] + ".csv", 0, 3, "./" + probleme + "/taille_compressee-fonction-n-" + versions[3] + ".txt")
    
    # puissance en fonction de n
    if probleme == "Produit-matrices":
        csv_vers_tikz("./" + probleme + "/" + versions[0] + ".csv", 0, 4, "./" + probleme + "/puissance_moyenne-fonction-n-" + versions[0] + ".txt")
        csv_vers_tikz("./" + probleme + "/" + versions[1] + ".csv", 0, 8, "./" + probleme + "/puissance_moyenne-fonction-n-" + versions[1] + ".txt")
        csv_vers_tikz("./" + probleme + "/" + versions[2] + ".csv", 0, 8, "./" + probleme + "/puissance_moyenne-fonction-n-" + versions[2] + ".txt")
        csv_vers_tikz("./" + probleme + "/" + versions[3] + ".csv", 0, 8, "./" + probleme + "/puissance_moyenne-fonction-n-" + versions[3] + ".txt")
    else:
        csv_vers_tikz("./" + probleme + "/" + versions[0] + ".csv", 0, 6, "./" + probleme + "/puissance_moyenne-fonction-n-" + versions[0] + ".txt")
        csv_vers_tikz("./" + probleme + "/" + versions[1] + ".csv", 0, 8, "./" + probleme + "/puissance_moyenne-fonction-n-" + versions[1] + ".txt")
        csv_vers_tikz("./" + probleme + "/" + versions[3] + ".csv", 0, 8, "./" + probleme + "/puissance_moyenne-fonction-n-" + versions[3] + ".txt")
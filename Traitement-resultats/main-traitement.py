import pandas as pd


def traiter_csv(fichier_entree_performances : str, fichier_entree_energie : str, compresseur : int, mode : int, fichier_sortie : str):

    if mode == 0:
        mode = 'rate'
    elif mode == 1 or mode == 2:
        mode = 'tolerance'

    df_performances = pd.read_csv(fichier_entree_performances)
    df_performances = df_performances.groupby('n', as_index = False).mean()

    df_energie = pd.read_csv(fichier_entree_energie)

    if compresseur == 0:  # sans compression
        df_sortie = pd.merge(df_performances, df_energie, on = 'n')
    elif compresseur == 1:  # avec zfp
        df_sortie = pd.merge(df_performances, df_energie, on = ['n', mode])
    elif compresseur == 2:  # avec sz
        df_sortie = pd.merge(df_performances, df_energie, on = ['n', mode])
    else:
        return None
    
    puissance_repos = 6.55 # Ce qui est mesuré de manière stable sur ma machine
    df_sortie['consommation_energie'] -= puissance_repos * df_sortie['temps_execution']
    
    df_sortie['puissance_moyenne'] = df_sortie['consommation_energie'] / df_sortie['temps_execution']

    df_sortie.to_csv(fichier_sortie, index = False)

    return df_sortie


# Problème 1
traiter_csv("../Problemes/Produit-matrices/Resultats-performance/0-base.csv",
            "../Problemes/Produit-matrices/Resultats-energie/0-base.csv",
            0,
            0,
            "./Produit-matrices/0-base.csv")

traiter_csv("../Problemes/Produit-matrices/Resultats-performance/1-zfp.csv",
            "../Problemes/Produit-matrices/Resultats-energie/1-zfp.csv",
            1,
            0,
            "./Produit-matrices/1-zfp.csv")

traiter_csv("../Problemes/Produit-matrices/Resultats-performance/1-zfp-local.csv",
            "../Problemes/Produit-matrices/Resultats-energie/1-zfp-local.csv",
            1,
            0,
            "./Produit-matrices/1-zfp-local.csv")

traiter_csv("../Problemes/Produit-matrices/Resultats-performance/2-sz.csv",
            "../Problemes/Produit-matrices/Resultats-energie/2-sz.csv",
            2,
            1,
            "./Produit-matrices/2-sz.csv")


# Problème 2
traiter_csv("../Problemes/Resolution-Gauss/Resultats-performance/0-base.csv",
            "../Problemes/Resolution-Gauss/Resultats-energie/0-base.csv",
            0,
            1,
            "./Resolution-Gauss/0-base.csv")

traiter_csv("../Problemes/Resolution-Gauss/Resultats-performance/1-zfp.csv",
            "../Problemes/Resolution-Gauss/Resultats-energie/1-zfp.csv",
            1,
            1,
            "./Resolution-Gauss/1-zfp.csv")

traiter_csv("../Problemes/Resolution-Gauss/Resultats-performance/2-sz.csv",
            "../Problemes/Resolution-Gauss/Resultats-energie/2-sz.csv",
            2,
            1,
            "./Resolution-Gauss/2-sz.csv")


# Problème 3
traiter_csv("../Problemes/Resolution-Cholesky/Resultats-performance/0-base.csv",
            "../Problemes/Resolution-Cholesky/Resultats-energie/0-base.csv",
            0,
            0,
            "./Resolution-Cholesky/0-base.csv")

traiter_csv("../Problemes/Resolution-Cholesky/Resultats-performance/1-zfp.csv",
            "../Problemes/Resolution-Cholesky/Resultats-energie/1-zfp.csv",
            1,
            1,
            "./Resolution-Cholesky/1-zfp.csv")

traiter_csv("../Problemes/Resolution-Cholesky/Resultats-performance/2-sz.csv",
            "../Problemes/Resolution-Cholesky/Resultats-energie/2-sz.csv",
            2,
            1,
            "./Resolution-Cholesky/2-sz.csv")
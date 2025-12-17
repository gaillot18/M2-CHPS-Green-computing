**Étude de la compression des données sur les performances et la consommation d'énergie pour des problèmes de calcul scientifique**

*par Jean-Baptiste Gaillot*

# Informations

Le but de ce projet est d'étudier l'impact de la compression des données sur la résolution de problèmes de calculs scientifiques.

L'approche générale est la suivante :
- On récupère des matrices depuis ```SDRBench```, on les adaptes pour les rendre un peu plus compatible avec les problèmes (à diagonale strictement dominante, symétrique, ...). On écrit ces nouvelles matrices dans des fichiers.
- A partir des fichiers de l'étape précédente, on les compresses avec ```zfp``` et ```sz```. On écrit les matrices compressées dans des fichiers.
- On traite les problèmes avec comme entrées les fichiers obtenus aux étapes précédentes, et en sortie les solutions du problème. On mesure des résultats et on les écrit dans des fichiers ```csv```.
- On traite les résultats pour créer des graphiques.

# Paquets

## C
- ```gcc```  
- ```cmake``` 
- ```zfp```  
- ```sz2```

## C++
- ```g++```

## Python
- ```conda numpy```  
- ```conda pandas```

## Autres
- ```powerjoular```
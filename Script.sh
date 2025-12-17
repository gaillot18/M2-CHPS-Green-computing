#!/bin/bash

echo Exécutions du projet...

# Récupération des matrices
cd Recuperation-matrices
./Script.sh
sleep 10


cd ..


# Commpression des matrices avec zfp
cd Compression-zfp
./Script.sh
sleep 10

cd ..


# Compression des matrices avec sz
cd Compression-sz
./Script.sh
sleep 10


cd ..
cd Problemes


# Exécutions pour le problème 1
cd Produit-matrices
./Script-performance.sh
sleep 10
sudo ./Script-energie.sh
sleep 10


cd ..


# Exécutions pour le problème 2
cd Resolution-Gauss
./Script-performance.sh
sleep 10
sudo ./Script-energie.sh
sleep 10


cd ..


# Exécutions pour le problème 1
cd Resolution-Cholesky
./Script-performance.sh
sleep 10
sudo ./Script-energie.sh
sleep 10


cd ../..


# Traitement des résultats
source ~/.bashrc
export PYTHONPATH=$HOME/.local/lib/python3.10/site-packages:$PYTHONPATH
cd Traitement-resultats
rm Produit-matrices/*.txt Produit-matrices/*.csv Resolution-Gauss/*.txt Resolution-Gauss/*.csv Resolution-Cholesky/*.txt Resolution-Cholesky/*.csv
python3 main-traitement.py
python3 main-visualisation.py


cd ..

echo Exécutions du projet terminées
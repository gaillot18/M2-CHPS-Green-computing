#!/bin/bash

BIN="./Binaires"

# Compilation

make clean
make 1

# Exécution

echo " "
echo "Génération des fichiers compressés avec sz..."
sleep 1

for n in 16 32 64 128 192 256 320 384 448 512 576 640 704 768 832 896 960 1024 1088 1152 1216 1280 1344 1408 1472 1536; do

    echo Générations pour n = $n...

    for tolerance in 1e-1 1e-2 1e-3 1e-4 1e-5 1e-6; do

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-1-A-$n.bin \
        $n \
        0 \
        $tolerance \
        Resultats/Probleme-1-A_comp-$n-$tolerance.bin

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-1-B-$n.bin \
        $n \
        0 \
        $tolerance \
        Resultats/Probleme-1-B_comp-$n-$tolerance.bin

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-2-A-$n.bin \
        $n \
        0 \
        $tolerance \
        Resultats/Probleme-2-A_comp-$n-$tolerance.bin \

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-3-A-$n.bin \
        $n \
        0 \
        $tolerance \
        Resultats/Probleme-3-A_comp-$n-$tolerance.bin \

    done

done

sleep 1
echo "Génération des fichiers compressés avec sz terminée"
echo " "
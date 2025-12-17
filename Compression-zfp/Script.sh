#!/bin/bash

BIN="./Binaires"

# Compilation

make clean
make 1

# Exécution

echo " "
echo "Génération des fichiers compressés avec zfp..."
sleep 1

for n in 16 32 64 128 192 256 320 384 448 512 576 640 704 768 832 896 960 1024 1088 1152 1216 1280 1344 1408 1472 1536; do

    echo Générations pour n = $n...

    for rate in 1 2 3 4 5 6 7 8 9 10 12 14 16 18 20 22 24 26 28 30 32; do

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-1-A-$n.bin \
        $n \
        0 \
        $rate \
        Resultats/Probleme-1-A_comp-$n-$rate.bin

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-1-B-$n.bin \
        $n \
        0 \
        $rate \
        Resultats/Probleme-1-B_comp-$n-$rate.bin

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-2-A-$n.bin \
        ../Recuperation-matrices/Resultats/Probleme-2-b-$n.bin \
        $n \
        0 \
        $rate \
        Resultats/Probleme-2-A_comp-$n-$rate.bin \
        Resultats/Probleme-2-b_comp-$n-$rate.bin \

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-3-A-$n.bin \
        ../Recuperation-matrices/Resultats/Probleme-3-b-$n.bin \
        $n \
        0 \
        $rate \
        Resultats/Probleme-3-A_comp-$n-$rate.bin \
        Resultats/Probleme-3-b_comp-$n-$rate.bin \

    done

    for tolerance in 1e-1 1e-2 1e-3 1e-4 1e-5 1e-6; do

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-1-A-$n.bin \
        $n \
        2 \
        $tolerance \
        Resultats/Probleme-1-A_comp-$n-$tolerance.bin

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-1-B-$n.bin \
        $n \
        2 \
        $tolerance \
        Resultats/Probleme-1-B_comp-$n-$tolerance.bin

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-2-A-$n.bin \
        ../Recuperation-matrices/Resultats/Probleme-2-b-$n.bin \
        $n \
        2 \
        $tolerance \
        Resultats/Probleme-2-A_comp-$n-$tolerance.bin \
        Resultats/Probleme-2-b_comp-$n-$tolerance.bin \

        ./$BIN/1 \
        ../Recuperation-matrices/Resultats/Probleme-3-A-$n.bin \
        ../Recuperation-matrices/Resultats/Probleme-3-b-$n.bin \
        $n \
        2 \
        $tolerance \
        Resultats/Probleme-3-A_comp-$n-$tolerance.bin \
        Resultats/Probleme-3-b_comp-$n-$tolerance.bin \

    done

done

sleep 1
echo "Génération des fichiers compressés avec zfp terminée"
echo " "
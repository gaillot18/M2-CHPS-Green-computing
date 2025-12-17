#!/bin/bash

# Variables
BIN=Binaires
DON=Donnees
RES_CAL=Resultats-calcul
RES_PER=Resultats-performance
RES=Resultats

V0=0-base
V1_1=1-zfp
V1_2=1-zfp-local
V2=2-sz


# Compilation
make clean_total
make $V0 MESURE_ENERGIE=0
make $V1_1 MESURE_ENERGIE=0
make $V1_2 MESURE_ENERGIE=0
make $V2 MESURE_ENERGIE=0


# Démarrage
echo " "
echo "Executions pour Problemes/Produit-matrices..."
echo " "
sleep 1

# Exécutions
nb_exec=5
for n in 384 448 512 576 640 704 768 832 896 960; do


    # Version 0-base
    for i in $(seq 1 $nb_exec); do
        ./$BIN/$V0 \
            ../../Recuperation-matrices/$RES/Probleme-1-A-$n.bin \
            ../../Recuperation-matrices/$RES/Probleme-1-B-$n.bin \
            $n \
            $RES_CAL/0-base-C-$n.bin \
            $RES_PER/0-base.csv
    done


    # Version 1-zfp
    for i in $(seq 1 $nb_exec); do
        for rate in 3; do
            ./$BIN/$V1_1 \
                $RES_CAL/0-base-C-$n.bin \
                ../../Compression-zfp/$RES/Probleme-1-A_comp-$n-$rate.bin \
                ../../Compression-zfp/$RES/Probleme-1-B_comp-$n-$rate.bin \
                $n \
                $rate \
                $RES_CAL/1-zfp-C-$n-$rate.bin \
                $RES_PER/1-zfp.csv
        done
    done


    # Version 1-zfp-local
    for i in $(seq 1 $nb_exec); do
        for rate in 3; do
            ./$BIN/$V1_2 \
                $RES_CAL/0-base-C-$n.bin \
                ../../Compression-zfp/$RES/Probleme-1-A_comp-$n-$rate.bin \
                ../../Compression-zfp/$RES/Probleme-1-B_comp-$n-$rate.bin \
                $n \
                $rate \
                $RES_CAL/1-zfp-local-C-$n-$rate.bin \
                $RES_PER/1-zfp-local.csv
        done
    done


    # Version 2-sz
    for i in $(seq 1 $nb_exec); do
        for tolerance in 1e-3; do
            ./$BIN/$V2 \
                $RES_CAL/0-base-C-$n.bin \
                ../../Compression-sz/$RES/Probleme-1-A_comp-$n-$tolerance.bin \
                ../../Compression-sz/$RES/Probleme-1-B_comp-$n-$tolerance.bin \
                $n \
                $tolerance \
                $RES_CAL/2-sz-C-$n-$tolerance.bin \
                $RES_PER/2-sz.csv
        done
    done

    
done

sleep 1
echo " "
echo "Executions pour Problemes/Produit-matrices terminées"
echo " "

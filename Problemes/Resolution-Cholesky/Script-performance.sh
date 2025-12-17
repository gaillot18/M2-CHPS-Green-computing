#!/bin/bash

# Variables
BIN=Binaires
DON=Donnees
RES_CAL=Resultats-calcul
RES_PER=Resultats-performance
RES=Resultats

V0=0-base
V1_1=1-zfp
V1_2=1-zfp-vecteur-comp
V2=2-sz


# Compilation
make clean_total
make $V0 MESURE_ENERGIE=0
make $V1_1 MESURE_ENERGIE=0
make $V1_2 MESURE_ENERGIE=0
make $V2 MESURE_ENERGIE=0


# Démarrage
echo " "
echo "Executions pour Problemes/Resolution-Cholesky..."
echo " "
sleep 1


# Exécutions
nb_exec=20
for n in 768 832 896 960 1024 1088 1152 1216 1280 1344 1408 1472 1536; do


    # Version 0-base
    for i in $(seq 1 $nb_exec); do
        ./$BIN/$V0 \
            ../../Recuperation-matrices/$RES/Probleme-2-A-$n.bin \
            ../../Recuperation-matrices/$RES/Probleme-2-b-$n.bin \
            $n \
            $RES_CAL/$V0-x-$n.bin \
            $RES_PER/$V0.csv
    done


    # Version 1-zfp
    for tolerance in 1e-3; do
        for i in $(seq 1 $nb_exec); do
            ./$BIN/$V1_1 \
                ../../Compression-zfp/$RES/Probleme-2-A_comp-$n-$tolerance.bin \
                ../../Recuperation-matrices/$RES/Probleme-2-b-$n.bin \
                $n \
                $tolerance \
                $RES_CAL/$V1_1-x-$n-$tolerance.bin \
                $RES_PER/$V1_1.csv
        done
    done


    # Version 2-sz
    for tolerance in 1e-3; do
        for i in $(seq 1 $nb_exec); do
            ./$BIN/$V2 \
                ../../Compression-sz/$RES/Probleme-2-A_comp-$n-$tolerance.bin \
                ../../Recuperation-matrices/$RES/Probleme-2-b-$n.bin \
                $n \
                $tolerance \
                $RES_CAL/$V2-x-$n.bin \
                $RES_PER/$V2.csv
        done
    done

done


# Fermeture
sleep 1
echo " "
echo "Executions pour Problemes/Resolution-Cholesky terminées"
echo " "

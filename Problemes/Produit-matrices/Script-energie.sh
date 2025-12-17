#!/bin/bash

# Variables
BIN=Binaires
DON=Donnees
RES_CAL=Resultats-calcul
RES_PER=Resultats-performance
RES_ENE=Resultats-energie
RES=Resultats

V0=0-base
V1_1=1-zfp
V1_2=1-zfp-local
V2=2-sz


# Compilation
make clean_partiel
make $V0 MESURE_ENERGIE=1
make $V1_1 MESURE_ENERGIE=1
make $V1_2 MESURE_ENERGIE=1
make $V2 MESURE_ENERGIE=1


# Préparation des fichiers de résultats d'énergie
rm -f $RES_ENE/*.csv
echo "n,consommation_energie" > $RES_ENE/$V0.csv
echo "n,rate,consommation_energie" > $RES_ENE/$V1_1.csv
echo "n,rate,consommation_energie" > $RES_ENE/$V1_2.csv
echo "n,tolerance,consommation_energie" > $RES_ENE/$V2.csv


# Démarrage
echo " "
echo "Mesures d'énergie pour Problemes/Produit-matrices..."
echo " "
sleep 1


# Exécutions
nb_exec=5
for n in 384 448 512 576 640 704 768 832 896 960; do
    echo "-Executions pour n = $n"


    # Version 0-base
    echo "--Executions pour $V0"
    output=$(timeout 60s bash -c "powerjoular -l &
        for i in \$(seq 1 $nb_exec); do
            ./$BIN/$V0 \
                ../../Recuperation-matrices/$RES/Probleme-1-A-$n.bin \
                ../../Recuperation-matrices/$RES/Probleme-1-B-$n.bin \
                $n \
                $RES_CAL/0-base-C-$n.bin \
                $RES_PER/0-base.csv
        done
        pkill -INT powerjoular" 2>&1)
    J=$(echo "$output" | grep -oP 'Total energy: \K[0-9.]+' )
    J=$(echo "scale=6; $J / $nb_exec" | bc -l)
    echo "$n,$J" >> $RES_ENE/$V0.csv


    # Version 1-zfp
    for rate in 3; do
        echo "--Executions pour $V1_1"
        output=$(timeout 60s bash -c "powerjoular -l &
            for i in \$(seq 1 $nb_exec); do
                ./$BIN/$V1_1 \
                    $RES_CAL/0-base-C-$n.bin \
                    ../../Compression-zfp/$RES/Probleme-1-A_comp-$n-$rate.bin \
                    ../../Compression-zfp/$RES/Probleme-1-B_comp-$n-$rate.bin \
                    $n \
                    $rate \
                    $RES_CAL/1-zfp-C_comp-$n-$rate.bin \
                    $RES_PER/1-zfp.csv
            done
            pkill -INT powerjoular" 2>&1)
        J=$(echo "$output" | grep -oP 'Total energy: \K[0-9.]+' )
        J=$(echo "scale=6; $J / $nb_exec" | bc -l)
        echo "$n,$rate,$J" >> $RES_ENE/$V1_1.csv
    done


    # Version 1-zfp-local
    for rate in 3; do
        echo "--Executions pour $V1_2"
        output=$(timeout 60s bash -c "powerjoular -l &
            for i in \$(seq 1 $nb_exec); do
                ./$BIN/$V1_2 \
                    $RES_CAL/0-base-C-$n.bin \
                    ../../Compression-zfp/$RES/Probleme-1-A_comp-$n-$rate.bin \
                    ../../Compression-zfp/$RES/Probleme-1-B_comp-$n-$rate.bin \
                    $n \
                    $rate \
                    $RES_CAL/1-zfp-local-C_comp-$n-$rate.bin \
                    $RES_PER/1-zfp-local.csv
            done
            pkill -INT powerjoular" 2>&1)
        J=$(echo "$output" | grep -oP 'Total energy: \K[0-9.]+' )
        J=$(echo "scale=6; $J / $nb_exec" | bc -l)
        echo "$n,$rate,$J" >> $RES_ENE/$V1_2.csv
    done


    # Version 2-sz
    for tolerance in 1e-3; do
        echo "--Executions pour $V2"
        output=$(timeout 60s bash -c "powerjoular -l &
            for i in \$(seq 1 $nb_exec); do
                ./$BIN/$V2 \
                    $RES_CAL/0-base-C-$n.bin \
                    ../../Compression-sz/$RES/Probleme-1-A_comp-$n-$tolerance.bin \
                    ../../Compression-sz/$RES/Probleme-1-B_comp-$n-$tolerance.bin \
                    $n \
                    $tolerance \
                    $RES_CAL/2-sz-C_comp-$n-$tolerance.bin \
                    $RES_PER/2-sz.csv
            done
            pkill -INT powerjoular" 2>&1)
        J=$(echo "$output" | grep -oP 'Total energy: \K[0-9.]+' )
        J=$(echo "scale=6; $J / $nb_exec" | bc -l)
        echo "$n,$tolerance,$J" >> $RES_ENE/$V2.csv
    done


done


sleep 1
echo " "
echo "Mesures d'énergie pour Problemes/Produit-matrices terminées"
echo " "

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
V1_2=1-zfp-vecteur-comp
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
echo "n,tolerance,consommation_energie" > $RES_ENE/$V1_1.csv
echo "n,tolerance,consommation_energie" > $RES_ENE/$V1_2.csv
echo "n,tolerance,consommation_energie" > $RES_ENE/$V2.csv


# Démarrage
echo " "
echo "Mesures d'énergie pour Problemes/Resolution-Cholesky..."
echo " "
sleep 1


# Exécutions
nb_exec=20
for n in 768 832 896 960 1024 1088 1152 1216 1280 1344 1408 1472 1536; do
    echo "-Executions pour n = $n"

    # Version 0-base
    echo "--Executions pour $V0"
    output=$(timeout 60s bash -c "powerjoular -l & 
        for i in \$(seq 1 $nb_exec); do
            ./$BIN/$V0 \
                ../../Recuperation-matrices/$RES/Probleme-2-A-$n.bin \
                ../../Recuperation-matrices/$RES/Probleme-2-b-$n.bin \
                $n \
                $RES_CAL/$V0-x-$n.bin \
                $RES_PER/$V0.csv
        done
        pkill -INT powerjoular" 2>&1)
    J=$(echo "$output" | grep -oP 'Total energy: \K[0-9.]+')
    J=$(echo "scale=3; $J / $nb_exec" | bc -l)
    echo "$n,$J" >> $RES_ENE/$V0.csv


    # Version 1-zfp
    echo "--Executions pour $V1_1"
    for tolerance in 1e-3; do
        output=$(timeout 60s bash -c "powerjoular -l & 
            for i in \$(seq 1 $nb_exec); do
                ./$BIN/$V1_1 \
                    ../../Compression-zfp/$RES/Probleme-2-A_comp-$n-$tolerance.bin \
                    ../../Recuperation-matrices/$RES/Probleme-2-b-$n.bin \
                    $n \
                    $tolerance \
                    $RES_CAL/$V1_1-x-$n-$tolerance.bin \
                    $RES_PER/$V1_1.csv
            done
            pkill -INT powerjoular" 2>&1)
        
        J=$(echo "$output" | grep -oP 'Total energy: \K[0-9.]+')
        J=$(echo "scale=3; $J / $nb_exec" | bc -l)
        echo "$n,$tolerance,$J" >> $RES_ENE/$V1_1.csv
    done


    # Version 2-sz
    echo "--Executions pour $V2"
    for tolerance in 1e-3; do
        output=$(timeout 60s bash -c "powerjoular -l & 
            for i in \$(seq 1 $nb_exec); do
                ./$BIN/$V2 \
                    ../../Compression-sz/$RES/Probleme-2-A_comp-$n-$tolerance.bin \
                    ../../Recuperation-matrices/$RES/Probleme-2-b-$n.bin \
                    $n \
                    $tolerance \
                    $RES_CAL/$V2-x-$n.bin \
                    $RES_PER/$V2.csv
            done
            pkill -INT powerjoular" 2>&1)
        J=$(echo "$output" | grep -oP 'Total energy: \K[0-9.]+')
        J=$(echo "scale=3; $J / $nb_exec" | bc -l)
        echo "$n,$tolerance,$J" >> $RES_ENE/$V2.csv
    done

done


# Fermeture
sleep 1
echo " "
echo "Mesures d'énergie pour Problemes/Resolution-Cholesky terminées"
echo " "
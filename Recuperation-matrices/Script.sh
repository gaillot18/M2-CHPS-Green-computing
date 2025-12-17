#!/bin/bash

BIN="./Binaires"

# Compilation

make clean
make 1

# Exécution

echo " "
echo "Génération des matrices adaptées pour les problèmes récupérées de SDRBench..."
sleep 1

for n in 16 32 64 128 192 256 320 384 448 512 576 640 704 768 832 896 960 1024 1088 1280 1152 1216 1280 1344 1408 1472 1536; do

    echo Générations pour n = $n...

	./$BIN/1 \
		1 \
		1800 \
		3600 \
		$n \
		"../Donnees/AEROD_v_1_1800_3600.f32" \
		"../Donnees/CLDHGH_1_1800_3600.f32" \
		"Resultats/Probleme-1-A-$n.bin" \
		"Resultats/Probleme-1-B-$n.bin"

	./$BIN/1 \
		2 \
		1800 \
		3600 \
		$n \
		"../Donnees/TSMX_1_1800_3600.f32" \
		"Resultats/Probleme-2-A-$n.bin" \
		"Resultats/Probleme-2-b-$n.bin"

	./$BIN/1 \
		3 \
		1800 \
		3600 \
		$n \
		"../Donnees/TSMX_1_1800_3600.f32" \
		"Resultats/Probleme-3-A-$n.bin" \
		"Resultats/Probleme-3-b-$n.bin"

done

sleep 1
echo "Génération des fichiers terminée"
echo " "
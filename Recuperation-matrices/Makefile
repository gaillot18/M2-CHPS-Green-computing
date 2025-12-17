# ======================================================
# Variables de répertoires
# ======================================================
BIN = Binaires
DON = Donnees
LIB = Librairies
OBJ = Objets
RES = Resultats
SOU = Sources

FCC = Fonctions-communes


# ======================================================
# Variables de compilation
# ======================================================
CC = gcc
CCP = g++
CCFLAGS = -Wall
CCPFLAGS = -Wall -std=c++17



# ======================================================
# Création de l'exécutable 1
# ======================================================
$(BIN)/1: $(OBJ)/main.o $(OBJ)/affichage.o $(OBJ)/calcul-matriciel.o $(OBJ)/entree-sortie.o
	$(CCP) $(CCPFLAGS) $^ -o $@ -lm

$(OBJ)/main.o: $(SOU)/main.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/affichage.o: ../$(FCC)/$(SOU)/affichage.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/calcul-matriciel.o: ../$(FCC)/$(SOU)/calcul-matriciel.c
	$(CC) $(CCFLAGS) -c $< -o $@

$(OBJ)/entree-sortie.o: ../$(FCC)/$(SOU)/entree-sortie.c
	$(CC) $(CCFLAGS) -c $< -o $@



# ======================================================
# Variables d'exécution
# ======================================================
n = 1024



# ======================================================
# Règles de compilations et exécutions
# ======================================================
.PHONY: clean

1: $(BIN)/1

exe-1:
	make clean
	make 1
	./$(BIN)/1 \
		1800 \
		3600 \
		$(n) \
		"../Donnees/AEROD_v_1_1800_3600.f32" \
		"../Donnees/CLDHGH_1_1800_3600.f32" \
		"Resultats/Probleme-1-A-$(n).bin" \
		"Resultats/Probleme-1-B-$(n).bin"

clean:
	rm -rf $(RES)/* $(OBJ)/*.o $(BIN)/1
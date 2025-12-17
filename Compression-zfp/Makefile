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
CCFLAGS =
CCPFLAGS = -std=c++17

ZFP_INC = /usr/local/include
ZFP_LIB = /usr/local/lib
ZFP_FLAGS = -lzfp



# ======================================================
# Création de l'exécutable 1
# ======================================================
$(BIN)/1: $(OBJ)/main.o $(OBJ)/compression.o $(OBJ)/decompression.o $(OBJ)/test-unitaire.o $(OBJ)/affichage.o $(OBJ)/calcul-matriciel.o $(OBJ)/entree-sortie.o
	$(CCP) $(CCPFLAGS) -L$(ZFP_LIB) $^ -o $@ -lm $(ZFP_FLAGS) -Wl,-rpath=$(ZFP_LIB)

$(OBJ)/main.o: $(SOU)/main.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/compression.o: $(SOU)/compression.c
	$(CC) $(CCFLAGS) -I$(ZFP_INC) -c $< -o $@

$(OBJ)/decompression.o: $(SOU)/decompression.c
	$(CC) $(CCFLAGS) -I$(ZFP_INC) -c $< -o $@

$(OBJ)/test-unitaire.o: $(SOU)/test-unitaire.cpp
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
rate = 8



# ======================================================
# Règles de compilations et exécutions
# ======================================================
.PHONY: clean

1: $(BIN)/1

exe-1:
	make clean
	make 1
	./$(BIN)/1 \
		../Donnees/CLDHGH_1_1800_3600.f32 \
		1800 \
		3600 \
		$(n) \
		0 \
		$(rate) \
		Resultats/CLDHGH_1_1800_3600-A_comp-$(n)-$(tolerance).bin

clean:
	@test -n "$(RES)" -a -n "$(OBJ)" -a -n "$(BIN)" || exit 1
	rm -rf $(RES)/* $(OBJ)/*.o $(BIN)/1
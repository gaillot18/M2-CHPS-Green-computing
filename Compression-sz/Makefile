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

SZ_INC = /usr/local/include
SZ_LIB = /usr/local/lib
SZ_FLAGS = -lSZ -lz -lzstd
LD_FLAGS = -Wl,--enable-new-dtags -Wl,-rpath=$(SZ_LIB)

# ======================================================
# Création de l'exécutable 1
# ======================================================
$(BIN)/1: $(OBJ)/main.o $(OBJ)/compression.o $(OBJ)/decompression.o $(OBJ)/test-unitaire.o $(OBJ)/affichage.o $(OBJ)/calcul-matriciel.o $(OBJ)/entree-sortie.o
	$(CCP) $(CCPFLAGS) -L$(SZ_LIB) $^ -o $@ -lm -lSZ -lz -lzstd $(LD_FLAGS)

$(OBJ)/main.o: $(SOU)/main.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/compression.o: $(SOU)/compression.c
	$(CC) $(CCFLAGS) -I$(SZ_INC) -c $< -o $@

$(OBJ)/decompression.o: $(SOU)/decompression.c
	$(CC) $(CCFLAGS) -I$(SZ_INC) -c $< -o $@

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
tolerance = 1



# ======================================================
# Règles de compilations et exécutions
# ======================================================
.PHONY: clean

1: $(BIN)/1

exe-1:
	make clean
	make 1
	./$(BIN)/1 \
		./$(BIN)/1 \
        ../Recuperation-matrices/Resultats/Probleme-1-A-$(n).bin \
        $(n) \
        0 \
        $(tolerance) \
        Resultats/Probleme-1-A_comp-$(n)-$(tolerance).bin

clean:
	rm -rf $(RES)/* $(OBJ)/*.o $(BIN)/1
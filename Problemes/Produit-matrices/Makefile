# Variables de répertoires
BIN = Binaires
DON = Donnees
RES-CAL = Resultats-calcul
RES-PER = Resultats-performance
LIB = Librairies
OBJ = Objets
RES = Resultats
SOU = Sources

FCC = Fonctions-communes
CZF = Compression-zfp
CSZ = Compression-sz

V0 = 0-base
V1-1 = 1-zfp
V1-2 = 1-zfp-local
V2 = 2-sz


# Variables de compilation
CC = gcc
CCP = g++
CCFLAGS = -Wall
CCPFLAGS = -Wall -std=c++17
MACRO = 
ifeq ($(MESURE_ENERGIE),1)
	MACRO += -DMESURE_ENERGIE
endif
ZFP_INC = /usr/local/include
ZFP_LIB = /usr/local/lib
ZFP_FLAGS = -lzfp
SZ_INC = /usr/local/include
SZ_LIB = /usr/local/lib
SZ_FLAGS = -lSZ -lz -lzstd
LD_FLAGS = -Wl,--enable-new-dtags -Wl,-rpath=$(SZ_LIB)


# Création de l'exécutable 0-base
$(BIN)/$(V0): $(OBJ)/$(V0)/main.o $(OBJ)/$(V0)/resolution.o $(OBJ)/$(V0)/test-unitaire.o $(OBJ)/$(V0)/affichage.o $(OBJ)/$(V0)/calcul-matriciel.o $(OBJ)/$(V0)/entree-sortie.o
	$(CCP) $(CCPFLAGS) $^ -o $@ -lm

$(OBJ)/$(V0)/main.o: $(SOU)/$(V0)/main.cpp
	$(CCP) $(CCPFLAGS) $(MACRO) -c $< -o $@

$(OBJ)/$(V0)/resolution.o: $(SOU)/$(V0)/resolution.c
	$(CC) $(CCFLAGS) -c $< -o $@

$(OBJ)/$(V0)/test-unitaire.o: $(SOU)/$(V0)/test-unitaire.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/$(V0)/affichage.o: ../../$(FCC)/$(SOU)/affichage.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/$(V0)/calcul-matriciel.o: ../../$(FCC)/$(SOU)/calcul-matriciel.c
	$(CC) $(CCFLAGS) -c $< -o $@

$(OBJ)/$(V0)/entree-sortie.o: ../../$(FCC)/$(SOU)/entree-sortie.c
	$(CC) $(CCFLAGS) -c $< -o $@


# Création de l'exécutable 1-zfp
$(BIN)/$(V1-1): $(OBJ)/$(V1-1)/main.o $(OBJ)/$(V1-1)/resolution.o $(OBJ)/$(V1-1)/compression.o $(OBJ)/$(V1-1)/decompression.o $(OBJ)/$(V1-1)/affichage.o $(OBJ)/$(V1-1)/calcul-matriciel.o $(OBJ)/$(V1-1)/entree-sortie.o
	$(CCP) $(CCPFLAGS) -L$(ZFP_LIB) $^ -o $@ -lm $(ZFP_FLAGS) -Wl,-rpath=$(ZFP_LIB)

$(OBJ)/$(V1-1)/main.o: $(SOU)/$(V1-1)/main.cpp
	$(CCP) $(CCPFLAGS) $(MACRO) -c $< -o $@

$(OBJ)/$(V1-1)/resolution.o: $(SOU)/$(V1-1)/resolution.c
	$(CC) $(CCFLAGS) -I$(ZFP_INC) -c $< -o $@

$(OBJ)/$(V1-1)/compression.o: ../../$(CZF)/$(SOU)/compression.c
	$(CC) $(CCFLAGS) -I$(ZFP_INC) -c $< -o $@

$(OBJ)/$(V1-1)/decompression.o: ../../$(CZF)/$(SOU)/decompression.c
	$(CC) $(CCFLAGS) -I$(ZFP_INC) -c $< -o $@

$(OBJ)/$(V1-1)/affichage.o: ../../$(FCC)/$(SOU)/affichage.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/$(V1-1)/calcul-matriciel.o: ../../$(FCC)/$(SOU)/calcul-matriciel.c
	$(CC) $(CCFLAGS) -c $< -o $@

$(OBJ)/$(V1-1)/entree-sortie.o: ../../$(FCC)/$(SOU)/entree-sortie.c
	$(CC) $(CCFLAGS) -c $< -o $@


# Création de l'exécutable 1-zfp-local
$(BIN)/$(V1-2): $(OBJ)/$(V1-2)/main.o $(OBJ)/$(V1-2)/resolution.o $(OBJ)/$(V1-2)/compression.o $(OBJ)/$(V1-2)/decompression.o $(OBJ)/$(V1-2)/affichage.o $(OBJ)/$(V1-2)/calcul-matriciel.o $(OBJ)/$(V1-2)/entree-sortie.o
	$(CCP) $(CCPFLAGS) -L$(ZFP_LIB) $^ -o $@ -lm $(ZFP_FLAGS) -Wl,-rpath=$(ZFP_LIB)

$(OBJ)/$(V1-2)/main.o: $(SOU)/$(V1-2)/main.cpp
	$(CCP) $(CCPFLAGS) $(MACRO) -c $< -o $@

$(OBJ)/$(V1-2)/resolution.o: $(SOU)/$(V1-2)/resolution.c
	$(CC) $(CCFLAGS) -I$(ZFP_INC) -c $< -o $@

$(OBJ)/$(V1-2)/compression.o: ../../$(CZF)/$(SOU)/compression.c
	$(CC) $(CCFLAGS) -I$(ZFP_INC) -c $< -o $@

$(OBJ)/$(V1-2)/decompression.o: ../../$(CZF)/$(SOU)/decompression.c
	$(CC) $(CCFLAGS) -I$(ZFP_INC) -c $< -o $@

$(OBJ)/$(V1-2)/affichage.o: ../../$(FCC)/$(SOU)/affichage.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/$(V1-2)/calcul-matriciel.o: ../../$(FCC)/$(SOU)/calcul-matriciel.c
	$(CC) $(CCFLAGS) -c $< -o $@

$(OBJ)/$(V1-2)/entree-sortie.o: ../../$(FCC)/$(SOU)/entree-sortie.c
	$(CC) $(CCFLAGS) -c $< -o $@


# Création de l'exécutable 2-sz
$(BIN)/$(V2): $(OBJ)/$(V2)/main.o $(OBJ)/$(V2)/resolution.o $(OBJ)/$(V2)/compression.o $(OBJ)/$(V2)/decompression.o $(OBJ)/$(V2)/affichage.o $(OBJ)/$(V2)/calcul-matriciel.o $(OBJ)/$(V2)/entree-sortie.o
	$(CCP) $(CCPFLAGS) -L$(SZ_LIB) $^ -o $@ -lm -lSZ -lz -lzstd $(LD_FLAGS)

$(OBJ)/$(V2)/main.o: $(SOU)/$(V2)/main.cpp
	$(CCP) $(CCPFLAGS) $(MACRO) -c $< -o $@

$(OBJ)/$(V2)/resolution.o: $(SOU)/$(V2)/resolution.c
	$(CC) $(CCFLAGS) -I$(SZ_INC) -c $< -o $@

$(OBJ)/$(V2)/compression.o: ../../$(CSZ)/$(SOU)/compression.c
	$(CC) $(CCFLAGS) -I$(SZ_INC) -c $< -o $@

$(OBJ)/$(V2)/decompression.o: ../../$(CSZ)/$(SOU)/decompression.c
	$(CC) $(CCFLAGS) -I$(SZ_INC) -c $< -o $@

$(OBJ)/$(V2)/affichage.o: ../../$(FCC)/$(SOU)/affichage.cpp
	$(CCP) $(CCPFLAGS) -c $< -o $@

$(OBJ)/$(V2)/calcul-matriciel.o: ../../$(FCC)/$(SOU)/calcul-matriciel.c
	$(CC) $(CCFLAGS) -c $< -o $@

$(OBJ)/$(V2)/entree-sortie.o: ../../$(FCC)/$(SOU)/entree-sortie.c
	$(CC) $(CCFLAGS) -c $< -o $@


# Variables d'exécution
n = 960
rate = 2
tolerance = 1e-4


# Règles de compilations et exécutions
.PHONY: clean_total clean
$(V0): $(BIN)/$(V0)
$(V1-1): $(BIN)/$(V1-1)
$(V1-2): $(BIN)/$(V1-2)
$(V2): $(BIN)/$(V2)

exe-0-base:
	make clean_total
	make $(V0)
	./$(BIN)/$(V0) \
		../../Recuperation-matrices/$(RES)/Probleme-1-A-$(n).bin \
		../../Recuperation-matrices/$(RES)/Probleme-1-B-$(n).bin \
		$(n) \
		$(RES-CAL)/0-base-C-$(n).bin \
		$(RES-PER)/0-base.csv

exe-1-zfp:
	make clean
	make $(V1-1)
	./$(BIN)/$(V1-1) \
		$(RES-CAL)/0-base-C-$(n).bin \
		../../Compression-zfp/$(RES)/Probleme-1-A_comp-$(n)-$(tolerance).bin \
		../../Compression-zfp/$(RES)/Probleme-1-B_comp-$(n)-$(tolerance).bin \
		$(n) \
		$(tolerance) \
		$(RES-CAL)/1-zfp-C-$(n)-$(tolerance).bin \
		$(RES-PER)/1-zfp.csv

exe-1-zfp-local:
	make clean
	make $(V1-2)
	./$(BIN)/$(V1-2) \
		Donnees/C-exact-$(n).bin \
		../../Compression-zfp/$(RES)/Probleme-1-A_comp-$(n)-$(rate).bin \
		../../Compression-zfp/$(RES)/Probleme-1-B_comp-$(n)-$(rate).bin \
		$(n) \
		$(rate) \
		$(RES-CAL)/1-zfp-local-C-$(n)-$(rate).bin \
		$(RES-PER)/1-zfp-local.csv

exe-2-sz:
	make clean
	make $(V2)
	./$(BIN)/$(V2) \
		Donnees/C-exact-$(n).bin \
		../../Compression-sz/$(RES)/Probleme-1-A_comp-$(n)-$(tolerance).bin \
		../../Compression-sz/$(RES)/Probleme-1-B_comp-$(n)-$(tolerance).bin \
		$(n) \
		$(tolerance) \
		$(RES-CAL)/2-sz-C-$(n)-$(tolerance).bin \
		$(RES-PER)/2-sz.csv

all:
	make $(V0)
	make $(V1-1)
	make $(V1-2)
	make $(V2)

clean_total:
	@test -n "$(RES-CAL)" -a -n "$(RES-PER)" -a -n "$(RES)" -a -n "$(OBJ)" -a -n "$(BIN)" || exit 1
	rm -rf $(RES-CAL)/* $(RES-PER)/* $(RES)/*.csv $(OBJ)/$(V0)/*.o $(OBJ)/$(V1-1)/*.o $(OBJ)/$(V1-2)/*.o $(OBJ)/$(V2)/*.o $(BIN)/*

clean_partiel:
	@test -n "$(RES-PER)" -a -n "$(OBJ)" -a -n "$(BIN)" || exit 1
	rm -rf $(RES-CAL)/*.csv $(OBJ)/$(V0)/*.o $(OBJ)/$(V1-1)/*.o $(OBJ)/$(V1-2)/*.o $(OBJ)/$(V2)/*.o $(BIN)/*

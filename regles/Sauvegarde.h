#pragma once
#include "Plateau.h"

struct DonneesSauvegardees {
    int meilleurScore;
    float tempsInitial;
    int joueurDernier;
};

class Sauvegarde {
public:
    static bool Enregistrer(const DonneesSauvegardees& d, const char* chemin);
    static bool Charger(DonneesSauvegardees& d, const char* chemin);
};
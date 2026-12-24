#include "Sauvegarde.h"
#include <cstdio>

bool Sauvegarde::Enregistrer(const DonneesSauvegardees& d, const char* chemin) {
    FILE* f = fopen(chemin, "w");
    if (!f) return false;
    fprintf(f, "meilleurScore=%d\n", d.meilleurScore);
    fprintf(f, "tempsInitial=%.1f\n", d.tempsInitial);
    fprintf(f, "joueurDernier=%d\n", d.joueurDernier);
    fclose(f);
    return true;
}

bool Sauvegarde::Charger(DonneesSauvegardees& d, const char* chemin) {
    FILE* f = fopen(chemin, "r");
    if (!f) {
        // valeurs par défaut si le fichier n'existe pas
        d.meilleurScore = 0;
        d.tempsInitial = 180.0f;
        d.joueurDernier = 1;
        return false;
    }
    char ligne[128];
    while (fgets(ligne, sizeof(ligne), f)) {
        int v; float t;
        if (sscanf(ligne, "meilleurScore=%d", &v) == 1) d.meilleurScore = v;
        if (sscanf(ligne, "tempsInitial=%f", &t) == 1) d.tempsInitial = t;
        if (sscanf(ligne, "joueurDernier=%d", &v) == 1) d.joueurDernier = v;
    }
    fclose(f);
    return true;
}
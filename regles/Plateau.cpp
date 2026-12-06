#include "Plateau.h"
#include <cstdio>

Plateau::Plateau() : mJoueur(1), mNbPositions(0) {
    Initialiser();
}

void Plateau::Initialiser() {
    for (int y = 0; y < TAILLE; y++)
        for (int x = 0; x < TAILLE; x++)
            mCases[y][x] = Case(0);

    for (int y = 0; y < 4; y++)
        for (int x = 0; x < TAILLE; x++)
            if ((x + y) % 2 != 0) mCases[y][x] = Case(2);

    for (int y = 6; y < TAILLE; y++)
        for (int x = 0; x < TAILLE; x++)
            if ((x + y) % 2 != 0) mCases[y][x] = Case(1);

    mJoueur = 1;
    mNbPositions = 0;

    // Initialisation du temps (180 secondes par défaut)
    mTemps[1] = 180.0f;
    mTemps[2] = 180.0f;
}

bool Plateau::EstDansPlateau(int x, int y) const { return x >= 0 && x < TAILLE && y >= 0 && y < TAILLE; }
Case Plateau::Lire(int x, int y) const { if (!EstDansPlateau(x, y)) return Case(-1); return mCases[y][x]; }
void Plateau::Ecrire(int x, int y, int v) { if (EstDansPlateau(x, y)) mCases[y][x] = Case(v); }
void Plateau::ChangerJoueur() { mJoueur = (mJoueur == 1) ? 2 : 1; }

int Plateau::NbPieces(int joueur) const {
    int n = 0;
    for (int y = 0; y < TAILLE; y++)
        for (int x = 0; x < TAILLE; x++) {
            int v = mCases[y][x].valeur;
            if (joueur == 1 && (v == 1 || v == 3)) n++;
            if (joueur == 2 && (v == 2 || v == 4)) n++;
        }
    return n;
}

bool Plateau::PartieTerminee() const {
    return NbPieces(1) == 0 || NbPieces(2) == 0 || TempsEcoule();
}

// --- Implémentation de la contrainte ---
float Plateau::TempsRestant(int joueur) const {
    if (joueur < 1 || joueur > 2) return 0.0f;
    return mTemps[joueur];
}

void Plateau::PasserLeTemps(float secondes) {
    mTemps[1] -= secondes;
    mTemps[2] -= secondes;
    if (mTemps[1] < 0) mTemps[1] = 0;
    if (mTemps[2] < 0) mTemps[2] = 0;
}

void Plateau::PayerAction(int typeAction) {
    // 1 = deplacement simple, 2 = prise
    float cout = (typeAction == 1) ? 2.0f : 5.0f;
    mTemps[mJoueur] -= cout;
    if (mTemps[mJoueur] < 0) mTemps[mJoueur] = 0;
}

bool Plateau::TempsEcoule() const {
    return mTemps[1] <= 0.0f || mTemps[2] <= 0.0f;
}

unsigned long long Plateau::Hash() const {
    unsigned long long h = 1469598103934665603ULL;
    for (int y = 0; y < TAILLE; y++)
        for (int x = 0; x < TAILLE; x++) {
            h ^= (unsigned long long)mCases[y][x].valeur;
            h *= 1099511628211ULL;
        }
    h ^= (unsigned long long)mJoueur;
    h *= 1099511628211ULL;
    return h;
}

void Plateau::NoterPosition() { if (mNbPositions < 512) mHistorique[mNbPositions++] = Hash(); }
bool Plateau::EstNulle() const {
    unsigned long long h = Hash();
    int compte = 0;
    for (int i = 0; i < mNbPositions; i++) if (mHistorique[i] == h) compte++;
    return compte >= 3;
}

void Plateau::AfficherConsole() const {
    printf("    ");
    for (int x = 0; x < TAILLE; x++) printf("%d ", x);
    printf("\n");
    for (int y = 0; y < TAILLE; y++) {
        printf("%2d  ", y);
        for (int x = 0; x < TAILLE; x++) {
            int v = mCases[y][x].valeur;
            char c = '.';
            if (v == 1) c = 'b'; if (v == 2) c = 'n';
            if (v == 3) c = 'B'; if (v == 4) c = 'N';
            printf("%c ", c);
        }
        printf("\n");
    }
    printf("Joueur : %s | Blancs : %d | Noirs : %d | Temps B: %.0f | Temps N: %.0f\n",
           mJoueur == 1 ? "blanc" : "noir", NbPieces(1), NbPieces(2), mTemps[1], mTemps[2]);
}
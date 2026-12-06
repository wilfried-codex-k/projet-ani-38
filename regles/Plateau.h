#pragma once

const int TAILLE = 10;

struct Case {
    int valeur;
    Case() : valeur(0) {}
    Case(int v) : valeur(v) {}
    bool EstVide()     const { return valeur == 0; }
    bool EstBlanc()    const { return valeur == 1 || valeur == 3; }
    bool EstNoir()     const { return valeur == 2 || valeur == 4; }
    bool EstDame()     const { return valeur == 3 || valeur == 4; }
    bool EstPion()     const { return valeur == 1 || valeur == 2; }
};

struct Position {
    int x;
    int y;
    Position() : x(-1), y(-1) {}
    Position(int col, int lig) : x(col), y(lig) {}
    bool EstValide() const { return x >= 0 && x < TAILLE && y >= 0 && y < TAILLE; }
    bool operator==(const Position &o) const { return x == o.x && y == o.y; }
};

class Plateau {
public:
    Plateau();

    void Initialiser();
    void AfficherConsole() const;

    Case Lire(int x, int y) const;
    void Ecrire(int x, int y, int v);
    bool EstDansPlateau(int x, int y) const;

    int  JoueurCourant() const { return mJoueur; }
    void ChangerJoueur();
    int  NbPieces(int joueur) const;
    bool PartieTerminee() const;

    unsigned long long Hash() const;
    void NoterPosition();
    bool EstNulle() const;

    // --- LA CONTRAINTE : Le temps est la vie ---
    float TempsRestant(int joueur) const;
    void PasserLeTemps(float secondes); // Fait avancer la pendule
    void PayerAction(int typeAction);   // Coût en temps d'un déplacement/prise
    bool TempsEcoule() const;           // Vrai si un joueur a 0 temps

private:
    Case mCases[TAILLE][TAILLE];
    int  mJoueur;
    unsigned long long mHistorique[512];
    int  mNbPositions;

    // Temps en secondes pour chaque joueur (indice 1 et 2)
    float mTemps[3]; 
};
#include "Regles.h"

bool Regles::DeplacementSimpleLegal(const Plateau& p, Position d, Position a) {
    if (!p.EstDansPlateau(d.x, d.y) || !p.EstDansPlateau(a.x, a.y)) return false;
    Case piece = p.Lire(d.x, d.y);
    if (piece.EstVide()) return false;
    if (p.Lire(a.x, a.y).valeur != 0) return false;

    int dx = a.x - d.x;
    int dy = a.y - d.y;
    int joueur = p.JoueurCourant();

    if (piece.EstBlanc() && joueur != 1) return false;
    if (piece.EstNoir()  && joueur != 2) return false;

    if (piece.EstPion()) {
        if (dx != 1 && dx != -1) return false;
        if (piece.EstBlanc() && dy != -1) return false;
        if (piece.EstNoir()  && dy !=  1) return false;
        return true;
    }

    if (piece.EstDame()) {
        if (dx != dy && dx != -dy) return false;
        int pasX = (dx > 0) ? 1 : -1;
        int pasY = (dy > 0) ? 1 : -1;
        int x = d.x + pasX;
        int y = d.y + pasY;
        while (x != a.x || y != a.y) {
            if (p.Lire(x, y).valeur != 0) return false;
            x += pasX;
            y += pasY;
            if (x == a.x && y == a.y) break;
        }
        return true;
    }
    return false;
}

void Regles::AppliquerDeplacement(Plateau& p, Position d, Position a) {
    int piece = p.Lire(d.x, d.y).valeur;
    p.Ecrire(d.x, d.y, 0);
    p.Ecrire(a.x, a.y, piece);
    if (piece == 1 && a.y == 0) p.Ecrire(a.x, a.y, 3);
    if (piece == 2 && a.y == TAILLE - 1) p.Ecrire(a.x, a.y, 4);
    p.PayerAction(1);
    p.ChangerJoueur();
    p.NoterPosition();
}

bool Regles::PriseLegale(const Plateau& p, Position d, Position a) {
    if (!p.EstDansPlateau(d.x, d.y) || !p.EstDansPlateau(a.x, a.y)) return false;
    Case piece = p.Lire(d.x, d.y);
    if (piece.EstVide()) return false;
    if (p.Lire(a.x, a.y).valeur != 0) return false;

    int dx = a.x - d.x;
    int dy = a.y - d.y;
    int joueur = p.JoueurCourant();
    if (piece.EstBlanc() && joueur != 1) return false;
    if (piece.EstNoir()  && joueur != 2) return false;

    if (piece.EstPion()) {
        if (dx != 2 && dx != -2) return false;
        if (dy != 2 && dy != -2) return false;
        int mx = d.x + dx / 2;
        int my = d.y + dy / 2;
        Case milieu = p.Lire(mx, my);
        if (piece.EstBlanc() && !milieu.EstNoir()) return false;
        if (piece.EstNoir()  && !milieu.EstBlanc()) return false;
        return true;
    }

    if (piece.EstDame()) {
        if (dx != dy && dx != -dy) return false;
        int pasX = (dx > 0) ? 1 : -1;
        int pasY = (dy > 0) ? 1 : -1;
        int x = d.x + pasX;
        int y = d.y + pasY;
        int nbAdverses = 0;
        while (x != a.x || y != a.y) {
            Case c = p.Lire(x, y);
            if (!c.EstVide()) {
                bool adverse = (piece.EstBlanc() && c.EstNoir()) ||
                               (piece.EstNoir()  && c.EstBlanc());
                if (!adverse) return false;
                nbAdverses++;
                if (nbAdverses > 1) return false;
            }
            x += pasX;
            y += pasY;
            if (x == a.x && y == a.y) break;
        }
        return nbAdverses == 1;
    }
    return false;
}

void Regles::AppliquerPrise(Plateau& p, Position d, Position a) {
    int piece = p.Lire(d.x, d.y).valeur;
    int dx = a.x - d.x;
    int dy = a.y - d.y;

    Position prise{-1, -1};
    if (piece == 1 || piece == 2) {
        prise = {d.x + dx / 2, d.y + dy / 2};
    } else {
        int pasX = (dx > 0) ? 1 : -1;
        int pasY = (dy > 0) ? 1 : -1;
        int x = d.x + pasX;
        int y = d.y + pasY;
        while (x != a.x || y != a.y) {
            if (p.Lire(x, y).valeur != 0) { prise = {x, y}; break; }
            x += pasX;
            y += pasY;
            if (x == a.x && y == a.y) break;
        }
    }

    p.Ecrire(d.x, d.y, 0);
    if (prise.x != -1) p.Ecrire(prise.x, prise.y, 0);
    p.Ecrire(a.x, a.y, piece);
    if (piece == 1 && a.y == 0) p.Ecrire(a.x, a.y, 3);
    if (piece == 2 && a.y == TAILLE - 1) p.Ecrire(a.x, a.y, 4);
    p.PayerAction(2);
    p.ChangerJoueur();
    p.NoterPosition();
}

int Regles::ScoreJoueur(const Plateau& p, int joueur) {
    int initial = 20;
    int restant = (joueur == 1) ? p.NbPieces(2) : p.NbPieces(1);
    int score = initial - restant;
    return score < 0 ? 0 : score;
}
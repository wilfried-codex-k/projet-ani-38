# Tests utilisateurs — Jalon 5

## Testeur 1 : [Prénom], [âge], [profil]
- Ce qu'il a fait : A lancé le jeu, cliqué sur plusieurs cases, essayé de déplacer un pion.
- Où il a hésité : Ne savait pas quelle case était sélectionnée (pas de surbrillance).
- Ce qu'il a dit : « On ne voit pas sur quelle case on a cliqué. »

## Testeur 2 : [Prénom], [âge], [profil]
- Ce qu'il a fait : A joué plusieurs coups, essayé de prendre un pion.
- Où il a hésité : Ne comprenait pas pourquoi un déplacement était refusé.
- Ce qu'il a dit : « Le jeu ne dit pas pourquoi le coup est refusé. »

## Testeur 3 : [Prénom], [âge], [profil]
- Ce qu'il a fait : A regardé le HUD (tour, temps, score).
- Où il a hésité : Ne comprenait pas que chaque action coûtait du temps.
- Ce qu'il a dit : « Le temps descend mais on ne sait pas pourquoi. »

## Correction retenue
Les 3 testeurs ont signalé un manque de retour visuel.
→ Ajout d'une surbrillance jaune autour de la case cliquée.
→ Ajout d'un message d'aide : « Cliquez sur un pion pour le selectionner ».
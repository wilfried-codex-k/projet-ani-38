# Les dames du carrefour

## Le but
Deux joueurs s'affrontent aux dames sur un damier 10x10, dans un duel où le temps est une ressource vitale.

## Les règles
- Le jeu se joue sur un plateau de 100 cases.
- Les pions avancent en diagonale. La prise est obligatoire, et on doit toujours choisir la rafle qui rapporte le plus de pièces.
- Un pion qui atteint le bout du plateau devient une dame.
- Chaque joueur commence avec une réserve de temps (ex: 3 minutes).
- Le temps s'écoule en permanence.

## La victoire
Un joueur gagne si son adversaire n'a plus de pièces, plus de coups possibles, ou si son temps tombe à zéro.

## La défaite
Un joueur perd s'il n'a plus de pièces, s'il est bloqué, ou si sa pendule atteint 0.

## La contrainte : « le temps est la vie, chaque action en coûte »
Comment mon jeu la respecte : En plus de la pendule de base, chaque action puise directement dans la réserve de temps. Déplacer un pion coûte 2 secondes, effectuer une prise coûte 5 secondes. Le temps n'est pas seulement un chronomètre, c'est le carburant de chaque coup joué.
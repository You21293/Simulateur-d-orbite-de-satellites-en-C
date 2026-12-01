# Simulateur orbital de satellites en C

Petit programme pédagogique qui calcule et compare les orbites circulaires de quatre satellites autour de la Terre.

## Fonctionnalités

- Demande le nom, l'altitude, la masse et l'angle initial de quatre satellites.
- Calcule leur vitesse orbitale circulaire et leur période à partir de la gravitation newtonienne.
- Affiche l'angle théorique toutes les dix minutes pendant une heure.
- Calcule les distances entre les positions initiales des satellites et signale celles qui sont à moins de 50 km.

Les noms saisis ne peuvent pas contenir d'espaces. Les altitudes sont en kilomètres, les masses en kilogrammes et les angles en degrés.

## Compilation et lancement

Avec GCC et une implémentation C99 :

```sh
gcc -std=c99 -Wall -Wextra -pedantic simulation_satellite.c -lm -o simulateur
./simulateur
```

Sous Windows, lance `simulateur.exe` après compilation avec un compilateur C compatible C99.

## Modèle et limites

Le programme suppose des orbites circulaires coplanaires et un champ gravitationnel terrestre sphérique. Il ne fait pas d'intégration numérique de la trajectoire : la position angulaire est déduite de la période orbitale calculée.

La distance n'est comparée qu'aux positions initiales. L'alerte à 50 km est un indicateur pédagogique et ne prédit pas une collision future. Les captures du dépôt illustrent des entrées et sorties du programme; elles ne valident pas la précision d'un modèle opérationnel.

## Fichiers

- `simulation_satellite.c` : programme en C.
- Les fichiers PNG : captures d'écran d'exemples.

## Checklist

- [x] Vérifier les saisies numériques et limiter la taille du nom.
- [x] Inclure l'angle initial dans l'évolution affichée.
- [x] Aligner la description du README sur le modèle implémenté.
- [ ] Calculer la distance minimale sur toute la durée simulée.
- [ ] Ajouter des tests automatisés pour les fonctions orbitales.

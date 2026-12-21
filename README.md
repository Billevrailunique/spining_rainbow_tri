# Spining Rainbow Tri

inspired by Tsoding's ["Terminal is All You Need"](https://www.youtube.com/watch?v=hKXsGZGeOic)

Un polygone arc-en-ciel qui tourne sur lui même ?

Que demande le peuple ?

écrit en C.

# Compilation
avec gcc : 
```bash
$ gcc main.c -lm
```

# Exécution
```bash
$ ./a.out
```

# Perspective

1. Math moi ça

Ce projet utilise pas mal de concept mathématique qui peuvent paraître obscure.
Il serait intéréssant d'écrire un petit programme dans un Proof Assisted by Computer qui breakdown pas à pas la logique.

2. Oopsiii~

Quelques petits caractères qui n'ont pas la couleur voulu peuvent apparaître.
C'est sans doute un problème de float à tout cassé et overall, le rendu est satisfaisant mais bon. Dans un monde idéal, il faudrait s'en occuper.

3. Interpolation

Pour l'instant, ce projet utilise les Mean Values Coordinates pour calculer la couleur d'un point du polygone. Le rendu donne des couleurs qui se mélange progressivement et tendent vers un bruit gris lorsqu'on augmente la taille.
Laisser le choix à l'utilisateur de ce qu'il veut comme dégradé (à quelle vitesse aussi) peut être un choix intéréssant.  

# Ce que ce projet m'a apporté

- p'tit rappel d'algèbre linéaire et de coordonnées barycentrique
- Introduction aux Mean Values Coordinates et à l'interpolation de couleur
- Introduction aux caractères d'échappement ANSI

cf [List of ANSI color escape sequences](https://stackoverflow.com/questions/4842424/list-of-ansi-color-escape-sequences)

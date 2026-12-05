# Plateforme de défis:

Plateforme web contenant 5 jeux codés en C et compilés en **WebAssembly** avec **Emscripten**

## Auteurs : Mhedhbi Mohamed Riadh / Louay Farjallah classe II1F

## Les jeux:

### Mastermind 
#### Principe: Trouver Deviner une séquence secrète de nombres en minimum d'essais
#### Structure de données: Tableaux

### Le compte est bon 
#### Principe:
Trouver une combinaison d'opérations pour atteindre un nombre cible
#### Structure de données:
Tableaux
### Course de robot 
#### Principe:
Trouver le chemin le plus court dans un labyrinthe
#### Structure de données:
Matrice 2D 
### Tri Ultime
#### Principe:
Trier un tableau avec des contraintes spécifiques: niveau 1 tri croissant , niveau 2 tri avec une contrainte (pair/impair/pair... avec les airs sont triés un trie croissant et les impaires sont triées un tri décroissant)
#### Structure de données:
Pile et File avec liste chainée

### Deviner le nombre 
#### Principe:
Trouver un nombre secret entre 1 et 1000 (avec des indices "très petit" ou très grand")
#### Structure de données:
Arbre binaire de recherche 

## Les taches supplémentaires:

### Tache 1:
Ajouter des niveaux de difficultés a deux jeux 
Mastermind : 1 facile (3 chiffres), 2 moyen (4 chiffres), 3 difficile (5 chiffres).
Tri : 1 normal (ordre croissant), 2 impossible (pairs croissants et impairs décroissants en alternance).

### Tache 2:
Un autre jeu Deviner le nombre 


## Fonctionnement 
La logique de chaque jeu est écrite en C.Les fonctions appelées depuis la page sont marquées EMSCRIPTEN_KEEPALIVE.
Emscripten compile le C en WebAssembly (.wasm) et génère un fichier .js qui le charge.
Chaque jeu est compilé séparément : il a son propre .js et son propre .wasm.
score.js additionne les points de chaque victoire et les stocke dans le localStorage du navigateur, ce qui permet de garder le score total d'une page à l'autre.

## Compilation

```
emcc src/devinette.c  -O2 -o docs/devinette.js  -sEXPORTED_RUNTIME_METHODS=cwrap
emcc src/mastermind.c -O2 -o docs/mastermind.js -sEXPORTED_RUNTIME_METHODS=cwrap
emcc src/jeu_grille.c -O2 -o docs/jeu_grille.js -sEXPORTED_RUNTIME_METHODS=cwrap
emcc src/tri.c        -O2 -o docs/tri.js        -sEXPORTED_RUNTIME_METHODS=cwrap
emcc src/compte.c     -O2 -o docs/compte.js     -sEXPORTED_RUNTIME_METHODS=cwrap
```

## Lancer la plateforme en local

```
python3 -m http.server 8000 --directory docs
```

Puis ouvrir http://127.0.0.1:8000/ dans le navigateur.





# terminal snake
Projet C++ (prog & algo) S1 E3 IMAC
Thuy Hang Nguyen

### Organisation du code
Position (.hpp et .cpp)

Snake (.hpp et .cpp)
- enum Direction
- struct Snake + méthodes : obtenir le prochain position de la tête *getNextStep()*, déplacer le serpent par une case *moveOneStep()*, changer la direction *setDirection()*, initialiser le serpent pour rejouer sans quitter *reset()*

Grid (.hpp et .cpp)
- struct Grid + méthodes : savoir si une position donnée est un mur *isWall()*, dessiner le plateau, le serpent et la nourriture *draw()*, générer de la nourriture *spawnFood()*

main.cpp
- enum GameState
- les niveaux avec murs internes (sous forme de texte)
- logique du jeu (détection des collisions, les entrée du joueur, affichage du jeu, passage entre des écrans)

### Améliorations
Ajouter des murs internes et des niveaux
- Implémentation : chaque niveau est prédéfini sous forme de texte, où chaque ligne correspond à une ligne du plateau. ce niveau est passé dans une paramètre optionnelle (map) dans Grid constructor.

Pause
- Implémentation : le serpent se déplace seulement si le jeu n'est pas mis en pause (pause = false).


### Quelques problèmes rencontré pendant le projet :
1. nourriture respawn tous les frames
- solution : appel à la fonction spawn_food dans main() et pas draw()
2. déplacement du snake ne fonctionnait pas
- solution : passer Snake de class --> struct, 
3. mauvais choix de répresentation de la grille
- de bas, la grille ne stocke que son longueur et hauteur --> il a fallu changer pour implémenter les murs internes
- solution : stocker tout la grille dans un vector + conversion entre coordonées (x,y) de position et index (x = i%width, y = i/width)
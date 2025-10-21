Projet de recherche de chemin dans le métro
Compilation

Pour compiler le programme, utilisez gcc :

gcc -o dijkstra dijkstra.c

Cela génère un exécutable nommé dijkstra.
Exécution

Pour exécuter le programme :

./dijkstra

Assurez-vous que le fichier metroparis.txt se trouve dans le même répertoire que l'exécutable.
Fonctions principales

    Trouver un chemin entre deux stations avec l'algorithme de Dijkstra.
    Charger le fichier .txt contenant les stations.
    Ajouter les stations au graphe.

Utilisation

Grâce au menu, vous pouvez consulter les différents noms de stations.

Les espaces contenus dans les noms des stations sont remplacés par des tirets du bas (_) et il n'y a pas de caractères spéciaux. Exemple :

    Barbès Rochechouart devient Barbes_Rochechouart

Le temps de trajet et les changements de ligne n'impactent pas le calcul, car ce n'est pas un graphe pondéré.

Le code indique un chemin linéaire. Bien que les changements de ligne soient pris en compte dans le graphe, ils ne sont pas affichés dans le résultat.
Exemple d'utilisation

Entrez la station de départ : Opera  
Entrez la station d'arrivée : Barbes_Rochechouart  

Le chemin le plus court entre Opera et Barbes_Rochechouart est :  
Opera -> Chaussee_d'Antin_La_Fayette -> Le_Peletier -> Cadet -> Poissonniere -> Gare_de_l'Est -> Gare_du_Nord -> Barbes_Rochechouart  


TAHRI SHAHINE L2-A

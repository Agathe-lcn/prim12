import numpy as np
import matplotlib.pyplot as plt

# Lecture du fichier .txt contenant les données générées par la fonction C
n_values = []
probs_empiriques = []

with open('/home/candice/Documents/ensiie/s2/projet/a.txt', 'r') as f:
    for line in f:
        # Supposons que chaque ligne est de la forme "n;P_approx_2_1"
        # On divise la ligne en deux valeurs en utilisant le point-virgule comme séparateur
        n, prob = line.split(';')
        n_values.append(int(n))
        probs_empiriques.append(float(prob))

# Convertir les listes en arrays numpy pour faciliter les calculs
n_values = np.array(n_values)
probs_empiriques = np.array(probs_empiriques)

# Paramètres pour la loi théorique
C1_1, C1_2 = 1, 2
C2_1, C2_2 = 2, 3

# Cette fonction retourne la probabilité conditionnelle théorique
def P_theorique(C1_1, C1_2, C2_1, C2_2):
    return 1/3

P_theorique_value = P_theorique(C1_1, C1_2, C2_1, C2_2)

# Tracer le nuage de points
plt.figure(figsize=(10, 6))

# Tracer le nuage de points P_approx_2_1_main(2,3,1,2,n)
plt.scatter(n_values, probs_empiriques, label='P_approx_2_1_main(2,3,1,2,n)', color='b', s=1)

# Ajouter la droite horizontale représentant la probabilité théorique
plt.axhline(y=P_theorique_value, color='r', linestyle='--', label=f'théorie P=1/3')

# Définir les limites des axes
plt.xlim(-500, max(n_values)+500)  
# L'axe des x commence avant 0 pour que l'on puisse voir les premières valeurs 
# et s'étend jusqu'à la valeur maximale de n
plt.ylim(min(probs_empiriques)-0.01,max(probs_empiriques)+0.01)  
# le 0.01 permet de bien distinguer les valeurs aux extrémités


# Ajouter des labels et une légende
plt.title("Probabilité que la main du Joueur 2 soit (2;3) sachant que la main du Joueur 1 est (1;2)")
plt.xlabel("n le nombre de tirages")
plt.ylabel("Probabilité que le joueur 2 tire les cartes 2,3")
plt.legend()

# Afficher le graphique
plt.show()

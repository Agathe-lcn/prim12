import numpy as np
import matplotlib.pyplot as plt

# Lecture du fichier .txt contenant les données générées par la fonction C
n_values = []
P_approx_1_main = []

with open('/home/alix.blondellarougery/projet/c4.txt', 'r') as f:
    for line in f:
        # Supposons que chaque ligne est de la forme "n;P_approx_2_1"
        # On divise la ligne en deux valeurs en utilisant le point-virgule comme séparateur
        for line in f:
            if ';' in line:  # Ne traite que les lignes contenant un point-virgule
                n, prob = line.strip().split(';')
                n_values.append(int(n))
                P_approx_1_main.append(float(prob))

        n_values.append(int(n))
        P_approx_1_main.append(float(prob))

# Convertir les listes en arrays numpy pour faciliter les calculs
n_values = np.array(n_values)
P_approx_1_main = np.array(P_approx_1_main)

# Paramètres pour la loi théorique
C1_1, C1_2 = 1, 2

# Cette fonction retourne la probabilité conditionnelle théorique
def P_theorique(C1_1, C1_2):
    return 4/15

P_theorique_value = P_theorique(C1_1, C1_2)

# Tracer le nuage de points
plt.figure(figsize=(10, 6))

# Tracer le nuage de points P_approx_2_1_main(2,3,1,2,n)
plt.scatter(n_values, P_approx_1_main, label='P_approx_1_main(1,2,n)', color='b', s=1)

# Ajouter la droite horizontale représentant la probabilité théorique
plt.axhline(y=P_theorique_value, color='r', linestyle='--', label=f'théorie P=4/15')

# Définir les limites des axes
plt.xlim(-500, max(n_values)+500)  
# L'axe des x commence avant 0 pour que l'on puisse voir les premières valeurs 
# et s'étend jusqu'à la valeur maximale de n
plt.ylim(min(P_approx_1_main)-0.01,max(P_approx_1_main)+0.01)  
# le 0.01 permet de bien distinguer les valeurs aux extrémités


# Ajouter des labels et une légende
plt.title("Probabilité que la main du Joueur 1 soit (1;2)")
plt.xlabel("n le nombre de tirages")
plt.legend()

# Afficher le graphique
plt.show()

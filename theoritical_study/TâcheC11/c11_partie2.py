import matplotlib.pyplot as plt
import pandas as pd

def tracer_nuages_et_droite(fichier):
    # Lire le fichier avec le séparateur ";"
    data = pd.read_csv(fichier, sep=";")
    
    # Extraire les colonnes nécessaires
    n = data["n"]
    p_approx = data["P_approx_2_main(2,3,n)"]
    p_approx_alter = data["P_approx_2_main_alter(2,3,n)"]

    # Créer la figure
    plt.figure(figsize=(8,6))
    
    # Tracer les deux nuages de points
    plt.scatter(n, p_approx, label="P_approx_2_main(2,3,n)", color="blue", s=20)
    plt.scatter(n, p_approx_alter, label="P_approx_2_main_alter(2,3,n)", color="red", s=20)
    
    # Tracer la droite horizontale y = 4/15
    y = 4/15
    plt.axhline(y=y, color="green", linestyle="--", label="y = 4/15")
    
    # Ajouter titres et légende
    plt.xlabel("n")
    plt.ylabel("Valeur Approximée")
    plt.title("Nuage de points et droite horizontale")
    plt.legend()
    plt.grid(True)
    plt.show()

tracer_nuages_et_droite("c11_partie2.txt")

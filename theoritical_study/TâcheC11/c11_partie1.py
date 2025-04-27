import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

def tracer_histogrammes(fichier):
    # Lecture du fichier CSV
    data = pd.read_csv(fichier, sep=';')

    # Extraction des colonnes
    abscisses = data["(i',j')"].values  # On prend juste les valeurs du label
    hist1 = data["P_approx_2(n)"].values
    hist2 = data["P_approx_2_alter(n)"].values

    # Troisième histogramme avec les valeurs théoriques
    hist3 = np.array([1/15, 4/15, 1/15, 4/15, 4/15, 1/15])

    # Préparation des positions
    bar_width = 0.25
    indices = np.arange(len(abscisses))

    plt.figure(figsize=(10,6))

    # Tracer les barres côte à côte
    plt.bar(indices - bar_width, hist1, width=bar_width, label="P_approx_2(n)")
    plt.bar(indices, hist2, width=bar_width, label="P_approx_2_alter(n)")
    plt.bar(indices + bar_width, hist3, width=bar_width, label="Valeurs théoriques")

    # Axe x avec les vrais labels
    plt.xlabel("(i',j')")
    plt.ylabel("Valeurs")
    plt.title("Histogrammes des valeurs approximées et théoriques")
    plt.xticks(indices, abscisses, rotation=45)
    plt.legend()
    plt.tight_layout()
    plt.show()

tracer_histogrammes('c11_partie1.txt')

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# 1. Charger ton CSV de la forêt de base
df = pd.read_csv("output/foret_base_arbres.csv", sep=";", comment="#")

# Les 3 variables demandées (rameaux = nombre de noeuds)
colonnes = ["rameaux", "cime", "extension"]

# 2. Calculer espérance, variance, écart-type et probabilités
for col in colonnes:
    x = df[col]
    E = np.mean(x)
    V = np.var(x, ddof=0)   #ddof=0 : loi exacte sur les 500 arbres
    sigma = np.std(x, ddof=0)
    p_sup = np.mean(x > E)
    p_ecart = np.mean(np.abs(x - E) > sigma)
    print(f"{col:10s} | E = {E:.2f} | P(X>E) = {p_sup:.3f} | P(|X-E|>sigma) = {p_ecart:.3f}")


# 3. Tracer et sauvegarder les 3 histogrammes
fig, axes = plt.subplots(1, 3, figsize=(14, 4))
for ax, col in zip(axes, colonnes):
    ax.hist(df[col], bins=25, density=True, edgecolor="white")
    ax.axvline(df[col].mean(), color="red", linestyle="--", label="Espérance")
    ax.set_title(col)
    ax.set_ylabel("Densité")
    ax.legend()

plt.tight_layout()
plt.savefig("output/fig1_lois.png", dpi=150)
plt.show()
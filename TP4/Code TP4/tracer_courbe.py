import csv
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker

tailles = []
temps_ms = []

# 1. Lecture des colonnes N et Temps_Erdos_ms depuis le fichier CSV exporté par le programme C
with open("complexite_tp4.csv", mode="r", encoding="utf-8") as fichier:
    lecteur = csv.DictReader(fichier)
    for ligne in lecteur:
        tailles.append(int(ligne["N"]))
        temps_ms.append(float(ligne["Temps_Erdos_ms"]))

# 2. Création du graphique unique en repère semi-logarithmique (X log, Y linéaire)
fig, ax = plt.subplots(figsize=(7, 4.5))

ax.plot(
    tailles,
    temps_ms,
    marker="o",
    linewidth=2,
    markersize=7,
    color="#1f77b4",
    label="Welsh-Powell — Erdős-Rényi G(N, p=0.10)",
)

# 3. Configuration des axes (abscisse logarithmique, ordonnée linéaire)
ax.set_xscale("log")
ax.set_xticks(tailles)
ax.set_xticklabels([f"{n:,}".replace(",", " ") for n in tailles])
ax.xaxis.set_minor_formatter(ticker.NullFormatter())

ax.set_xlabel("Taille du graphe N (échelle logarithmique)", fontsize=11)
ax.set_ylabel("Temps de calcul CPU (ms)", fontsize=11)
ax.set_title("Temps d'exécution de Welsh-Powell en fonction de N", fontsize=12, fontweight="bold")
ax.grid(True, which="major", linestyle="--", alpha=0.6)
ax.legend(loc="upper left")

# 4. Annotation des valeurs exactes pour garder les petits paliers lisibles
for x, y in zip(tailles, temps_ms):
    decalage_y = 10 if y < max(temps_ms) * 0.9 else -16
    align_h = "center" if x < max(tailles) else "right"
    ax.annotate(
        f"{y:.3f} ms" if y < 1 else f"{y:.1f} ms",
        xy=(x, y),
        xytext=(0, decalage_y),
        textcoords="offset points",
        ha=align_h,
        fontsize=9,
        fontweight="bold",
    )

# 5. Sauvegarde au format PNG
plt.tight_layout()
plt.savefig("courbe_complexite_tp4.png", dpi=300)
plt.show()
#!/usr/bin/env python3
"""Simulation stochastique 3x3 au voisinage d'un point exceptionnel d'ordre 3 (EP3).

J(eps) = N + eps * E, N = bloc de Jordan nilpotent 3x3 ; les valeurs propres se separent en eps^(1/3).
Z_R(t) ci-dessous est un INDICATEUR PROXY (z-score du logarithme du conditionnement) :
a remplacer par le diagnostic de courbure de Fisher-Rao du manuscrit.
"""
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

rng = np.random.default_rng(20261229)
N = np.diag([1.0, 1.0], k=1)
E = np.zeros((3, 3)); E[2, 0] = 1.0

eps = np.logspace(-8, -2, 60)
split = np.array([np.max(np.abs(np.linalg.eigvals(N + e * E))) for e in eps])
slope = np.polyfit(np.log10(eps), np.log10(split), 1)[0]

T = 400
logcond = np.empty(T)
for t in range(T):
    e = 1e-4 * (1.0 + 0.5 * np.sin(2 * np.pi * t / T))
    J = N + e * E + 1e-6 * rng.standard_normal((3, 3))
    V = np.linalg.eig(J)[1]
    logcond[t] = np.log10(np.linalg.cond(V))
zr = (logcond - logcond.mean()) / logcond.std()

fig, (a1, a2) = plt.subplots(1, 2, figsize=(10, 4))
a1.loglog(eps, split, label="max |lambda|")
a1.loglog(eps, eps ** (1 / 3), "--", label=r"$\epsilon^{1/3}$")
a1.set_xlabel(r"$\epsilon$"); a1.set_title("Separation spectrale EP3"); a1.legend()
a2.plot(zr); a2.axhline(-3.5, color="r", linestyle="--", label="seuil -3,5")
a2.set_xlabel("t"); a2.set_ylabel("Z (proxy)"); a2.set_title("Indicateur proxy"); a2.legend()
fig.tight_layout()
fig.savefig("audit_ep3_ricci_chameleon.pdf")
print("pente log-log de la separation spectrale : %.3f (attendu ~ 1/3)" % slope)

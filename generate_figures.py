#!/usr/bin/env python3
"""Figures vectorielles : (a) plan (Tr J, det J) et (b) erreur de l'approximation rationnelle de Omega^(-7/3)."""
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(10, 4))

# (a) Frontieres spectrales exactes d'une matrice 2x2 reelle : Tr = 0 et discriminant nul (det = Tr^2 / 4)
tr = np.linspace(-3, 3, 400)
ax1.plot(tr, tr**2 / 4, label=r"EP2 : $\det = \mathrm{Tr}^2/4$")
ax1.axvline(0.0, linestyle="--", label=r"$\mathrm{Tr}(J)=0$")
# Trajectoire qualitative illustrative (NON derivee) : dilution de rho_b(z) ~ (1+z)^3
z = np.linspace(5, 0, 200)
rho = (1 + z) ** 3 / (1 + 5) ** 3
ax1.plot(-2.5 * rho + 0.2, 0.2 + 1.8 * rho**0.5 * (1 - rho), "k:", label="trajectoire illustrative")
ax1.set_xlabel(r"$\mathrm{Tr}(J)$")
ax1.set_ylabel(r"$\det(J)$")
ax1.set_title("(a) Frontieres spectrales")
ax1.legend(fontsize=8)

# (b) Erreur relative de 0.5*(O^-2 + O^-3) par rapport a O^(-7/3) sur [0.1, 10]
om = np.logspace(-1, 1, 400)
approx = 0.5 * (om**-2 + om**-3)
exact = om ** (-7.0 / 3.0)
rel = approx / exact - 1.0
ax2.semilogx(om, rel)
ax2.axhline(0.0, color="k", linewidth=0.5)
ax2.set_xlabel(r"$\Omega$")
ax2.set_ylabel("erreur relative signee")
ax2.set_title(r"(b) $\frac{1}{2}(\Omega^{-2}+\Omega^{-3})$ vs $\Omega^{-7/3}$")

fig.tight_layout()
fig.savefig("phase_diagram_and_sensitivity.pdf")
print("erreur relative min/max sur [0.1, 10] : %.3f / %.3f" % (rel.min(), rel.max()))

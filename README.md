# Non-Stœchiométrie Cosmologique Baryons / Trous Noirs, Équilibre MHD Saturé et Audit Caméléon (EP3 / SCCI-2026)

[![ORCID](https://img.shields.io/badge/ORCID-0009--0002--1443--7599-a6ce39?logo=orcid&logoColor=white)](https://orcid.org/0009-0002-1443-7599)
[![Verification](https://img.shields.io/badge/Frama--C%2FWP-v%C3%A9rification%20partielle-orange)](#4-v%C3%A9rification-formelle-et-ex%C3%A9cution)
[![Code](https://img.shields.io/badge/code-MIT-blue)](#6-licences)
[![Manuscrit](https://img.shields.io/badge/manuscrit-CC%20BY%204.0-lightgrey)](https://creativecommons.org/licenses/by/4.0/)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25768956.svg)](https://doi.org/10.5281/zenodo.25768956)
[![DOI v0.3.0](https://zenodo.org/badge/DOI/10.5281/zenodo.25797871.svg)](https://doi.org/10.5281/zenodo.25797871)

* **Auteur :** Mohamed Nour Kayad
* **Affiliation :** Ministère de l'Éducation nationale et de la Formation professionnelle (MENFOP), République de Djibouti
* **ORCID :** [0009-0002-1443-7599](https://orcid.org/0009-0002-1443-7599)
* **Date :** Décembre 2026

---

## 1. Résumé du dépôt

Ce dépôt rassemble le manuscrit LaTeX unifié, les scripts numériques et le noyau C99 **annoté ACSL (vérification partielle sous Frama-C / WP)** dédiés à l'étude de la **non-stœchiométrie cosmologique** entre la densité baryonique ($\Omega_b$) et la densité totale des trous noirs ($\Omega_{\text{BH}}$, sans distinction d'origine) sous contrainte de **Réalisabilité Physique (PRA)**.

L'architecture articule explicitement deux niveaux :
1. **Résultats analytiques dérivés :** expression locale (forme explicite en cours de rédaction) du couplage magnétique $\alpha_{\text{MHD}}(\beta_{\text{crit}})$ à partir de la contrainte de cisaillement de Maxwell, diagonalisation canonique d'une fonction de Lyapunov ($\dot{V} < 0$) et conditions spectrales de coalescence modale ($\text{EP2}$ / $\text{EP3}$) dans le plan $(\mathrm{Tr}(\mathbf{J}), \det(\mathbf{J}))$.
2. **Hypothèses de fermeture en champ moyen (*mean-field*) et extension conforme :** transposition du taux d'accrétion local vers le bilan cosmologique global ($\nu_{\text{coll}} \propto \rho_b \propto (1+z)^3$), couplage caméléon $`\tilde{g}_{\mu\nu} = \Omega^2(\Phi)g_{\mu\nu}`$ (EP3), diagnostic géométrique par courbure scalaire de Ricci de Fisher-Rao ($Z_R(t) < -3{,}5$) et garde-fou d'abstention déterministe.

---

## 2. Arborescence du dépôt

```text
.
├── main.tex                          # Manuscrit LaTeX unifié
├── main.pdf                          # Manuscrit compilé (généré via make pdf)
├── generate_figures.py               # Figures : frontières spectrales et erreur de l'approximation rationnelle
├── audit_ep3_ricci.py                # Simulation stochastique 3x3 (EP3) et indicateur Z_R(t)
├── phase_diagram_and_sensitivity.pdf # Figure générée par generate_figures.py
├── audit_ep3_ricci_chameleon.pdf     # Figure générée par audit_ep3_ricci.py
├── scci_mhd_chameleon_kernel.h       # Constantes, codes de statut et prototypes du noyau
├── scci_mhd_chameleon_kernel.c       # Noyau C99 / ACSL (sans stdio ni pow) pour Frama-C / WP
├── test_harness.c                    # Harnais de tests unitaires et par lot (isolé du noyau WP)
├── Makefile                          # Chaîne : tests, WP horodaté, figures, PDF, ENV.txt, SHA-256
├── framac_wp_audit.log               # Journal brut horodaté de vérification WP (généré)
├── ENV.txt                           # Versions d'environnement (généré)
├── SHA256SUMS.txt                    # Manifeste d'intégrité (généré)
├── CITATION.cff                      # Métadonnées de citation
├── LICENSE                           # Double licence : MIT (code) et CC-BY-4.0 (manuscrit)
├── .gitignore
└── README.md
```

---

## 3. Statut épistémologique et discipline de gouvernance

Conformément aux règles de traçabilité du cadre **SCCI-2026**, ce dépôt distingue les résultats analytiques des postulats de fermeture et des approximations numériques :

* **Résultats analytiques dérivés :**
  * Expression locale de $\alpha_{\text{MHD}}(\beta_{\text{crit}})$ issue de la composante $T^{r\phi}_{\text{Max}}$ du tenseur de Maxwell (forme explicite à compléter dans le manuscrit).
  * Diagonalisation de $\dot{V}$ par le poids canonique $w_\beta = \frac{\kappa_{s\beta}}{k_B^2\kappa_{\beta s}}$ et conditions spectrales de coalescence $\text{EP2}$ / $\text{EP3}$.
* **Hypothèses de fermeture en champ moyen (*mean-field*) :**
  * Identification de l'échelle dynamique d'effondrement au temps de Hubble $H(z)^{-1}$, absorption du facteur de remplissage volumique dans le paramètre libre $\epsilon_{\text{geom}}$, et interprétation de $\nu_{\text{coll}}$ comme taux effectif d'isotropisation cinétique lorsque le libre parcours moyen dépasse l'échelle du système ($\lambda_{\text{mfp}} > L$).
* **Approximation rationnelle de travail (noyau C99) :**
  * Dans `scci_mhd_chameleon_kernel.c`, le facteur conforme $\Omega^{-7/3}$ est remplacé par la moyenne rationnelle $\frac{1}{2}(\Omega^{-2} + \Omega^{-3})$ sur $\Omega \in [0{,}1,\,10]$ afin d'éviter l'appel transcendant `pow()` dans les solveurs SMT ; il s'agit d'une approximation de travail et non d'un encadrement strict (l'erreur relative est tracée dans `phase_diagram_and_sensitivity.pdf`, panneau `(b)`).
* **Noyau et indicateur proxy :**
  * Le noyau expose des garde-fous d'abstention (entrées non finies ou hors domaine, $v_A^2 \ge c^2$) ; l'indicateur $Z_R(t)$ de `audit_ep3_ricci.py` est un proxy à remplacer par le diagnostic de Fisher-Rao du manuscrit.
* **Trajectoire illustrative :**
  * Dans le panneau `(a)` de `phase_diagram_and_sensitivity.pdf`, les frontières spectrales ($\mathrm{Tr}(\mathbf{J})=0$ et ligne $\text{EP2}$) sont exactes, tandis que la trajectoire cosmologique est une paramétrisation qualitative illustrative de la dilution de $\rho_b(z)$.
* **Comptabilité des preuves formelles :**
  * Aucun chiffre de preuve n'est rapporté avant exécution effective du `Makefile` sur ce noyau. Les buts `Unknown` ou `Timeout` (`-wp-model "Typed+float"`) sont horodatés et conservés dans `framac_wp_audit.log`, sans jamais être comptabilisés comme prouvés.
  * **Résultat exécuté (v0.3.0) :** `make test` : tous les tests passent. `make wp` (Frama-C 33.0, WP, `Typed+float`, Alt-Ergo 2.6.2 et Z3 4.8.12, délai 60 s) : **65 buts prouvés sur 66** ; le but restant (`assert_rte_is_nan_or_infinite_6`, garde de non-finitude) est en timeout et n'est pas comptabilisé comme prouvé. Journal : `wp_65_66.log`. Domaine de validité : ρ_b ∈ [1e-100 ; 1e100] kg/m³, |B| ≤ 1e100 T, Ω ∈ [0,1 ; 10] ; abstention hors domaine. Version archivée : [10.5281/zenodo.25797871](https://doi.org/10.5281/zenodo.25797871).

---

## 4. Vérification formelle et exécution

### Chaîne d'outils de référence (`ENV.txt`)
* **Compilateur C99 :** `gcc` (`-std=c99 -Wall -Wextra -Werror -O2`)
* **Plateforme de vérification formelle :** `Frama-C 33.0` avec `Why3 1.8.2`
* **Prouveurs SMT épinglés :** `Alt-Ergo 2.6.2` (`alt-ergo:2.6.2`) et `Z3 4.8.12` (`z3:4.8.12`)
* **Calcul scientifique & PDF :** `Python 3.9+` (`numpy`, `matplotlib`) et `pdflatex` (`amsmath`, `amssymb`, `amsthm`, `booktabs`, `hyperref`, `graphicx`, `babel`)

### Exécution

~~~~bash
make test       # tests dynamiques C99 stricts
make wp         # audit Frama-C / WP horodaté -> framac_wp_audit.log
make figures    # figures vectorielles
make pdf        # main.pdf
make all        # chaîne complète + ENV.txt + SHA256SUMS.txt
~~~~

---

## 5. Citation

~~~~bibtex
@misc{kayad_2026_mhd_bh_chameleon,
  author = {Kayad, Mohamed Nour},
  title  = {Non-St{\oe}chiom{\'e}trie Cosmologique Baryons / Trous Noirs, {\'E}quilibre MHD Satur{\'e} et Audit Cam{\'e}l{\'e}on (EP3 / SCCI-2026)},
  year   = {2026},
  month  = dec,
  doi    = {10.5281/zenodo.25768956},
  note   = {ORCID: 0009-0002-1443-7599. Cadre SCCI-2026 (noyau C99 annot{\'e} ACSL, v{\'e}rification partielle)}
}
~~~~

---

## 6. Licences

* **Code source (`*.c`, `*.h`, `*.py`, `Makefile`) :** Licence **MIT** (`MIT`).
* **Manuscrit et documentation (`main.tex`, `*.pdf`, `README.md`) :** Licence **Creative Commons Attribution 4.0 International** (`CC-BY-4.0`).

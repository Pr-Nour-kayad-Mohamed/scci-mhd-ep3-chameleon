#include <stdio.h>
#include "scci_mhd_chameleon_kernel.h"

static int failures = 0;

static double absd(double x) { return x < 0.0 ? -x : x; }

static void check(int cond, const char *name)
{
    if (cond) { printf("PASS  %s\n", name); }
    else      { printf("FAIL  %s\n", name); failures++; }
}

int main(void)
{
    volatile double zero = 0.0;
    double nan_v = zero / zero;
    double inf_v = 1.0 / zero;
    double out = -1.0;
    double expected;

    /* Nominal */
    check(scci_audit_mhd_chameleon_step(1e-20, 1e-6, 1.0, &out) == SCCI_OK, "nominal: statut OK");
    expected = ((1e-6 * 1e-6) / (SCCI_MU0 * 1e-20)) / SCCI_C_LIGHT_SQ;
    check(absd(out - expected) <= 1e-12 * expected, "nominal: valeur (omega = 1, facteur = 1)");

    /* Entrees invalides */
    check(scci_audit_mhd_chameleon_step(nan_v, 1e-6, 1.0, &out) == SCCI_ABSTAIN_INPUT, "rho NaN");
    check(scci_audit_mhd_chameleon_step(1e-20, nan_v, 1.0, &out) == SCCI_ABSTAIN_INPUT, "B NaN");
    check(scci_audit_mhd_chameleon_step(1e-20, 1e-6, inf_v, &out) == SCCI_ABSTAIN_INPUT, "omega infini");
    check(scci_audit_mhd_chameleon_step(0.0, 1e-6, 1.0, &out) == SCCI_ABSTAIN_INPUT, "rho nul");
    check(scci_audit_mhd_chameleon_step(-1e-20, 1e-6, 1.0, &out) == SCCI_ABSTAIN_INPUT, "rho negatif");
    check(scci_audit_mhd_chameleon_step(1e-20, 1e-6, 0.05, &out) == SCCI_ABSTAIN_INPUT, "omega < 0.1");
    check(scci_audit_mhd_chameleon_step(1e-20, 1e-6, 20.0, &out) == SCCI_ABSTAIN_INPUT, "omega > 10");
    check(scci_audit_mhd_chameleon_step(1e-20, 1e101, 1.0, &out) == SCCI_ABSTAIN_INPUT, "B hors domaine (1e101)");
    check(scci_audit_mhd_chameleon_step(1e101, 1e-6, 1.0, &out) == SCCI_ABSTAIN_INPUT, "rho hors domaine haut (1e101)");
    check(scci_audit_mhd_chameleon_step(1e-101, 1e-6, 1.0, &out) == SCCI_ABSTAIN_INPUT, "rho hors domaine bas (1e-101)");
    check(out == 0.0, "sortie nulle apres abstention");

    /* Etat super-Alfvenien */
    check(scci_audit_mhd_chameleon_step(1e-30, 1e11, 1.0, &out) == SCCI_ABSTAIN_SUPER, "super-Alfvenien (rho 1e-30, B 1e11)");
    check(out == 0.0, "sortie nulle apres abstention super-Alfvenienne");

    /* Facteur conforme */
    check(absd(scci_conf_factor(1.0) - 1.0) <= 1e-15, "facteur conforme(1) = 1");

    /* Lot vide et lot mixte */
    {
        int st_dummy[1];
        double out_dummy[1];
        check(scci_audit_mhd_batch(0, 0, 0, 0, out_dummy, st_dummy) == 0, "lot vide (n = 0)");
    }
    {
        double rho[4] = {1e-20, nan_v, 1e-30, 1e-20};
        double b[4]   = {1e-6, 1e-6, 1e11, 2e-6};
        double om[4]  = {1.0, 1.0, 1.0, 2.0};
        double o[4];
        int st[4];
        int ok = scci_audit_mhd_batch(4, rho, b, om, o, st);
        check(ok == 2, "lot mixte: 2 OK");
        check(st[0] == SCCI_OK && st[1] == SCCI_ABSTAIN_INPUT && st[2] == SCCI_ABSTAIN_SUPER && st[3] == SCCI_OK,
              "lot mixte: statuts par element");
    }

    printf("%s (%d echec(s))\n", failures == 0 ? "TOUS LES TESTS PASSENT" : "ECHECS", failures);
    return failures == 0 ? 0 : 1;
}

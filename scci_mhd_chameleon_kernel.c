/* Noyau C99 de reference : sans stdio, sans pow, annote ACSL (verification partielle).
 * Les contrats utilisent des litteraux numeriques (pas de macros) pour rester lisibles par WP.
 */
#include "scci_mhd_chameleon_kernel.h"

/* Approximation rationnelle de travail de Omega^(-7/3) :
 * 0.5 * (Omega^-2 + Omega^-3). Pas un encadrement strict sur [0.1, 10]. */
/*@ requires 0.1 <= omega <= 10.0;
    assigns \nothing;
    ensures 0.0 < \result <= 600.0;
*/
double scci_conf_factor(double omega)
{
    double inv = 1.0 / omega;
    return 0.5 * (inv * inv + inv * inv * inv);
}

/*@ assigns \nothing;
    ensures \result == 0 || \result == 1;
    ensures \result == 1 ==> \is_finite(x);
*/
static int scci_is_finite(double x)
{
    return (x - x == 0.0) ? 1 : 0;
}

/* Statut : 0 = OK ; 1 = abstention (entree invalide) ; 2 = abstention (v_A^2 >= c^2 ou non fini).
 * Sortie *out = (v_A^2 / c^2) * facteur conforme si OK, 0.0 sinon. */
/*@ requires \valid(out);
    assigns *out;
    ensures \result == 0 || \result == 1 || \result == 2;
    ensures \result != 0 ==> *out == 0.0;
*/
int scci_audit_mhd_chameleon_step(double rho_b, double b_field, double omega, double *out)
{
    double denom, v_a_sq, ratio, cf;

    *out = 0.0;

    if (!scci_is_finite(rho_b) || !scci_is_finite(b_field) || !scci_is_finite(omega)) {
        return SCCI_ABSTAIN_INPUT;
    }
    if (!(rho_b >= 1.0e-100 && rho_b <= 1.0e100)) {
        return SCCI_ABSTAIN_INPUT;
    }
    if (!(b_field >= -1.0e100 && b_field <= 1.0e100)) {
        return SCCI_ABSTAIN_INPUT;
    }
    if (!(omega >= 0.1 && omega <= 10.0)) {
        return SCCI_ABSTAIN_INPUT;
    }
    denom = SCCI_MU0 * rho_b;
    if (!(denom > 0.0)) {
        return SCCI_ABSTAIN_INPUT;
    }
    v_a_sq = (b_field * b_field) / denom;
    if (!(v_a_sq < SCCI_C_LIGHT_SQ)) {
        return SCCI_ABSTAIN_SUPER;
    }
    ratio = v_a_sq / SCCI_C_LIGHT_SQ;
    /*@ assert 0.0 <= ratio <= 1.0; */
    cf = scci_conf_factor(omega);
    /*@ assert 0.0 < cf <= 600.0; */
    *out = ratio * cf;
    return SCCI_OK;
}

/* Retourne le nombre d'elements au statut OK. n == 0 est valide (pointeurs eventuellement NULL). */
/*@ requires n >= 0;
    requires \valid_read(rho_b + (0 .. n-1));
    requires \valid_read(b_field + (0 .. n-1));
    requires \valid_read(omega + (0 .. n-1));
    requires \valid(out + (0 .. n-1));
    requires \valid(status + (0 .. n-1));
    requires \separated(out + (0 .. n-1), status + (0 .. n-1));
    assigns out[0 .. n-1], status[0 .. n-1];
    ensures 0 <= \result <= n;
*/
int scci_audit_mhd_batch(int n, const double *rho_b, const double *b_field,
                         const double *omega, double *out, int *status)
{
    int i;
    int ok = 0;
    /*@ loop invariant 0 <= i <= n;
        loop invariant 0 <= ok <= i;
        loop assigns i, ok, out[0 .. n-1], status[0 .. n-1];
        loop variant n - i;
    */
    for (i = 0; i < n; i++) {
        status[i] = scci_audit_mhd_chameleon_step(rho_b[i], b_field[i], omega[i], &out[i]);
        if (status[i] == SCCI_OK) {
            ok++;
        }
    }
    return ok;
}

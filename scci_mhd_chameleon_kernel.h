#ifndef SCCI_MHD_CHAMELEON_KERNEL_H
#define SCCI_MHD_CHAMELEON_KERNEL_H

/* Constantes SI */
#define SCCI_MU0        1.25663706212e-6
#define SCCI_C_LIGHT_SQ 8.987551787368176e16

/* Domaine de validite du facteur conforme rationnel */
#define SCCI_OMEGA_MIN  0.1
#define SCCI_OMEGA_MAX  10.0

/* Codes de statut */
#define SCCI_OK              0
#define SCCI_ABSTAIN_INPUT   1
#define SCCI_ABSTAIN_SUPER   2

double scci_conf_factor(double omega);
int scci_audit_mhd_chameleon_step(double rho_b, double b_field, double omega, double *out);
int scci_audit_mhd_batch(int n, const double *rho_b, const double *b_field,
                         const double *omega, double *out, int *status);

#endif

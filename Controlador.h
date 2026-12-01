#ifndef Controlador_h
#define Cotrolador_h

#include "Herramientas.h"
#include "Observador.h"

float control_estados(varEstados_t* x);
float control_ref(varEstados_t* x, float* r);
float control_integral(float* x_aug, float* r);
void actualizar_aug(varEstados_t* x, float* x_aug, float e);

/*
// ========== Práctica 8 ==========
enum variables_estado{
  ang_barra,
  vel_barra,
  q
};

void actualizar_var_est(float* x_aug, float ang, float vel, float e);
float control_anidado(float x_aug[3], float e);
*/

//float control_bilinear(circular_t e, circular_t u);
float control_bilinear(float* e, float* u);

float control_p(float e0);
float control_d(float* derivativo_acumulado, float e0, float e1);
float control_i(float* integral_acumulado, float e0, float e1);
float control_pd(float* derivativo_acumulado, float e0, float e1);
float control_pi(float* integral_acumulado, float e0, float e1);
float control_pid(float* derivativo_acumulado, float* integral_acumulado, float e0, float e1);

#endif
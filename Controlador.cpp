#include "Controlador.h"
#include "MisConstantes.h"


static float T = MICROS_50HZ / MICROS_EN_SEG;

float K[4] = {2.2976, 0.9039, -169.8686, -10.7437}; 
float F[2] = {-2.2976, 0};
float KH[5] = {1.7232, 0.4972, -62.0035, -4.4415, -1.1488};

float control_estados(varEstados_t* x){
  float u = 0;
  for(int i=0;  i<4; i++){
    u += K[i]*x->x_hat[i];
  }
  return u;
}

float control_ref(varEstados_t* x, float* r){
  float p = 0;
  float r_aux = 0;

  for (int i=0; i<2;i++){
    r_aux += F[i]*r[i];
  }
  for(int i=0;  i<4; i++){
    p += K[i]*x->x_hat[i];
  }
  return p + r_aux;
}

float control_integral(float* x_aug, float* r){
  float u = 0;
  float r_aux = 0;

  for (int i=0; i<2;i++){
    r_aux += F[i]*r[i];
  }
  
  for(int i=0;  i<5; i++){
    u += KH[i]*x_aug[i];
  }
  return u + r_aux;
}

void actualizar_aug(varEstados_t* x, float* x_aug, float e){
  for(int i=0; i<x->size; i++){
    x_aug[i] = x->x_hat[i];
  }
  x_aug[x->size] += T*e; // error posicion
}
// =========== Práctica 8 ===========
/*
// K y H que conforman K_aumentado con acción integral
float K[2] = {-1.2328   -0.0746}; //-0.5897 -0.0402
float H = 7.7035; // 3.8518;

void actualizar_var_est(float* x_aug, float ang, float vel, float e){
  x_aug[ang_barra] = ang;
  x_aug[vel_barra] = vel;
  x_aug[q] += T*e;
}

float control_anidado(float x_aug[3], float e){ // práctica 8
  return K[ang_barra]*x_aug[ang_barra] + K[vel_barra]*x_aug[vel_barra] + H*x_aug[q];
}

float control_bilinear(float* e, float*  u){
  //return 3.746*e[0] - 6.007*e[1] + 2.408*e[2] + 0.6667*u[1] + 0.3333*u[2]; // w_gc=11 respuesta lenta
  return 3.01*e[0] - 4.826*e[1] + 1.935*e[2] + 0.6667*u[1] + 0.3333*u[2]; // w_gc=22
  
  // servo         3.746 z^2 - 6.007 z + 2.408
  //--------- = ----------------------------------- con w_gc=11, cercana a frec natural
  // barra           z^2 - 0.6667 z - 0.3333
}
*/

float control_p(float e0){ // error de posición en instante k
  float k_p = -1;//-1.5;
  return k_p * e0;
}

float control_d(float* derivativo_acumulado, float e0, float e1){
  float k_d = -0.05;
  float D_k = (2.0/MICROS_50HZ) * (e0 - e1) - *derivativo_acumulado; // D_k = (2/T)*(e_k-e_{k-1}) - D_{k-1} 
  *derivativo_acumulado = D_k;
  return k_d * D_k;
}

float control_i(float* integral_acumulado, float e0, float e1){
  float k_i = -0.0000001;
  float I_k = *integral_acumulado + (MICROS_50HZ/2) * (e0 + e1); //I_k = I_{k-1} + T/2 * e_k + T/2 * e_{k-1}
  *integral_acumulado = I_k;
  return k_i * I_k;
}

float control_pd(float* derivativo_acumulado, float e0, float e1){
  float p = control_p(e0);
  float d = control_d(derivativo_acumulado, e0, e1);
  return p + d;
}

float control_pi(float* integral_acumulado, float e0, float e1){
  float p =  control_p(e0);
  float i = control_i(integral_acumulado,e0, e1);
  return p + i;
}

float control_pid(float* derivativo_acumulado, float* integral_acumulado, float e0, float e1){
  float p = control_p(e0);
  float pi = control_pi(integral_acumulado, e0, e1);
  float pd = control_pd(derivativo_acumulado, e0, e1);
  // pi + pd = p + k_i * I_k + p + k_d * D_k = 2p + k_i * I_k
  return pi + pd - p;
}
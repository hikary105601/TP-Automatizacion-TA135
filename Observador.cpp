#include "Observador.h"
#include <Arduino.h>
/*
// ---------- Matrices Observador ----------
float A_d[2][2] = {{1.00,0.02}, {-2.32, 0.634}};
float B_d[2] = {0, 1.455};
//float C_d[2] = {1, 0};
float L[2] = {0.7700, 1.9575}; // obs 4 veces más rápido que controlador
*/
/*
// ---------- Matrices Observador Bias ----------
float Ad_aug[3][3] = {
  {1.0000, 0.0200, 0},
  {-2.3200, 0.6342, 0},
  {0, 0, 1.0000}  };
float Bd_aug[3] = {0, 1.4554, 0};
//float Cd_aug[3][2] = {{1, 0, 0},  {0, 1, 1} };
float L_aug[3][2]={
  {0.4931, 0.1299},
  {-2.7330, 0.1917},
  {0.0956, 0.1352}  };
*/
/*
void actualizar_estimadas(float* datos_observador){
  float estimador[2];
  float A_aux[2]; // A_d x^_k
  float B_aux[2]; // B_d u_k
  float L_aux[2]; // L (y_k - y^_k)
  float e_y = datos_observador[angReal] - datos_observador[angEst];  // Cx

  for(int i=0; i < 2; i++){
    A_aux[i] = A_d[i][0] * datos_observador[angEst] + A_d[i][1] * datos_observador[velEst];
    B_aux[i] = B_d[i] *  datos_observador[accionControl];
    L_aux[i] = L[i] * e_y;

    estimador[i] = A_aux[i] + B_aux[i] + L_aux[i]; 
  }
  datos_observador[angEst] = estimador[0];
  datos_observador[velEst] = estimador[1];
}*/
/*
void act_est_aument(float* datos_observador){
  float A_aux[3] = {};
  float B_aux[3] = {};
  float L_aux[3] = {};
  float e_y[2];
  e_y[0] = datos_observador[angReal] - datos_observador[angEst];
  e_y[1] = datos_observador[velReal] - (datos_observador[velEst]+ datos_observador[biasEst]); // velReal - (est + bias)?

  for(int fila=0; fila < 3; fila++){
    for(int col=0; col < 3; col++){ // A es 3x3
      A_aux[fila] += Ad_aug[fila][col]*datos_observador[col];
    }

    B_aux[fila] = Bd_aug[fila]*datos_observador[accionControl]; // B es 3x1
    
    for(int col=0; col < 2; col++){ // L es 3x2
      L_aux[fila] += L_aug[fila][col]*e_y[col];
    }
  }

  for(int fila=0; fila < 3; fila++){
    datos_observador[fila] = A_aux[fila] + B_aux[fila] + L_aux[fila];
  }
}
*/


 // ================= TP3 =================

varEstados_t crear_varEstados(int size){
  varEstados_t var;
  var.size = size;
  var.x = (float*) malloc(sizeof(float)*size);
  var.x_hat = (float*) malloc(sizeof(float)*size);
  var.u = 0;
  return var;
}

void init_estados(varEstados_t estados){
  for(int i=0; i<estados.size; i++){
    estados.x[i] = 0;
    estados.x_hat[i] = 0;
  }
  estados.u = 0.0;
}
 
 float A_tp [4][4] = {{1.0000, 0.0200, 0, 0},
                      {0, 0.9486, -0.3364, 0},
                      {0, 0, 1.0000, 0.0200},
                      {0, 0, -2.3200, 0.6342}};
float B_tp [4] = {0, 0, 0, 0.0254};
float L_tp[4][2] = { 
    {0.4437,   0.0000},
    {0.7620,   -19.2860},
    {0.0000,    0.2610},
    {0.0000,   -2.5578}
}; 


void actualizar_estimadas_tp(varEstados_t* datos){
  float A_aux[4] = {};
  float B_aux[4] = {};
  float L_aux[4] = {};
  float e_y[2];
  e_y[0] = datos->x[posReal] - datos->x_hat[posEst]; // posicion
  e_y[1] = datos->x[angReal] - datos->x_hat[angEst]; // angulo


  for(int fila=0; fila < 4; fila++){
    for(int col=0; col < 4; col++){ 
      A_aux[fila] += A_tp[fila][col]*datos->x_hat[col];
    }

    B_aux[fila] = B_tp[fila]*datos->u;
    
    for(int col=0; col < 2; col++){ // L es 4x2
      L_aux[fila] += L_tp[fila][col]*e_y[col];
    }
  }


  for(int fila=0; fila < 4; fila++){
    datos->x_hat[fila] = A_aux[fila] + B_aux[fila] + L_aux[fila];
  }
}
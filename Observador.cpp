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
 
 float A_tp [4][4] = {{1.0000, 0.0200, 0, 0},
                      {0, 0.9486, -0.3364, 0},
                      {0, 0, 1.0000, 0.0200},
                      {0, 0, -2.3200, 0.6342}};
float B_tp [4] = {0, 0, 0, 0.0254};
float L_tp[4][2] = {  //polos x 4 4 2 4
    {0.5691,   -0.5168},
    {0.6335,   -1.0113},
    {0.0626,    0.3241},
   {-1.4010,   -4.7127}
};

/*
{ //  todos los polos x4
    {0.5674,   -0.3843},
    {0.6243,   -0.8350},
    {0.0853,    0.4140},
   {-1.3530,   -3.7413}};
*/


void act_obs_tp(float* datos_observador){
  float A_aux[4] = {};
  float B_aux[4] = {};
  float L_aux[4] = {};
  float e_y[2];
  e_y[0] = datos_observador[posReal] - datos_observador[posEst]; // posicion
  e_y[1] = datos_observador[angReal] - datos_observador[angEst]; // angulo

  for(int fila=0; fila < 4; fila++){
    for(int col=0; col < 4; col++){ 
      A_aux[fila] += A_tp[fila][col]*datos_observador[col];
    }

    B_aux[fila] = B_tp[fila]*datos_observador[accionControl];
    
    for(int col=0; col < 2; col++){ // L es 4x2
      L_aux[fila] += L_tp[fila][col]*e_y[col];
    }
  }

  for(int fila=0; fila < 4; fila++){
    datos_observador[fila] = A_aux[fila] + B_aux[fila] + L_aux[fila];
  }
}
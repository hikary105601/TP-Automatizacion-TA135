#ifndef Observador_h
#define Observador_h

/*
enum variables_observador{ // practica
  angEst,      // angulo de barra estimado
  velEst,      // velocidad angular estimada
  biasEst,     // sesgo de velocidad angular
  angReal,     // angulo imu
  velReal,     // velocidad angular giroscopo
  accionControl
};
*/

enum var_observador_tp3{ // TP3
  posEst,      // posición carrito
  velLinEst,      // velocidad carrito
  angEst,      // angulo de barra estimado
  velAngEst,    // velocidad angular estimada
  posReal,     // posicion sonar
  angReal,     // angulo imu
  accionControl
};


void actualizar_estimadas(float* datos_observador);
void act_est_aument(float* datos_observador);

void act_obs_tp(float* datos_observador); // TP3

#endif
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
  posEst,      // posición carrito [cm]
  velLinEst,      // velocidad carrito [cm/s?]
  angEst,      // angulo de barra estimado [rad]
  velAngEst,    // velocidad angular estimada [rad/s]
  posReal,     // posicion sonar [cm]
  angReal,     // angulo imu [rad]
  accionControl // angulo servo [°]
};


void actualizar_estimadas(float* datos_observador);
void act_est_aument(float* datos_observador);

void act_obs_tp(float* datos_observador); // TP3

#endif
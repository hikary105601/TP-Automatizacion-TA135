#ifndef Observador_h
#define Observador_h

enum variables_observador{
  angEst,      // angulo de barra estimado
  velEst,      // velocidad angular estimada
  biasEst,     // sesgo de velocidad angular
  angReal,     // angulo imu
  velReal,     // velocidad angular giroscopo
  accionControl
};

void actualizar_estimadas(float* datos_observador);
void act_est_aument(float* datos_observador);

#endif
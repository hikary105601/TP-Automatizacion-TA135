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

//void actualizar_estimadas(float* datos_observador);
//void act_est_aument(float* datos_observador);
*/

struct varEstados_t{
  int size;
  float* x; //pos, velLin, ang, velAng;
  float* x_hat; //posEst, velLinEst, angEst, velAngEst;
  float u;
};

enum estadoReal_t { // TP3
  posReal = 0,     // posicion sonar [cm]
  velLinReal,
  angReal,     // angulo imu [rad]
  velAngReal
};

enum estadoEst_t {
  posEst = 0,      // posición estimada carrito [cm]
  velLinEst,   // velocidad estimada carrito [cm/s?]
  angEst,      // angulo de barra estimado [rad]
  velAngEst    // velocidad angular estimada [rad/s]
};

varEstados_t crear_varEstados(int size);
void init_estados(varEstados_t estados);

void actualizar_estimadas_tp(varEstados_t *datos); // TP3

#endif
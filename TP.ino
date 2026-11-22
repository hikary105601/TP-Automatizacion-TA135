#include <NewPing.h>
#include <Servo.h>
#include "MisConstantes.h"
#include "Sensores.h"
#include "MiServo.h"
#include "Herramientas.h"
#include "Controlador.h"
#include "Observador.h"

unsigned long t_inicio_loop;
unsigned long t_actual;
unsigned long t_envio;  // ciclo transferencia datos a simulink
unsigned long t_servo;
unsigned long t_sonar;
static bool servo_up, servo_down = false;

NewPing sonar(PIN_TRIG, PIN_ECHO, DISTANCIA_MAX);
Servo servo;
Adafruit_MPU6050 mpu;

sensors_event_t a, g, temp;
float filter_angle;
float desvio_accel;
float desvio_gyro;

enum variables_regresion {Y, U};
float datos_regresion[2]; // [y_n u_n]

float ref_barra;
float x_aug[3] = {};

float referencia_d = 16.0;
float referencia_p = 0.0;
float distancia;
float posicion;
float derivativo_acumulado;
float integral_acumulado;

//circular_t e = crear_cola(3); // posición de carrito
circular_t u_obs = crear_cola(3); // angulo de servo
float e[3]={};
float u[3]={};

float datos_observador[6] = {};
float observador_bias[6] = {};

void setup() {
  Serial.begin(115200);

  while (!Serial) delay(10);  // will pause Zero, Leonardo, etc until serial console opens
  if (!mpu.begin()) {         // Try to initialize!
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG); //2000
  mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);

  Serial.println("");
  delay(100);

  servo.attach(PIN_SERVO, SERVO_MIN, SERVO_MAX);
  inicializar_servo(servo); // se pone la barra en horizontal
  delay(200);

  filter_angle = 0.0;
  float suma_accel = 0.0;
  float suma_gyro = 0.0;
  for (int i = 0; i < 100; i++) { // calcula desvio para calibrar a 0°
    mpu.getEvent(&a, &g, &temp);
    suma_accel += get_angle_acceleration(a,0.0);
    suma_gyro += -degrees(g.gyro.x);
  }
  desvio_gyro = suma_gyro / 100;
  desvio_accel = suma_accel / 100;
  
  for(int i=0; i<2; i++){
    datos_regresion[i] = 0.0;
  }

  derivativo_acumulado = 0.0;
  integral_acumulado = 0.0;
  
 // cola_init(&e);
  cola_init(&u_obs);

  for(int i=0; i<6; i++){
    datos_observador[i] = 0.0;
    observador_bias[i] = 0.0;
  }

  ref_barra = 0.0;

  t_envio = 0;  // ciclo transferencia datos a simulink
  t_servo = 0;  // ciclo cuadradas servo
  t_sonar = 0;  // ciclo lecturas sonar

  t_inicio_loop = micros();
}
float error_barra=0;
void loop() {
  t_actual = micros();

  if (t_actual - t_sonar >= MICROS_SONAR) {
    t_sonar += MICROS_SONAR;
    distancia = distancia_cm(sonar);
  }

  if (t_actual - t_inicio_loop >= MICROS_50HZ) {
    t_inicio_loop += MICROS_50HZ;

    mpu.getEvent(&a, &g, &temp);
    filter_angle = get_angle_filter(a, g, filter_angle, 0.0, 0.0);
    
    
    actualizar_estimadas(datos_observador);
    //act_est_aument(observador_bias);

    datos_observador[angReal] = filter_angle;
    datos_observador[velReal] = -degrees(g.gyro.x) - desvio_gyro; // negativo porque la IMU está al revés, degrees porque gyro devuelve radianes
    //observador_bias[angReal] = filter_angle;
    //observador_bias[velReal] = -degrees(g.gyro.x) - 30; // bias artificial de -30°


    error_barra = ref_barra - datos_observador[angEst];
    actualizar_var_est(x_aug, datos_observador[angEst], datos_observador[velEst], error_barra);
    encolar(control_anidado(x_aug, error_barra), &u_obs);

// ==================== TP4 ====================
/*
    e[2] = e[1];
    e[1] = e[0];
    e[0] = 0.0 - filter_angle;

    u[2] = u[1];
    u[1] = u[0];
    u[0] = control_bilinear(e, u);

    servo_angulo(servo, u[0]);
*/
// ==============================================

    datos_observador[accionControl] = dato_n(u_obs,0);
    //observador_bias[accionControl] = dato_n(u,0);
    servo_angulo(servo, datos_observador[accionControl]);
  }

  if(t_actual - t_servo >= MICROS_SERVO){ // cuadrada servos
    t_servo += MICROS_SERVO;
    if(servo_up && servo_down){ // 11
      ref_barra = 0.0;
      //servo_angulo(servo, 0.0);
      servo_up = false; // 01
    }else if(!servo_up && servo_down){ // 01
      ref_barra = 5.0;
      //servo_angulo(servo, -10.0);
      servo_down = false; // 00
    }else if(!servo_up && !servo_down){ // 00
      ref_barra = 0.0;
      //servo_angulo(servo, 0.0);
      servo_up = true; // 10
    }else if(servo_up && !servo_down){ // 10
      ref_barra = -5.0;
      //servo_angulo(servo, 10.0);
      servo_down = true; // 11
    }
    //encolar(servo.read()-90, &u); // Resto 90° para centrar en 0°
  }

  if (t_actual - t_envio >= MICROS_ENVIO) {
    t_envio += MICROS_ENVIO;
    float aux[2];
    aux[0] = ref_barra;
    aux[1] = error_barra; //datos_observador[accionControl];
    matlab_send(aux,2);
  }

}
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

float ref_d = 16.0;
float distancia;
float posicion;
float pos_anterior = 0.0;
float r[2] = {0, 0}; // referencia de posición y ángulo


varEstados_t estados = crear_varEstados(4);
float x_aug[5] ={};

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

  //derivativo_acumulado = 0.0;
  //integral_acumulado = 0.0;
  
  //cola_init(&e);
  //cola_init(&u_obs);

  init_estados(estados);

  t_envio = 0;  // ciclo transferencia datos a simulink
  t_servo = 0;  // ciclo cuadradas servo
  t_sonar = 0;  // ciclo lecturas sonar

  t_inicio_loop = micros();
}


void loop() {
  t_actual = micros();

  if (t_actual - t_sonar >= MICROS_SONAR) {
    t_sonar += MICROS_SONAR;
    distancia = distancia_cm(sonar);
    posicion = ref_d - distancia;
  }

  if (t_actual - t_inicio_loop >= MICROS_50HZ) {
    t_inicio_loop += MICROS_50HZ;

    mpu.getEvent(&a, &g, &temp);
    filter_angle = get_angle_filter(a, g, filter_angle, 0.0, 0.0); // rad
    
    actualizar_estimadas_tp(&estados);
    estados.x[posReal] = posicion;
    estados.x[velLinReal] = (posicion - pos_anterior)/0.02;
    estados.x[angReal] = filter_angle; // rad
    estados.x[velAngReal] = -g.gyro.x;

    pos_anterior = posicion;

    //estados.u = control_estados(&estados); // proporcional
    estados.u = control_ref(&estados, r); // seguimiento de referencias
    
    //float e = r[0] - estados.x_hat[posEst]; //error posicion
    //actualizar_aug(&estados, x_aug, e);
    //estados.u = control_integral(x_aug); // acción integral
    
    servo_angulo(servo, estados.u);
  }

    
  if(t_actual - t_servo >= MICROS_SERVO){ // cuadrada servos
    t_servo += MICROS_SERVO;
    float comando_servo;// grados
    if(servo_up && servo_down){ // 11
      //comando_servo = -8;
      r[0] = -5;
      servo_up = false; // 01
    }else if(!servo_up && servo_down){ // 01
      servo_down = false; // 00
    }else if(!servo_up && !servo_down){ // 00
      //comando_servo = 5;
      r[0] = 5;
      servo_up = true; // 10
    }else if(servo_up && !servo_down){ // 10
      servo_down = true; // 11
    }
    //servo_angulo(servo, comando_servo);
    //estados.u = comando_servo;
  }

  if (t_actual - t_envio >= MICROS_ENVIO) {
    t_envio += MICROS_ENVIO;
    float aux[9] = {};
    for(int i=0; i<4;i++){
      aux[i] = estados.x[i];
      aux[i+4] = estados.x_hat[i];
    }
    aux[8] = estados.u;
    matlab_send(aux,9);
    
  }

}
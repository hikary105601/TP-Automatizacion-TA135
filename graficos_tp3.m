close all;

Ts = 0.02;

%% Datos muestreados de planta real
data1 = load('test_integral_ref.mat');
% 'test_referencia.mat'
%'test_proporcional.mat'
%'obs_tp3.mat'
campos = fieldnames(data1);
contenedor = data1.(campos{1});

pos_raw     = contenedor.ScopeData{1}.Values.Data;
velLin_raw  = contenedor.ScopeData{2}.Values.Data;
ang_raw     = contenedor.ScopeData{3}.Values.Data;
velAng_raw  = contenedor.ScopeData{4}.Values.Data;
u_raw       = contenedor.ScopeData{5}.Values.Data;

tiempo1   = contenedor.ScopeData{1}.Values.Time;


% Asegurar orientación correcta (muestras en filas, variables en columnas)
matriz_pos      = squeeze(pos_raw);
matriz_velLin   = squeeze(velLin_raw);
matriz_ang      = squeeze(ang_raw);
matriz_velAng   = squeeze(velAng_raw);
matriz_u        = squeeze(u_raw);

if size(matriz_pos, 1) < size(matriz_pos, 2)
    matriz_pos      = matriz_pos';
    matriz_velLin   = matriz_velLin'; 
    matriz_ang      = matriz_ang';
    matriz_velAng   = matriz_velAng';
    matriz_u        = matriz_u';
end

% Recorto inicio de toma de datos porque es ruidosa
inicio_muestras = 0.1; % segundo en el que empezar a tomar
idx_inicio = round(inicio_muestras / Ts) + 2;

% Extraer las señales individuales 
%idx_inicio-8:end-8
posReal     = matriz_pos(:, 1);
posEst      = matriz_pos(:, 2);
velLinReal  = matriz_velLin(:, 1);
velLinEst   = matriz_velLin(:, 2);
angReal     = matriz_ang(:, 1);
angEst      = matriz_ang(:, 2);
velAngReal  = matriz_velAng(:, 1);
velAngEst   = matriz_velAng(:, 2);
u           = matriz_u(:, 1);

%% Simulación
data2 = load('test_integral_ref_sim.mat');
campos2 = fieldnames(data2);
contenedor2 = data2.(campos2{1});

matriz_pos_sim      = squeeze(contenedor2.ScopeData{1}.Values.Data);
matriz_velLin_sim   = squeeze(contenedor2.ScopeData{2}.Values.Data);
matriz_ang_sim      = squeeze(contenedor2.ScopeData{3}.Values.Data);
matriz_velAng_sim   = squeeze(contenedor2.ScopeData{4}.Values.Data);
matriz_u_sim        = squeeze(contenedor2.ScopeData{5}.Values.Data);
tiempo2             = contenedor2.ScopeData{1}.Values.Time;

if size(matriz_pos_sim, 1) < size(matriz_pos_sim, 2)
    matriz_pos_sim      = matriz_pos_sim';
    matriz_velLin_sim   = matriz_velLin_sim';
    matriz_ang_sim      = matriz_ang_sim';
    matriz_velAng_sim   = matriz_velAng_sim';
    matriz_u_sim        = matriz_u_sim';
end

pos_sim     = matriz_pos_sim(:, 1);
velLin_sim  = matriz_velLin_sim(:, 1);
ang_sim     = matriz_ang_sim(:, 1);
velAng_sim  = matriz_velAng_sim(:, 1);
u_sim       = matriz_u_sim(:, 1);

%% Gráficos

figure;
plot(tiempo2, u, 'LineWidth', 1.5); hold on;
plot(tiempo2, u_sim, 'LineWidth', 1.5); 
xlabel('Tiempo [s]');
ylabel('Ángulo Servo [°]');
title('Controlador Acción Integral - Comparación u');
legend('real', 'simulada');
grid on;
hold off;

figure;
plot(tiempo2, posReal, 'LineWidth', 1.5); hold on;
plot(tiempo2, posEst, 'LineWidth', 1.5); 
plot(tiempo2, pos_sim, 'LineWidth', 1.5); 
xlabel('Tiempo [s]');
ylabel('Posición [cm]');
title('Controlador Acción Integral  - Comparación posición');
legend('real', 'estimada', 'simulada');
grid on;
hold off;

figure;
plot(tiempo2, velLinReal, 'LineWidth', .75); hold on;
plot(tiempo2, velLinEst, 'LineWidth', 1.5); 
plot(tiempo2, velLin_sim, 'LineWidth', 1.5); 
xlabel('Tiempo [s]');
ylabel('Velocidad [cm/s]');
title('Controlador Acción Integral - Comparación velocidad');
legend('real', 'estimada', 'simulada');
grid on;
hold off;

figure;
plot(tiempo2, angReal, 'LineWidth', 1.5); hold on;
plot(tiempo2, angEst, 'LineWidth', 1.5); 
plot(tiempo2, ang_sim, 'LineWidth', 1.5); 
xlabel('Tiempo [s]');
ylabel('Ángulo Barra [rad]');
title('Controlador Acción Integral - Comparación ángulo');
legend('real', 'estimada', 'simulada');
grid on;
hold off;

figure;
plot(tiempo2, velAngReal, 'LineWidth', 1.5); hold on;
plot(tiempo2, velAngEst, 'LineWidth', 1.5); 
plot(tiempo2, velAng_sim, 'LineWidth', 1.5); 
xlabel('Tiempo [s]');
ylabel('Velocidad angular Barra [rad/s]');
title('Controlador Acción Integral - Comparación Velocidad Angular');
legend('real', 'estimada', 'simulada');
grid on;
hold off;


%% Para integrador

info = stepinfo(posReal, tiempo2)

sobrepico_porcentaje = info.Overshoot      % Sobrepico (%)
tiempo_establecimiento = info.SettlingTime % Tiempo al 2% (segundos)
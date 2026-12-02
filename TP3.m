% Hallo matrices de forma manual despejando variables de estado de las
% transferencias Psb y Pbc

A = [0 1 0 0;
    0 -2.572 -964.3 0; %-16.82
    0 0 0 1;
    0 0 -116 -18.29];
B = [0;
     0;
     0;
     1.2694]; %1.2694 rad
C = [1 0 0 0;
     0 0 1 0];
D = [0; 0];

T = 0.02; %50Hz
A_d = eye(4) + A*T;
B_d = B*T;
C_d = C;
D_d = D;

Wo = obsv(A,C);
rank(Wo); % full rank => observable

% sigue siendo observable si solo se mira p? solo theta?
Wo2 = obsv(A, [1 0 0 0]); % full rank, observable
Wo3 = obsv(A, [0 0 1 0]); % rango menor a 4, no observable

%% observador Luenberger
% polos de planta
s1 = -9.1467 + 5.6885i;
s2 = -9.1467 - 5.6885i;
s3 = -2.5716;
s4 = -1; % muevo el polo para que no quede justo sobre el círculo unitario

zL1 = exp(5 * s1 * T);
zL2 = exp(5 * s2 * T);
zL3 = exp(5 * s3 * T);
zL4 = exp(5 * s4 * T);

L = place(A_d', C_d', [0.6 0.6 zL3 zL4])';
eig(A_d - L*C_d);

%% Controlador proporcional
K = -place(A_d, B_d, [0.76 0.75 0.85 0.95]); %A-BK 
eig(A_d+B_d*K);

%% Seguimiento referencia
F = pinv(C * inv(eye(4)-(A_d+B_d*K)) * B_d);

%% Acción integral
% x_k+1 = |Ad    0| +  |Bd|[K H]|x_k|
%         |-CdT  I|    |0 |     | q |
% Ad 4x4, Cd 1x4 => 5x5 => 0 4x1, I 1x1
aux1 = [0;0;0;0]; %2x1
aux2 = eye(1);
A_aug = [A_d aux1; -[1 0 0 0]*T aux2]; % C solo posición del carrito
B_aug = [B_d; 0];

% Pruebo mismos polos que proporcional + 0.97 para integral
% Modifiqué los polos para que sean un poco más lentos
KH = -place(A_aug, B_aug, [0.84 0.85 0.9 0.95 0.97])
eig(A_aug + B_aug*KH);
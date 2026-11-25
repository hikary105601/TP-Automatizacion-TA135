% Hallo matrices de forma manual despejando variables de estado de las
% transferencias Psb y Pbc

A = [0 1 0 0;
    0 -2.572 -16.82 0;
    0 0 0 1;
    0 0 -116 -18.29];
B = [0;
     0;
     0;
     1.2694]; % rad
C = [1 0 0 0;
     0 0 1 0];
D = 0;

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

zL1 = exp(3* s1 * T);
zL2 = exp(3 * s2 * T);
zL3 = exp(2.5* s3 * T);
zL4 = exp(3 * s4 * T);

L = place(A_d', C_d', [zL1 zL2 zL3 zL4])';
eig(A_d - L*C_d);
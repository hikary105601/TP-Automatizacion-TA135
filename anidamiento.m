% servo-barra
%        72.768
%  --------------------
%  (s^2 + 18.29s + 116)  
% 

A = [0 1;
     -116 -18.29];
B = [0;
     72.768];
C = [1 0];
D = 0;

T = 0.02; % 50Hz

A_d = eye(2) + A*T; %2x2
B_d = B*T; %2x1
C_d = C;
D_d = D;

s1 =  -9.1467 + 5.6885i;
s2 =  -9.1467 - 5.6885i;

% sistema aumentado con acción integral
aux1 = [0; 0]; %2x1
aux2 = eye(1);
A_int = [A_d aux1; -C_d*T 1]; % 3x3
B_int = [B_d; 0];

% tomo como referencia la acción integral de TP anterior
% k = -1, L = k*P
s = tf('s');
L = 1224/(s*(s+2.572)*(s^2 + 18.29*s + 116));
S = 1/(1+L);
pole(S)
s1 = -9.9945 + 6.0616i;
s2 = -9.9945 - 6.0616i;
z1 = exp(s1*T);
z2 = exp(s2*T);
%para z3 uso s=0 o z=1 ligeramente corrido por si se desestabiliza
P = [z1 z2 0.95];

K_int = -place(A_int, B_int, P) % A-BK_in
eig(A_int + B_int*K_int)
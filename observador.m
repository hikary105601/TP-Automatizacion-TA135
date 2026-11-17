% servo-barra
%        72.768
%  --------------------
%  (s^2 + 18.29s + 116)  
% 


A = [0 1,
     -116 -18.29];
B = [0,
     72.768];
C = [1 0];
D = 0;

T = 0.02; % 50Hz

A_d = eye(2) + A*T;
B_d = B*T;
C_d = C;
D_d = D;

s1 =  -9.1467 + 5.6885i;
s2 =  -9.1467 - 5.6885i;

zL1 = exp(4* s1 * T);
zL2 = exp(4* s2 * T);

L = acker(A_d', C_d', [zL1 zL2])';
eig(A_d - L*C_d);


%% Sistema aumentado con bias de vel angular
% supongo que el bias se mantiene, por lo que bias_{k+1} = bias_k
% Esto quiere decir que el polo asociado a bias es z=1 o s=0
A_aug = [0     1     0,
        -116 -18.29  0,
          0     0    0];
B_aug = [0,
         72.768,
         0];
C_aug = [1 0 0,
          0 1 1];
Ad_aug = eye(3) + A_aug*T;
Bd_aug = B_aug*T;
Cd_aug = C_aug;

s1 = -9.1467 + 5.6885i;
s2 = -9.1467 - 5.6885i;
s3 = 0;

zL1_aug = exp(4* s1 * T);
zL2_aug = exp(4* s2 * T);
zL3_aug = 0.85; % usando s=0 cae en el círculo unitario, pero quiero que sea estable

L_aug = place(Ad_aug', Cd_aug', [zL1_aug zL2_aug zL3_aug])';
eig(Ad_aug - L_aug*Cd_aug);
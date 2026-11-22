% barra          72.77
% ------ = -------------------
%  servo    s^2 + 18.29 s + 116

s = tf('s');
G = 72.77/(s^2 + 18.29*s + 116);

C = (s+11)^2/(s*(s+200));
bode(C); % veo cuanta ganancia necesita para que w_gc = 11
k = db2mag(-14.8); %19.2
C = C*k
c2d(C,0.02,'Tustin')
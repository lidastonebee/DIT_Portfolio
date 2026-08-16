mystep=@(t)(t>=0);

t = [0:0.001:0.1];
x = mystep(t-0.05) - mystep(t-0.1);
%plot(t, x);

% DSB-SC
fc = 350;
c = cos(2*pi*fc.*t);
xam = x.*c;

subplot(3,1,1);
plot(t, c);
title('Carrier');
subplot(3,1,2);
plot(t, x);
title('Message');
subplot(3,1,3);
plot(t, xam);
title('DSB-SC');
figure;

f0=1000;
freq = [-f0/2:f0/128:(f0/2-1/128)];
XAM = abs(fftshift(fft(xam, 128)));
YAM = abs(fftshift(fft(x, 128)));
filtro = mystep(freq+fc) - mystep(freq-fc);
filtro2 = 1 - filtro;
Xlsb = XAM.*filtro;
Xusb = XAM.*filtro2;
subplot(3,1,1);
plot(freq, YAM);
subplot(3,1,2);
plot(freq, XAM);
subplot(3,1,3);
plot(freq, Xlsb);
figure;

subplot(2,1,1);
plot(freq, Xusb);
subplot(2,1,2);
plot(freq, Xlsb);
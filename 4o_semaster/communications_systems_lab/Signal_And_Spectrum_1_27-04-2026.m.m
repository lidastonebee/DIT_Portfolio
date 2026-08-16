Ac = 2;
mu = 1.2;
fc = 25;
fm = 2;
t = [0:0.01:1];
Xam = Ac.*(1+mu.*cos(2.*pi.*fm.*t)).*cos(2.*pi.*fc.*t);
Xenu = Ac.*abs(1+mu.*cos(2.*pi.*fm.*t));
plot(t,Xam,t,Xenu);
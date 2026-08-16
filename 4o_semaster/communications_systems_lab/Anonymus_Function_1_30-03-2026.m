t=[0:0.01:4];
x1=cos(2*pi*5*t);
x2=exp(-0.5*t);
a1=2;
a2=1.25;
x=a1.*x1+a2.*x2;
%plot(t,x);

sysa=@(x)5*x;
ya1=sysa(x1);
ya2=sysa(x2);
ya=sysa(x);

%plot(t, ya, t, a1.*ya1+a2.*ya2);

sysb=@(x)5*x+3;

yb1=sysb(x1);
yb2=sysb(x2);
yb=sysb(x);

%plot(t, yb, t, a1.*yb1+a2.*yb2);

sysc=@(x)3*x.*x;
yc1=sysc(x1);
yc2=sysc(x2);
yc=sysc(x);

%plot(t, yc, t, a1.*yc1+a2.*yc2);

sysd=@(x)cos(x);

yd1=sysb(x1);
yd2=sysb(x2);
yd=sysb(x);

%plot(t, yd, t, a1.*yd1+a2.*yd2);

subplot(2,2,1); plot(t, ya, t, a1.*ya1+a2.*ya2); subplot(2,2,2); plot(t, yb, t, a1.*yb1+a2.*yb2); subplot(2,2,3); plot(t, yc, t, a1.*yc1+a2.*yc2); subplot(2,2,4); plot(t, yd, t, a1.*yd1+a2.*yd2);
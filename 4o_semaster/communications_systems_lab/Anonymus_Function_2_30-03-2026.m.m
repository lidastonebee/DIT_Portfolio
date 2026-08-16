t=[0:0.01:10];
x1=@(t)exp(-0.5*t).*(t>=0);

%x1 = x(t);
%x2 = x(t-2);

systa=@(x)5.*x1(t);

y1=systa(x(t));
y2=systa(x(t-2));

plot(t, y1, t, y2);
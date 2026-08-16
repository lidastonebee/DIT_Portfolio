fs = 1000;
t = [0:1/fs:1-1/fs];
g1 = cos(6*pi.*t);
g2 = cos(14*pi.*t);
g3 = cos(26*pi.*t);
g = g1+g2+g3;

subplot(4,1,1);
plot(t, g1);
subplot(4,1,2);
plot(t, g2);
subplot(4,1,3);
plot(t, g3);
subplot(4,1,4);
plot(t, g);

figure;

fs1 = 26;
t1 = [0:1/fs1:1-1/fs1];
g1 = cos(6*pi.*t1);
g2 = cos(14*pi.*t1);
g3 = cos(26*pi.*t1);
go1 = g1+g2+g3;

subplot(4,1,1);
plot(t1, g1);
subplot(4,1,2);
plot(t1, g2);
subplot(4,1,3);
plot(t1, g3);
subplot(4,1,4);
plot(t1, go1);

figure;

fs2 = 10;
t2 = [0:1/fs2:1-1/fs2];
g1 = cos(6*pi.*t2);
g2 = cos(14*pi.*t2);
g3 = cos(26*pi.*t2);
go2 = g1+g2+g3;

subplot(4,1,1);
plot(t2, g1);
subplot(4,1,2);
plot(t2, g2);
subplot(4,1,3);
plot(t2, g3);
subplot(4,1,4);
plot(t2, go2);

figure;

subplot(3,1,1);
plot(t,g);
subplot(3,1,2);
plot(t1,go1);
subplot(3,1,3);
plot(t2,go2);
figure;

for i=1:length(g)
    gr1(i)=sum(go1.*sinc(fs1.*(t(i)-t1)));
end

subplot(2,1,1);
plot(t,gr1);

for i=1:length(g)
    gr2(i)=sum(go2.*sinc(fs2.*(t(i)-t2)));
end

subplot(2,1,2);
plot(t,gr2);
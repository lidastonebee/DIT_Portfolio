N = 4;
l = 1024;
t = [0:1/l:1-1/l];
A = zeros(N,l);
for i=1:N
    A(i,:)=random('unid',4,1,1)*cos(2*pi*random('unid',4,1,1)*t + random('Uniform',-pi,pi,1,1)) + 0.1*randn(1,l);
    subplot(N,1,i); plot(t,A(i,:));
end
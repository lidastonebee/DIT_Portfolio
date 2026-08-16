x = normrnd(0,1,1,100);
y = normrnd(0,1,1,100);
z = (4*x+y)/5;
p = mycorr(x,y);
disp(p);
plot(x,y,'+');
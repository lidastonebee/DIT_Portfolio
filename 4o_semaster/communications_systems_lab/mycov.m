function c = mycov(x,y)
%UNTITLED Summary of this function goes here
%   Detailed explanation goes here
mx = mean(x);
my = mean(y);
c = mean((x-mx).*(y-my));
end
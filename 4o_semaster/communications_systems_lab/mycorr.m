function [p] = mycorr(x,y)
%UNTITLED2 Summary of this function goes here
%   Detailed explanation goes here
p = mycov(x,y)/(std(x).*std(y));
end
function [d, y, e] = quantizer(x, L)
%UNTITLED2 Summary of this function goes here
%   Detailed explanation goes here
A = max(x);
d = (2*A)/L;
y = zeros(1, length(x));
if (mod(L, 2) == 0)
    for i=1:length(x)
        
    end
end
end
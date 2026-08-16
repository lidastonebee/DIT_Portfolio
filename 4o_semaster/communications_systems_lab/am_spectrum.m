function X = am_spectrum(x)
%UNTITLED4 Summary of this function goes here
%   Detailed explanation goes here
X=abs(fftshift(fft(x)));
end
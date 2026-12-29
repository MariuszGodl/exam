function [D] = density(t)
delta=3;
u=10;
b=delta*sqrt(2*pi);
power=-((t-u).^2)/(2*delta.^2);
D=(1/b)*exp(power);
end

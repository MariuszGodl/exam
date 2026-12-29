function [value] = compute_impedance( omega )

result = 1/(sqrt(1/725^2 + ( omega*0.00008 - 1/(omega*2) )^2 ));
value = result - 75;
end
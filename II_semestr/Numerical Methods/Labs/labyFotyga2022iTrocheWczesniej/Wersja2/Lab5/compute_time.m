function [value] = compute_time( time )

result = 2000 * log(150000 / (150000 - 2700*time )) - 9.81*time;
value = result - 750;
end
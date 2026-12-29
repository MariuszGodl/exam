clc
clear all 
close all
load wig20;

SIGNAL = zeros(1000,1);
EMA_12_vector = zeros(1000,1);
EMA_26_vector = zeros(1000,1);

for i = 30:length(WIG20)
    N12 = 12;
    alpha = 2/(N12 + 1);
    alpha_vect12 = (1-alpha).^[0:N12];
    denominator_EMA = sum(alpha_vect12);
    numerator_EMA = alpha_vect12(end:-1:1)*WIG20(i-N12:i);
    EMA_12 = numerator_EMA / denominator_EMA;
    EMA_12_vector(i) = EMA_12;

    N26 = 26;
    alpha = 2/(N26 + 1);
    alpha_vect26 = (1-alpha).^[0:N26];
    denominator_EMA = sum(alpha_vect26);
    numerator_EMA = alpha_vect26(end:-1:1)*WIG20(i-N26:i);
    EMA_26 = numerator_EMA / denominator_EMA;
    EMA_26_vector(i) = EMA_26;

    MACD = EMA_12_vector - EMA_26_vector;

    N9 = 9;
    alpha = 2/(N9 + 1);
    alpha_vect9 = (1-alpha).^[0:N9];
    denominator_EMA = sum(alpha_vect9);
    numerator_EMA = alpha_vect9(end:-1:1)*MACD(i-N9:i);
    EMA_9 = numerator_EMA / denominator_EMA;
    SIGNAL(i) = EMA_9;
end
plot(MACD)
hold on
plot(SIGNAL)
plot(WIG20)
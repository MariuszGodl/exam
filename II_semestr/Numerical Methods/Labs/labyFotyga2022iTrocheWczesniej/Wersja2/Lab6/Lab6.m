clc
clear all 
close all

load("trajectory2.mat", "x", "y", "z","n")
plot3(x, y, z, 'o')
grid on
axis equal
interp3(x,y,z)
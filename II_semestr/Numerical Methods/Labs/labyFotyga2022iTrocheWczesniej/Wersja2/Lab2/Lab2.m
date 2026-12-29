clc
clear all
close all

% Problem A
Edges = [1 4; 1 6;
        2 3; 2 4; 2 5;
        3 5; 3 6; 3 7;
        4 5; 4 6;
        5 4; 5 6;
        6 4; 6 7;
        7 6]'; %connection between pages

% Problem B
d = 0.85; %damping factor
n = max(max(Edges)); %number of pages
b = (ones(n, 1)-d)/n; %RHS vector
I = speye(n); %identity matrix
B0 = zeros(n,n); 
for i = 1:size(Edges, 2)
    B0(Edges(2,i),Edges(1,i)) = 1;
end %matrix of connections
B = sparse(Edges(2,:), Edges(1,:), 1); %faster way
l = sum(B); %number of links outgoing 
A = sparse(diag(1./l)); %matrix of inverse of l
M = sparse(I - d * B * A);

% Problem C
r = M\b;

% Problem D
bar(r);
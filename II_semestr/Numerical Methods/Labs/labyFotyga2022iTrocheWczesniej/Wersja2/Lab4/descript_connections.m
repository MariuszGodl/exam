function [A, B, I, b, M] = descript_connections(Edges)
n = max(max(Edges));
nr_of_links = size(Edges,2);
d = 0.85;

b = ones(n,1) * (1 - d)/n;
I = speye(n);
B = sparse(Edges(2, :), Edges(1, :), ones(1,nr_of_links));
L = full(sum(B))  ; 
A = sparse(1:n, 1:n, 1./L);
M = I - d * B * A;

end
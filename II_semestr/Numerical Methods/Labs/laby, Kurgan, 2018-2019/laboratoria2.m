Edges = [1,4; 1,6; 2,3; 2,4; 2,5; 3,5;3,6; 3,7; 4,5; 4,6; 5, 4; 5, 6; 6, 4; 6, 7; 7,6]';
N = max(max(Edges));
size(Edges);
I = (eye(N));
b=ones(1,N);
d=0.85;
s=(1-d)/N;
b=s*b;
B=sparse(Edges(2,:),Edges(1,:), 1);
L = ones (1,N);
% for i=1:N
%     L(i)=sum(B(:,i));
% end
L=sum(full(B));
A=sparse(diag(1./L));

M = I - d * B * A;
r = M\b';
bar(r);
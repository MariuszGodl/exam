%Task E
clc
clear all
close all
N = [500, 1000, 3000, 6000,12000];
function [Edges] = generate_network(N, density)

Edges = randi(N, 2, N * density) ;

Edges(:, find((Edges(1,:) - Edges(2,:))==0))=[];    

Edges_temp = sortrows(Edges'); 
d_connections = find(sum(abs(Edges_temp(2:end,:) - Edges_temp(1:end-1,:)),2) == 0);  
Edges_temp(d_connections,:) = [];   
Edges = Edges_temp';

Sites_uniq = unique(Edges(1,:));
nr_of_end_sites = 0;

  for k = 1:N
      if ~ismember(k, Sites_uniq)
          nr_of_end_sites = nr_of_end_sites + 1;
          Edges = [Edges [[ones(1,N-1) * k]; [1:k-1 k+1:N]]];
      end
  end

end

density=10;
eps=10^-10;
iterMax=10^3;

for i=1:1:length(N)
   Z = N(i);
  [Edges] = generate_network(Z,density);
  I = (eye(Z));
  b = ones(1,Z);
  d = 0.85;
  s = (1 - d)/Z;
  b = s*b;
  B = sparse(Edges(2,:),Edges(1,:), 1);
  L = ones (1,Z);
  L = sum(full(B));
  A = sparse(diag(1./L));
  
  M = I - d * B * A;
  
  L=tril(M,-1);
  U=triu(M,1);
  D=diag(diag(M));
  r = ones(Z,1);
  
  tic
  fprintf('Executing Jacobi method for N=%i:\n',N(i));
   
  for j = 1:1:iterMax
     r = (-D)\(L+U) * r + (D)\b';
     res=M*r-b';
     nres(j)= norm(res);
     disp(nres(j)) % displays the current norm of 'res'
     if nres(j)<=eps % stop condition
        timeJacobi(i)=toc;
        iter(i)=j;
        nresAll(i)=nres(j);
        fprintf('Number of iterations for N=%i: %i\n',N(i),iter(i));
        break
     end
   end
end

figure(1)
plot(N,timeJacobi)
saveas(gcf,'taskE_175599','png')

figure(2)
plot(N,iter)
saveas(gcf,'taskE_175599','png')

figure(3)
plot(N,nresAll)
saveas(gcf,'taskE_175599','png')
    

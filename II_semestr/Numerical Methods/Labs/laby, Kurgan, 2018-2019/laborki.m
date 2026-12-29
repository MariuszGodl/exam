N = [500, 1000, 3000, 6000];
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

k = length(N);
density = 10;
%w przypadku for'a ostatnia przypisana wartosc zostaje
for i = 1:k
  tic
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
  r = inv(M)*b';
  % nie wiem ktory, czy z b czy z b'
  % r = M\b';
  timeDirect(i)= toc; 
endfor

figure(1)
plot(N, time)
saveas(gcf,'taskD_175599','png')

figure(2)
plot(N, semilogy(time))
saveas(gcf,'taskD_semilog_175599','png')


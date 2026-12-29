N=10;
density =3;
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
[Edges] = generate_network(N,density);

%N=10;
%density = 3;
%Edges=generate_network(N,density);
I = (eye(N));
b=ones(1,N);
d=0.85;
s=(1-d)/N;
b=s*b;
B=sparse(Edges(2,:),Edges(1,:), 1);
L = ones (1,N);
L=sum(full(B));
A=sparse(diag(1./L));

M = I - d * B * A;
r = M\b';
bar(r);





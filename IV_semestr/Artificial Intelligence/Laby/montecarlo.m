pB = 0.70;
pW = 0.007;
pS_W = 0.17;
pS_nie_W = 0.07;
pG_S = 0.10;
pG_nie_S = 0.03;
pZ_B_S = 0.60;
pZ_nie_B_S = 0.15;
pZ_B_nie_S = 0.35;
pZ_nie_B_nie_S = 0.05;
pU_Z = 0.1;
pU_nie_Z = 0.02;

z = zeros(n,6);
x = 100000;

for i = 1:x
  W = rand < pW;
  B = rand < pB;

  if (W == 1)
        S = rand < pS_W;
  else
        S = rand < pS_nie_W;
  end
    
  if (S == 1 && B == 0 ) 
    Z = rand < pZ_nie_B_S;
  end        
  if (S == 0 && B == 0)     
          Z = rand < pZ_nie_B_nie_S;
  end
  if (S == 1 && B == 1)
          Z = rand < pZ_B_S;
  end
  if (S == 0 && B == 1)
         Z = rand < pZ_B_nie_S;
  end
if (S == 0)
         G = rand < pG_nie_S;
  end
  if (S==1)
          G = rand < pG_S;
  end
  

   if (Z == 1)
        U = rand(1) < pU_Z;
   end
   if (Z==0)
        U = rand(1) < pU_nie_Z;
   end

       z(i,:) = [W,B,S,Z,G,U];
end

sW = sum(z(:,1));
sB = sum(z(:,2));
sS = sum(z(:,3));
sZ = sum(z(:,4));
sG = sum(z(:,5));
sU = sum(z(:,6));

wykres = zeros(n,1);
licznik = 0;
for i = 1:n
    if (z(i,6) == 1 && z(i,2) == 0)
        licznik=licznik + 1;
    end
    wykres(i,:) = licznik/(i);
    wykres(i,:) =  wykres(i,:)/(n);
    wykres(i,:) =  wykres(i,:)/(1-pB);
end
%wykres;
%plot(wykres)
temp = licznik/n;
pUinB = temp/(1-pB)

licznik2 = 0;
licznik3 = 0;
for i = 1:n
    if (z(i,3) == 1 && z(i,6) == 1)
        licznik2=licznik2 + 1;
        if(z(i,1) == 1)
            licznik3 = licznik3 + 1;
    end
  end
    wykres2(i,:) = licznik2/(i);
    wykres2(i,:) =  wykres2(i,:)/(n);
    wykres2(i,:) =  wykres2(i,:)/(pS_W);
    wykres3(i,:) = licznik3/(i);
    wykres3(i,:) =  wykres3(i,:)/(n);
    wykres3(i,:) =  wykres3(i,:)/(pS_W);
end

SiU = licznik2/n;
WiSiU = licznik3/n;

pWSiU = WiSiU/SiU 

licznik4 = 0;
for i = 1:n
    if (z(i,5) == 1 && z(i,6) == 1)
        licznik4=licznik4 + 1;
    end
     wykres4(i,:) = licznik4/(i);
    wykres4(i,:) =  wykres4(i,:)/(n);
    wykres4(i,:) =  wykres4(i,:)/(pS_W);
end

UiG = licznik4/n

plot(wykres3)
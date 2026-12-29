rm(list = ls())
#Podane
B = .7
W = .007
S.W = .17
S.notW = .07
G.S = .1
G.notS = .03
Z.BiS = .6
Z.notBiS = .15
Z.BinotS = .35
Z.notBinotS = .05
U.Z = .1
U.notZ = .02

#1
S = S.W * W + S.notW * (1 - W)
Z.notB = Z.notBiS * S + Z.notBinotS * (1 - S)
U.notB = U.Z * Z.notB + U.notZ * (1 - Z.notB)

#222
#### TO JEST DOBRE  Z = Z.BiS * B * S + Z.BinotS * B * (1 - S) + Z.notBiS * (1 - B) * S + Z.notBinotS * (1 - S) * (1 - B)
#### TO JEST DOBRE  U = U.Z * Z + U.notZ * (1 - Z)
Z.S = Z.BiS * B + Z.notBiS * (1 - B)
WiS = W * S.W
WiSiU = U.Z * Z * WiS + U.notZ * (1 - Z) * WiS
WiS.U = WiSiU / U
U.S = U.Z * Z.S + U.notZ * (1 - Z.S)
S.U = U.S * S / U
SiU = U.S * S
W.SiU = WiSiU / SiU

W.SiU = (W * S.W * U.S) / (U.S * S)


#3
G = G.S * S + G.notS * (1 - S)
BiS = B * S
Z = Z.BiS * BiS + Z.notBinotS * (1 - BiS)
U = U.Z * Z + U.notZ * (1 - Z)
UiG = U * G

(odp = c(U.notB, W.SiU, UiG))

#1
#P(S) = P(S|W) * P(W) + P(S|~W) * (1 - P(W))
#P(Z|~B) = P(Z|~B,S) * P(S) + P(Z|~B,~S) * (1 - P(S))
#P(U|~B) = P(U|Z) * P(Z|~B) + P(U|~Z) * (1 - P(Z|~B))

#2
#P(Z|S) = P(Z|B,S) * P(B) + P(Z|~B,S) * (1 - P(B))
#P(U|S) = P(U|Z) * P(Z|S) + P(U|~Z) * (1 - P(Z|S))
#P(S,U) = P(U|S) * P(S)
#P(Z|~S) = P(Z|B,~S) * P(B) + P(Z|~B,~S) * (1 - P(B))
#
#P(U|S,W) =
#P(U|Z) * P(Z|S) * P(S|W) +
#P(U|Z) * P(Z|S) * P(S|~W) +
#P(U|Z) * P(Z|~S) * P(S|W) +
#P(U|Z) * P(Z|~S) * P(S|~W) +
#P(U|~Z) * P(Z|S) * P(S|W) +
#P(U|~Z) * P(Z|S) * P(S|~W) +
#P(U|~Z) * P(Z|~S) * P(S|W) +
#P(U|~Z) * P(Z|~S) * P(S|~W)
#
#P(W,S,U) = P(U|S,W) * P(S|W) * P(W)
#P(W|S,U) = P(W,S,U) / P(S,U)

#3
#P(G) = P(G|S) * P(S) + P(G|~S) * (1 - P(S))
#P(B,S) = P(B) * P(S)
#P(Z) = P(Z|B,S) * P(B,S) + P(Z|~B,~S) * (1 - P(B,S))
#P(U) = P(U|Z) * P(Z) + P(U|~Z) * (1 - P(Z))
#P(U,G) = P(U) * P(G)

#Formulas:
#P(A,B) = P(A|B) * P(B)
#P(A|B) = P(A,B) / P(B)
#install.packages('pacman')
pacman::p_load(dplyr)


m1 = function(X) {
  tibble(U1 = if_else(runif(X) < .007,if_else(runif(X) < .17,if_else(runif(X) < .15,if_else(runif(X) < .1,1,0),0),0),0)) %>%
  mutate(U2 = if_else(runif(X) < .007,if_else(runif(X) < .17,if_else(runif(X) < .15,0,if_else(runif(X) < .02,1,0)),0),0)) %>%
  mutate(U3 = if_else(runif(X) < .007,if_else(runif(X) < .17,0,if_else(runif(X) < .05,if_else(runif(X) < .1,1,0),0)),0)) %>%
  mutate(U4 = if_else(runif(X) < .007,if_else(runif(X) < .17,0,if_else(runif(X) < .05,0,if_else(runif(X) < .02,1,0))),0)) %>%
  mutate(U5 = if_else(runif(X) < .007,0,if_else(runif(X) < .07,if_else(runif(X) < .15,if_else(runif(X) < .1,1,0),0),0))) %>%
  mutate(U6 = if_else(runif(X) < .007,0,if_else(runif(X) < .07,if_else(runif(X) < .15,0,if_else(runif(X) < .02,1,0)),0))) %>%
  mutate(U7 = if_else(runif(X) < .007,0,if_else(runif(X) < .07,0,if_else(runif(X) < .05,if_else(runif(X) < .1,1,0),0)))) %>%
  mutate(U8 = if_else(runif(X) < .007,0,if_else(runif(X) < .07,0,if_else(runif(X) < .05,0,if_else(runif(X) < .02,1,0))))) %>%
  summarise(outcome = sum(colSums(.))/X)
}
plot(1:5,mapply(m1,c(1e2,1e3,1e4,1e5,1e6)), 'l')
#counter = 0
#zaj = 0

# zajscia W / zajscia U,S
m2 = function(X) {
  tibble(W = rep(X, 0), S = rep(X, 0)) %>%
  mutate(U1 = if_else(runif(X) < .007,W = W + 1 & if_else(runif(X) < .17 & runif(X) > .7,S = S + 1 & if_else(runif(X) < .15,if_else(runif(X) < .1,1,0),0),0),0)) %>%
  mutate(U2 = if_else(runif(X) < .007,W = W + 1 & if_else(runif(X) < .17 & runif(X) > .7,S = S + 1 & if_else(runif(X) < .15,0,if_else(runif(X) < .02,1,0)),0),0)) %>%
  mutate(U3 = if_else(runif(X) < .007,W = W + 1 & if_else(runif(X) > .17 & runif(X) > .7,if_else(runif(X) < .05,if_else(runif(X) < .1,1,0),0),0),0)) %>%
  mutate(U4 = if_else(runif(X) < .007,W = W + 1 & if_else(runif(X) > .17 & runif(X) > .7,if_else(runif(X) < .05,0,if_else(runif(X) < .02,1,0)),0),0)) %>%
  mutate(U5 = if_else(runif(X) < .007,W = W + 1 & if_else(runif(X) < .17 & runif(X) < .7,S = S + 1 & if_else(runif(X) < .6,if_else(runif(X) < .1,1,0),0),0),0)) %>%
  mutate(U6 = if_else(runif(X) < .007,W = W + 1 & if_else(runif(X) < .17 & runif(X) < .7,S = S + 1 & if_else(runif(X) < .6,0,if_else(runif(X) < .02,1,0),0),0),0)) %>%
  mutate(U7 = if_else(runif(X) < .007,W = W + 1 & if_else(runif(X) > .17 & runif(X) < .7,if_else(runif(X) < .35,if_else(runif(X) < .1,1,0),0),0),0)) %>%
  mutate(U8 = if_else(runif(X) < .007,W = W + 1 & if_else(runif(X) > .17 & runif(X) < .7,if_else(runif(X) > .35,if_else(runif(X) < .02,1,0),0),0),0)) %>%
  mutate(U9 = if_else(runif(X) > .007,if_else(runif(X) < .07,S = S + 1 & if_else(runif(X) < .15,if_else(runif(X) < .1,1,0),0),0),0)) %>%
  mutate(U10 = if_else(runif(X) > .007,if_else(runif(X) < .07,S = S + 1 & if_else(runif(X) > .15,if_else(runif(X) < .02,1,0),0),0),0)) %>%
  mutate(U11 = if_else(runif(X) > .007,if_else(runif(X) > .07,if_else(runif(X) < .05,if_else(runif(X) < .1,1,0),0),0),0)) %>%
  mutate(U12 = if_else(runif(X) > .007,if_else(runif(X) > .07,if_else(runif(X) > .05,if_else(runif(X) < .02,1,0),0),0),0)) %>%
  mutate(U = rowsum(.-c(W,S))) %>%
  summarise(if_else(U > 0,if_else(S > 0,counter = counter + 1 & if_else(W > 0,zaj = zaj + 1)))) %>%
  summarise(zaj / counter)
}

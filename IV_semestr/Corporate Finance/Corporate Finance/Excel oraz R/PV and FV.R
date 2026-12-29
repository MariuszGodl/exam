install.packages("FinCal")
library(FinCal)


#We put in a bank 100$ for ten years. The interest rate is equal to 5% yearly. 
#Calculate the FV of that investment.

Problem1 <- fv(r=0.05, n=10, pv=-100)

#or

problem1v2.0 <- fv.simple(r=0.05, n=10, pv=-100)

#How much is worth today a payment equal to 100$, that you will receive after ten years? 
#The interest rate is equal to 5% yearly. Calculate the FV of that investment.

Problem2 <- pv(r=0.05, n=10, fv=-100)

#or

Problem2v2.0 <- pv.simple(r=0.05, n=10, fv=-100)

#We put, always at the beginning of each year, in a bank 100$. 
#The interest rate is equal to 5% yearly. Calculate the FV of that investment after ten years.

Problem3 <- fv(r=0.05, n=10, pmt=-100, type=1)

#or

Problem3v2.0 <- fv.annuity(r=0.05, n=10, pmt=-100, type=1)


#Your company receive a bank loan at an amount of 100000$, 
#the interest rate is equal to 7% yearly. You will be repaing that loan in monthly instalments 
#for 4 years. You will be paying at the end of the month. Calculate the montly value of the 
#instalment if you will be paying each month the same amount.

Problem4 <- pmt(r=0.07/12, n=4*12, pv=-100000, fv=0, type=0)


Problem3a <- fv(r = 0.1, n = 10, pmt = -400, type = 0)
Problem3b <- fv(r = 0.05, n = 5, pmt = -200, type = 0)
Problem3c <- fv(r = 0, n = 5, pmt = -400, type = 0)
Problem3da <- fv(r = 0.1, n = 10, pmt = -400, type = 1)
Problem3db <- fv(r = 0.05, n = 5, pmt = -200, type = 1)
Problem3dc <- fv(r = 0, n = 5, pmt = -400, type = 1)

Problem4a <- pv(r = 0.1, n = 10, pmt = -400, type = 0)
Problem4b <- pv(r = 0.05, n = 5, pmt = -200, type = 0)
Problem4c <- pv(r = 0, n = 5, pmt = -400, type = 0)
Problem4da <- pv(r = 0.1, n = 10, pmt = -400, type = 1)
Problem4db <- pv(r = 0.05, n = 5, pmt = -200, type = 1)
Problem4dc <- pv(r = 0, n = 5, pmt = -400, type = 1)

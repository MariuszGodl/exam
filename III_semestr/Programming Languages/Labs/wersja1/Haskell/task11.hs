-- by Piotr Juszczyk
-- na 100%

import Data.List

sortuj :: Ord a => [a] -> [a]
sortuj [] = []
sortuj (pierwszy:reszta) =
    let mniejsze = sortuj [w | w<-reszta, w<pierwszy]
        rowne = [pierwszy] ++ [w | w<-reszta, w==pierwszy]
        wieksze = sortuj [w | w<-reszta, w>pierwszy]
    in  (mniejsze ++ rowne) ++ wieksze

czy_rowne :: Ord a => [a] -> [a] -> Bool
czy_rowne [] [] = True
czy_rowne (x01:xr1) (x02:xr2) =
    if x01 /= x02 then False else czy_rowne xr1 xr2

czy_perm :: Ord a => [a] -> [a] -> Bool
czy_perm [] _ = False
czy_perm _ [] = False
czy_perm (x01:xr1) (x02:xr2) =
    if length xr1 /= length xr2 then False else czy_rowne (sortuj (x01:xr1)) (sortuj (x02:xr2))

main = do
    wejscie <- getLine
    let x = (read wejscie :: [Int])
    wejscie <- getLine
    let y = (read wejscie :: [Int])
    print (czy_perm x y)

-- by Piotr Juszczyk
-- na 100%

import Data.List

odl_od_srodka :: (Floating a, Ord a) => (a, a) -> a
odl_od_srodka (x, y) = sqrt (x*x + y*y)

sortuj :: (Floating a, Ord a) => [(a, a)] -> [(a, a)]
sortuj [] = []
sortuj (pierwsza:reszta) =
    let mniejsze = sortuj (filter (\(x, y) -> odl_od_srodka (x, y) < odl_od_srodka pierwsza) reszta)
        rowne = [pierwsza] ++ filter (\(x, y) -> odl_od_srodka (x, y) == odl_od_srodka pierwsza) reszta
        wieksze = sortuj (filter (\(x, y) -> odl_od_srodka (x, y) > odl_od_srodka pierwsza) reszta)
    in  (mniejsze ++ rowne) ++ wieksze

main = do
    wejscie <- getLine
    let x = (read wejscie :: [(Float, Float)])
    print (sortuj x)

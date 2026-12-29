-- 1)
l = [1,3,-4,3]
l_ind = zip l [1..length l]
 -- Zipujemy (spinamy ze sobą) dwie listy - listę l oraz listę zawierającą jej indeksy
--- Tę drugą tworzymy, generując liczby od 1 do (length l), czyli długości listy l


-- 2)
ind x l = let
    list_with_indices = zip l [1..length l]
    searched_elements = filter (\(value, _) -> value == x) list_with_indices in map snd searched_elements
-- Generujemy listę pomocniczą zawierającą pary (wartość, indeks) podobnie jak w zadaniu wcześniej
-- Następnie filtrujemy ją, aby uzyskać listę złożoną tylko z list, których pierwszy element (value) jest równy x
-- Używamy do tego wyrażenia lambda (\(value, _) -> value == x) w którym dopasowujemy każdy element listy do wzorca (value, _) 
-- Na końcu używamy funkcji map, która do każdego elementu na liście searched_elements zastosuje funkcję "snd" (od second)
-- zwracając tym samym wszystkie drugie elementy (czyli indeksy, o które nam chodziło)


-- 3)
-- Niestety nie mam w głowie na tyle matematyki, by w miarę szybko dojść do tego, o co chodzi w tym zadaniu.
-- Rozumiem, że otrzymujemy listę wektorów (cztery wektory), ale jak w takim wypadku mamy uzyskać iloczyn skalarny z nich wszystkich?
-- Bez problemu możemy wyliczyć iloczyn skalarny między dwoma wektorami, więc może jednak chodzi tu o iloczyn wektorowy czterech wektorów? 
-- Tak czy inaczej, w zadaniu należy dopisać dwa argumenty funkcji foldl - pierwszym będzie jakaś funkcja, która będzie operować na kolejnych elementach listy
-- Zaś drugim element początkowy, od którego rozpoczniemy "zwijanie" listy.


-- 4)
getVarL l = let
    generate_list first others =  map (\e -> [first, e]) others 
    list_of_lists = map (\e -> generate_list e l) l in concat list_of_lists
-- Tworzymy sobie funkcję pomocniczą "generate_list", która po podaniu dwóch parametrów: first - pojedynczej liczby, oraz others = listy liczb,
-- będzie tworzyła listę złożoną z par w postaci (first, x_i), gdzie x_i to kolejne elementy listy others. Czyli np. wywołując
-- generate_list 5 [3,7,2] otrzymamy wynik w postaci [[5,3],[5,7],[5,2]]
-- Funkcji tej używamy w kolejne linii, gdzie mapujemy każdy element naszej listy wejściowej do postaci takiej właśnie listy list. 
-- Na sam koniec używamy funkcji concat, która "spłaszczy" naszą listę list, tzn. z listy w postaci [[[1,1],[1,2]],[[2,1],[2,2]]]
-- uczyni nam pojedynczą listę  [[1,1],[1,2],[2,1],[2,2]]


-- 5)
remFromL x l = filter (/=x) l
-- Filtrujemy listę l, podając jako warunek to, że element ma być rózny ( symbol /= ) od x.
-- Równie dobrze (choć niepotrzebnie komplikując) można by to zrobić przy użyciu funkcji lambda:
remFromL x l = filter (\n -> n/=x) l
-- Albo za pomocą lists comprehensions:
remFromL x l = [n | n <- l, n /= x] 


-- 6)
getVarNoRepl l = let
    generate_list first others =  map (\e -> [first, e]) (filter (/=first) others)
    list_of_lists = map (\e -> generate_list e l) l in concat list_of_lists
-- Bardzo podobnie jak w zadaniu czwartym, z tą różnicą, że w funkcji generującej pary elementów
-- Dokładamy w drugim argumencie filtrowanie, które wyrzuca nam elementy, będące takie same jak first


-- 7)
isSorted [x, y] = x <= y
isSorted (first:second:others) = first <= second && isSorted (second : others)
-- Jeśli otrzymujemy listę dwuelementową, to jest ona posortowana jeżeli pierwszy element jest mniejszy bądź równy od drugiego
-- Jeśli zaś lista jest dłuższa, to jest posortowana wtedy gdy pierwszy element jest mniejszy lub równy od kolejnego oraz wszystkie pozostałe
-- elementy listy też są posortowane (używamy wywołania rekurencyjnego)
-- Nie zdefiniowałem zachowania dla listy pustej, ale można dopisać, żeby zwracało np. True


-- 8)
permuteL [] = []
permuteL [a, b] = [[a,b], [b, a]]
permuteL l = let
    listWithoutElem x = filter (/=x) l
    generate_list first =  map (\e -> first : e) (permuteL (listWithoutElem first))    
    list_of_lists = map (\e -> generate_list e) l in concat list_of_lists
-- Zadanie podobne do zad. 6, ale z kilkoma różnicami. W funkcji "generate_list" mapujemy poddane permutacji pozostałe elementy listy 
-- (bez elementu first, utworzyliśmy funkcję pomocniczą listWithoutElem, żeby było czytelniej), ale w taki sposób, że nie tworzymy z nich par jak poprzednio,
-- ale doklejamy first do kolejnych list.
-- Oprócz tego, tak jak było to zasugerowane w treści zadania, definiujemy permuteL dla listy pustej, a także dla listy zawierającej dwa elementy
-- dzięki czemu nasza permutacja działa jak należy, tzn. wykonuje wszystkie możliwe przestawienia elementów


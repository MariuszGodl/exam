using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace algorytm
{
    class Program
    {
        /*
         
         * 
PROCEDURE Quicksort( l, r )
BEGIN
    WHILE l < r DO                 { dopóki fragment dłuższy niż 1 element }
    BEGIN
        i := PodzielTablice( l, r );
        IF (i-l) ≤ (r-i) THEN        { sprawdź, czy lewa część krótsza }
        BEGIN                      { TAK? }
            Quicksort( l, i-1 );     { posortuj lewą, krótszą część }
            l := i+1                 { i kontynuuj dzielenie dłuższej }
        END
        ELSE
        BEGIN                      { NIE }
            Quicksort( i, r );       { posortuj prawą, krótszą część }
            r := i-1                 { i kontynuuj dzielenie dłuższej }
        END
    END
END
         * */

        /*
         * PSEUDOKOD
         *func QSORT(A, l, h)
         *  x := A[RandInt(l,h)]
         *  i := l
         *  j := h
         *  
         * do
         *  while A[i] < x
         *      i := i+1
         *  endwhile
         *  
         *  while A[j] > x
         *      j := j-1
         *  endwhile
         *  
         *  if i <= j
         *      zamien A[i] z A[j]
         *      i := i+1
         *      j := j-1
         *  endif
         * while i < j
         * 
         * if l < j
         *  QSORT(A,l,j)
         * endif
         * 
         * if h > i
         *  QSORT(A,i,h)
         * endif
         *  
         *endfunc
         * 
         * 
         * */
        private static void QSort(ref string[][] tab, int l, int h, int col)
        {
            Random rand = new Random();
            string x = tab[rand.Next(h-l)+l+1][col];
            int i = l, j = h;
            do
            {
                while (tab[i][col].CompareTo(x) < 0)
                    ++i;
                while (tab[j][col].CompareTo(x) > 0)
                    --j;
                if (i <= j)
                {
                    for (int c = 0; c < tab[0].Length; ++c)
                    {
                        string tmp = tab[i][c];
                        tab[i][c] = tab[j][c];
                        tab[j][c] = tmp;
                    }
                    ++i;
                    --j;
                }
            }
            while (i < j);
            if (l < j)
                QSort(ref tab, l, j, col);
            if (h > i)
                QSort(ref tab, i, h, col);
        }

        //http://pl.wikipedia.org/wiki/Algorytm_Luhna
        //mod 10
        /*PSEUDOKOD:
         * 
         * dodawanie cyfry kontrolnej
         * 
         *1.func LUHN(A,n)
         *2.  sum1 := 0
         *3.  sum2 := 0 
         *4.  for i in n-1..1 step -2
         *5.      sum1 := sum1 + A[i]
         *6.  endfor
         *7.  for i in n..1 step -2
         *8.      if 2*A[i] > 9
         *9.          sum2 := sum2 + suma_cyfr(2*A[i])
         *10.      else
         *11.          sum2 := sum2 + A[i]
         *12.      endif
         *13.  endfor
         *14.  if (sum1 + sum2) % 10 = 0
         *15.      A[n+1] := (sum1 + sum2) % 10
         *16.  else
         *17.      A[n+1] := 10 - ((sum1 + sum2) % 10)
         *18.  endif
         *19.endfunc
         *
         * sprawdzanie poprawności
         
         *1.func LUHN2(A,n)
         *2.  powtórz kroki 2-13 z funkcji LUHN
         *3.      if (sum1+sum2) % 10 = 0
         *4.          return true
         *5.      else
         *6.          return false
         *7.      endif
         *8.  endfunc
         * * */
        public static bool Luhn(ref string number, bool mod)
        {
            int sum1 = 0;
            int sum2 = 0;
            //sumujemy liczby na miejscach nieparzystych
            for(int i = number.Length-2 ; i >= 0 ; i -= 2)
                sum1 += (number[i] - '0');
            //sumujemy liczby na miejscach parzystych
            for (int i = number.Length-1; i >= 0; i -= 2)
            {
                //podwajamy cyfrę
                int a = 2 * (number[i]-'0');
                //jeśli wynik mniejszy od 9 - dodajemy do sumy
                if (a < 9)
                    sum2 += a;
                // wprzeciwnym razie - dodajemy sumę cyfr wyniku
                else
                    sum2 += (a % 10 + 1);
            }
            //dodajemy sumy
            sum1 += sum2;
            sum1 %= 10;
            if (!mod)
            {
                if (sum1 != 0)
                    sum1 = 10 - sum1;
                number += sum1.ToString();
                return false;
            }
            else
            {
                //jeśli wynik jest podzielny przez 10 - liczba jest prawidłowa
                if (sum1 == 0)
                    return true;
                else
                    return false;
            }
        }

        static void Main(string[] args)
        {
            string str = "92480";
            Console.WriteLine(str);
            Luhn(ref str, false);
            Console.WriteLine(str);
            Console.WriteLine(Luhn(ref str, true));

            string[] tab = new string[]
            {
                "2012-07-12 abrc fhgj sdga",
                "2012-04-12 fjgr acbd llgb",
                "2012-03-12 bdhj hgju kale",
                "2012-11-12 hduj laok juch",
                "2012-03-02 edab bhlo abcd"
            };

            string[][] tr = new string[tab.Length][];
            for (int i = 0; i < tab.Length; ++i)
                tr[i] = tab[i].Split(' ');

            for (int i = 0; i < tr.Length; ++i)
            {
                for (int j = 0; j < tr[i].Length; ++j)
                    Console.Write(tr[i][j] + " ");
                Console.WriteLine();
            }
            Console.WriteLine();

            QSort(ref tr, 0, tr.Length - 1, 0);

            for (int i = 0; i < tr.Length; ++i)
            {
                for (int j = 0; j < tr[i].Length; ++j)
                    Console.Write(tr[i][j] + " ");
                Console.WriteLine();
            }
        }
    }
}

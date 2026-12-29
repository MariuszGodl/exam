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
        private static void QSort(ref string[] tab, int l, int h)
        {
            string x = tab[(l+h)/2];
            int i = l, j = h;
            do
            {
                while (tab[i].CompareTo(x) < 0)
                    ++i;
                while (tab[j].CompareTo(x) > 0)
                    --j;
                if (i <= j)
                {
                    string tmp = tab[i];
                    tab[i] = tab[j];
                    tab[j] = tmp;
                    ++i;
                    --j;
                }
            }
            while (i < j);
            if (l < j)
                QSort(ref tab, l, j);
            if (h > i)
                QSort(ref tab, i, h);
        }

        private static void Sort(ref string[][] transfer, int col)
        {
            QSort(ref transfer[col], 0, transfer[col].Length-1);
        }


        //http://pl.wikipedia.org/wiki/Algorytm_Luhna
        //mod 10
        public static bool Luhn(ref string number, bool mod)
        {
            int sum1 = 0;
            int sum2 = 0;
            //sumujemy liczby na miejscach nieparzystych
            for(int i = number.Length-1 ; i >= 0 ; i -= 2)
                sum1 += (number[i] - '0');
            //sumujemy liczby na miejscach parzystych
            for (int i = number.Length-2; i >= 0; i -= 2)
            {
                //podwajamy cyfrę
                int a = 2 * (number[i]-'0');
                //jeśli wynik mniejszy od 9 - dodajemy do sumy
                if (a < 9)
                    sum2 += a;
                // wprzeciwnym razie - dodajemy sumę cyfr wyniku
                else
                    sum2 += (a % 10 + a / 10);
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
                if ((sum1 + sum2) % 10 == 0)
                    return true;
                else
                    return false;
            }
        }

        static void Main(string[] args)
        {
            string str = "4853928344613904";
            Console.WriteLine(str);
            Luhn(ref str, false);
            Console.WriteLine(str);
            Console.WriteLine(Luhn(ref str, true));

            string[] tab = new string[]
            {
                "abrc fhgj sdga",
                "fjgr acbd llgb",
                "bdhj hgju kale",
                "hduj laok juch",
                "edab bhlo abcd"
            };

            string[][] tr = new string[tab.Length][];
            for (int i = 0; i < tab.Length; ++i)
                tr[i] = tab[i].Split(' ');

            //for (int i = 0; i < tr.Length; ++i)
            //{
            //    for (int j = 0; j < tr[i].Length; ++j)
            //        Console.Write(tr[i][j] + " ");
            //    Console.WriteLine();
            //}
            //Console.WriteLine();

            //Sort(ref tr, 1);

            //for (int i = 0; i < tr.Length; ++i)
            //{
            //    for (int j = 0; j < tr[i].Length; ++j)
            //        Console.Write(tr[i][j] + " ");
            //    Console.WriteLine();
            //}

            for (int i = 0; i < tab.Length; ++i)
            {
                Console.WriteLine(tab[i]);
            }
            Console.WriteLine();

            QSort(ref tab, 0, tab.Length-1);

            for (int i = 0; i < tab.Length; ++i)
            {
                Console.WriteLine(tab[i]);
            }
        }
    }
}

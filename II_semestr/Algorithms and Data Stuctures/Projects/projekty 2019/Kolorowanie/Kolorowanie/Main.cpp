#include <iostream>
#include <string>

int main() {

	std::string tablica;
	std::string mala_tablica;
	short int ilosc_zapytan, krawedz, krawedz_kwadrat, licznik, stopien;
	bool czy_okrag, czy_kompletny;
	int i = 0, j;
	std::cin >> ilosc_zapytan;

	while (i < ilosc_zapytan) {

		scanf_s(" %d ", &krawedz);
		krawedz_kwadrat = krawedz * krawedz;

		std::cin >> tablica;

		stopien = 0;
		licznik = 0;
		czy_okrag = true;
		czy_kompletny = true;

		for (j = 0; j < krawedz; j++) {
			mala_tablica.assign(tablica, j*krawedz, krawedz);
			for (auto ch_wsk = std::begin(mala_tablica); ch_wsk != std::end(mala_tablica); ++ch_wsk)
				if (*ch_wsk == '1')
					stopien++;

			if (stopien != 2)
				czy_okrag = false;
			if (stopien != (krawedz - 1))
				czy_kompletny = false;
			if (czy_kompletny == false && czy_okrag == false)
				break;

			stopien = 0;
		}

		if (czy_okrag) {
			if (krawedz % 2)
				std::cout << "True\n";
			else
				std::cout << "False\n";
		}
		else if (czy_kompletny)
			std::cout << "True\n";
		else
			std::cout << "False\n";

		i++;
	}

	return 0;
}
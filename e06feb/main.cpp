#include <iostream>
#include <array>
#include <fstream>
#include <cmath>
#define FHIVASOK "./hivasok.txt"
#define FPERCEK "./percek.txt"

struct ido_t {
     int ora, perc, mperc;
};

struct szamla_t {
     ido_t kezd;
     ido_t veg;
     int telszam;
};
std::array<szamla_t, 200> hivasok;
szamla_t sz{};
#define fout(N) std::cout << N <<". feladat" << std::endl
void f1() {
     fout(1);
     std::cin >> sz.telszam;
     std::string tels = std::to_string(sz.telszam);
     if (auto stels = tels.substr(0,2);
	 stels == "39" ||
	 stels == "41" ||
	 stels == "71")
	  std::cout << "Mobilszam" << std::endl;
     else std::cout << "Nem mobilszam" << std::endl;
}
int msum(szamla_t sz) {
     int percossz = sz.veg.perc -  sz.kezd.perc;
     if (sz.kezd.mperc > sz.veg.perc) percossz++;
     int orak = sz.veg.ora - sz.kezd.ora;
     percossz += orak * 60; 
     return percossz;
}
void f2() { 
     fout(2);
     std::cin >> sz.kezd.ora >> sz.kezd.perc >> sz.kezd.mperc;
     std::cin >> sz.veg.ora >> sz.veg.perc >> sz.veg.mperc;
     int percossz = msum(sz);
     
     std::cout << "A beszelgetes " << percossz << " perces."
	       << std::endl;
}
void f3() {
     std::ifstream hf(FHIVASOK);
     std::ofstream mf(FPERCEK);
     szamla_t sz{};
     while( hf >> sz.kezd.ora >> sz.kezd.perc >> sz.kezd.mperc                 >> sz.veg.ora >> sz.veg.perc >> sz.veg.mperc
	   >> sz.telszam) {
	  mf << msum(sz) << ' ' << sz.telszam << '\n';
     }
     hf.close();
     mf.close();
}
void f4() {
     fout(4);
     std::ifstream hf(FHIVASOK);
     szamla_t sz{};
     int cs = 0, ncs = 0;
     while (hf >> sz.kezd.ora >> sz.kezd.perc >> sz.kezd.mperc
	    >> sz.veg.ora >> sz.veg.perc >> sz.veg.mperc
	    >> sz.telszam) {
	  if (sz.kezd.ora >= 7 && sz.kezd.ora < 18) cs++;
	  else ncs++;
     }
     std::cout << cs << " telefonhivas volt csucsidoben, "
	       << ncs << " telefonhivas volt csucsidon kivul\n";
     hf.close();
}
void f5() {
     fout(5);
     std::ifstream hf(FHIVASOK);
     szamla_t sz{};
     int mobil = 0, nmobil = 0;
     while (hf >> sz.kezd.ora >> sz.kezd.perc >> sz.kezd.mperc
	    >> sz.veg.ora >> sz.veg.perc >> sz.veg.mperc
	    >> sz.telszam) {
	  if (auto stels = std::to_string(sz.telszam)
	      .substr(0,2);
	      stels == "39" ||
	      stels == "41" ||
	      stels == "71") mobil++;
	  else nmobil++;
     }
     std::cout << mobil << " mobilszam volt, " << nmobil
	       << " vezetekes.\n";
}
void f6() {
     fout(6);
     int dij{};
     std::ifstream hf(FHIVASOK);
     szamla_t sz{};
     while (hf >> sz.kezd.ora >> sz.kezd.perc >> sz.kezd.mperc
	    >> sz.veg.ora >> sz.veg.perc >> sz.veg.mperc
	    >> sz.telszam) {
	  if (sz.kezd.ora >= 7 && sz.kezd.ora < 18) {
	       if (auto stels = std::to_string(sz.telszam)
		   .substr(0,2);
		   stels == "39" ||
		   stels == "41" ||
		   stels == "71") dij += std::round(69.175*msum(sz));
	       else dij += 30*msum(sz);
	  }
     }
     std::cout << "A felhasznalonak " << dij
	       << " forintot kell fizetnie a csucsdijas hivasokert" << std::endl;
}


int main() {
     f3();
     f4();
     f5();
     f6();
}

// g++ main.cpp -o main -fanalyzer && ./main

#include <iostream>
#include <clocale>
std::string& fmtkod(std::string& s) {
     std::string ek = "ÁÉÍÖÜÓŐÚŰ";
     std::string nek = "AEIOUOOUU";
     for (auto& x : s) {
	  x = std::toupper(x);
	  if (ek.find(x) != std::string::npos) {
	       s[ek.find(x)] = nek[ek.find(x)];
	  }
	  
     }
     return s;
}
int main() {
     if (!std::setlocale(LC_ALL, "")) {
	  printf("nem");
     }
     std::string in{};
     in.reserve(255);
     std::cin >> in;
     std::cout << fmtkod(in) << std::endl;
     std::string key{};
     std::cin >> key;

     for (auto& c : key) c = std::toupper(c);
     std::string keyregi = key;
     while (in.length() >= key.length() + keyregi.length()) {
	  key.append(keyregi);
     }
     key.append(
	  keyregi.substr(
		     0, in.length() - key.length()
	       )
	  );
     
     std::cout << key << std::endl;
}

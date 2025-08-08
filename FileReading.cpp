#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <locale>
void showMenu() {
	std::cout << "\t-commands-\n";
	std::cout << "1 - I will read your file\n";
	std::cout << "2 - exit\n";
}
void fileRead() {
	std::cout << "Enter your file name. Example: fileRead.txt\n";
	std::string filename;
	std::getline(std::cin, filename);
	if (filename.substr(filename.size() - 4) == ".txt" && filename.size() >= 4) {
		std::fstream file(filename);
		if (!file) {
			std::cout << "ERROR: your file " << filename << "do not opening\n";
			return;
		}
		std::string line;
		int CountString = 0;
		int CountLetter = 0;
		int CountWords = 0;
		bool emptyLines = false;
		std::string CW;
		std::string LW;
		while (std::getline(file, line)) {
			if (line == "\n") {
				emptyLines = true;
				continue;
			}
			CountString++;
			bool inword = false;
			for (char c : line) {
				if (isalpha(c) || isdigit(c) || c == '\'') {
					CW += c;
					CountLetter++;
					if (!inword) {
						CountWords++;
						inword = true;
					}
				}
				else {
					if (CW.size() > LW.size() && !CW.empty()) {
						LW = CW;
						CW.clear();
					}
					inword = false;
				}
			}
		}
		std::cout << "Your file have:\n";
		std::cout << CountString << " lines,\n";
		if (emptyLines) {
			std::cout << "But have empty lines,\n";
		}
		std::cout << CountWords << " words,\n";
		std::cout << "Longest word: " << LW << ",\n";
		std::cout << CountLetter << " letters.\n";
		file.close();
	}
	else {
		std::cout << "ERROR: Invalid input\n";
	}
}
int main() {
	setlocale(LC_ALL, "en_US.UTF-8");
	std::cout << "\tHello, i am your File Reader\n";
	while (true) {
		showMenu();
		std::string num;
		std::cin >> num;
		std::cin.ignore();
		if (num == "1") {
			fileRead();
		}
		else if (num == "2") {
			break;
		}
		else {
			std::cout << "ERROR: Invalid input\nTry again\n";
		}
	}
	return 0;
}
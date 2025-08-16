#include "../include/String.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

bool compareIgnoreCase(const String& a, const String& b) {
	String aLower = a.toLower();
	String bLower = b.toLower();
	return aLower < bLower;
}

int main() {
	std::vector<String> strings;
	std::string input;

	std::cout << "Enter strings (empty string to end input):" << std::endl;

	while (true) {
		std::cout << "Enter string: ";
		std::getline(std::cin, input);

		if (input.empty()) {
			break;
		}

		strings.push_back(String(input.c_str()));
	}

	if (strings.empty()) {
		std::cout << "No strings entered." << std::endl;
		return 0;
	}

	std::cout << "\nOriginal list of strings:" << std::endl;
	for (const auto& str : strings) {
		str.Print();
	}

	sort(strings.begin(), strings.end(), compareIgnoreCase);
	reverse(strings.begin(), strings.end());

	std::cout << "\nList of strings in reverse lexicographical order (without considering case):" << std::endl;
	for (const auto& str : strings) {
		str.Print();
	}

	std::cin.get();

	return 0;
}
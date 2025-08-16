#include "../include/String.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

String::String() : str(nullptr), size(0) {}

String::String(const char* newStr) : str(nullptr), size(0) {
	if (newStr) {
		size_t newSize = strlen(newStr);
		if (newSize > 0) {
			str = static_cast<char*>(malloc(newSize + 1));
			if (str) {
				strcpy(str, newStr);
				size = newSize;
			}
		}
	}
}

String::String(const String& str2) : str(nullptr), size(0) {
	if (str2.size > 0 && str2.str) {
		str = static_cast<char*>(malloc(str2.size + 1));
		if (str) {
			strcpy(str, str2.str);
			size = str2.size;
		}
	}
}

String::String(String&& str2) noexcept : str(str2.str), size(str2.size) {
	str2.str = nullptr;
	str2.size = 0;
}

String& String::operator=(const String& str2) {
	if (this != &str2) {
		if (str) free(str);
		str = nullptr;
		size = 0;

		if (str2.size > 0 && str2.str) {
			str = static_cast<char*>(malloc(str2.size + 1));
			if (str) {
				strcpy(str, str2.str);
				size = str2.size;
			}
		}
	}
	return *this;
}

String& String::operator=(String&& str2) noexcept {
	if (this != &str2) {
		if (str) free(str);
		str = str2.str;
		size = str2.size;
		str2.str = nullptr;
		str2.size = 0;
	}
	return *this;
}

String& String::operator+=(const String& str2) {
	if (str2.size == 0 || !str2.str) return *this;

	size_t newSize = size + str2.size;
	char* newStr = static_cast<char*>(realloc(str, newSize + 1));

	if (newStr) {
		if (size == 0) {
			strcpy(newStr, str2.str);
		}
		else {
			strcat(newStr, str2.str);
		}
		str = newStr;
		size = newSize;
	}
	return *this;
}

String& String::operator+=(const char* str2) {
	if (!str2) return *this;

	size_t str2Size = strlen(str2);
	if (str2Size == 0) return *this;

	if (size == 0) {
		*this = String(str2);
		return *this;
	}

	size_t newSize = size + str2Size;
	char* newStr = static_cast<char*>(realloc(str, newSize + 1));

	if (newStr) {
		strcat(newStr, str2);
		str = newStr;
		size = newSize;
	}
	return *this;
}

String::~String() {
	if (str) free(str);
}

void String::Print() const {
	if (str) {
		printf("%s\n", str);
	}
	else {
		printf("\n");
	}
}

String operator+(const String& str1, const String& str2) {
	String result(str1);
	result += str2;
	return result;
}

String operator+(const String& str1, const char* str2) {
	String result(str1);
	result += str2;
	return result;
}

String operator+(const char* str1, const String& str2) {
	String result(str1);
	result += str2;
	return result;
}

bool String::operator<(const String& other) const {
	const char* s1 = str ? str : "";
	const char* s2 = other.str ? other.str : "";
	return strcmp(s1, s2) < 0;
}

bool String::operator==(const String& other) const {
	const char* s1 = str ? str : "";
	const char* s2 = other.str ? other.str : "";
	return strcmp(s1, s2) == 0;
}

String String::toLower() const {
	if (!str) return String();

	String result(*this);

	if (result.str) {
		for (size_t i = 0; i < size; i++) {
			result.str[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(str[i])));
		}
	}

	return result;
}

const char* String::c_str() const {
	return str ? str : "";
}

size_t String::length() const {
	return size;
}

bool String::empty() const {
	return size == 0;
}
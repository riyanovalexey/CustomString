#pragma once

class String {
public:
	String();
	String(const char* newStr);
	String(const String& str2);
	String(String&& str2) noexcept;
	String& operator =(const String& str2);
	String& operator =(String&& str2) noexcept;
	String& operator +=(const String& str2);
	String& operator +=(const char* str2);

	~String();
	void Print() const;

	bool operator<(const String& other) const;
	bool operator==(const String& other) const;

	const char* c_str() const;
	size_t length() const;
	bool empty() const;

	String toLower() const;

private:
	char* str;
	size_t size;
	friend String operator +(const String& str1, const String& str2);
	friend String operator +(const String& str1, const char* str2);
	friend String operator +(const char* str1, const String& str2);
};
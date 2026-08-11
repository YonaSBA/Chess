#pragma once

#include <string>

#define LEN 8

using std::stoi;
using std::pair;
using std::string;
using std::make_pair;

class Square : public pair<int, int>
{
public:
	Square(const string Square);
	Square(const int column, const int row);
	~Square();

	bool isValid() const;

	friend bool operator==(const Square& me, const Square& other);
};
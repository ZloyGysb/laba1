#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

bool isTerminal(char c) {
	return islower(c) || c == '*';
}

bool isNonTerminal(char c) {
	return isupper(c);
}

int getCleanLength(const string& str) {
	int lenght = 0;
	for (char c : str) {
		if (c != '*') {
			lenght++;
		}
	}
	return lenght;
}

string classifyGrammar(const map<string, vector<string>>& grammar) {
	bool isType3 = true;
	bool isType2 = true;
	bool isType1 = true;
	for (const auto& rule : grammar) {
		const string& left = rule.first;
		const vector<string>& rightList = rule.second;

		if (left.size() != 1 || !isNonTerminal(left[0])) {
			isType2 = false;
			isType3 = false;
		}
		for (const string& right : rightList) {
			int cleanRightLength = getCleanLength(right);

			if (isType1) {
				if (right == "ε" && left == "S") {
					bool sInRightSide = false;
					for (const auto& otherRule : grammar) {
						for (const string& otherRight : otherRule.second) {
							if (otherRight.find('S') != string::npos) {
								sInRightSide = true;
								break;
							}
						}
						if (sInRightSide) break;
					}
					if (sInRightSide) {
						isType1 = false;
					}
					continue;
				}

				if (right == "ε") {
					isType1 = false;
					continue;
				}

				if (left.size() > cleanRightLength) {
					isType1 = false;
				}

				if (left.size() > 1) {
					isType2 = false;
					isType3 = false;
				}
			}

			if (isType2) {
				if (left.size() != 1 || !isNonTerminal(left[0])) {
					isType2 = false;
				}
				else {
				}
			}

			if (isType3) {
				if (right == "ε") {
					continue;
				}

				int nonTerminalCount = 0;
				int nonTerminalPos = -1;

				for (size_t i = 0; i < right.size(); i++) {
					if (isNonTerminal(right[i])) {
						nonTerminalCount++;
						nonTerminalPos = i;
					}
				}

				if (nonTerminalCount > 1) {
					isType3 = false;
				}
				else if (nonTerminalCount == 1) {
					if (nonTerminalPos != 0 && nonTerminalPos != right.size() - 1) {
						isType3 = false;
					}
					else {
						for (size_t i = 0; i < right.size(); i++) {
							if (i != nonTerminalPos && !isTerminal(right[i])) {
								isType3 = false;
								break;
							}
						}
					}
				}
				else {
					for (char c : right) {
						if (!isTerminal(c)) {
							isType3 = false;
							break;
						}
					}
				}
			}
		}
	}

	if (isType3) {
		return "Tip 3 (Regulyarnaya)";
	}
	else if (isType2) {
		return "Tip 2 (Kontekstno-svobodnaya, KS)";
	}
	else if (isType1) {
		return "Tip 1 (Kontekstno-zavisimaya, KZ)";
	}
	else {
		return "Tip 0";
	}
}

vector<string> split(const string& s, char delimiter) {
	vector<string> tokens;
	string token;
	istringstream tokenStream(s);
	while (getline(tokenStream, token, delimiter)) {
		tokens.push_back(token);
	}
	return tokens;
}

string trim(const string& str) {
	size_t start = str.find_first_not_of(" \t\n\r");
	if (start == string::npos) {
		return "";
	}
	size_t end = str.find_last_not_of(" \t\n\r");
	return str.substr(start, end - start + 1);
}

int main() {
	cout << "Analizator grammatik po klassifikacii Homskogo" << endl;
	cout << "Vvedite pravila grammatiki" << endl;
	cout << "Format: dlya kazhdogo pravila vvedite odnu stroku: 'A -> abc'" << endl;
	cout << "Ispolzuyte '*' dlya pustoy stroki. Dlya zaversheniya vvoda vvedite 'end'" << endl;
	cout << endl;

	map<string, vector<string>> grammarDict;

	while (true) {
		string userInput;
		cout << ">";
		getline(cin, userInput);
		userInput = trim(userInput);
		if (userInput == "end") {
			break;
		}
		if (userInput.empty()) {
			continue;
		}
		size_t arrowPos = userInput.find("->");
		if (arrowPos == string::npos) {
			cout << "Oshibka formata: ne nayden '->'. Propuskayu." << endl;
			continue;
		}
		string leftSide = trim(userInput.substr(0, arrowPos));
		string rightSide = trim(userInput.substr(arrowPos + 2));
		if (leftSide.empty() || rightSide.empty()) {
			cout << "Oshibka formata: pustaya levaya ili pravaya chast. Propuskayu." << endl;
			continue;
		}
		grammarDict[leftSide].push_back(rightSide);
	}
	if (grammarDict.empty()) {
		cout << "Grammatika ne vvedena." << endl;
		return 0;
	}
	cout << "\n" << string(50, '=') << endl;
	cout << "Rezultat analiza:" << endl;
	string grammarType = classifyGrammar(grammarDict);
	cout << grammarType << endl;
	return 0;
}
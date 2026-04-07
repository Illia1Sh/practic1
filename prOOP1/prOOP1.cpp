#include <iostream>
#include <cmath>
#include <string>
#include <cstdlib>
#include <limits>
using namespace std;

double geoTerm(double a1, double q, int n) {
	if (n == 1)
		return a1;

	return geoTerm(a1, q, n - 1) * q;
}

double geoSum(double a1, double q, int n) {
	if (n == 1)
		return a1;

	return geoSum(a1, q, n - 1) + geoTerm(a1, q, n);
}

int getMonth(string m) {
	if (m == "january") return 1;
	if (m == "february") return 2;
	if (m == "march") return 3;
	if (m == "april") return 4;
	if (m == "may") return 5;
	if (m == "june") return 6;
	if (m == "july") return 7;
	if (m == "august") return 8;
	if (m == "september") return 9;
	if (m == "october") return 10;
	if (m == "november") return 11;
	if (m == "december") return 12;
	return 0;
}
string dateconverter() {
	string input,datenew;
	int date, year, month, day;
	int d[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	while (true) {
		cout << "Write date = ";
		getline(cin,input);
		if (input.length() == 8 && isdigit(input[0])) {
			date = stoi(input);
			year = date / 10000;
			month = date / 100 % 100;
			day = date % 100;
		}
		else {
			string monthStr, dayStr;
			int space1 = input.find(' ');
			int space2 = input.find(' ', space1 + 1);
			if (space1 == -1 || space2 == -1) {
				cout << "Anvalid format\n";
				continue;
			}
			monthStr = input.substr(0, space1);
			for (char& c : monthStr) {
				c = tolower(c);
			}
			dayStr = input.substr(space1 + 1, space2 - space1 - 1);
			year = stoi(input.substr(space2 + 1));
			month = getMonth(monthStr);

			if (dayStr.back() == ',') {
				dayStr.pop_back();
			}
			if (dayStr.length() > 2) {
				string ending = dayStr.substr(dayStr.length() - 2);
				if (ending == "st" || ending == "nd" || ending == "rd" || ending == "th") {
					dayStr = dayStr.substr(0, dayStr.length() - 2);
				}
			}
			bool valid = true;
			for (char c : dayStr) {
				if (!isdigit(c)) {
					cout << "Invalid day format\n";
					valid = false;
					break;
				}
			}
			if (!valid)continue;
			day = stoi(dayStr);
		}
		if (month > 12 || month < 1)
		{
			cout << "Not correct month\n";
			continue;
		}
		if (day < 1 || day > d[month - 1]) {
			cout << "Not correct day\n";
			continue;
		}
		break;
	}
	datenew = to_string(year) + '.';
	if (month < 10) {
		datenew += '0';
	}
	datenew += to_string(month) + '.';
	if (day < 10) {
		datenew += '0';
	}
	datenew += to_string(day);
	cout << "----today = " << datenew << "----\n";
	return datenew;
}
int hoursconverter() {
	int time;
	int result;
	char a, m;

	while (true) {
		cout << "enter time (AM/PM) = ";
		cin >> time >> a >> m;
		a = tolower(a);
		m = tolower(m);
		if (time >= 1 && time <= 12 && (a == 'a' || a == 'p') && (m == 'm')) {
			break;
		}
		cout << "Invalid input, try again\n";
	}
	if (a == 'a') {
		if (time == 12) result = 0;
		else result = time;
	}
	else if (a == 'p') {
		if (time != 12) result = time + 12;
		else result = 12;
	}
	cout << "Now in (24hours) format = " << result << ":00 hours " << endl;
	return result;
}


int main()
{
	while (true) {
		int zadanie;
		cout << "----Zadanie N1----\n" << "----Zadanie N2----\n" << "----Zadanie N3----\n" << "----Exit N4----\n" << "---->";
		if (!(cin >> zadanie)) {
			cout << "Invalid input, try again\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}

		if (zadanie == 1) {
			//1 zadanie
			while (true) {
				int number1;
				cout << "what do you want?\n" << "(<=>)Comparison of results-->1\n" <<
					"(-)Difference in results-->2\n" << "(?)Convert hours-->3\n" << "----Exit--->4\n" << "--->";
				if (!(cin >> number1)) {
					cout << "Invalid input, try again\n";
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
					continue;
				}
				if (number1 == 1) {
					int result1 = hoursconverter();
					int result2 = hoursconverter();
					if (result1 < result2)
						cout << "-----Second time later-----\n";
					else if (result1 > result2)
						cout << "-----First time later-----\n";
					else
						cout << "-----Time equals-----\n";
				}
				else if (number1 == 2) {
					int result1 = hoursconverter();
					int result2 = hoursconverter();
					int result3 = abs(result1 - result2);
					cout << "-----Difference in results = " << result3 << "------\n";
				}
				else if (number1 == 3) {
					hoursconverter();
				}
				else if (number1 == 4) {
					system("cls");
					break;
				}
				else { cout << "Invalid input, try again\n"; }
			}
		}
		else if (zadanie == 2) {
			//2 zadanie
			while (true) {
				int number2;
				string input;
				cout << "what do you want?\n" << "---Convert date-->1\n" <<
					"---Find out who is older-->2\n" << "---Exit-->3\n" << "--->";
				if (!(cin >> number2)) {
					cout << "Invalid input, try again\n";
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
					continue;
				}
				cin.ignore();
				if (number2 == 1) {
					dateconverter();
				}
				else if (number2 == 2) {
					string result1 = dateconverter();
					string result2 = dateconverter();
					if (result1 < result2)
						cout << "-----The first is older-----\n";
					else if (result1 > result2)
						cout << "-----The second is older-----\n";
					else
						cout << "-----Same age-----\n";
				}
				else if (number2 == 3) {
					system("cls");
					break;
				}
				else {
					cout << "Invalid input, try again\n";
				}
			}
		}
		else if (zadanie == 3) {
			while (true) {
				int number3;
				cout << "what do you want ? \n" << "---Find N-GeoTerm-->1\n" <<
					"---Sum of first-n terms-->2\n" << "---Exit-->3\n" << "--->"; 
					if (!(cin >> number3)) {
						cout << "Invalid input, try again\n";
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
						continue;
					}
					if (number3 == 1) {
							
						double a1, q;
						int n;
						cout << "---Enter first term (a1)--> ";
						cin >> a1;
						cout << "---Enter ratio (q)--> ";
						cin >> q;
						cout << "---Enter n--> ";
						cin >> n;
						if (n <= 0) {
							cout << "n must be > 0\n";
							continue;
						}
						double result = geoTerm(a1, q, n);
						cout << "---n-th term--=" << result << endl;
					}
					else if (number3 == 2) {

						double a1, q;
						int n;
						cout << "---Enter first term (a1)--> ";
						cin >> a1;
						cout << "---Enter ratio (q)--> ";
						cin >> q;
						cout << "---Enter n--> ";
						cin >> n;
						if (n <= 0) {
							cout << "n must be > 0\n";
							continue;
						}
						double result = geoSum(a1, q, n);
						cout << "---Sum of first n terms--=" << result << endl;
					}
					else if (number3 == 3) {
						system("cls");
						break;
					}
					else {
						cout << "Invalid input, try again\n";
					}
			}

		}
		else if (zadanie == 4) {
			break;
		}
		else {
			cout << "Invalid input, try again\n";
		}
	}
	return 0;
}


#include <iostream>

int main() {
	char str[50] = "\0";

	std::cin.getline(str, 50);

	/* Вывод слова в обратном порядке
	char buf[50] = {};
	int len = 0, count = 0;
	for (int i = 0; i < strlen(str); i++) {
		if (str[strlen(str) - i - 1] != ' ') {
			buf[count] = str[strlen(str) - i - 1];
			count++;
		}
	}
	buf[count] = '\0';
	printf(buf);*/

	for (int i = 0; i < strlen(str); i++) {
		if (str[i] == str[strlen(str) - i - 1]) {
			std::cout << "This is palindrom"; break;
		}
		else {
			std::cout << "NO!!!!!!"; break;
		}
	} 

	/* Дубликаты 
	char buf[51]{};
	int count = 0;
	for (int i = 0; i < strlen(str); i++) {
		buf[count++] = str[i];
		buf[count++] = str[i];
	}
	printf(buf); */


}
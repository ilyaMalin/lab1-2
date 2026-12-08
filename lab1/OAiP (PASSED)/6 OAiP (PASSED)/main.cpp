#include <iostream>
#include <cstring>

using namespace std;

int main() {
    char str[50]{}, word[50][50]{};

    cout << "Enter some words: ";
    cin.getline(str, 50);
    int len_str = strlen(str);

    if (str[len_str] != ' ') {
        strcat_s(str, " ");
        len_str++;
    }

    int* pos_index;
    pos_index = new int [50];
    int pos = 0, s_str = 0, len_word = 0, count = 0, start_pos = 0;
    for (int i = 0; i < len_str; i++) {
        if (str[i] != ' ') {
            if (len_word == 0) {
                start_pos = i;
                pos_index[count] = start_pos;
            }
            len_word++;
        }
        else if (len_word > 0) {
            strncpy_s(word[count], str + start_pos, len_word);
            word[count][len_word] = '\0';
            count++;
            len_word = 0;
        }
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(word[j], word[j + 1]) > 0) {
                char temp[50];
                strcpy_s(temp, word[j]);
                strcpy_s(word[j], word[j + 1]);
                strcpy_s(word[j + 1], temp);

                int temp_pos = pos_index[j];
                pos_index[j] = pos_index[j + 1];
                pos_index[j + 1] = temp_pos;
            }
        }
    }

    cout << "Sorted words: ";
    for (int i = 0; i < count; i++) {
        cout << word[i] << " ";
    }
    cout << endl;
    delete pos_index;
}


#include <stdio.h>
#include <string.h>

void reverseString(char str[], int panjang) {
    int mulai = 0;
    int akhir = panjang - 1;
    while (mulai < akhir) {
        
        char temp = str[mulai];
        str[mulai] = str[akhir];
        str[akhir] = temp;

        mulai++;
        akhir--;
    }
}

void stringCapitalize(char str[], int panjang) {
    for (int i = 0; i < panjang; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') { // Convert huruf kecil ke huruf besar
            
            str[i] = str[i] - 'a' + 'A';
        } else if (str[i] >= 'A' && str[i] <= 'Z') { // Convert huruf besar ke huruf kecil
            
            str[i] = str[i] - 'A' + 'a';
        }
    }
}

int main() {
    char inputString[101];  
    scanf("%s", inputString);

    int panjang = strlen(inputString);

    if (panjang < 1 || panjang > 100) {
        return 1;
    }

    reverseString(inputString, panjang);

    stringCapitalize(inputString, panjang);

    printf("%s\n", inputString);

    return 0;
}


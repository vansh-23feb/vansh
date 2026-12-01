
#include <stdio.h>
#include <ctype.h>

int main() {
    char input[200], newStr[200];

    printf("Enter string: ");
    fgets(input, sizeof(input), stdin);

    int length = 0;

    for(int i = 0; input[i] != '\0'; i++) {
        if(isalnum(input[i]))
            newStr[length++] = tolower(input[i]);
    }

    int palindrome = 1;

    for(int i = 0; i < length / 2; i++) {
        if(newStr[i] != newStr[length - 1 - i]) {
            palindrome = 0;
            break;
        }
    }

    if(palindrome && length > 0)
        printf("It is a palindrome.\n");
    else
        printf("It is not a palindrome.\n");

    return 0;
}

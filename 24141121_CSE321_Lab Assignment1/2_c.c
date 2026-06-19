#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

int main() {
    char password[100];
    
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    

    bool lowercase = false;
    bool uppercase = false;
    bool digit = false;
    bool special = false;

    for (int i = 0; i < strlen(password); i++) {
        char ch = password[i];
        if (islower(ch)) {
            lowercase = true;
        }
        if (isupper(ch)) {
            uppercase = true;
        }
        if (isdigit(ch)) {
            digit = true;
        }
        if (ch == '_' || ch == '@' || ch == '$' || ch == '#') {
            special = true;
        }
    }

    bool first = true;
    

    if (!lowercase) {
        if (!first) {
            printf(", ");
        }
        printf("Lowercase character missing");
        first = false;
    }
    if (!uppercase) {
        if (!first) {
            printf(", ");
        }
        printf("Uppercase character missing");
        first = false;
    }
    if (!digit) {
        if (!first) {
            printf(", ");
        }
        printf("Digit missing");
        first = false;
    }
    if (!special) {
        if (!first) {
            printf(", ");
        }
        printf("Special character missing");
        first = false;
    }

    if (lowercase && uppercase && digit && special) {
        printf("OK");
    }

    printf("\n");

    return 0;
}


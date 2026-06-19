#include <stdio.h>
#include <string.h>

void checkEmailDomain(const char *email);

int main() {
    char userEmail[100];

    printf("Enter an email address: ");
    fgets(userEmail, sizeof(userEmail), stdin);

    userEmail[strcspn(userEmail, "\n")] = '\0';

    checkEmailDomain(userEmail);

    return 0;
}

void checkEmailDomain(const char *email) {
    const char *oldDomain = "kaaj.com";
    const char *newDomain = "sheba.xyz";

    const char *atPosition = strchr(email, '@');

    if (atPosition == NULL) {
        printf("Invalid email address\n");
        return;
    }
    if (strcmp(atPosition + 1, oldDomain) == 0) {
        printf("Email address is outdated\n");
    } else if (strcmp(atPosition + 1, newDomain) == 0) {
        printf("Email address is okay\n");
    } else {
        printf("Unknown domain\n");
    }
}


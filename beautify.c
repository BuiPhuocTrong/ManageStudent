#include <ctype.h>
#include <string.h>
#include "beautify.h"

void beautifyName(char name[]) {
    int i = 0, j = 0;
    while (name[i] == ' ') i++;
    int spaceFlag = 0;

    while (name[i] != '\0') {
        if (name[i] != ' ') {
            name[j++] = name[i];
            spaceFlag = 0;
        } else {
            if (spaceFlag == 0) {
                name[j++] = ' ';
                spaceFlag = 1;
            }
        }
        i++;
    }

    if (j > 0 && name[j - 1] == ' ') j--;
    name[j] = '\0';

    int start = 1;
    for (i = 0; name[i] != '\0'; i++) {
        if (start && name[i] >= 'a' && name[i] <= 'z')
            name[i] -= 32;
        else if (!start && name[i] >= 'A' && name[i] <= 'Z')
            name[i] += 32;

        start = (name[i] == ' ');
    }
}

void beautifyID(char id[]) {
    int i = 0, j = 0;
    while (id[i] != '\0' && isspace((unsigned char)id[i])) i++;

    for (; id[i] != '\0'; i++) {
        if (!isspace((unsigned char)id[i])) {
            id[j++] = id[i];
        }
    }

    id[j] = '\0';
}

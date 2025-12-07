#include <windows.h>
#include "menu.h"
#include "fileio.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    loadStudentsIntoArray();
    loopMenu();
    return 0;
}

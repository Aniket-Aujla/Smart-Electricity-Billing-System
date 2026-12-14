
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <string.h>

int main()
{
    char path[MAX_PATH];

    // Get the folder where run.exe is located
    GetModuleFileNameA(NULL, path, MAX_PATH);

    char *slash = strrchr(path, '\\');

    if (slash != NULL)
    {
        *slash = '\0';
        SetCurrentDirectoryA(path);
    }

    printf("====================================\n");
    printf("  SMART ELECTRICITY BILLING SYSTEM\n");
    printf("====================================\n\n");

    printf("Compiling project...\n\n");

    int result = system(
        "gcc main.c customer.c bill.c -o SMART_METER.exe"
    );

    if (result != 0)
    {
        printf("\nCompilation failed!\n");
        printf("Please check your source code.\n");
        system("pause");
        return 1;
    }

    printf("\nCompilation successful!\n");
    printf("Launching SMART_METER...\n\n");

    system(".\\SMART_METER.exe");

    printf("\nProgram execution completed.\n");
    system("pause");

    return 0;
}

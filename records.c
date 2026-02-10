// Created by Regina Anyaso on 2026-02-05.
/*
  Program: Binary File Records

  This program:
  - Writes 3 records (SIN + Name) to a binary file
  - Reads and displays all records from the file
  - Searches for a record using SIN

  Each record contains:
  - SIN (integer)
  - Name (character array)
*/

#include <stdio.h>      // Needed for printf, scanf, fopen, fread, fwrite, fclose
#include <stdlib.h>     // General utilities (not heavily used here)
#include <string.h>     // Needed for strcspn (used to remove newline)

// RECORD_COUNT: how many records the program will store
#define RECORD_COUNT 3

// MAX_NAME_SIZE: maximum length of the name including '\0'
#define MAX_NAME_SIZE 20


/*
 clearInputBuffer()

 After scanf(), the ENTER key leaves a '\n' character in the input buffer.
 If we do not remove it, fgets() will immediately read it and skip user input.

 This function removes everything from the buffer until it finds:
 - '\n' (Enter key)
 - or EOF (end of file)
*/
static void clearInputBuffer(void) {
    int c;   // Variable used to store one character at a time

    // Read characters one by one and throw them away
    // Stop when newline or EOF is reached
    for (c = getchar(); c != '\n' && c != EOF; c = getchar());
    /*
       getchar() reads a single character from keyboard input.

       This loop keeps reading and discarding characters until:
       - the Enter key ('\n') is found
       - OR the end of file (EOF) is reached

       This prevents input problems when switching between scanf and fgets.
    */
}


/*
 writeRecord()

 Opens a binary file for writing.
 Prompts user for SIN and name.
 Writes 3 records to the file.
*/
void writeRecord(const char *filename) {

    FILE *openFile;              // File pointer used to access the file
    int SIN;                    // Holds the SIN entered by the user
    char name[MAX_NAME_SIZE];   // Holds the user's name
    int a;                      // Loop counter

    // Open file in binary write mode ("wb")
    // "w" = write (creates or overwrites file)
    // "b" = binary mode
    openFile = fopen(filename, "wb");

    // Check if file opened correctly
    if (openFile == NULL) {
        printf("Error opening file");
        return;   // Stop function if file cannot open
    }

    // Loop RECORD_COUNT times (3 records)
    for (a = 0; a < RECORD_COUNT; a++) {

        // Display record number (a starts at 0, so add 1 for user display)
        printf("\nRecord %d\n", a + 1);

        // Ask user for SIN
        printf("Enter SIN: ");

        // Read integer SIN from keyboard
        // &SIN means "store the input into SIN"
        scanf("%d", &SIN);

        // Remove leftover newline from scanf
        clearInputBuffer();

        // Ask user for name
        printf("Enter name: ");

        // fgets reads the entire line including spaces
        // stdin = standard keyboard input
        fgets(name, MAX_NAME_SIZE, stdin);

        // Remove newline character added by fgets
        // strcspn finds where '\n' appears and replaces it with '\0'
        name[strcspn(name, "\n")] = '\0';

        /*
           fwrite writes raw binary data to the file.

           &SIN          → address of SIN
           sizeof(int)  → size of one integer
           1            → write one integer
           openFile     → file destination
        */
        if (fwrite(&SIN, sizeof(int), 1, openFile) != 1) {
            printf("Error writing SIN");
            fclose(openFile);
            return;
        }

        /*
           Write name to file as fixed-size block.

           sizeof(char) * MAX_NAME_SIZE means:
           always write 20 bytes for the name,
           even if the actual name is shorter.

           This keeps every record the same size,
           which makes reading easier later.
        */
        if (fwrite(name, sizeof(char), MAX_NAME_SIZE, openFile) != MAX_NAME_SIZE) {
            printf("Error writing name");
            fclose(openFile);
            return;
        }
    }

    // Close file after writing all records
    // Always close files to avoid data loss
    fclose(openFile);
}


/*
 readRecords()

 Opens the binary file for reading.
 Reads each SIN and name pair.
 Displays them on the screen.
*/
void readRecords(const char *filename)
{
    FILE *openFile;              // File pointer
    int SIN;                    // Holds SIN read from file
    char name[MAX_NAME_SIZE];   // Holds name read from file
    int recordNum = 1;          // Used to number displayed records

    // Open file in binary read mode ("rb")
    openFile = fopen(filename, "rb");

    // Check if file opened successfully
    if (openFile == NULL) {
        printf("Error opening file for reading");
        return;
    }

    printf("\n--- Records in File ---\n");

    /*
       fread returns how many items were successfully read.
       When it can no longer read (EOF), it returns something other than 1.
    */
    while (fread(&SIN, sizeof(int), 1, openFile) == 1) {

        // Read corresponding name (20 bytes)
        if (fread(name, sizeof(char), MAX_NAME_SIZE, openFile) != MAX_NAME_SIZE)
            break;

        // Display record information
        printf("Record %d: SIN = %d, Name = %s\n",
               recordNum++, SIN, name);
    }

    // Close file after reading
    fclose(openFile);
}


/*
 findRecordBySIN()

 Searches the file for a specific SIN.
 If found, prints the matching name.
*/
void findRecordBySIN(const char *filename, int targetSIN)
{
    FILE *openFile;              // File pointer
    int SIN;                    // Holds SIN read from file
    char name[MAX_NAME_SIZE];   // Holds name read from file
    int found = 0;              // Flag to track if record is found (0 = false, 1 = true)

    // Open file in binary read mode
    openFile = fopen(filename, "rb");

    if (openFile == NULL) {
        printf("Error opening file");
        return;
    }

    /*
       Loop through file record by record.

       Each loop reads:
       1 integer (SIN)
       1 fixed-size name
    */
    while (fread(&SIN, sizeof(int), 1, openFile) == 1) {

        // Read name associated with this SIN
        fread(name, sizeof(char), MAX_NAME_SIZE, openFile);

        // Compare file SIN with user-entered SIN
        if (SIN == targetSIN) {

            // If match is found, display result
            printf("Found record: SIN = %d, Name = %s\n", SIN, name);

            found = 1;   // Mark as found
            break;       // Exit loop immediately
        }
    }

    // If SIN was never found
    if (!found)
        printf("Record with SIN %d not found.\n", targetSIN);

    // Close file
    fclose(openFile);
}

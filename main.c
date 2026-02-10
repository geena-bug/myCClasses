#include <stdio.h>

// function prototypes (or put these in records.h and include it)
void writeRecord(const char *filename);
void readRecords(const char *filename);
void findRecordBySIN(const char *filename, int targetSIN);

int main(void)
{
    const char *filename = "records.bin";
    int targetSIN;

    // 1) write 3 records
    writeRecord(filename);

    // 2) read and display all records
    readRecords(filename);

    // 3) search by SIN
    printf("\nEnter SIN to search for: ");
    scanf("%d", &targetSIN);

    findRecordBySIN(filename, targetSIN);

    return 0;
}

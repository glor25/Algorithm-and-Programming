#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_DATA 4000
#define MAX_STRING 100

// Structure to store information for each real estate entry
typedef struct {
    char loc[MAX_STRING];
    char city[MAX_STRING];
    char price[MAX_STRING];
    char room[MAX_STRING];
    char bath[MAX_STRING];
    char park[MAX_STRING];
    char type[MAX_STRING];
    char furnish[MAX_STRING];
} Data;

Data data[MAX_DATA];
int size;

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Reads data from a CSV file into the 'data' array
void read(char file[]) {
    int i = 0;
    FILE *p = fopen(file, "r");
    char empty[MAX_STRING];
    if (p == NULL) {
        printf("Error opening file: %s\n", file);
        exit(EXIT_FAILURE);
    }
    fscanf(p, "%[^\n]\n", empty);
    while (fscanf(p, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]\n",
                  data[i].loc, data[i].city, data[i].price, data[i].room,
                  data[i].bath, data[i].park, data[i].type, data[i].furnish) == 8) {
        i++;
    }
    size = i;
    fclose(p);
}

// Saves data from the 'data' array into a CSV file
void saveFile(char file[]) {
    char extension[] = ".csv";
    strcat(file, extension);
    FILE *p = fopen(file, "w");
    if (p == NULL) {
        printf("Error creating file: %s\n", file);
        exit(EXIT_FAILURE);
    }
    fprintf(p, "Location,City,Price,Rooms,Bathrooms,CarParks,Type,Furnish\n");
    for (int i = 0; i < size; i++) {
        fprintf(p, "%s,%s,%s,%s,%s,%s,%s,%s\n", data[i].loc, data[i].city, data[i].price,
                data[i].room, data[i].bath, data[i].park, data[i].type, data[i].furnish);
        if (i == size - 1) {
            printf("File successfully exported to %s\n", file);
        }
    }
    fclose(p);
}

// Displays a specified number of rows from the 'data' array
void displayData(int n) {
    printf("%-15s%-16s%-10s%-8s%-11s%-10s%-11s%-15s\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
    for (int i = 0; i < n && i < size; i++) {
        printf("%-15s%-16s%-10s%-8s%-11s%-10s%-11s%-15s\n", data[i].loc, data[i].city, data[i].price,
               data[i].room, data[i].bath, data[i].park, data[i].type, data[i].furnish);
    }
    getchar();
}

// Searches for data in the 'data' array based on a specified column and search string
void searchData(char columnName[], char searchTerm[]) {
    int valid = 0;
    toLowerCase(columnName);  // Convert to lowercase for case-insensitive comparison
    for (int i = 0; i < size; i++) {
        char *str;
        toLowerCase(data[i].loc);
        toLowerCase(data[i].city);
        toLowerCase(data[i].price);
        toLowerCase(data[i].room);
        toLowerCase(data[i].bath);
        toLowerCase(data[i].park);
        toLowerCase(data[i].type);
        toLowerCase(data[i].furnish);

        if (strcmp(columnName, "location") == 0) {
            str = data[i].loc;
        } else if (strcmp(columnName, "city") == 0) {
            str = data[i].city;
        } else if (strcmp(columnName, "price") == 0) {
            str = data[i].price;
        } else if (strcmp(columnName, "room") == 0) {
            str = data[i].room;
        } else if (strcmp(columnName, "bath") == 0) {
            str = data[i].bath;
        } else if (strcmp(columnName, "park") == 0) {
            str = data[i].park;
        } else if (strcmp(columnName, "type") == 0) {
            str = data[i].type;
        } else if (strcmp(columnName, "furnish") == 0) {
            str = data[i].furnish;
        }

        if (strcmp(str, searchTerm) == 0) {
            printf("%-15s%-16s%-10s%-8s%-11s%-10s%-11s%-15s\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
            printf("%-15s%-16s%-10s%-8s%-11s%-10s%-11s%-15s\n", data[i].loc, data[i].city, data[i].price,
                   data[i].room, data[i].bath, data[i].park, data[i].type, data[i].furnish);
            valid = 1;
        }
    }
    if (!valid) {
        printf("Data not found!\n");
    }
    getchar();
}

// Swaps two Data structures
void swap(Data *a, Data *b) {
    Data temp = *b;
    *b = *a;
    *a = temp;
}

// Prints all data in the 'data' array
void printArr() {
    printf("%-15s%-16s%-10s%-8s%-11s%-10s%-11s%-15s\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
    for (int i = 0; i < size; i++) {
        printf("%-15s%-16s%-10s%-8s%-11s%-10s%-11s%-15s\n", data[i].loc, data[i].city, data[i].price,
               data[i].room, data[i].bath, data[i].park, data[i].type, data[i].furnish);
    }
}

// Sorts the 'data' array based on a specified column and order
void sort(char col[]) {
    char ing[MAX_STRING];
    char sequence[][MAX_STRING] = {"ascending", "descending"};
    int tries = 0;
    int validate = 1;

    do {
        printf("In which order do you want Ascending or Descending: ");
        scanf("%s", ing);
        getchar();
        tries++;
    } while (!(strcmpi(ing, "ascending") == 0 || strcmpi(ing, "descending") == 0) && tries < 5);

    int column;
    if (col[0] >= '1' && col[0] <= '8' && col[1] == '\0') {
        column = col[0] - '0';
    } else {
        char columns[][MAX_STRING] = {"location", "city", "price", "rooms", "bathroom", "carpark", "type", "furnish"};
        int len = strlen(col);
        int valid = 0;
        for (int i = 0; i < 8; i++) {
            if (strcmpi(col, columns[i]) == 0) {
                valid = 1;
                column = i + 1;
                break;
            }
        }
        if (!valid) {
            printf("Invalid column name.\n");
            return;
        }
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            char *str;
            char *compare;
            switch (column) {
                case 1:
                    str = data[j].loc;
                    compare = data[j + 1].loc;
                    break;
                case 2:
                    str = data[j].city;
                    compare = data[j + 1].city;
                    break;
                case 3:
                    str = data[j].price;
                    compare = data[j + 1].price;
                    break;
                case 4:
                    str = data[j].room;
                    compare = data[j + 1].room;
                    break;
                case 5:
                    str = data[j].bath;
                    compare = data[j + 1].bath;
                    break;
                case 6:
                    str = data[j].park;
                    compare = data[j + 1].park;
                    break;
                case 7:
                    str = data[j].type;
                    compare = data[j + 1].type;
                    break;
                case 8:
                    str = data[j].furnish;
                    compare = data[j + 1].furnish;
                    break;
            }
            int value, comparison;
            value = atoi(str);
            comparison = atoi(compare);
            if (strcmpi(ing, "ascending") == 0) {
                if (strcmp(str, compare) > 0 && (column < 3 || column > 6)) {
                    swap(&data[j], &data[j + 1]);
                } else if (value > comparison) {
                    swap(&data[j], &data[j + 1]);
                }
            } else if (strcmpi(ing, "descending") == 0) {
                if (strcmp(str, compare) < 0 && (column < 3 || column > 6)) {
                    swap(&data[j], &data[j + 1]);
                } else if (value < comparison) {
                    swap(&data[j], &data[j + 1]);
                }
            }
        }
    }
    if (validate)
        printArr();
}

// Main function
int main() {
    char choice[MAX_STRING];
    int option;
    char file[MAX_STRING] = "file.csv";
    read(file);

    do {
        printf("What do you want to do?\n");
        printf("1. Display data\n");
        printf("2. Search data\n");
        printf("3. Sort data\n");
        printf("4. Export data\n");
        printf("5. Exit\n");
        printf("Your choice: ");
        scanf("%s", choice);

        while (!(choice[0] >= '1' && choice[0] <= '5')) {
            printf("Invalid choice. Please enter a number between 1 and 5.\n");
            printf("Your choice: ");
            scanf("%s", choice);
        }

        option = choice[0] - '0';

        switch (option) {
            case 1: {
                int rows;
                do {
                    printf("Number of rows: ");
                    scanf("%d", &rows);
                } while (rows <= 0);
                puts("");
                displayData(rows);
                getchar();
                break;
            }
            case 2: {
                char columnName[MAX_STRING];
                char searchTerm[MAX_STRING];
                printf("Choose column : ");
                do {
                    scanf("%s", columnName);
                    toLowerCase(columnName);
                } while (
                    strcmp(columnName, "location") != 0 &&
                    strcmp(columnName, "city") != 0 &&
                    strcmp(columnName, "price") != 0 &&
                    strcmp(columnName, "room") != 0 &&
                    strcmp(columnName, "bath") != 0 &&
                    strcmp(columnName, "park") != 0 &&
                    strcmp(columnName, "type") != 0 &&
                    strcmp(columnName, "furnish") != 0
                );
                printf("What data do you want to find? ");
                scanf("%s", searchTerm);
                searchData(columnName, searchTerm);
                break;
            }
            case 3: {
                char col[MAX_STRING];
                char columnName[MAX_STRING];
                char searchTerm[MAX_STRING];
                printf("Choose column : ");
                do {
                    scanf("%s", columnName);
                    toLowerCase(columnName);
                } while (
                    strcmp(columnName, "location") != 0 &&
                    strcmp(columnName, "city") != 0 &&
                    strcmp(columnName, "price") != 0 &&
                    strcmp(columnName, "room") != 0 &&
                    strcmp(columnName, "bath") != 0 &&
                    strcmp(columnName, "park") != 0 &&
                    strcmp(columnName, "type") != 0 &&
                    strcmp(columnName, "furnish") != 0
                );
                printf("Sort ascending or descending? ");
                scanf("%s", col);
                sort(col);
                getchar();
                break;
            }
            case 4: {
                char save[MAX_STRING];
                printf("File name: ");
                scanf("%s", save);
                saveFile(save);
                getchar();
                break;
            }
                        case 5:
                printf("Thank you for visiting us!\n");
                break;
        }
    } while (choice[0] != '5');

    return 0;
}


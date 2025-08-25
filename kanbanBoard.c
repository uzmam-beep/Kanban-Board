#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item {
    char name[50];
    struct Item *next;
} Item;

typedef struct List {
    char name[50];
    Item *items;
    struct List *next;
} List;

List *board = NULL; //global variable holds board data

void displayMenu();
void displayBoard();
void loadBoard(const char *filename);
void editList();
void editBoard();
void saveBoard(const char *filename);
void quit();
void addItem(List *list);
void deleteItem(List *list);
void editListName();
void deleteList();
void freeList(List *list);
void addList();
void editItem(List *list);

int main() {
    int choice;
    char filename[100];


    FILE *file = fopen("sampleBoard.txt", "w");
    if (file == NULL) {
        printf("Error: Unable to create file.\n");
        fflush(stdout);
        return 1; // Return error code
    }

    // Write board data to file
    fprintf(file, "Kitchen: Blender Knife Fryer\n");
    fprintf(file, "Room: Lamp Cupboard\n");
    fprintf(file, "Office: Pen\n");
    fflush(stdout);

    fclose(file);
    //sample board
    loadBoard("sampleBoard.txt");

    do {
        displayMenu();
        scanf("%d", &choice);
        getchar(); //consumes new line char

        switch(choice) {
            case 1:
                displayBoard();
                break;
            case 2:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; //gets rid of new line character
                loadBoard(filename);
                break;
            case 3:
                editList();
                break;
            case 4:
                editBoard();
                break;
            case 5:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; 
                saveBoard(filename);
                break;
            case 6:
                quit();
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 6);

    return 0;
}

void displayMenu() {
    printf("\nMenu:\n");
    printf("1. Display board\n");
    printf("2. Load board from a file\n");
    printf("3. Edit list\n");
    printf("4. Edit board\n");
    printf("5. Save board to a file\n");
    printf("6. Quit\n");
    printf("Enter your choice (1-6): ");
}

void displayBoard() {
  List *currentList = board;

  if (currentList == NULL) {
      printf("Board is empty.\n");
      return;
  }

  printf("State of the board:\n");

  //go through the linked lists
  while (currentList != NULL) {
      printf("%s:\n", currentList->name);

      //display items in current list
      Item *currentItem = currentList->items;
      while (currentItem != NULL) {
          printf("  %s\n", currentItem->name);
          currentItem = currentItem->next;
      }
      currentList = currentList->next;
  }
}

void loadBoard(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Cant open the file for reading.\n");
        return;
    }

    //clears board data
    while (board != NULL) {
        List *tempList = board;
        board = board->next;
        //frees list items (gets rid of them to free up memory)
        while (tempList->items != NULL) {
            Item *tempItem = tempList->items;
            tempList->items = tempList->items->next;
            free(tempItem);
        }
        //free list to save memory
        free(tempList);
    }

    //empty board before inserting new data
    board = NULL;

    //read data in and fill board
    char line[100];
    while (fgets(line, sizeof(line), file)) {
        //go through each line to find list name and item names
        char *listName = strtok(line, ":");
        if (listName == NULL) {
            printf("Error: Invalid format in file '%s'.\n", filename);
            fclose(file);
            return;
        }
        List *newList = (List *)malloc(sizeof(List));
        if (newList == NULL) {
            printf("Error: Memory allocation failed.\n");
            fclose(file);
            return;
        }
        strcpy(newList->name, listName);
        newList->items = NULL; //initialize items list for the new list
        newList->next = NULL;

        char *itemName = strtok(NULL, " \n");
        while (itemName != NULL) {
            //create a new item and add it to the items list of the current list
            Item *newItem = (Item *)malloc(sizeof(Item));
            if (newItem == NULL) {
                printf("Error: Memory allocation failed.\n");
                fclose(file);
                return;
            }
            strcpy(newItem->name, itemName);
            newItem->next = NULL;

            //add new item to the end of the items list
            if (newList->items == NULL) {
                newList->items = newItem;
            } else {
                Item *tempItem = newList->items;
                while (tempItem->next != NULL) {
                    tempItem = tempItem->next;
                }
                tempItem->next = newItem;
            }

            itemName = strtok(NULL, " \n");
        }

        //add new list to the end of the board
        if (board == NULL) {
            board = newList;
        } else {
            List *tempList = board;
            while (tempList->next != NULL) {
                tempList = tempList->next;
            }
            tempList->next = newList;
        }
    }

    fclose(file);
}


void editList() {
    char listName[50];
    printf("Enter the name of the list to edit: ");
    fgets(listName, sizeof(listName), stdin);
    listName[strcspn(listName, "\n")] = 0;

    //search for inputted list
    List *currentList = board;
    while (currentList != NULL) {
        if (strcmp(currentList->name, listName) == 0) {
            //if found display options
            printf("Options:\n");
            printf("1. Edit an item\n");
            printf("2. Add a new item\n");
            printf("3. Delete an item\n");
            printf("4. Return to main menu\n");
            printf("Enter your option: ");

            int option;
            scanf("%d", &option);
            getchar(); //consume newline char

            switch(option) {
                case 1:
                    // Edit an existing item
                    editItem(currentList);
                    break;
                case 2:
                    // Add a new item to the list
                    addItem(currentList);
                    break;
                case 3:
                    // Delete an existing item from the list
                    deleteItem(currentList);
                    break;
                case 4:
                    // Return to main menu
                    return;
                default:
                    printf("Invalid option. Please try again.\n");
            }
            return; //exit function after editing list
        }
        currentList = currentList->next;
    }
    printf("List '%s' not found.\n", listName);
}

void editItem(List *list) {
    char itemName[50];
    printf("Enter the name of the item to edit: ");
    fgets(itemName, sizeof(itemName), stdin);
    itemName[strcspn(itemName, "\n")] = 0;

    //search for item inputted
    Item *currentItem = list->items;
    while (currentItem != NULL) {
        if (strcmp(currentItem->name, itemName) == 0) {
            //if found, enter a new name
            printf("Enter new name for item '%s': ", itemName);
            fgets(currentItem->name, sizeof(currentItem->name), stdin);
            currentItem->name[strcspn(currentItem->name, "\n")] = 0; //Get rid of newline character
            printf("Item '%s' updated successfully.\n", itemName);
            return;
        }
        currentItem = currentItem->next;
    }
    printf("Item '%s' not found in list '%s'.\n", itemName, list->name);
}

void addItem(List *list) {
    char itemName[50];
    printf("Enter the name of the new item: ");
    fgets(itemName, sizeof(itemName), stdin);
    itemName[strcspn(itemName, "\n")] = 0; 

    //create new item
    Item *newItem = (Item *)malloc(sizeof(Item));
    if (newItem == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    strcpy(newItem->name, itemName);
    newItem->next = NULL;

    //add the new item to the end of the list
    if (list->items == NULL) {
        list->items = newItem;
    } else {
        Item *tempItem = list->items;
        while (tempItem->next != NULL) {
            tempItem = tempItem->next;
        }
        tempItem->next = newItem;
    }
}

void deleteItem(List *list) {
    char itemName[50];
    printf("Enter the name of the item to delete: ");
    fgets(itemName, sizeof(itemName), stdin);
    itemName[strcspn(itemName, "\n")] = 0; 

    //search list for inputted item
    Item *currentItem = list->items;
    Item *prevItem = NULL;
    while (currentItem != NULL) {
        if (strcmp(currentItem->name, itemName) == 0) {
            //if found, delete from list
            if (prevItem == NULL) {
                //if item id first item in list
                list->items = currentItem->next;
            } else {
                prevItem->next = currentItem->next;
            }
            free(currentItem);
            printf("Item '%s' deleted from list '%s'.\n", itemName, list->name);
            return;
        }
        prevItem = currentItem;
        currentItem = currentItem->next;
    }
    printf("Item '%s' not found in list '%s'.\n", itemName, list->name);
}


void editBoard() {
    printf("Options:\n");
    printf("1. Edit the name of a list\n");
    printf("2. Add a new list\n");
    printf("3. Delete a list\n");
    printf("4. Return to main menu\n");
    printf("Enter your option: ");

    int option;
    scanf("%d", &option);
    getchar(); //get rid of newline char

    switch(option) {
        case 1:
            editListName();
            break;
        case 2:
            addList();
            break;
        case 3:
            deleteList();
            break;
        case 4:
            return;
        default:
            printf("Invalid option. Please try again.\n");
    }
}

void editListName() {
    char listName[50];
    printf("Enter the name of the list to edit: ");
    fgets(listName, sizeof(listName), stdin);
    listName[strcspn(listName, "\n")] = 0; //remove new line character

    //search for inputted list
    List *currentList = board;
    while (currentList != NULL) {
        if (strcmp(currentList->name, listName) == 0) {
            //if found enter new name
            printf("Enter new name for list '%s': ", listName);
            fgets(currentList->name, sizeof(currentList->name), stdin);
            currentList->name[strcspn(currentList->name, "\n")] = 0;
            printf("List name updated successfully.\n");
            return;
        }
        currentList = currentList->next;
    }
    printf("List '%s' not found.\n", listName);
}

void addList() {
    char listName[50];
    printf("Enter the name of the new list: ");
    fgets(listName, sizeof(listName), stdin);
    listName[strcspn(listName, "\n")] = 0;

    //create new list
    List *newList = (List *)malloc(sizeof(List));
    if (newList == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    strcpy(newList->name, listName);
    newList->items = NULL; //initialize items list for the new list
    newList->next = NULL;

    //Add new list to end of the board
    if (board == NULL) {
        board = newList;
    } else {
        List *tempList = board;
        while (tempList->next != NULL) {
            tempList = tempList->next;
        }
        tempList->next = newList;
    }
    printf("New list '%s' added to the board.\n", listName);
}

void deleteList() {
    char listName[50];
    printf("Enter the name of the list to delete: ");
    fgets(listName, sizeof(listName), stdin);
    listName[strcspn(listName, "\n")] = 0;

    //search for the specified list
    List *currentList = board;
    List *prevList = NULL;
    while (currentList != NULL) {
        if (strcmp(currentList->name, listName) == 0) {
            //list found, delete it from the board
            if (prevList == NULL) {
                // if list is the first one in the board
                board = currentList->next;
            } else {
                prevList->next = currentList->next;
            }
            freeList(currentList);
            printf("List '%s' deleted from the board.\n", listName);
            return;
        }
        prevList = currentList;
        currentList = currentList->next;
    }
    printf("List '%s' not found.\n", listName);
}

void freeList(List *list) {
    //free items in the list (get rid of)
    while (list->items != NULL) {
        Item *tempItem = list->items;
        list->items = list->items->next;
        free(tempItem);
    }
    //free the list (delete)
    free(list);
}


void saveBoard(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Unable to open file '%s' for writing.\n", filename);
        return;
    }

    //write board data to file
    List *currentList = board;
    while (currentList != NULL) {
        fprintf(file, "%s:", currentList->name);
        Item *currentItem = currentList->items;
        while (currentItem != NULL) {
            fprintf(file, " %s", currentItem->name);
            currentItem = currentItem->next;
        }
        fprintf(file, "\n");
        currentList = currentList->next;
    }

    fclose(file);
    printf("Board saved to file '%s' successfully.\n", filename);
}


void quit() {
    printf("Exiting program.\n");
    exit(0);
}

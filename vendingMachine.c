    #include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define CLEAR "cls"
#else
#define CLEAR "clear"
#endif

#define MAX_PRODUCTS 100

typedef struct{
    int id;
    char category[50];
    char name[50];
    int price;
    int stock;
} Product;

void header(int balance);
void pauseScreen();
void clearInputBuffer();

int loadProducts(Product products[]);
void saveProducts(Product products[], int count);

int loadBalance();
void saveBalance(int balance);

void viewProducts(Product products[], int count);

void buyProduct(Product products[],
                int *count,
                int *balance);

void updateInventory(char product[],
                     int quantity);

void reloadData(Product products[],
                int *count,
                int *balance);

char toLowerChar(char c);



/* =====================================
   LOWERCASE FUNCTION
===================================== */

char toLowerChar(char c){

    if(c >= 'A' && c <= 'Z'){

        c += 32;
    }

    return c;
}



/* =====================================
   UPDATE INVENTORY
===================================== */

void updateInventory(char product[],
                     int quantity){

    FILE *fp = fopen("inventory.txt","r");

    char products[100][50];
    int quantities[100];

    int count = 0;
    int found = 0;

    if(fp != NULL){

        while(fscanf(fp,
                     "%49[^|]|%d\n",
                     products[count],
                     &quantities[count]) == 2){

            if(strcmp(products[count],
                      product) == 0){

                quantities[count] += quantity;

                found = 1;
            }

            count++;
        }

        fclose(fp);
    }

    if(!found){

        strcpy(products[count],
               product);

        quantities[count] = quantity;

        count++;
    }

    fp = fopen("inventory.txt","w");

    if(fp == NULL){

        printf("\nError saving inventory.\n");

        return;
    }

    for(int i = 0; i < count; i++){

        fprintf(fp,
                "%s|%d\n",
                products[i],
                quantities[i]);
    }

    fclose(fp);
}



/* =====================================
   RELOAD DATA
===================================== */

void reloadData(Product products[],
                int *count,
                int *balance){

    *count = loadProducts(products);

    *balance = loadBalance();
}



/* =====================================
   MAIN
===================================== */

int main(){

    Product products[MAX_PRODUCTS];

    int productCount;
    int balance;

    char choice;

    while(1){

        reloadData(products,
                   &productCount,
                   &balance);

        header(balance);

        printf("\n=========== MENU ===========\n\n");

        printf("V => View Products\n");
        printf("B => Buy Product\n");
        printf("I => View Inventory\n");
        printf("Q => Exit\n");

        printf("\nSelect: ");

        if(scanf(" %c",&choice) != 1){

            clearInputBuffer();

            printf("\nInvalid input.\n");

            pauseScreen();

            continue;
        }

        clearInputBuffer();

        choice = toLowerChar(choice);

        switch(choice){

            case 'v':

                reloadData(products,
                           &productCount,
                           &balance);

                header(balance);

                viewProducts(products,
                             productCount);

                pauseScreen();

                break;

            case 'b':

                buyProduct(products,
                           &productCount,
                           &balance);

                break;

            case 'i':{

                FILE *fp = fopen("inventory.txt","r");

                char product[50];
                int quantity;

                reloadData(products,
                           &productCount,
                           &balance);

                header(balance);

                if(fp == NULL){

                    printf("\nInventory is empty.\n");

                }else{

                    printf("\n======= INVENTORY =======\n\n");

                    while(fscanf(fp,
                                 "%49[^|]|%d\n",
                                 product,
                                 &quantity) == 2){

                        printf("Product  : %s\n",
                               product);

                        printf("Quantity : %d\n",
                               quantity);

                        printf("-----------------------------\n");
                    }

                    fclose(fp);
                }

                pauseScreen();

                break;
            }

            case 'q':

                printf("\nGoodbye!\n");

                exit(0);

            default:

                printf("\nInvalid choice.\n");

                pauseScreen();
        }
    }

    return 0;
}



/* =====================================
   HEADER
===================================== */

void header(int balance){

    system(CLEAR);

    printf("====================================\n");
    printf("      KUYA JIRM VENDING MACHINE\n");
    printf("====================================\n");

    printf("\nCurrent Balance: %d pesos\n",
           balance);
}



/* =====================================
   PAUSE SCREEN
===================================== */

void pauseScreen(){

    printf("\nPress Enter to continue...");
    getchar();
}



/* =====================================
   CLEAR INPUT BUFFER
===================================== */

void clearInputBuffer(){

    int c;

    while((c = getchar()) != '\n' &&
          c != EOF);
}



/* =====================================
   LOAD BALANCE
===================================== */

int loadBalance(){

    FILE *fp = fopen("balance.txt","r");

    int balance;

    if(fp == NULL){

        fp = fopen("balance.txt","w");

        fprintf(fp,"500");

        fclose(fp);

        return 500;
    }

    fscanf(fp,"%d",&balance);

    fclose(fp);

    return balance;
}



/* =====================================
   SAVE BALANCE
===================================== */

void saveBalance(int balance){

    FILE *fp = fopen("balance.txt","w");

    if(fp == NULL){

        printf("\nError saving balance.\n");

        return;
    }

    fprintf(fp,"%d",balance);

    fclose(fp);
}



/* =====================================
   LOAD PRODUCTS
===================================== */

int loadProducts(Product products[]){

    FILE *fp = fopen("products.txt","r");

    int count = 0;

    if(fp == NULL){

        printf("\nproducts.txt not found.\n");

        return 0;
    }

    while(count < MAX_PRODUCTS &&
          fscanf(fp,
                 "%d|%49[^|]|%49[^|]|%d|%d\n",
                 &products[count].id,
                 products[count].category,
                 products[count].name,
                 &products[count].price,
                 &products[count].stock) == 5){

        count++;
    }

    fclose(fp);

    return count;
}



/* =====================================
   SAVE PRODUCTS
===================================== */

void saveProducts(Product products[],
                  int count){

    FILE *fp = fopen("products.txt","w");

    if(fp == NULL){

        printf("\nError saving products.\n");

        return;
    }

    for(int i = 0; i < count; i++){

        fprintf(fp,
                "%d|%s|%s|%d|%d\n",
                products[i].id,
                products[i].category,
                products[i].name,
                products[i].price,
                products[i].stock);
    }

    fclose(fp);
}



/* =====================================
   VIEW PRODUCTS
===================================== */

void viewProducts(Product products[],
                  int count){

    printf("\n======= AVAILABLE PRODUCTS =======\n\n");

    for(int i = 0; i < count; i++){

        printf("ID       : %d\n",
               products[i].id);

        printf("Category : %s\n",
               products[i].category);

        printf("Product  : %s\n",
               products[i].name);

        printf("Price    : %d pesos\n",
               products[i].price);

        printf("Stock    : %d\n",
               products[i].stock);

        if(products[i].stock <= 5){

            printf("[LOW STOCK]\n");
        }

        printf("-----------------------------\n");
    }
}



/* =====================================
   BUY PRODUCT
===================================== */

void buyProduct(Product products[],
                int *count,
                int *balance){

    char categoryChoice;

    char selectedCategory[50];

    while(1){

        reloadData(products,
                   count,
                   balance);

        header(*balance);

        printf("\n========= SELECT STORE =========\n\n");

        printf("D => Drinks Store\n");
        printf("C => Chips Store\n");
        printf("B => Biscuit Store\n");
        printf("N => Noodle Store\n");
        printf("X => Back\n");

        printf("\nSelect Store: ");

        if(scanf(" %c",&categoryChoice) != 1){

            clearInputBuffer();

            printf("\nInvalid input.\n");

            pauseScreen();

            continue;
        }

        clearInputBuffer();

        categoryChoice = toLowerChar(categoryChoice);

        switch(categoryChoice){

            case 'd':

                strcpy(selectedCategory,
                       "DRINKS");

                break;

            case 'c':

                strcpy(selectedCategory,
                       "CHIPS");

                break;

            case 'b':

                strcpy(selectedCategory,
                       "BISCUITS");

                break;

            case 'n':

                strcpy(selectedCategory,
                       "NOODLES");

                break;

            case 'x':

                return;

            default:

                printf("\nInvalid category.\n");

                pauseScreen();

                continue;
        }

        reloadData(products,
                   count,
                   balance);

        header(*balance);

        printf("\n======= %s STORE =======\n\n",
               selectedCategory);

        int foundProducts = 0;

        for(int i = 0; i < *count; i++){

            if(strcmp(products[i].category,
                      selectedCategory) == 0){

                printf("ID       : %d\n",
                       products[i].id);

                printf("Product  : %s\n",
                       products[i].name);

                printf("Price    : %d pesos\n",
                       products[i].price);

                printf("Stock    : %d\n",
                       products[i].stock);

                if(products[i].stock <= 5){

                    printf("[LOW STOCK]\n");
                }

                printf("-----------------------------\n");

                foundProducts = 1;
            }
        }

        if(foundProducts == 0){

            printf("\nNo products available.\n");

            pauseScreen();

            continue;
        }

        int id;
        int quantity;

        printf("\nEnter Product ID (0 to Back): ");

        if(scanf("%d",&id) != 1){

            clearInputBuffer();

            printf("\nInvalid ID.\n");

            pauseScreen();

            continue;
        }

        clearInputBuffer();

        if(id == 0){

            continue;
        }

        reloadData(products,
                   count,
                   balance);

        int found = -1;

        for(int i = 0; i < *count; i++){

            if(products[i].id == id &&
               strcmp(products[i].category,
                      selectedCategory) == 0){

                found = i;

                break;
            }
        }

        if(found == -1){

            printf("\nProduct not found.\n");

            pauseScreen();

            continue;
        }

        printf("\nEnter Quantity: ");

        if(scanf("%d",&quantity) != 1){

            clearInputBuffer();

            printf("\nInvalid quantity.\n");

            pauseScreen();

            continue;
        }

        clearInputBuffer();

        if(quantity <= 0){

            printf("\nQuantity must be greater than 0.\n");

            pauseScreen();

            continue;
        }

        if(quantity > products[found].stock){

            printf("\nInsufficient stock.\n");

            pauseScreen();

            continue;
        }

        int total =
            products[found].price * quantity;

        if(total > *balance){

            printf("\nInsufficient balance.\n");

            pauseScreen();

            continue;
        }

        char confirm;

        printf("\nTotal Price: %d pesos\n",
               total);

        printf("\nContinue Purchase? (Y/N): ");

        scanf(" %c",&confirm);

        clearInputBuffer();

        confirm = toLowerChar(confirm);

        if(confirm == 'n'){

            printf("\nPurchase Cancelled.\n");

            pauseScreen();

            continue;
        }

        if(confirm != 'y'){

            printf("\nInvalid choice.\n");

            pauseScreen();

            continue;
        }

        *balance -= total;

        products[found].stock -= quantity;

        saveBalance(*balance);

        saveProducts(products,
                     *count);

        updateInventory(products[found].name,
                        quantity);

        header(*balance);

        printf("\n");
        printf("====================================\n");
        printf("              RECEIPT\n");
        printf("====================================\n");

        printf("Store      : %s\n",
               selectedCategory);

        printf("Product    : %s\n",
               products[found].name);

        printf("Price      : %d pesos\n",
               products[found].price);

        printf("Quantity   : %d\n",
               quantity);

        printf("------------------------------------\n");

        printf("Total      : %d pesos\n",
               total);

        printf("Balance    : %d pesos\n",
               *balance);

        printf("====================================\n");

        printf("\nThank you for purchasing!\n");

        pauseScreen();

        return;
    }
}


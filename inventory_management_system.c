#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product
{
    int pid;
    char name[30];
    float price;
    int quantity;
    char supplier[30];
};

void addProduct();
void viewProduct();
void modifyProduct();
void deleteProduct();
void searchProduct();
int main()
{
    int choice;

    while (1)
    {
        system("cls");
        printf("====================================\n");
        printf("   INVENTORY MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Add Product\n");
        printf("2. View Products\n");
        printf("3. Modify Product\n");
        printf("4. Delete Product\n");
        printf("5. Search Product\n");
        printf("6. Exit\n");
        printf("------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            addProduct();
        }
        else if (choice == 2)
        {
            viewProduct();
        }
        else if (choice == 3)
        {
            modifyProduct();
        }
        else if (choice == 4)
        {
            deleteProduct();
        }
        else if (choice == 5)
        {
            searchProduct();
        }
        else if (choice == 6)
        {
            exit(0);
        }
        else
        {
            printf("\nInvalid choice!\n");
        }

        printf("\nPress Enter to continue...");
        getchar();
        getchar();
    }
}

/* ADD PRODUCT */
void addProduct()
{
    FILE *fp;
    struct Product p;

    fp = fopen("STOCK.bin", "ab");
    if (fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &p.pid);

    printf("Enter Product Name: ");
    scanf(" %29[^\n]", p.name);

    printf("Enter Price: ");
    scanf("%f", &p.price);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter Supplier Name: ");
    scanf(" %29[^\n]", p.supplier);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("\nProduct added successfully!\n");
}

/* VIEW PRODUCTS */
void viewProduct()
{
    FILE *fp;
    struct Product p;
    int found = 0;

    fp = fopen("STOCK.bin", "rb");
    if (fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nID   Name                Price   Qty   Supplier\n");
    printf("----------------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp))
    {
        printf("%-4d %-18s %-7.2f %-5d %-15s\n",
               p.pid, p.name, p.price, p.quantity, p.supplier);
        found = 1;
    }

    fclose(fp);

    if (!found)
        printf("\nNo products available!\n");
}

/* MODIFY PRODUCT */
void modifyProduct()
{
    FILE *fp, *fp1;
    struct Product p;
    int id, found = 0;

    printf("\nEnter Product ID to modify: ");
    scanf("%d", &id);

    fp = fopen("STOCK.bin", "rb");
    fp1 = fopen("TEMP.bin", "wb");

    if (fp == NULL || fp1 == NULL)
    {
        printf("File error!\n");
        return;
    }

    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.pid == id)
        {
            found = 1;
            printf("\nEnter New Name: ");
            scanf(" %29[^\n]", p.name);

            printf("Enter New Price: ");
            scanf("%f", &p.price);

            printf("Enter New Quantity: ");
            scanf("%d", &p.quantity);

            printf("Enter New Supplier: ");
            scanf(" %29[^\n]", p.supplier);
        }
        fwrite(&p, sizeof(p), 1, fp1);
    }

    fclose(fp);
    fclose(fp1);

    if (found)
    {
        remove("STOCK.bin");
        rename("TEMP.bin", "STOCK.bin");
        printf("\nProduct modified successfully!\n");
    }
    else
    {
        remove("TEMP.bin");
        printf("\nProduct not found!\n");
    }
}

/* DELETE PRODUCT */
void deleteProduct()
{
    FILE *fp, *fp1;
    struct Product p;
    int id, found = 0;

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);

    fp = fopen("STOCK.bin", "rb");
    fp1 = fopen("TEMP.bin", "wb");

    if (fp == NULL || fp1 == NULL)
    {
        printf("File error!\n");
        return;
    }

    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.pid == id)
        {
            found = 1;
            continue;
        }
        fwrite(&p, sizeof(p), 1, fp1);
    }

    fclose(fp);
    fclose(fp1);

    if (found)
    {
        remove("STOCK.bin");
        rename("TEMP.bin", "STOCK.bin");
        printf("\nProduct deleted successfully!\n");
    }
    else
    {
        remove("TEMP.bin");
        printf("\nProduct not found!\n");
    }
}

/* SEARCH PRODUCT */
void searchProduct()
{
    FILE *fp;
    struct Product p;
    int id, found = 0;

    printf("\nEnter Product ID to search: ");
    scanf("%d", &id);

    fp = fopen("STOCK.bin", "rb");
    if (fp == NULL)
    {
        printf("\nFile not found!\n");
        return;
    }

    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.pid == id)
        {
            printf("\nProduct Found!\n");
            printf("Name     : %s\n", p.name);
            printf("Price    : %.2f\n", p.price);
            printf("Quantity : %d\n", p.quantity);
            printf("Supplier : %s\n", p.supplier);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("\nProduct not found!\n");
}


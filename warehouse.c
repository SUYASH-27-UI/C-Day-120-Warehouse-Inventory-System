#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define LOW_STOCK_LIMIT 5

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
};

struct Product products[MAX_PRODUCTS];
int productCount = 0;

int findProduct(int id) {
    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            return i;
        }
    }

    return -1;
}

void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("\nWarehouse storage is full!\n");
        return;
    }

    struct Product p;

    printf("\nEnter product ID: ");
    scanf("%d", &p.id);

    if (findProduct(p.id) != -1) {
        printf("Product ID already exists!\n");
        return;
    }

    printf("Enter product name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter price: ");
    scanf("%f", &p.price);

    if (p.quantity < 0 || p.price < 0) {
        printf("Quantity and price cannot be negative!\n");
        return;
    }

    products[productCount++] = p;

    printf("\nProduct added successfully!\n");
}

void displayProducts() {
    if (productCount == 0) {
        printf("\nNo products found!\n");
        return;
    }

    printf("\n===== WAREHOUSE INVENTORY =====\n");

    printf("%-8s %-20s %-10s %-10s\n",
           "ID", "Name", "Quantity", "Price");

    for (int i = 0; i < productCount; i++) {
        printf("%-8d %-20s %-10d Rs.%-8.2f\n",
               products[i].id,
               products[i].name,
               products[i].quantity,
               products[i].price);
    }
}

void updateStock() {
    int id, quantity, index;

    printf("\nEnter product ID: ");
    scanf("%d", &id);

    index = findProduct(id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    printf("Enter additional stock quantity: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("Enter a positive quantity!\n");
        return;
    }

    products[index].quantity += quantity;

    printf("Stock updated successfully!\n");
    printf("New quantity: %d\n", products[index].quantity);
}

void sellProduct() {
    int id, quantity, index;

    printf("\nEnter product ID: ");
    scanf("%d", &id);

    index = findProduct(id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    printf("Enter quantity to sell: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    if (quantity > products[index].quantity) {
        printf("Insufficient stock!\n");
        return;
    }

    products[index].quantity -= quantity;

    printf("\nSale completed successfully!\n");
    printf("Total amount: Rs.%.2f\n",
           quantity * products[index].price);
    printf("Remaining stock: %d\n",
           products[index].quantity);
}

void searchProduct() {
    int id, index;

    printf("\nEnter product ID: ");
    scanf("%d", &id);

    index = findProduct(id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    printf("\nProduct Found!\n");
    printf("Name: %s\n", products[index].name);
    printf("Quantity: %d\n", products[index].quantity);
    printf("Price: Rs.%.2f\n", products[index].price);
}

void lowStockReport() {
    int found = 0;

    printf("\n===== LOW STOCK REPORT =====\n");

    for (int i = 0; i < productCount; i++) {
        if (products[i].quantity <= LOW_STOCK_LIMIT) {
            printf("%s - Only %d units left!\n",
                   products[i].name,
                   products[i].quantity);

            found = 1;
        }
    }

    if (!found) {
        printf("All products have sufficient stock.\n");
    }
}

int main() {
    int choice;

    do {
        printf("\n===== WAREHOUSE MANAGEMENT =====\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Update Stock\n");
        printf("4. Sell Product\n");
        printf("5. Search Product\n");
        printf("6. Low Stock Report\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                updateStock();
                break;

            case 4:
                sellProduct();
                break;

            case 5:
                searchProduct();
                break;

            case 6:
                lowStockReport();
                break;

            case 7:
                printf("\nWarehouse system closed.\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_CART_ITEMS 100
#define MAX_CUSTOMERS 1000
#define MAX_SALES 10000
#define ADMIN_FILE "admin_credentials.txt"

// Admin credentials
char adminUsername[50] = "amey420";
char adminPassword[50] = "projectx";
int isLoggedIn = 0;

// Product arrays
int productIDs[MAX_PRODUCTS];
char productNames[MAX_PRODUCTS][100];
float productPrices[MAX_PRODUCTS];
int productQuantities[MAX_PRODUCTS];
int totalProducts = 0;

// Cart arrays
int cartProductIDs[MAX_CART_ITEMS];
int cartQuantities[MAX_CART_ITEMS];
int cartSize = 0;

// Customer arrays
int customerIDs[MAX_CUSTOMERS];
char customerNames[MAX_CUSTOMERS][100];
char customerPhones[MAX_CUSTOMERS][20];
int customerLoyaltyPoints[MAX_CUSTOMERS];
int totalCustomers = 0;

// Sales arrays
int saleBillIDs[MAX_SALES];
char saleDates[MAX_SALES][11];
int saleProductCounts[MAX_SALES];
int saleProductIDs[MAX_SALES][MAX_CART_ITEMS];
int saleProductQtys[MAX_SALES][MAX_CART_ITEMS];
float saleProductPrices[MAX_SALES][MAX_CART_ITEMS];
float saleTotals[MAX_SALES];
int totalSales = 0;

// Utility variables
int currentBillID = 1000;

//  ADMIN FUNCTIONS

void loadAdminCredentials()
{
    FILE *fp = fopen(ADMIN_FILE, "r");
    if (fp != NULL)
    {
        if (fscanf(fp, "%49s %49s", adminUsername, adminPassword) != 2)
        {
            // File exists but content is invalid - reset to default
            strcpy(adminUsername, "amey420");
            strcpy(adminPassword, "projectx");
        }
        fclose(fp);
    }
}

void saveAdminCredentials()
{
    FILE *fp = fopen(ADMIN_FILE, "w");
    if (fp != NULL)
    {
        fprintf(fp, "%s %s", adminUsername, adminPassword);
        fclose(fp);
    }
}

int adminLogin()
{
    char username[50], password[50];
    printf("Admin Login \n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    if (strcmp(username, adminUsername) == 0 && strcmp(password, adminPassword) == 0)
    {
        isLoggedIn = 1;
        return 1;
    }
    return 0;
}

void resetAdminPassword()
{
    char currentPassword[50], newPassword[50], confirmPassword[50];

    printf("Password Reset\n");
    printf("Enter current password: ");
    scanf("%s", currentPassword);

    if (strcmp(currentPassword, adminPassword) != 0)
    {
        printf("Incorrect current password!\n");
        return;
    }

    printf("Enter new password: ");
    scanf("%s", newPassword);
    printf("Confirm new password: ");
    scanf("%s", confirmPassword);

    if (strcmp(newPassword, confirmPassword) != 0)
    {
        printf("Passwords do not match!\n");
        return;
    }

    strcpy(adminPassword, newPassword);
    saveAdminCredentials();
    printf("Password reset successfully!\n");
}

// PRODUCT FILE HANDLING

void saveProductsToFile()
{
    FILE *fp = fopen("products.txt", "w");
    if (fp == NULL)
    {
        printf("Error saving products.\n");
        return;
    }
    for (int i = 0; i < totalProducts; i++)
    {
        fprintf(fp, "%d %s %.2f %d\n", productIDs[i], productNames[i], productPrices[i], productQuantities[i]);
    }
    fclose(fp);
}

void loadProductsFromFile()
{
    FILE *fp = fopen("products.txt", "r");
    if (fp == NULL)
    {
        return;  // No file is okay, start fresh
    }
    totalProducts = 0;
    while (fscanf(fp, "%d %99s %f %d", &productIDs[totalProducts], productNames[totalProducts],
                  &productPrices[totalProducts], &productQuantities[totalProducts]) == 4)
    {
        totalProducts++;
        if (totalProducts >= MAX_PRODUCTS) break;
    }
    fclose(fp);
}

// CUSTOMER FILE HANDLING

void saveCustomersToFile()
{
    FILE *fp = fopen("customers.txt", "w");
    if (fp == NULL)
    {
        printf("Error saving customers.\n");
        return;
    }
    for (int i=0; i<totalCustomers; i++)
    {
        fprintf(fp, "%d %s %s %d\n", customerIDs[i], customerNames[i], customerPhones[i], customerLoyaltyPoints[i]);
    }
    fclose(fp);
}

void loadCustomersFromFile()
{
    FILE *fp = fopen("customers.txt", "r");
    if (fp == NULL)
    {
        return;  // No file is okay, start fresh
    }
    totalCustomers = 0;
    while (fscanf(fp, "%d %99s %19s %d", &customerIDs[totalCustomers], customerNames[totalCustomers],
                  customerPhones[totalCustomers], &customerLoyaltyPoints[totalCustomers]) == 4)
    {
        totalCustomers++;
        if (totalCustomers >= MAX_CUSTOMERS) break;
    }
    fclose(fp);
}

//  SALES FILE HANDLING

void saveSalesToFile()
{
    FILE *fp = fopen("sales.txt", "w");
    if (fp == NULL)
    {
        printf("Error saving sales.\n");
        return;
    }
    for (int i=0; i<totalSales; i++)
    {
        fprintf(fp, "%d %s %d ", saleBillIDs[i], saleDates[i], saleProductCounts[i]);
        for (int j=0; j<saleProductCounts[i]; j++)
        {
            fprintf(fp, "%d %d %.2f ", saleProductIDs[i][j], saleProductQtys[i][j], saleProductPrices[i][j]);
        }
        fprintf(fp, "%.2f\n", saleTotals[i]);
    }
    fclose(fp);
}

void loadSalesFromFile()
{
    FILE *fp = fopen("sales.txt", "r");
    if (fp == NULL)
    {
        return;  // No file is okay, start fresh
    }
    totalSales = 0;
    while (totalSales < MAX_SALES)
    {
        int billID, count;
        char date[11];
        if (fscanf(fp, "%d %10s %d", &billID, date, &count) != 3) break;

        saleBillIDs[totalSales] = billID;
        strcpy(saleDates[totalSales], date);
        saleProductCounts[totalSales] = count;

        for (int i=0; i<count; i++)
        {
            int pid, qty;
            float price;
            if (fscanf(fp, "%d %d %f", &pid, &qty, &price) != 3)
                break;
            saleProductIDs[totalSales][i] = pid;
            saleProductQtys[totalSales][i] = qty;
            saleProductPrices[totalSales][i] = price;
        }
        if (fscanf(fp, "%f", &saleTotals[totalSales]) != 1) break;
        totalSales++;
    }
    fclose(fp);
}

// PRODUCT MANAGEMENT

void addProduct()
{
    if (totalProducts >= MAX_PRODUCTS)
    {
        printf("Product list full!\n");
        return;
    }

    int id, quantity;
    char name[100];
    float price;

    printf("Enter product ID: ");
    scanf("%d", &id);

    // Check duplicate product ID
    for (int i=0; i<totalProducts; i++)
    {
        if (productIDs[i] == id)
        {
            printf("Product ID already exists.\n");
            return;
        }
    }

    printf("Enter product name: ");
    scanf(" %[^\n]", name);  // Read names with spaces
    printf("Enter product price: ");
    scanf("%f", &price);
    printf("Enter product quantity: ");
    scanf("%d", &quantity);

    productIDs[totalProducts] = id;
    strcpy(productNames[totalProducts], name);
    productPrices[totalProducts] = price;
    productQuantities[totalProducts] = quantity;
    totalProducts++;

    saveProductsToFile();
    printf("Product added successfully!\n");
}

void updateProduct()
{
    if (totalProducts == 0)
    {
        printf("No products to update.\n");
        return;
    }

    int id;
    printf("Enter product ID to update: ");
    scanf("%d", &id);

    int found = -1;
    for (int i = 0; i < totalProducts; i++)
    {
        if (productIDs[i] == id)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("Product not found!\n");
        return;
    }

    int choice;
    printf(" Update Product Menu \n");
    printf("1. Update name\n");
    printf("2. Update price\n");
    printf("3. Update quantity\n");
    printf("4. Update all\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
    case 1:
        printf("Enter new name: ");
        scanf(" %[^\n]", productNames[found]);
        break;
    case 2:
        printf("Enter new price: ");
        scanf("%f", &productPrices[found]);
        break;
    case 3:
        printf("Enter new quantity: ");
        scanf("%d", &productQuantities[found]);
        break;
    case 4:
        printf("Enter new name: ");
        scanf(" %[^\n]", productNames[found]);
        printf("Enter new price: ");
        scanf("%f", &productPrices[found]);
        printf("Enter new quantity: ");
        scanf("%d", &productQuantities[found]);
        break;
    default:
        printf("Invalid choice!\n");
        return;
    }

    saveProductsToFile();
    printf("Product updated successfully!\n");
}

void deleteProduct()
{
    if (totalProducts == 0)
    {
        printf("No products to delete.\n");
        return;
    }

    int id;
    printf("Enter product ID to delete: ");
    scanf("%d", &id);

    int found = -1;
    for (int i = 0; i < totalProducts; i++)
    {
        if (productIDs[i] == id)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("Product not found!\n");
        return;
    }

    // Remove from products array
    for (int i = found; i < totalProducts - 1; i++)
    {
        productIDs[i] = productIDs[i+1];
        strcpy(productNames[i], productNames[i+1]);
        productPrices[i] = productPrices[i+1];
        productQuantities[i] = productQuantities[i+1];
    }
    totalProducts--;

    // Remove from cart if present
    for (int i = 0; i < cartSize; i++)
    {
        if (cartProductIDs[i] == id)
        {
            for (int j = i; j < cartSize - 1; j++)
            {
                cartProductIDs[j] = cartProductIDs[j+1];
                cartQuantities[j] = cartQuantities[j+1];
            }
            cartSize--;
            i--; // Check same index again after shift
        }
    }

    saveProductsToFile();
    printf("Product deleted successfully!\n");
}

void showAllProducts()
{
    if (totalProducts == 0)
    {
        printf("No products available.\n");
        return;
    }
    printf("\nID\tName\tPrice\tQuantity\n");
    for (int i=0; i<totalProducts; i++)
    {
        printf("%d\t%s\t%.2f\t%d\n", productIDs[i], productNames[i], productPrices[i], productQuantities[i]);
    }
}

// CUSTOMER MANAGEMENT

void addCustomer()
{
    if (totalCustomers >= MAX_CUSTOMERS)
    {
        printf("Customer list full!\n");
        return;
    }

    int id;
    char name[100];
    char phone[20];

    printf("Enter customer ID: ");
    scanf("%d", &id);
    for (int i=0; i<totalCustomers; i++)
    {
        if (customerIDs[i] == id)
        {
            printf("Customer ID already exists.\n");
            return;
        }
    }
    printf("Enter customer name: ");
    scanf(" %[^\n]", name);  // Read names with spaces
    printf("Enter customer phone: ");
    scanf("%s", phone);

    customerIDs[totalCustomers] = id;
    strcpy(customerNames[totalCustomers], name);
    strcpy(customerPhones[totalCustomers], phone);
    customerLoyaltyPoints[totalCustomers] = 0;
    totalCustomers++;

    saveCustomersToFile();
    printf("Customer added successfully!\n");
}

void viewAllCustomers()
{
    if (totalCustomers == 0)
    {
        printf("No customers available.\n");
        return;
    }
    printf("\nID\tName\tPhone\tLoyalty Points\n");
    for (int i=0; i<totalCustomers; i++)
    {
        printf("%d\t%s\t%s\t%d\n", customerIDs[i], customerNames[i], customerPhones[i], customerLoyaltyPoints[i]);
    }
}

// CART & BILLING

void addToCart()
{
    if (cartSize >= MAX_CART_ITEMS)
    {
        printf("Cart full!\n");
        return;
    }
    int id, qty;
    printf("Enter product ID to add to cart: ");
    scanf("%d", &id);

    int productIndex = -1;
    for (int i=0; i<totalProducts; i++)
    {
        if (productIDs[i] == id)
        {
            productIndex = i;
            break;
        }
    }
    if (productIndex == -1)
    {
        printf("Product not found.\n");
        return;
    }
    printf("Enter quantity: ");
    scanf("%d", &qty);
    if (qty <= 0)
    {
        printf("Invalid quantity.\n");
        return;
    }
    if (qty > productQuantities[productIndex])
    {
        printf("Not enough stock. Available: %d\n", productQuantities[productIndex]);
        return;
    }

    // Check if already in cart
    for (int i=0; i<cartSize; i++)
    {
        if (cartProductIDs[i] == id)
        {
            cartQuantities[i] += qty;
            printf("Added more quantity to existing cart item.\n");
            return;
        }
    }

    // Add new item to cart
    cartProductIDs[cartSize] = id;
    cartQuantities[cartSize] = qty;
    cartSize++;
    printf("Product added to cart.\n");
}

void viewCart()
{
    if (cartSize == 0)
    {
        printf("Cart is empty.\n");
        return;
    }
    printf("\nCart Items:\nID\tName\tQty\tPrice\tSubtotal\n");
    float total = 0;
    for (int i=0; i<cartSize; i++)
    {
        int id = cartProductIDs[i];
        int qty = cartQuantities[i];
        int pIndex = -1;
        for (int j=0; j<totalProducts; j++)
        {
            if (productIDs[j] == id)
            {
                pIndex = j;
                break;
            }
        }
        if (pIndex != -1)
        {
            float subtotal = productPrices[pIndex] * qty;
            total += subtotal;
            printf("%d\t%s\t%d\t%.2f\t%.2f\n", id, productNames[pIndex], qty, productPrices[pIndex], subtotal);
        }
    }
    printf("Total: %.2f\n", total);
}

int isValidDate(char *date)
{
    if (strlen(date) != 10)
        return 0;
    if (date[4] != '-' || date[7] != '-')
        return 0;

    int year = (date[0]-'0')*1000 + (date[1]-'0')*100 + (date[2]-'0')*10 + (date[3]-'0');
    int month = (date[5]-'0')*10 + (date[6]-'0');
    int day = (date[8]-'0')*10 + (date[9]-'0');

    if (year < 2000 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;

    if ((month==4 || month==6 || month==9 || month==11) && day > 30) return 0;
    if (month==2)
    {
        if (day > 29) return 0;
        if (day == 29 && (year % 4 != 0 || (year % 100 == 0 && year % 400 != 0))) return 0;
    }

    return 1;
}

void generateBill()
{
    if (cartSize == 0)
    {
        printf("Cart is empty, cannot generate bill.\n");
        return;
    }

    char date[11];
    printf("Enter sale date (YYYY-MM-DD): ");
    scanf("%s", date);
    if (!isValidDate(date))
    {
        printf("Invalid date format.\n");
        return;
    }

    int customerID;
    printf("Enter customer ID: ");
    scanf("%d", &customerID);

    int cIndex = -1;
    for (int i=0; i<totalCustomers; i++)
    {
        if (customerIDs[i] == customerID)
        {
            cIndex = i;
            break;
        }
    }
    if (cIndex == -1)
    {
        printf("Customer not found. Please add customer first.\n");
        return;
    }

    // Validate cart items before processing
    for (int i = 0; i < cartSize; i++)
    {
        int pid = cartProductIDs[i];
        int qty = cartQuantities[i];
        int pIndex = -1;
        for (int j = 0; j < totalProducts; j++)
        {
            if (productIDs[j] == pid)
            {
                pIndex = j;
                break;
            }
        }
        if (pIndex == -1)
        {
            printf("Product %d not found in inventory. Sale aborted.\n", pid);
            return;
        }
        if (productQuantities[pIndex] < qty)
        {
            printf("Not enough stock for product %s (available: %d, requested: %d). Sale aborted.\n",
                   productNames[pIndex], productQuantities[pIndex], qty);
            return;
        }
    }

    // Update inventory after validation
    for (int i = 0; i < cartSize; i++)
    {
        int pid = cartProductIDs[i];
        int qty = cartQuantities[i];
        for (int j = 0; j < totalProducts; j++)
        {
            if (productIDs[j] == pid)
            {
                productQuantities[j] -= qty;
                break;
            }
        }
    }
    saveProductsToFile();  // Save updated inventory

    // Calculate total and save sale
    float total = 0;
    for (int i=0; i<cartSize; i++)
    {
        int pid = cartProductIDs[i];
        int pIndex = -1;
        for (int j=0; j<totalProducts; j++)
        {
            if (productIDs[j] == pid)
            {
                pIndex = j;
                break;
            }
        }
        if (pIndex != -1)
        {
            float subtotal = productPrices[pIndex] * cartQuantities[i];
            total += subtotal;
        }
    }

    // Save sale info in sales arrays
    saleBillIDs[totalSales] = currentBillID++;
    strcpy(saleDates[totalSales], date);
    saleProductCounts[totalSales] = cartSize;
    for (int i=0; i<cartSize; i++)
    {
        saleProductIDs[totalSales][i] = cartProductIDs[i];
        saleProductQtys[totalSales][i] = cartQuantities[i];
        int pIndex = -1;
        for (int j=0; j<totalProducts; j++)
        {
            if (productIDs[j] == cartProductIDs[i])
            {
                pIndex = j;
                break;
            }
        }
        if (pIndex != -1) saleProductPrices[totalSales][i] = productPrices[pIndex];
    }
    saleTotals[totalSales] = total;
    totalSales++;
    saveSalesToFile();

    // Add loyalty points: 1 point per 100 currency unit
    int pointsEarned = (int)(total / 100);
    customerLoyaltyPoints[cIndex] += pointsEarned;
    saveCustomersToFile();

    // Generate bill file
    FILE *fp = fopen("bill.txt", "w");
    if (fp == NULL)
    {
        printf("Failed to create bill file.\n");
        return;
    }
    fprintf(fp, "--- BILL ---\n");
    fprintf(fp, "Bill ID: %d\nDate: %s\nCustomer: %s\n\n", saleBillIDs[totalSales-1], date, customerNames[cIndex]);
    fprintf(fp, "ID\tName\tQty\tPrice\tSubtotal\n");
    for (int i=0; i<cartSize; i++)
    {
        int pid = cartProductIDs[i];
        int pIndex = -1;
        for (int j=0; j<totalProducts; j++)
        {
            if (productIDs[j] == pid)
            {
                pIndex = j;
                break;
            }
        }
        if (pIndex != -1)
        {
            float subtotal = productPrices[pIndex] * cartQuantities[i];
            fprintf(fp, "%d\t%s\t%d\t%.2f\t%.2f\n", pid, productNames[pIndex], cartQuantities[i], productPrices[pIndex], subtotal);
        }
    }
    fprintf(fp, "Total: %.2f\n", total);
    fprintf(fp, "Loyalty points earned: %d\n", pointsEarned);
    fclose(fp);

    printf("Bill generated in 'bill.txt'\n");
    cartSize = 0; // empty cart after billing
}

//  LOW STOCK ALERT

void lowStockAlert()
{
    int alertCount = 0;
    printf("\n--- Low Stock Alert (Quantity <= 5) ---\n");
    for (int i = 0; i < totalProducts; i++)
    {
        if (productQuantities[i] <= 5)
        {
            printf("Product ID: %d, Name: %s, Qty: %d\n", productIDs[i], productNames[i], productQuantities[i]);
            alertCount++;
        }
    }
    if (alertCount == 0)
    {
        printf("All products have sufficient stock.\n");
    }
}

// SALES REPORT

void salesReport()
{
    if (totalSales == 0)
    {
        printf("No sales recorded yet.\n");
        return;
    }

    printf("\n--- Sales Report ---\n");
    for (int i=0; i<totalSales; i++)
    {
        printf("Bill ID: %d\nDate: %s\nProducts:\n", saleBillIDs[i], saleDates[i]);
        printf("ID\tName\tQty\tPrice\tSubtotal\n");
        for (int j=0; j < saleProductCounts[i]; j++)
        {
            int pid = saleProductIDs[i][j];
            int pIndex = -1;
            for (int k=0; k<totalProducts; k++)
            {
                if (productIDs[k] == pid)
                {
                    pIndex = k;
                    break;
                }
            }
            if (pIndex != -1)
            {
                float subtotal = saleProductPrices[i][j] * saleProductQtys[i][j];
                printf("%d\t%s\t%d\t%.2f\t%.2f\n", pid, productNames[pIndex], saleProductQtys[i][j], saleProductPrices[i][j], subtotal);
            }
        }
        printf("Total: %.2f\n\n", saleTotals[i]);
    }
}

// ADMIN MENU

void adminMenu()
{
    int choice;
    while (1)
    {
        printf("\n--- Admin Menu ---\n");
        printf("1. Reset Password\n");
        printf("2. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            resetAdminPassword();
        }
        else if (choice == 2)
        {
            break;
        }
        else
        {
            printf("Invalid choice!\n");
        }
    }
}

//  MAIN MENU

int main()
{
    loadAdminCredentials();
    loadProductsFromFile();
    loadCustomersFromFile();
    loadSalesFromFile();

    // Login system
    int loginAttempts = 0;
    while (!isLoggedIn && loginAttempts < 3)
    {
        if (adminLogin())
        {
            printf("\nLogin successful!\n");
            break;
        }
        else
        {
            loginAttempts++;
            if (loginAttempts < 3)
            {
                printf("Invalid credentials. %d attempts remaining.\n", 3 - loginAttempts);
            }
        }
    }

    if (!isLoggedIn)
    {
        printf("Too many failed attempts. Exiting...\n");
        return 0;
    }

    int choice;
    while (1)
    {
        printf("\n--- Department Store Management ---\n");
        printf("1. Add Product\n");
        printf("2. Show All Products\n");
        printf("3. Update Product\n");
        printf("4. Delete Product\n");
        printf("5. Add Customer\n");
        printf("6. View All Customers\n");
        printf("7. Add to Cart\n");
        printf("8. View Cart\n");
        printf("9. Generate Bill\n");
        printf("10. Low Stock Alert\n");
        printf("11. Sales Report\n");
        printf("12. Admin Settings\n");
        printf("13. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) addProduct();
        else if (choice == 2) showAllProducts();
        else if (choice == 3) updateProduct();
        else if (choice == 4) deleteProduct();
        else if (choice == 5) addCustomer();
        else if (choice == 6) viewAllCustomers();
        else if (choice == 7) addToCart();
        else if (choice == 8) viewCart();
        else if (choice == 9) generateBill();
        else if (choice == 10) lowStockAlert();
        else if (choice == 11) salesReport();
        else if (choice == 12) adminMenu();
        else if (choice == 13)
        {
            printf("Exiting...\n");
            break;
        }
        else
        {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}

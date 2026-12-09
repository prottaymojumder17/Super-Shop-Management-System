#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_PRODUCTS 100
#define MAX_CART 20
#define MAX_SALES 200
#define MAX_PURCHASES 200
#define MAX_USERS 50
#define LOW_STOCK 10

struct Product
{
    int id;
    char name[50];
    char category[30];
    float price;
    int quantity;
    char expiry[20];
    int sold;
};

struct CartItem
{
    int productId;
    char name[50];
    int quantity;
    float price;
};

struct Sale
{
    int saleId;
    char date[20];
    int itemCount;
    struct CartItem items[MAX_CART];
    float subtotal;
    float discount;
    float total;
    float paid;
    float change;
};

struct Purchase
{
    int purchaseId;
    int productId;
    int quantity;
    char supplier[50];
    char date[20];
};

struct User
{
    char username[30];
    char password[30];
};

struct Product products[MAX_PRODUCTS];
struct Sale sales[MAX_SALES];
struct Purchase purchases[MAX_PURCHASES];
struct CartItem cart[MAX_CART];
struct User managers[MAX_USERS];
struct User customers[MAX_USERS];

int productCount = 0;
int saleCount = 0;
int purchaseCount = 0;
int cartCount = 0;
int managerCount = 0;
int customerCount = 0;
char today[20];

void saveAllData();

void setTodayDateAuto()
{
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    sprintf(today, "%04d-%02d-%02d",
            tm_info->tm_year + 1900,
            tm_info->tm_mon + 1,
            tm_info->tm_mday);
}

void clearBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void getLine(char *str, int size)
{
    if (fgets(str, size, stdin) != NULL)
    {
        size_t len = strlen(str);
        if (len > 0 && str[len - 1] == '\n')
        {
            str[len - 1] = '\0';
        }
    }
}

int getInt()
{
    int n;
    while (scanf("%d", &n) != 1)
    {
        clearBuffer();
        printf("Please enter a valid number: ");
    }
    clearBuffer();
    return n;
}

float getFloat()
{
    float n;
    while (scanf("%f", &n) != 1)
    {
        clearBuffer();
        printf("Please enter a valid number: ");
    }
    clearBuffer();
    return n;
}

char getChar()
{
    char c;
    scanf(" %c", &c);
    clearBuffer();
    return c;
}

int findProduct(int id)
{
    int i;
    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

int findInCart(int id)
{
    int i;
    for (i = 0; i < cartCount; i++)
    {
        if (cart[i].productId == id)
        {
            return i;
        }
    }
    return -1;
}

void showProductHeader()
{
    printf("\n%-6s %-22s %-16s %9s %8s %12s\n",
           "ID", "Name", "Category", "Price", "Stock", "Expiry");
}

void showProductRow(struct Product p)
{
    printf("%-6d %-22s %-16s %9.2f %8d %12s\n",
           p.id, p.name, p.category, p.price, p.quantity, p.expiry);
}

void addProduct()
{
    struct Product p;
    if (productCount >= MAX_PRODUCTS)
    {
        printf("Inventory is full. Cannot add more products.\n");
        return;
    }
    printf("Enter Product ID: ");
    p.id = getInt();
    if (p.id <= 0)
    {
        printf("Error: Product ID must be positive.\n");
        return;
    }
    if (findProduct(p.id) != -1)
    {
        printf("Error: Product ID %d already exists.\n", p.id);
        return;
    }
    printf("Enter Product Name: ");
    getLine(p.name, sizeof(p.name));

    printf("Enter Category (e.g. Daily Groceries, Cold Drinks): ");
    getLine(p.category, sizeof(p.category));

    printf("Enter Unit Price: ");
    p.price = getFloat();
    while (p.price <= 0)
    {
        printf("Price must be greater than 0. Enter again: ");
        p.price = getFloat();
    }
    printf("Enter Initial Quantity: ");
    p.quantity = getInt();
    while (p.quantity < 0)
    {
        printf("Quantity cannot be negative. Enter again: ");
        p.quantity = getInt();
    }
    printf("Enter Expiry Date (YYYY-MM-DD or None): ");
    getLine(p.expiry, sizeof(p.expiry));
    if (strlen(p.expiry) == 0)
    {
        strcpy(p.expiry, "None");
    }

    p.sold = 0;
    products[productCount] = p;
    productCount++;
    saveAllData();
    printf("Product added and saved.\n");
}

void updateProduct()
{
    int id, pos, choice;
    printf("Enter Product ID to update: ");
    id = getInt();
    pos = findProduct(id);
    if (pos == -1)
    {
        printf("Product not found.\n");
        return;
    }

    printf("1. Update Unit Price\n");
    printf("2. Update Quantity\n");
    printf("3. Update Name and Category\n");
    printf("Choose: ");
    choice = getInt();
    if (choice == 1)
    {
        float newPrice;
        printf("Enter new unit price: ");
        newPrice = getFloat();
        if (newPrice <= 0)
        {
            printf("Invalid price. Update cancelled.\n");
            return;
        }
        products[pos].price = newPrice;
    }
    else if (choice == 2)
    {
        int newQty;
        printf("Enter new stock quantity: ");
        newQty = getInt();
        if (newQty < 0)
        {
            printf("Invalid quantity. Update cancelled.\n");
            return;
        }
        products[pos].quantity = newQty;
    }
    else if (choice == 3)
    {
        printf("Enter new name: ");
        getLine(products[pos].name, sizeof(products[pos].name));
        printf("Enter new category: ");
        getLine(products[pos].category, sizeof(products[pos].category));
    }
    else
    {
        printf("Invalid option.\n");
        return;
    }
    saveAllData();
    printf("Product updated successfully.\n");
}

void removeProduct()
{
    int id, pos, i;
    char confirm;
    printf("Enter Product ID to remove: ");
    id = getInt();
    pos = findProduct(id);
    if (pos == -1)
    {
        printf("Product not found.\n");
        return;
    }
    printf("Delete product '%s' (ID %d)? (y/n): ", products[pos].name, products[pos].id);
    confirm = getChar();
    if (confirm == 'y' || confirm == 'Y')
    {
        for (i = pos; i < productCount - 1; i++)
        {
            products[i] = products[i + 1];
        }
        productCount--;
        saveAllData();
        printf("Product removed.\n");
    }
    else
    {
        printf("Deletion cancelled.\n");
    }
}

void viewAllProducts()
{
    int i;
    if (productCount == 0)
    {
        printf("No products available in stock.\n");
        return;
    }
    showProductHeader();
    for (i = 0; i < productCount; i++)
    {
        showProductRow(products[i]);
    }
}

void searchProduct()
{
    int choice, id, i, found = 0;
    char query[50];
    printf("Search by: 1. Product ID 2. Name 3. Category\n");
    printf("Choose: ");
    choice = getInt();
    if (choice == 1)
    {
        printf("Enter Product ID: ");
        id = getInt();
        showProductHeader();
        for (i = 0; i < productCount; i++)
        {
            if (products[i].id == id)
            {
                showProductRow(products[i]);
                found = 1;
            }
        }
    }
    else if (choice == 2)
    {
        printf("Enter Product Name: ");
        getLine(query, sizeof(query));
        showProductHeader();
        for (i = 0; i < productCount; i++)
        {
            if (strstr(products[i].name, query) != NULL)
            {
                showProductRow(products[i]);
                found = 1;
            }
        }
    }
    else if (choice == 3)
    {
        printf("Enter Category: ");
        getLine(query, sizeof(query));
        showProductHeader();
        for (i = 0; i < productCount; i++)
        {
            if (strstr(products[i].category, query) != NULL)
            {
                showProductRow(products[i]);
                found = 1;
            }
        }
    }
    else
    {
        printf("Invalid search option.\n");
        return;
    }
    if (!found)
    {
        printf("No matching product found.\n");
    }
}

void showAlerts()
{
    int i, found = 0;
    printf("\n--- Low-Stock & Expiry Alerts (Date: %s) ---\n", today);
    for (i = 0; i < productCount; i++)
    {
        if (products[i].quantity < LOW_STOCK)
        {
            printf("[LOW STOCK] %s (ID %d): %d units left\n",
                   products[i].name, products[i].id, products[i].quantity);
            found = 1;
        }
        if (strcmp(products[i].expiry, "None") != 0 &&
            strcmp(products[i].expiry, "0") != 0 &&
            strcmp(products[i].expiry, today) < 0)
        {
            printf("[EXPIRED] %s (ID %d): expired on %s\n",
                   products[i].name, products[i].id, products[i].expiry);
            found = 1;
        }
    }
    if (!found)
    {
        printf("No low-stock or expired product alerts.\n");
    }
}

void addToCart()
{
    int id, qty, pos, inCart, existingQty;
    char more;
    do
    {
        printf("Enter Product ID: ");
        id = getInt();
        pos = findProduct(id);

        if (pos == -1)
        {
            printf("Product not found.\n");
        }
        else
        {
            printf("Enter quantity: ");
            qty = getInt();
            inCart = findInCart(id);
            existingQty = (inCart != -1) ? cart[inCart].quantity : 0;
            if (qty <= 0)
            {
                printf("Quantity must be at least 1.\n");
            }
            else if (qty + existingQty > products[pos].quantity)
            {
                printf("Insufficient stock. Available: %d\n", products[pos].quantity);
            }
            else if (inCart != -1)
            {
                cart[inCart].quantity += qty;
                printf("Updated quantity in cart.\n");
            }
            else if (cartCount >= MAX_CART)
            {
                printf("Cart is full.\n");
            }
            else
            {
                cart[cartCount].productId = products[pos].id;
                strcpy(cart[cartCount].name, products[pos].name);
                cart[cartCount].quantity = qty;
                cart[cartCount].price = products[pos].price;
                cartCount++;
                printf("Added %s to cart.\n", products[pos].name);
            }
        }
        printf("Add another item? (y/n): ");
        more = getChar();
    } while (more == 'y' || more == 'Y');
}

float getSubtotal()
{
    int i;
    float sum = 0.0f;
    for (i = 0; i < cartCount; i++)
    {
        sum += cart[i].quantity * cart[i].price;
    }
    return sum;
}

float getDiscount(float subtotal)
{
    if (subtotal >= 2000.0f)
    {
        return subtotal * 0.10f;
    }
    else if (subtotal >= 1000.0f)
    {
        return subtotal * 0.05f;
    }
    return 0.0f;
}

void showCart()
{
    int i;
    float subtotal, discount;
    if (cartCount == 0)
    {
        printf("Cart is empty.\n");
        return;
    }
    printf("\n%-4s %-6s %-22s %5s %9s %10s\n",
           "No", "ID", "Item", "Qty", "Price", "LineTotal");
    for (i = 0; i < cartCount; i++)
    {
        printf("%-4d %-6d %-22s %5d %9.2f %10.2f\n",
               i + 1,
               cart[i].productId,
               cart[i].name,
               cart[i].quantity,
               cart[i].price,
               cart[i].quantity * cart[i].price);
    }
    subtotal = getSubtotal();
    discount = getDiscount(subtotal);
    printf("-------------------------------------------------------------\n");
    printf("Subtotal : %.2f\n", subtotal);
    printf("Discount : %.2f\n", discount);
    printf("Payable  : %.2f\n", subtotal - discount);
}

void updateCartItem()
{
    int id, inCart, pos, newQty;
    if (cartCount == 0)
    {
        printf("Cart is empty.\n");
        return;
    }
    showCart();
    printf("Enter Product ID to update quantity: ");
    id = getInt();
    inCart = findInCart(id);
    if (inCart == -1)
    {
        printf("Item is not in the cart.\n");
        return;
    }
    printf("Enter new quantity: ");
    newQty = getInt();
    pos = findProduct(id);
    if (newQty <= 0)
    {
        printf("Quantity must be at least 1. Use Remove Item to delete it.\n");
    }
    else if (newQty > products[pos].quantity)
    {
        printf("Insufficient stock. Available: %d\n", products[pos].quantity);
    }
    else
    {
        cart[inCart].quantity = newQty;
        printf("Cart item updated.\n");
        showCart();
    }
}

void removeCartItem()
{
    int id, inCart, i;
    if (cartCount == 0)
    {
        printf("Cart is empty.\n");
        return;
    }
    showCart();
    printf("Enter Product ID to remove from cart: ");
    id = getInt();
    inCart = findInCart(id);
    if (inCart == -1)
    {
        printf("Item is not in the cart.\n");
        return;
    }
    for (i = inCart; i < cartCount - 1; i++)
    {
        cart[i] = cart[i + 1];
    }
    cartCount--;
    printf("Item removed from cart.\n");
    showCart();
}

void printInvoice(struct Sale s)
{
    int i;
    printf("\n================ CUSTOMER INVOICE ================\n");
    printf("Sale ID : %-8d Date: %s\n", s.saleId, s.date);
    printf("%-22s %5s %9s %10s\n", "Item", "Qty", "Price", "Total");
    for (i = 0; i < s.itemCount; i++)
    {
        printf("%-22s %5d %9.2f %10.2f\n",
               s.items[i].name, s.items[i].quantity,
               s.items[i].price, s.items[i].quantity * s.items[i].price);
    }
    printf("--------------------------------------------------\n");
    printf("Subtotal : %.2f\n", s.subtotal);
    printf("Discount : %.2f\n", s.discount);
    printf("Total    : %.2f\n", s.total);
    printf("Paid     : %.2f\n", s.paid);
    printf("Change   : %.2f\n", s.change);
    printf("Thank you for shopping with us!\n");
}

int checkout()
{
    struct Sale s;
    char confirm;
    int i, pos;
    if (cartCount == 0)
    {
        printf("Cart is empty. Add items before checkout.\n");
        return 0;
    }
    if (saleCount >= MAX_SALES)
    {
        printf("Sales storage is full.\n");
        return 0;
    }
    s.subtotal = getSubtotal();
    s.discount = getDiscount(s.subtotal);
    s.total = s.subtotal - s.discount;
    showCart();
    printf("Confirm checkout? (y/n): ");
    confirm = getChar();
    if (confirm != 'y' && confirm != 'Y')
    {
        printf("Checkout cancelled.\n");
        return 0;
    }
    printf("Enter cash paid: ");
    s.paid = getFloat();
    while (s.paid < s.total)
    {
        printf("Paid amount is less than %.2f. Enter again: ", s.total);
        s.paid = getFloat();
    }
    s.change = s.paid - s.total;
    s.saleId = (saleCount == 0) ? 1001 : sales[saleCount - 1].saleId + 1;
    strcpy(s.date, today);
    s.itemCount = cartCount;
    for (i = 0; i < cartCount; i++)
    {
        s.items[i] = cart[i];
        pos = findProduct(cart[i].productId);
        if (pos != -1)
        {
            products[pos].quantity -= cart[i].quantity;
            products[pos].sold += cart[i].quantity;
        }
    }
    sales[saleCount] = s;
    saleCount++;
    saveAllData();
    printInvoice(s);
    cartCount = 0;
    return 1;
}

void saleMenu()
{
    int choice;
    cartCount = 0;
    do
    {
        printf("\n--- New Sale / Shopping Cart ---\n");
        printf("1. Add item to cart\n");
        printf("2. Update item quantity\n");
        printf("3. Remove item from cart\n");
        printf("4. View cart and bill\n");
        printf("5. Checkout and print invoice\n");
        printf("0. Cancel and return\n");
        printf("Choose: ");
        choice = getInt();
        if (choice == 1)
            addToCart();
        else if (choice == 2)
            updateCartItem();
        else if (choice == 3)
            removeCartItem();
        else if (choice == 4)
            showCart();
        else if (choice == 5)
        {
            if (checkout() == 1)
            {
                choice = 0;
            }
        }
        else if (choice != 0)
        {
            printf("Invalid option.\n");
        }
    } while (choice != 0);
    cartCount = 0;
}

void recordPurchase()
{
    int id, qty, pos;
    struct Purchase pu;

    if (purchaseCount >= MAX_PURCHASES)
    {
        printf("Purchase log is full.\n");
        return;
    }
    printf("Enter delivered Product ID: ");
    id = getInt();
    pos = findProduct(id);
    if (pos == -1)
    {
        printf("Product ID not found. Add the product first.\n");
        return;
    }
    printf("Enter delivered quantity: ");
    qty = getInt();
    if (qty <= 0)
    {
        printf("Quantity must be greater than 0.\n");
        return;
    }
    printf("Enter supplier name: ");
    getLine(pu.supplier, sizeof(pu.supplier));

    pu.purchaseId = (purchaseCount == 0) ? 5001 : purchases[purchaseCount - 1].purchaseId + 1;
    pu.productId = id;
    pu.quantity = qty;
    strcpy(pu.date, today);
    purchases[purchaseCount] = pu;
    purchaseCount++;
    products[pos].quantity += qty;
    saveAllData();
    printf("Purchase #%d recorded (Date: %s). %s stock is now %d.\n",
           pu.purchaseId, pu.date, products[pos].name, products[pos].quantity);
}

void stockReport()
{
    int i, totalUnits = 0;
    float totalValue = 0.0f;
    if (productCount == 0)
    {
        printf("No products in inventory.\n");
        return;
    }
    printf("\n--- Stock Summary Report ---\n");
    showProductHeader();
    for (i = 0; i < productCount; i++)
    {
        showProductRow(products[i]);
        totalUnits += products[i].quantity;
        totalValue += products[i].quantity * products[i].price;
    }
    printf("\nTotal Products   : %d\n", productCount);
    printf("Total Units      : %d\n", totalUnits);
    printf("Total Stock Value: %.2f\n", totalValue);
}

void lowStockReport()
{
    int i, reorderQty, found = 0;
    printf("\n--- Low-Stock Reorder List (Below %d Units) ---\n", LOW_STOCK);
    printf("%-6s %-22s %8s %12s\n", "ID", "Name", "Stock", "ReorderQty");
    for (i = 0; i < productCount; i++)
    {
        if (products[i].quantity < LOW_STOCK)
        {
            reorderQty = (LOW_STOCK * 2) - products[i].quantity;
            printf("%-6d %-22s %8d %12d\n",
                   products[i].id, products[i].name, products[i].quantity, reorderQty);
            found = 1;
        }
    }
    if (!found)
    {
        printf("All products are above the low-stock threshold.\n");
    }
}

void dailySalesReport()
{
    int i, count = 0;
    char date[20];
    float dayTotal = 0.0f;
    printf("Enter date (YYYY-MM-DD, press Enter for today %s): ", today);
    getLine(date, sizeof(date));
    if (strlen(date) == 0)
    {
        strcpy(date, today);
    }
    printf("\n--- Daily Sales Report (%s) ---\n", date);
    printf("%-8s %6s %12s\n", "SaleID", "Items", "Total");
    for (i = 0; i < saleCount; i++)
    {
        if (strcmp(sales[i].date, date) == 0)
        {
            printf("%-8d %6d %12.2f\n", sales[i].saleId, sales[i].itemCount, sales[i].total);
            count++;
            dayTotal += sales[i].total;
        }
    }
    if (count == 0)
    {
        printf("No sales recorded on %s.\n", date);
    }
    else
    {
        printf("Total Invoices: %d\n", count);
        printf("Daily Sales   : %.2f\n", dayTotal);
    }
}

void popularProducts()
{
    struct Product sorted[MAX_PRODUCTS];
    struct Product temp;
    int i, j, rank = 1, anySold = 0;
    if (productCount == 0)
    {
        printf("No products available.\n");
        return;
    }
    for (i = 0; i < productCount; i++)
    {
        sorted[i] = products[i];
    }
    for (i = 0; i < productCount - 1; i++)
    {
        for (j = 0; j < productCount - i - 1; j++)
        {
            if (sorted[j].sold < sorted[j + 1].sold)
            {
                temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\n--- Popular Products (By Units Sold) ---\n");
    printf("%-5s %-6s %-22s %10s\n", "Rank", "ID", "Name", "Sold");
    for (i = 0; i < productCount; i++)
    {
        if (sorted[i].sold > 0)
        {
            printf("%-5d %-6d %-22s %10d\n",
                   rank++, sorted[i].id, sorted[i].name, sorted[i].sold);
            anySold = 1;
        }
    }
    if (!anySold)
    {
        printf("No products have been sold yet.\n");
    }
}

void totalRevenue()
{
    int i;
    float revenue = 0.0f;
    for (i = 0; i < saleCount; i++)
    {
        revenue += sales[i].total;
    }
    printf("\n--- Overall Revenue Summary ---\n");
    printf("Total Completed Sales: %d\n", saleCount);
    printf("Total Revenue        : %.2f\n", revenue);
}

void lookupSale()
{
    int id, i, found = 0;
    printf("Enter Sale ID: ");
    id = getInt();
    for (i = 0; i < saleCount; i++)
    {
        if (sales[i].saleId == id)
        {
            printInvoice(sales[i]);
            found = 1;
        }
    }
    if (!found)
    {
        printf("Sale ID %d not found.\n", id);
    }
}

void registerManager()
{
    char user[30], pass[30];
    int i;
    if (managerCount >= MAX_USERS)
    {
        printf("Manager limit reached.\n");
        return;
    }
    printf("\n--- Register New Manager ---\n");
    printf("Enter Manager Username: ");
    getLine(user, sizeof(user));

    if (strcmp(user, "owner") == 0 || strcmp(user, "manager") == 0)
    {
        printf("Username already exists.\n");
        return;
    }
    for (i = 0; i < managerCount; i++)
    {
        if (strcmp(managers[i].username, user) == 0)
        {
            printf("Username already exists.\n");
            return;
        }
    }

    printf("Enter Manager Password: ");
    getLine(pass, sizeof(pass));

    strcpy(managers[managerCount].username, user);
    strcpy(managers[managerCount].password, pass);
    managerCount++;
    saveAllData();
    printf("Manager '%s' registered successfully!\n", user);
}

void registerCustomer()
{
    char user[30], pass[30];
    int i;
    if (customerCount >= MAX_USERS)
    {
        printf("Customer limit reached.\n");
        return;
    }
    printf("\n--- Customer Registration ---\n");
    printf("Enter Username: ");
    getLine(user, sizeof(user));

    for (i = 0; i < customerCount; i++)
    {
        if (strcmp(customers[i].username, user) == 0)
        {
            printf("Username already taken. Try another.\n");
            return;
        }
    }

    printf("Enter Password: ");
    getLine(pass, sizeof(pass));

    strcpy(customers[customerCount].username, user);
    strcpy(customers[customerCount].password, pass);
    customerCount++;
    saveAllData();
    printf("Registration successful! You can now login as Customer.\n");
}

void saveAllData()
{
    FILE *fp;
    int i, j;
    fp = fopen("products.txt", "w");
    if (fp != NULL)
    {
        for (i = 0; i < productCount; i++)
        {
            fprintf(fp, "%d|%s|%s|%.2f|%d|%s|%d\n",
                    products[i].id, products[i].name, products[i].category,
                    products[i].price, products[i].quantity, products[i].expiry,
                    products[i].sold);
        }
        fclose(fp);
    }
    fp = fopen("purchases.txt", "w");
    if (fp != NULL)
    {
        for (i = 0; i < purchaseCount; i++)
        {
            fprintf(fp, "%d|%d|%d|%s|%s\n",
                    purchases[i].purchaseId, purchases[i].productId,
                    purchases[i].quantity, purchases[i].supplier,
                    purchases[i].date);
        }
        fclose(fp);
    }
    fp = fopen("sales.txt", "w");
    if (fp != NULL)
    {
        for (i = 0; i < saleCount; i++)
        {
            fprintf(fp, "%d|%s|%d|%.2f|%.2f|%.2f|%.2f|%.2f\n",
                    sales[i].saleId, sales[i].date, sales[i].itemCount,
                    sales[i].subtotal, sales[i].discount, sales[i].total,
                    sales[i].paid, sales[i].change);
            for (j = 0; j < sales[i].itemCount; j++)
            {
                fprintf(fp, "%d|%s|%d|%.2f\n",
                        sales[i].items[j].productId, sales[i].items[j].name,
                        sales[i].items[j].quantity, sales[i].items[j].price);
            }
        }
        fclose(fp);
    }
    fp = fopen("managers.txt", "w");
    if (fp != NULL)
    {
        for (i = 0; i < managerCount; i++)
        {
            fprintf(fp, "%s|%s\n", managers[i].username, managers[i].password);
        }
        fclose(fp);
    }
    fp = fopen("customers.txt", "w");
    if (fp != NULL)
    {
        for (i = 0; i < customerCount; i++)
        {
            fprintf(fp, "%s|%s\n", customers[i].username, customers[i].password);
        }
        fclose(fp);
    }
}

void loadAllData()
{
    FILE *fp;
    int j;
    fp = fopen("products.txt", "a");
    if (fp != NULL)
        fclose(fp);
    fp = fopen("purchases.txt", "a");
    if (fp != NULL)
        fclose(fp);
    fp = fopen("sales.txt", "a");
    if (fp != NULL)
        fclose(fp);
    fp = fopen("managers.txt", "a");
    if (fp != NULL)
        fclose(fp);
    fp = fopen("customers.txt", "a");
    if (fp != NULL)
        fclose(fp);

    productCount = 0;
    fp = fopen("products.txt", "r");
    if (fp != NULL)
    {
        while (productCount < MAX_PRODUCTS &&
               fscanf(fp, "%d|%49[^|]|%29[^|]|%f|%d|%19[^|]|%d\n",
                      &products[productCount].id,
                      products[productCount].name,
                      products[productCount].category,
                      &products[productCount].price,
                      &products[productCount].quantity,
                      products[productCount].expiry,
                      &products[productCount].sold) == 7)
        {
            productCount++;
        }
        fclose(fp);
    }
    purchaseCount = 0;
    fp = fopen("purchases.txt", "r");
    if (fp != NULL)
    {
        while (purchaseCount < MAX_PURCHASES &&
               fscanf(fp, "%d|%d|%d|%49[^|]|%19[^\n]\n",
                      &purchases[purchaseCount].purchaseId,
                      &purchases[purchaseCount].productId,
                      &purchases[purchaseCount].quantity,
                      purchases[purchaseCount].supplier,
                      purchases[purchaseCount].date) == 5)
        {
            purchaseCount++;
        }
        fclose(fp);
    }
    saleCount = 0;
    fp = fopen("sales.txt", "r");
    if (fp != NULL)
    {
        while (saleCount < MAX_SALES &&
               fscanf(fp, "%d|%19[^|]|%d|%f|%f|%f|%f|%f\n",
                      &sales[saleCount].saleId,
                      sales[saleCount].date,
                      &sales[saleCount].itemCount,
                      &sales[saleCount].subtotal,
                      &sales[saleCount].discount,
                      &sales[saleCount].total,
                      &sales[saleCount].paid,
                      &sales[saleCount].change) == 8)
        {
            for (j = 0; j < sales[saleCount].itemCount && j < MAX_CART; j++)
            {
                fscanf(fp, "%d|%49[^|]|%d|%f\n",
                       &sales[saleCount].items[j].productId,
                       sales[saleCount].items[j].name,
                       &sales[saleCount].items[j].quantity,
                       &sales[saleCount].items[j].price);
            }
            saleCount++;
        }
        fclose(fp);
    }
    managerCount = 0;
    fp = fopen("managers.txt", "r");
    if (fp != NULL)
    {
        while (managerCount < MAX_USERS &&
               fscanf(fp, "%29[^|]|%29[^\n]\n",
                      managers[managerCount].username,
                      managers[managerCount].password) == 2)
        {
            managerCount++;
        }
        fclose(fp);
    }
    customerCount = 0;
    fp = fopen("customers.txt", "r");
    if (fp != NULL)
    {
        while (customerCount < MAX_USERS &&
               fscanf(fp, "%29[^|]|%29[^\n]\n",
                      customers[customerCount].username,
                      customers[customerCount].password) == 2)
        {
            customerCount++;
        }
        fclose(fp);
    }
}

int ownerLogin()
{
    char user[30], pass[30];
    int tries;
    for (tries = 1; tries <= 3; tries++)
    {
        printf("Owner Username: ");
        getLine(user, sizeof(user));
        printf("Owner Password: ");
        getLine(pass, sizeof(pass));
        if (strcmp(user, "owner") == 0 && strcmp(pass, "owner123") == 0)
        {
            return 1;
        }
        printf("Invalid credentials. Attempts remaining: %d\n", 3 - tries);
    }
    return 0;
}

int managerLogin()
{
    char user[30], pass[30];
    int tries, i;
    for (tries = 1; tries <= 3; tries++)
    {
        printf("Manager Username: ");
        getLine(user, sizeof(user));
        printf("Manager Password: ");
        getLine(pass, sizeof(pass));

        if (strcmp(user, "manager") == 0 && strcmp(pass, "manager123") == 0)
        {
            return 1;
        }
        for (i = 0; i < managerCount; i++)
        {
            if (strcmp(managers[i].username, user) == 0 &&
                strcmp(managers[i].password, pass) == 0)
            {
                return 1;
            }
        }
        printf("Invalid credentials. Attempts remaining: %d\n", 3 - tries);
    }
    return 0;
}

int customerLogin()
{
    char user[30], pass[30];
    int tries, i;
    for (tries = 1; tries <= 3; tries++)
    {
        printf("Customer Username: ");
        getLine(user, sizeof(user));
        printf("Customer Password: ");
        getLine(pass, sizeof(pass));

        for (i = 0; i < customerCount; i++)
        {
            if (strcmp(customers[i].username, user) == 0 &&
                strcmp(customers[i].password, pass) == 0)
            {
                return 1;
            }
        }
        printf("Invalid credentials. Attempts remaining: %d\n", 3 - tries);
    }
    return 0;
}

void ownerMenu()
{
    int choice;
    do
    {
        printf("\n===== SHOP OWNER MENU (Date: %s) =====\n", today);
        printf(" 1. Add Product\n");
        printf(" 2. Update Product\n");
        printf(" 3. Remove Product\n");
        printf(" 4. Search Product\n");
        printf(" 5. View All Stock\n");
        printf(" 6. Low-Stock & Expiry Alerts\n");
        printf(" 7. Record Supplier Purchase\n");
        printf(" 8. Stock Report\n");
        printf(" 9. Low-Stock Reorder List\n");
        printf("10. Daily Sales Report\n");
        printf("11. Popular Products\n");
        printf("12. Total Revenue\n");
        printf("13. Lookup Sale / Invoice\n");
        printf("14. Manager Registration\n");
        printf(" 0. Logout\n");
        printf("Choose: ");
        choice = getInt();
        if (choice == 1)
            addProduct();
        else if (choice == 2)
            updateProduct();
        else if (choice == 3)
            removeProduct();
        else if (choice == 4)
            searchProduct();
        else if (choice == 5)
            viewAllProducts();
        else if (choice == 6)
            showAlerts();
        else if (choice == 7)
            recordPurchase();
        else if (choice == 8)
            stockReport();
        else if (choice == 9)
            lowStockReport();
        else if (choice == 10)
            dailySalesReport();
        else if (choice == 11)
            popularProducts();
        else if (choice == 12)
            totalRevenue();
        else if (choice == 13)
            lookupSale();
        else if (choice == 14)
            registerManager();
        else if (choice != 0)
            printf("Invalid choice.\n");
    } while (choice != 0);
}

void managerMenu()
{
    int choice;
    do
    {
        printf("\n===== MANAGER MENU (Date: %s) =====\n", today);
        printf("1. Add Product\n");
        printf("2. Search Product\n");
        printf("3. View All Stock\n");
        printf("4. Low-Stock & Expiry Alerts\n");
        printf("5. New Sale (Cart & Checkout)\n");
        printf("6. Record Supplier Purchase\n");
        printf("7. Stock Report\n");
        printf("8. Low-Stock Reorder List\n");
        printf("9. Lookup Sale / Invoice\n");
        printf("0. Logout\n");
        printf("Choose: ");
        choice = getInt();
        if (choice == 1)
            addProduct();
        else if (choice == 2)
            searchProduct();
        else if (choice == 3)
            viewAllProducts();
        else if (choice == 4)
            showAlerts();
        else if (choice == 5)
            saleMenu();
        else if (choice == 6)
            recordPurchase();
        else if (choice == 7)
            stockReport();
        else if (choice == 8)
            lowStockReport();
        else if (choice == 9)
            lookupSale();
        else if (choice != 0)
            printf("Invalid choice.\n");
    } while (choice != 0);
}

void customerMenu()
{
    int choice;
    do
    {
        printf("\n===== CUSTOMER MENU (Date: %s) =====\n", today);
        printf("1. View All Products\n");
        printf("2. Search Product\n");
        printf("3. Shop & Checkout (Cart)\n");
        printf("4. Lookup My Invoice\n");
        printf("0. Logout\n");
        printf("Choose: ");
        choice = getInt();
        if (choice == 1)
            viewAllProducts();
        else if (choice == 2)
            searchProduct();
        else if (choice == 3)
            saleMenu();
        else if (choice == 4)
            lookupSale();
        else if (choice != 0)
            printf("Invalid choice.\n");
    } while (choice != 0);
}

int main()
{
    int choice;
    setTodayDateAuto();
    loadAllData();

    do
    {
        printf("\n===== SUPER SHOP MANAGEMENT SYSTEM (Date: %s) =====\n", today);
        printf("1. Owner Login\n");
        printf("2. Manager Login\n");
        printf("3. Customer Registration\n");
        printf("4. Customer Login\n");
        printf("0. Save and Exit\n");
        printf("Choose: ");
        choice = getInt();

        if (choice == 1)
        {
            if (ownerLogin())
            {
                ownerMenu();
            }
            else
            {
                printf("Owner login failed.\n");
            }
        }
        else if (choice == 2)
        {
            if (managerLogin())
            {
                managerMenu();
            }
            else
            {
                printf("Manager login failed.\n");
            }
        }
        else if (choice == 3)
        {
            registerCustomer();
        }
        else if (choice == 4)
        {
            if (customerLogin())
            {
                customerMenu();
            }
            else
            {
                printf("Customer login failed.\n");
            }
        }
        else if (choice != 0)
        {
            printf("Invalid option.\n");
        }
    } while (choice != 0);

    saveAllData();
    printf("All data saved. Goodbye!\n");
    return 0;
}

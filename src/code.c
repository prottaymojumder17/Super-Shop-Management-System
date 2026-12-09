#include <stdio.h>
#include <string.h>
#include <time.h>
#include <conio.h>

#define MAX_PRODUCTS 100
#define MAX_CART 20
#define MAX_SALES 200
#define MAX_PURCHASES 200
#define MAX_USERS 50
#define MAX_COUPONS 30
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
    char customerUsername[30];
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

struct Coupon
{
    char code[20];
    float discountPercent;
    float minSpend;
};

struct Product products[MAX_PRODUCTS];
struct Sale sales[MAX_SALES];
struct Purchase purchases[MAX_PURCHASES];
struct CartItem cart[MAX_CART];
struct User managers[MAX_USERS];
struct User customers[MAX_USERS];
struct Coupon coupons[MAX_COUPONS];
struct User passRequests[MAX_USERS]; // Pending manager password requests

char ownerPass[30] = "owner123";
int productCount = 0;
int saleCount = 0;
int purchaseCount = 0;
int cartCount = 0;
int managerCount = 0;
int customerCount = 0;
int couponCount = 0;
int requestCount = 0;
char today[20];
char currentUser[30] = "";
int currentRole = 0; // 1 = Owner, 2 = Manager, 3 = Customer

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

void getPassword(char *pass, int maxLen)
{
    int i = 0;
    char ch;
    while (1)
    {
        ch = _getch();
        if (ch == '\r' || ch == '\n')
        {
            pass[i] = '\0';
            printf("\n");
            break;
        }
        else if (ch == '\b' || ch == 127)
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if (i < maxLen - 1 && ch >= 32 && ch <= 126)
        {
            pass[i++] = ch;
            printf("*");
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

int findCoupon(const char *code)
{
    int i;
    for (i = 0; i < couponCount; i++)
    {
        if (strcmp(coupons[i].code, code) == 0)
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

void addCoupon()
{
    struct Coupon c;
    if (couponCount >= MAX_COUPONS)
    {
        printf("Coupon storage is full.\n");
        return;
    }
    printf("\n--- Add New Coupon ---\n");
    printf("Enter Coupon Code (e.g. EID10, SAVE20): ");
    getLine(c.code, sizeof(c.code));

    if (strlen(c.code) == 0)
    {
        printf("Coupon code cannot be empty.\n");
        return;
    }
    if (findCoupon(c.code) != -1)
    {
        printf("Coupon '%s' already exists.\n", c.code);
        return;
    }
    printf("Enter Discount Percentage (1 to 100): ");
    c.discountPercent = getFloat();
    while (c.discountPercent <= 0 || c.discountPercent > 100)
    {
        printf("Invalid percentage. Enter between 1 and 100: ");
        c.discountPercent = getFloat();
    }
    printf("Enter Minimum Purchase Amount (0 for no minimum): ");
    c.minSpend = getFloat();
    while (c.minSpend < 0)
    {
        printf("Minimum spend cannot be negative. Enter again: ");
        c.minSpend = getFloat();
    }

    coupons[couponCount] = c;
    couponCount++;
    saveAllData();
    printf("Coupon '%s' (%.1f%% off, Min Spend: %.2f) added successfully!\n",
           c.code, c.discountPercent, c.minSpend);
}

void viewAllCoupons()
{
    int i;
    if (couponCount == 0)
    {
        printf("\nNo active coupons available right now.\n");
        return;
    }
    printf("\n--- Available Coupons ---\n");
    printf("%-5s %-18s %12s %15s\n", "No", "Coupon Code", "Discount(%)", "Min Spend");
    printf("-----------------------------------------------------\n");
    for (i = 0; i < couponCount; i++)
    {
        printf("%-5d %-18s %11.1f%% %15.2f\n",
               i + 1, coupons[i].code, coupons[i].discountPercent, coupons[i].minSpend);
    }
}

void removeCoupon()
{
    char code[20], confirm;
    int pos, i;
    if (couponCount == 0)
    {
        printf("\nNo coupons available to remove.\n");
        return;
    }
    viewAllCoupons();
    printf("Enter Coupon Code to remove: ");
    getLine(code, sizeof(code));
    pos = findCoupon(code);
    if (pos == -1)
    {
        printf("Coupon '%s' not found.\n", code);
        return;
    }
    printf("Remove coupon '%s'? (y/n): ", code);
    confirm = getChar();
    if (confirm == 'y' || confirm == 'Y')
    {
        for (i = pos; i < couponCount - 1; i++)
        {
            coupons[i] = coupons[i + 1];
        }
        couponCount--;
        saveAllData();
        printf("Coupon '%s' removed successfully.\n", code);
    }
    else
    {
        printf("Removal cancelled.\n");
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
    printf("Subtotal        : %.2f\n", subtotal);
    printf("Regular Discount: %.2f\n", discount);
    printf("Payable         : %.2f\n", subtotal - discount);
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

void saveInvoiceToFile(struct Sale s)
{
    char filename[50];
    FILE *fp;
    int i;
    sprintf(filename, "invoice_%d.txt", s.saleId);
    fp = fopen(filename, "w");
    if (fp != NULL)
    {
        fprintf(fp, "================ CUSTOMER INVOICE ================\n");
        fprintf(fp, "Sale ID  : %-8d Date: %s\n", s.saleId, s.date);
        fprintf(fp, "Customer : %s\n", s.customerUsername);
        fprintf(fp, "--------------------------------------------------\n");
        fprintf(fp, "%-22s %5s %9s %10s\n", "Item", "Qty", "Price", "Total");
        for (i = 0; i < s.itemCount; i++)
        {
            fprintf(fp, "%-22s %5d %9.2f %10.2f\n",
                    s.items[i].name, s.items[i].quantity,
                    s.items[i].price, s.items[i].quantity * s.items[i].price);
        }
        fprintf(fp, "--------------------------------------------------\n");
        fprintf(fp, "Subtotal : %.2f\n", s.subtotal);
        fprintf(fp, "Discount : %.2f\n", s.discount);
        fprintf(fp, "Total    : %.2f\n", s.total);
        fprintf(fp, "Paid     : %.2f\n", s.paid);
        fprintf(fp, "Change   : %.2f\n", s.change);
        fprintf(fp, "Thank you for shopping with us!\n");
        fclose(fp);
        printf("Receipt saved as '%s'\n", filename);
    }
}

void printInvoice(struct Sale s)
{
    int i;
    printf("\n================ CUSTOMER INVOICE ================\n");
    printf("Sale ID  : %-8d Date: %s\n", s.saleId, s.date);
    printf("Customer : %s\n", s.customerUsername);
    printf("--------------------------------------------------\n");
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
    char confirm, code[20];
    int i, pos, cPos;
    float couponDiscount = 0.0f;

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
    showCart();

    if (couponCount > 0)
    {
        printf("Have a coupon code? Enter code (or press Enter to skip): ");
        getLine(code, sizeof(code));
        if (strlen(code) > 0)
        {
            cPos = findCoupon(code);
            if (cPos == -1)
            {
                printf("Invalid coupon code! Proceeding without coupon.\n");
            }
            else if (s.subtotal < coupons[cPos].minSpend)
            {
                printf("Minimum spend %.2f required for '%s'. Proceeding without coupon.\n",
                       coupons[cPos].minSpend, code);
            }
            else
            {
                couponDiscount = s.subtotal * (coupons[cPos].discountPercent / 100.0f);
                s.discount += couponDiscount;
                if (s.discount > s.subtotal)
                {
                    s.discount = s.subtotal;
                }
                printf("Coupon '%s' applied! Extra %.2f discount added.\n", code, couponDiscount);
            }
        }
    }

    s.total = s.subtotal - s.discount;
    printf("Final Payable Amount: %.2f\n", s.total);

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

    if (currentRole == 3)
    {
        strcpy(s.customerUsername, currentUser);
    }
    else
    {
        printf("Enter Customer Username (or press Enter for Walk-in): ");
        getLine(s.customerUsername, sizeof(s.customerUsername));
        if (strlen(s.customerUsername) == 0)
        {
            strcpy(s.customerUsername, "Walk-in");
        }
    }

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
    saveInvoiceToFile(s);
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
    printf("%-8s %-18s %6s %12s\n", "SaleID", "Customer", "Items", "Total");
    for (i = 0; i < saleCount; i++)
    {
        if (strcmp(sales[i].date, date) == 0)
        {
            printf("%-8d %-18s %6d %12.2f\n",
                   sales[i].saleId, sales[i].customerUsername, sales[i].itemCount, sales[i].total);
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
            if (currentRole == 3 && strcmp(sales[i].customerUsername, currentUser) != 0)
            {
                printf("Access Denied: This invoice belongs to another customer.\n");
                return;
            }
            printInvoice(sales[i]);
            found = 1;
        }
    }
    if (!found)
    {
        printf("Sale ID %d not found.\n", id);
    }
}

void myOrderHistory()
{
    int i, count = 0;
    float totalSpent = 0.0f;
    printf("\n--- Purchase History for %s ---\n", currentUser);
    printf("%-8s %-12s %6s %12s\n", "SaleID", "Date", "Items", "Total");
    for (i = 0; i < saleCount; i++)
    {
        if (strcmp(sales[i].customerUsername, currentUser) == 0)
        {
            printf("%-8d %-12s %6d %12.2f\n",
                   sales[i].saleId, sales[i].date, sales[i].itemCount, sales[i].total);
            count++;
            totalSpent += sales[i].total;
        }
    }
    if (count == 0)
    {
        printf("You have not made any purchases yet.\n");
    }
    else
    {
        printf("------------------------------------------\n");
        printf("Total Orders : %d | Total Spent: %.2f\n", count, totalSpent);
    }
}

void changePassword()
{
    char oldPass[30], newPass[30], confirmPass[30];
    int i;

    printf("\n--- Change Password ---\n");
    printf("Enter Current Password: ");
    getPassword(oldPass, sizeof(oldPass));

    if (currentRole == 1)
    {
        if (strcmp(oldPass, ownerPass) != 0)
        {
            printf("Incorrect current password!\n");
            return;
        }
    }
    else if (currentRole == 2)
    {
        if (strcmp(currentUser, "manager") == 0)
        {
            printf("Default manager password cannot be changed. Please use a registered manager account.\n");
            return;
        }
        int found = 0;
        for (i = 0; i < managerCount; i++)
        {
            if (strcmp(managers[i].username, currentUser) == 0 &&
                strcmp(managers[i].password, oldPass) == 0)
            {
                found = 1;
                break;
            }
        }
        if (!found)
        {
            printf("Incorrect current password!\n");
            return;
        }
    }
    else if (currentRole == 3)
    {
        int found = 0;
        for (i = 0; i < customerCount; i++)
        {
            if (strcmp(customers[i].username, currentUser) == 0 &&
                strcmp(customers[i].password, oldPass) == 0)
            {
                found = 1;
                break;
            }
        }
        if (!found)
        {
            printf("Incorrect current password!\n");
            return;
        }
    }

    printf("Enter New Password: ");
    getPassword(newPass, sizeof(newPass));
    if (strlen(newPass) == 0)
    {
        printf("Password cannot be empty.\n");
        return;
    }

    printf("Confirm New Password: ");
    getPassword(confirmPass, sizeof(confirmPass));
    if (strcmp(newPass, confirmPass) != 0)
    {
        printf("New passwords do not match!\n");
        return;
    }

    if (currentRole == 1)
    {
        strcpy(ownerPass, newPass);
        saveAllData();
        printf("Password changed successfully!\n");
    }
    else if (currentRole == 2)
    {
        // Manager password goes to pending request list for Owner approval
        int reqIdx = -1;
        for (i = 0; i < requestCount; i++)
        {
            if (strcmp(passRequests[i].username, currentUser) == 0)
            {
                reqIdx = i;
                break;
            }
        }
        if (reqIdx != -1)
        {
            strcpy(passRequests[reqIdx].password, newPass);
        }
        else if (requestCount < MAX_USERS)
        {
            strcpy(passRequests[requestCount].username, currentUser);
            strcpy(passRequests[requestCount].password, newPass);
            requestCount++;
        }
        else
        {
            printf("Request queue is full. Try again later.\n");
            return;
        }
        saveAllData();
        printf("Password change request sent to Owner! It will update once Owner approves.\n");
    }
    else if (currentRole == 3)
    {
        for (i = 0; i < customerCount; i++)
        {
            if (strcmp(customers[i].username, currentUser) == 0)
            {
                strcpy(customers[i].password, newPass);
                break;
            }
        }
        saveAllData();
        printf("Password changed successfully!\n");
    }
}

void managePasswordRequests()
{
    int i, j, choice, action;
    if (requestCount == 0)
    {
        printf("\nNo pending manager password change requests.\n");
        return;
    }

    printf("\n--- Pending Manager Password Requests ---\n");
    printf("%-5s %-20s %-20s\n", "No", "Manager Username", "Requested Password");
    printf("------------------------------------------------\n");
    for (i = 0; i < requestCount; i++)
    {
        printf("%-5d %-20s %-20s\n", i + 1, passRequests[i].username, passRequests[i].password);
    }

    printf("\nEnter Request No to review (0 to cancel): ");
    choice = getInt();
    if (choice <= 0 || choice > requestCount)
    {
        return;
    }

    int idx = choice - 1;
    printf("1. Accept / Approve\n");
    printf("2. Reject / Delete Request\n");
    printf("Choose: ");
    action = getInt();

    if (action == 1)
    {
        for (i = 0; i < managerCount; i++)
        {
            if (strcmp(managers[i].username, passRequests[idx].username) == 0)
            {
                strcpy(managers[i].password, passRequests[idx].password);
                break;
            }
        }
        for (j = idx; j < requestCount - 1; j++)
        {
            passRequests[j] = passRequests[j + 1];
        }
        requestCount--;
        saveAllData();
        printf("Request approved! Manager password has been updated.\n");
    }
    else if (action == 2)
    {
        for (j = idx; j < requestCount - 1; j++)
        {
            passRequests[j] = passRequests[j + 1];
        }
        requestCount--;
        saveAllData();
        printf("Password change request rejected and removed.\n");
    }
    else
    {
        printf("Invalid option.\n");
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

    if (strlen(user) == 0 || strcmp(user, "owner") == 0 || strcmp(user, "manager") == 0)
    {
        printf("Invalid or existing username.\n");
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
    getPassword(pass, sizeof(pass));

    strcpy(managers[managerCount].username, user);
    strcpy(managers[managerCount].password, pass);
    managerCount++;
    saveAllData();
    printf("Manager '%s' registered successfully!\n", user);
}

void viewAllManagers()
{
    int i;
    printf("\n--- Registered Managers List ---\n");
    printf("%-5s %-25s\n", "No", "Username");
    printf("--------------------------------\n");
    printf("%-5d %-25s (Default)\n", 1, "manager");
    for (i = 0; i < managerCount; i++)
    {
        printf("%-5d %-25s\n", i + 2, managers[i].username);
    }
}

void removeManager()
{
    char user[30], confirm;
    int i, pos = -1;
    if (managerCount == 0)
    {
        printf("No registered managers available to remove (default manager cannot be removed).\n");
        return;
    }
    viewAllManagers();
    printf("Enter Manager Username to remove: ");
    getLine(user, sizeof(user));

    if (strcmp(user, "manager") == 0)
    {
        printf("Default manager account cannot be removed.\n");
        return;
    }
    for (i = 0; i < managerCount; i++)
    {
        if (strcmp(managers[i].username, user) == 0)
        {
            pos = i;
            break;
        }
    }
    if (pos == -1)
    {
        printf("Manager '%s' not found.\n", user);
        return;
    }
    printf("Remove manager '%s'? (y/n): ", user);
    confirm = getChar();
    if (confirm == 'y' || confirm == 'Y')
    {
        for (i = pos; i < managerCount - 1; i++)
        {
            managers[i] = managers[i + 1];
        }
        managerCount--;
        saveAllData();
        printf("Manager '%s' removed successfully.\n", user);
    }
    else
    {
        printf("Removal cancelled.\n");
    }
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

    if (strlen(user) == 0)
    {
        printf("Username cannot be empty.\n");
        return;
    }
    for (i = 0; i < customerCount; i++)
    {
        if (strcmp(customers[i].username, user) == 0)
        {
            printf("Username already taken. Try another.\n");
            return;
        }
    }

    printf("Enter Password: ");
    getPassword(pass, sizeof(pass));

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

    fp = fopen("owner.txt", "w");
    if (fp != NULL)
    {
        fprintf(fp, "%s\n", ownerPass);
        fclose(fp);
    }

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
            fprintf(fp, "%d|%s|%s|%d|%.2f|%.2f|%.2f|%.2f|%.2f\n",
                    sales[i].saleId, sales[i].date, sales[i].customerUsername,
                    sales[i].itemCount, sales[i].subtotal, sales[i].discount,
                    sales[i].total, sales[i].paid, sales[i].change);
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

    fp = fopen("coupons.txt", "w");
    if (fp != NULL)
    {
        for (i = 0; i < couponCount; i++)
        {
            fprintf(fp, "%s|%.2f|%.2f\n",
                    coupons[i].code, coupons[i].discountPercent, coupons[i].minSpend);
        }
        fclose(fp);
    }

    fp = fopen("pass_requests.txt", "w");
    if (fp != NULL)
    {
        for (i = 0; i < requestCount; i++)
        {
            fprintf(fp, "%s|%s\n", passRequests[i].username, passRequests[i].password);
        }
        fclose(fp);
    }
}

void loadAllData()
{
    FILE *fp;
    int j;

    const char *files[] = {"owner.txt", "products.txt", "purchases.txt", "sales.txt", "managers.txt", "customers.txt", "coupons.txt", "pass_requests.txt"};
    for (j = 0; j < 8; j++)
    {
        fp = fopen(files[j], "a");
        if (fp != NULL)
            fclose(fp);
    }

    fp = fopen("owner.txt", "r");
    if (fp != NULL)
    {
        if (fscanf(fp, "%29[^\n]\n", ownerPass) != 1 || strlen(ownerPass) == 0)
        {
            strcpy(ownerPass, "owner123");
        }
        fclose(fp);
    }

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
               fscanf(fp, "%d|%19[^|]|%29[^|]|%d|%f|%f|%f|%f|%f\n",
                      &sales[saleCount].saleId,
                      sales[saleCount].date,
                      sales[saleCount].customerUsername,
                      &sales[saleCount].itemCount,
                      &sales[saleCount].subtotal,
                      &sales[saleCount].discount,
                      &sales[saleCount].total,
                      &sales[saleCount].paid,
                      &sales[saleCount].change) == 9)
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

    couponCount = 0;
    fp = fopen("coupons.txt", "r");
    if (fp != NULL)
    {
        while (couponCount < MAX_COUPONS &&
               fscanf(fp, "%19[^|]|%f|%f\n",
                      coupons[couponCount].code,
                      &coupons[couponCount].discountPercent,
                      &coupons[couponCount].minSpend) == 3)
        {
            couponCount++;
        }
        fclose(fp);
    }

    requestCount = 0;
    fp = fopen("pass_requests.txt", "r");
    if (fp != NULL)
    {
        while (requestCount < MAX_USERS &&
               fscanf(fp, "%29[^|]|%29[^\n]\n",
                      passRequests[requestCount].username,
                      passRequests[requestCount].password) == 2)
        {
            requestCount++;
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
        getPassword(pass, sizeof(pass));
        if (strcmp(user, "owner") == 0 && strcmp(pass, ownerPass) == 0)
        {
            strcpy(currentUser, user);
            currentRole = 1;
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
        getPassword(pass, sizeof(pass));

        if (strcmp(user, "manager") == 0 && strcmp(pass, "manager123") == 0)
        {
            strcpy(currentUser, user);
            currentRole = 2;
            return 1;
        }
        for (i = 0; i < managerCount; i++)
        {
            if (strcmp(managers[i].username, user) == 0 &&
                strcmp(managers[i].password, pass) == 0)
            {
                strcpy(currentUser, user);
                currentRole = 2;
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
        getPassword(pass, sizeof(pass));

        for (i = 0; i < customerCount; i++)
        {
            if (strcmp(customers[i].username, user) == 0 &&
                strcmp(customers[i].password, pass) == 0)
            {
                strcpy(currentUser, user);
                currentRole = 3;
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
        printf("15. View All Managers\n");
        printf("16. Remove Manager\n");
        printf("17. View All Coupons\n");
        printf("18. Change Password\n");
        printf("19. Password Change Requests (%d pending)\n", requestCount);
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
        else if (choice == 15)
            viewAllManagers();
        else if (choice == 16)
            removeManager();
        else if (choice == 17)
            viewAllCoupons();
        else if (choice == 18)
            changePassword();
        else if (choice == 19)
            managePasswordRequests();
        else if (choice != 0)
            printf("Invalid choice.\n");
    } while (choice != 0);
    currentRole = 0;
    strcpy(currentUser, "");
}

void managerMenu()
{
    int choice;
    do
    {
        printf("\n===== MANAGER MENU (%s | Date: %s) =====\n", currentUser, today);
        printf(" 1. Add Product\n");
        printf(" 2. Search Product\n");
        printf(" 3. View All Stock\n");
        printf(" 4. Low-Stock & Expiry Alerts\n");
        printf(" 5. New Sale (Cart & Checkout)\n");
        printf(" 6. Record Supplier Purchase\n");
        printf(" 7. Stock Report\n");
        printf(" 8. Low-Stock Reorder List\n");
        printf(" 9. Lookup Sale / Invoice\n");
        printf("10. Set / Add Coupon\n");
        printf("11. View All Coupons\n");
        printf("12. Remove Coupon\n");
        printf("13. Change Password\n");
        printf(" 0. Logout\n");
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
        else if (choice == 10)
            addCoupon();
        else if (choice == 11)
            viewAllCoupons();
        else if (choice == 12)
            removeCoupon();
        else if (choice == 13)
            changePassword();
        else if (choice != 0)
            printf("Invalid choice.\n");
    } while (choice != 0);
    currentRole = 0;
    strcpy(currentUser, "");
}

void customerMenu()
{
    int choice;
    do
    {
        printf("\n===== CUSTOMER MENU (%s | Date: %s) =====\n", currentUser, today);
        printf("1. View All Products\n");
        printf("2. Search Product\n");
        printf("3. View Available Coupons\n");
        printf("4. Shop & Checkout (Cart)\n");
        printf("5. My Purchase History\n");
        printf("6. Lookup My Invoice by Sale ID\n");
        printf("7. Change Password\n");
        printf("0. Logout\n");
        printf("Choose: ");
        choice = getInt();
        if (choice == 1)
            viewAllProducts();
        else if (choice == 2)
            searchProduct();
        else if (choice == 3)
            viewAllCoupons();
        else if (choice == 4)
            saleMenu();
        else if (choice == 5)
            myOrderHistory();
        else if (choice == 6)
            lookupSale();
        else if (choice == 7)
            changePassword();
        else if (choice != 0)
            printf("Invalid choice.\n");
    } while (choice != 0);
    currentRole = 0;
    strcpy(currentUser, "");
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

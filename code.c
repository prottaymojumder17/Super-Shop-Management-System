#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CART 20
#define MAX_SALES 200
#define MAX_PURCHASES 200
#define LOW_STOCK 10

struct Product
{
int id;
char name[30];
char category[20];
float price;
int quantity;
int expiry;
int sold;
};
struct CartItem
{
int productId;
char name[30];
int quantity;
float price;
};
struct Sale
{
int saleId;
int date;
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

char supplier[30];
int date;
};

struct Product products[MAX_PRODUCTS];
struct Sale sales[MAX_SALES];
struct Purchase purchases[MAX_PURCHASES];
struct CartItem cart[MAX_CART];
int productCount = 0;
int saleCount = 0;
int purchaseCount = 0;
int cartCount = 0;
int today = 0;
int getInt()
{
int n;
while (scanf("%d", &n) != 1)
{
while (getchar() != '\n')
;
printf("Please enter a valid number: ");
}
return n;
}
float getFloat()
{
float n;
while (scanf("%f", &n) != 1)
{
while (getchar() != '\n')
;
printf("Please enter a valid number: ");
}
return n;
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
printf("\n%-6s %-20s %-15s %9s %8s %10s\n",
"ID", "Name", "Category", "Price", "Stock", "Expiry");
}
void showProductRow(struct Product p)
{
printf("%-6d %-20s %-15s %9.2f %8d %10d\n",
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
printf("Enter Product Name (no spaces): ");
scanf("%29s", p.name);
printf("Enter Category (no spaces, e.g. Groceries, Beverages): ");
scanf("%19s", p.category);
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
printf("Enter Expiry Date (YYYYMMDD, 0 if none): ");
p.expiry = getInt();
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
printf("Enter new name (no spaces): ");
scanf("%29s", products[pos].name);
printf("Enter new category (no spaces): ");
scanf("%19s", products[pos].category);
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
scanf(" %c", &confirm);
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
char query[30];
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
scanf("%29s", query);
showProductHeader();
for (i = 0; i < productCount; i++)
{
if (strcmp(products[i].name, query) == 0)
{
showProductRow(products[i]);
found = 1;
}
}
}
else if (choice == 3)
{
printf("Enter Category: ");
scanf("%29s", query);
showProductHeader();
for (i = 0; i < productCount; i++)
{
if (strcmp(products[i].category, query) == 0)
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
printf("\n--- Low-Stock & Expiry Alerts ---\n");
for (i = 0; i < productCount; i++)
{
if (products[i].quantity < LOW_STOCK)
{
printf("[LOW STOCK] %s (ID %d): %d units left\n",
products[i].name, products[i].id, products[i].quantity);
found = 1;
}
if (products[i].expiry != 0 && products[i].expiry < today)
{
printf("[EXPIRED] %s (ID %d): expired on %d\n",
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
scanf(" %c", &more);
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
printf("\n%-4s %-6s %-20s %5s %9s %10s\n",
"No", "ID", "Item", "Qty", "Price", "LineTotal");
for (i = 0; i < cartCount; i++)
{
printf("%-4d %-6d %-20s %5d %9.2f %10.2f\n",
i + 1,
cart[i].productId,
cart[i].name,
cart[i].quantity,
cart[i].price,
cart[i].quantity * cart[i].price);
}
subtotal = getSubtotal();
discount = getDiscount(subtotal);
printf("-----------------------------------------------------------\n");
printf("Subtotal : %.2f\n", subtotal);
printf("Discount : %.2f\n", discount);
printf("Payable : %.2f\n", subtotal - discount);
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
printf("Sale ID : %-8d Date: %d\n", s.saleId, s.date);
printf("%-20s %5s %9s %10s\n", "Item", "Qty", "Price", "Total");
for (i = 0; i < s.itemCount; i++)
{
printf("%-20s %5d %9.2f %10.2f\n",
s.items[i].name,
s.items[i].quantity,
s.items[i].price,
s.items[i].quantity * s.items[i].price);
}
printf("--------------------------------------------------\n");
printf("Subtotal : %.2f\n", s.subtotal);
printf("Discount : %.2f\n", s.discount);
printf("Total : %.2f\n", s.total);
printf("Paid : %.2f\n", s.paid);
printf("Change : %.2f\n", s.change);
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
scanf(" %c", &confirm);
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
s.date = today;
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
printf("\n--- New Sale ---\n");
printf("1. Add item to cart\n");
printf("2. Update item quantity\n");
printf("3. Remove item from cart\n");
printf("4. View cart and bill\n");
printf("5. Checkout and print invoice\n");
printf("0. Cancel sale and return\n");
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
printf("Enter supplier name (no spaces): ");
scanf("%29s", pu.supplier);
pu.purchaseId = (purchaseCount == 0) ? 5001 : purchases[purchaseCount - 1].purchaseId +
1;
pu.productId = id;
pu.quantity = qty;
pu.date = today;
purchases[purchaseCount] = pu;
purchaseCount++;
products[pos].quantity += qty;
saveAllData();
printf("Purchase #%d recorded. %s stock is now %d.\n",
pu.purchaseId, products[pos].name, products[pos].quantity);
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
printf("\nTotal Products : %d\n", productCount);
printf("Total Units : %d\n", totalUnits);
printf("Total Stock Value: %.2f\n", totalValue);
}
void lowStockReport()
{
int i, reorderQty, found = 0;
printf("\n--- Low-Stock Reorder List (Below %d Units) ---\n", LOW_STOCK);
printf("%-6s %-20s %8s %12s\n", "ID", "Name", "Stock", "ReorderQty");
for (i = 0; i < productCount; i++)
{
if (products[i].quantity < LOW_STOCK)
{
reorderQty = (LOW_STOCK * 2) - products[i].quantity;
printf("%-6d %-20s %8d %12d\n",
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
int i, date, count = 0;
float dayTotal = 0.0f;
printf("Enter date (YYYYMMDD): ");
date = getInt();
printf("\n--- Daily Sales Report (%d) ---\n", date);
printf("%-8s %6s %12s\n", "SaleID", "Items", "Total");
for (i = 0; i < saleCount; i++)

{
if (sales[i].date == date)
{
printf("%-8d %6d %12.2f\n", sales[i].saleId, sales[i].itemCount, sales[i].total);
count++;
dayTotal += sales[i].total;
}
}
if (count == 0)
{
printf("No sales recorded on %d.\n", date);
}
else
{
printf("Total Invoices: %d\n", count);
printf("Daily Sales : %.2f\n", dayTotal);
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
printf("%-5s %-6s %-20s %10s\n", "Rank", "ID", "Name", "Sold");
for (i = 0; i < productCount; i++)
{
if (sorted[i].sold > 0)
{
printf("%-5d %-6d %-20s %10d\n",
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
printf("Total Revenue : %.2f\n", revenue);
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

void saveAllData()
{
FILE *fp;
int i, j;
fp = fopen("products.txt", "w");
if (fp != NULL)
{
for (i = 0; i < productCount; i++)
{
fprintf(fp, "%d %s %s %.2f %d %d %d\n",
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
fprintf(fp, "%d %d %d %s %d\n",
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
fprintf(fp, "%d %d %d %.2f %.2f %.2f %.2f %.2f\n",
sales[i].saleId, sales[i].date, sales[i].itemCount,
sales[i].subtotal, sales[i].discount, sales[i].total,
sales[i].paid, sales[i].change);
for (j = 0; j < sales[i].itemCount; j++)
{
fprintf(fp, "%d %s %d %.2f\n",
sales[i].items[j].productId, sales[i].items[j].name,
sales[i].items[j].quantity, sales[i].items[j].price);

}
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
productCount = 0;
fp = fopen("products.txt", "r");
if (fp != NULL)
{
while (productCount < MAX_PRODUCTS &&
fscanf(fp, "%d %29s %19s %f %d %d %d",
&products[productCount].id,
products[productCount].name,
products[productCount].category,
&products[productCount].price,
&products[productCount].quantity,
&products[productCount].expiry,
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
fscanf(fp, "%d %d %d %29s %d",
&purchases[purchaseCount].purchaseId,
&purchases[purchaseCount].productId,
&purchases[purchaseCount].quantity,

purchases[purchaseCount].supplier,
&purchases[purchaseCount].date) == 5)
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
fscanf(fp, "%d %d %d %f %f %f %f %f",
&sales[saleCount].saleId,
&sales[saleCount].date,
&sales[saleCount].itemCount,
&sales[saleCount].subtotal,
&sales[saleCount].discount,
&sales[saleCount].total,
&sales[saleCount].paid,
&sales[saleCount].change) == 8)
{
for (j = 0; j < sales[saleCount].itemCount && j < MAX_CART; j++)
{
fscanf(fp, "%d %29s %d %f",
&sales[saleCount].items[j].productId,
sales[saleCount].items[j].name,
&sales[saleCount].items[j].quantity,
&sales[saleCount].items[j].price);
}
saleCount++;
}
fclose(fp);
}
}
int login()
{
char user[20], pass[20];
int tries;
for (tries = 1; tries <= 3; tries++)
{
printf("Username: ");
scanf("%19s", user);
printf("Password: ");
scanf("%19s", pass);
if (strcmp(user, "owner") == 0 && strcmp(pass, "owner123") == 0)

{
return 1;
}
else if (strcmp(user, "manager") == 0 && strcmp(pass, "manager123") == 0)
{
return 2;
}
else
{
printf("Invalid credentials. Attempts remaining: %d\n", 3 - tries);
}
}
return 0;
}
void ownerMenu()
{
int choice;
do
{
printf("\n===== SHOP OWNER MENU =====\n");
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
printf(" 0. Save and Exit\n");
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
else if (choice != 0)
printf("Invalid choice.\n");
} while (choice != 0);
}
void managerMenu()
{
int choice;
do
{
printf("\n===== MANAGER MENU =====\n");
printf("1. Add Product\n");
printf("2. Search Product\n");
printf("3. View All Stock\n");
printf("4. Low-Stock & Expiry Alerts\n");
printf("5. New Sale (Cart & Checkout)\n");
printf("6. Record Supplier Purchase\n");
printf("7. Stock Report\n");
printf("8. Low-Stock Reorder List\n");
printf("9. Lookup Sale / Invoice\n");
printf("0. Save and Exit\n");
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
int main()
{
int role;
loadAllData();
printf("===== SUPER SHOP MANAGEMENT SYSTEM =====\n");
role = login();
if (role == 0)
{
printf("Too many failed login attempts. Exiting.\n");
return 0;
}
printf("Enter today's date (YYYYMMDD): ");
today = getInt();
while (today < 20000101 || today > 21001231)
{
printf("Invalid date. Enter again (YYYYMMDD): ");
today = getInt();
}
if (role == 1)
{
ownerMenu();
}
else
{
managerMenu();
}
saveAllData();
printf("All data saved. Goodbye!\n");
return 0;
}

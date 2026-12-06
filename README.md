# 🛒 Super Shop Management System

A complete console-based Super Shop Management System developed in C Programming for the Software Development Capstone Project.

The system helps manage products, inventory, sales transactions, customer billing, supplier purchases, stock monitoring, and revenue reporting in a retail supermarket environment. It provides role-based access control, automated billing, inventory tracking, sales history management, low-stock alerts, and permanent data storage using file handling.

---

## 📌 Project Overview

Managing products, sales records, inventory, and customer billing manually can be time-consuming and error-prone.

This project was developed to automate the daily operations of a super shop by providing:

- Product Management
- Inventory Control
- Customer Billing
- Purchase Management
- Sales Tracking
- Revenue Reporting
- Role-Based Access Control
- Persistent Data Storage

The system is implemented entirely using the C Programming Language and demonstrates fundamental software engineering concepts such as structures, arrays, functions, searching, sorting, validation, and file handling.

---

## 🚀 Key Features

### 🔐 Authentication & Authorization

- Owner Login
- Manager Login
- Role-Based Menu Access
- Login Attempt Validation

---

### 📦 Product Management

- Add New Product
- Update Product Price
- Update Product Quantity
- Update Product Information
- Delete Product
- Search Product by:
  - Product ID
  - Product Name
  - Category
- View Complete Product List

---

### 📊 Inventory Management

- Track Product Stock
- Low Stock Alert
- Expiry Product Alert
- Inventory Summary Report
- Reorder Recommendation Report

---

### 🛍️ Customer Sales & Billing

- Shopping Cart System
- Add Items to Cart
- Update Cart Quantity
- Remove Cart Items
- Automatic Stock Validation

---

### 💰 Billing System

- Automatic Subtotal Calculation
- Discount Calculation
- Final Bill Generation
- Change Calculation
- Invoice Printing

Discount Rules:

| Purchase Amount | Discount |
|---------------|----------|
| 1000+ | 5% |
| 2000+ | 10% |

---

### 🚚 Supplier Purchase Management

- Record Supplier Deliveries
- Purchase ID Generation
- Automatic Inventory Restocking

---

### 📈 Reporting & Analytics

- Stock Report
- Low Stock Report
- Daily Sales Report
- Popular Products Report
- Revenue Report
- Sales History Lookup

---

### 💾 Data Persistence

All information is permanently stored using text files.

Data files:

- products.txt
- purchases.txt
- sales.txt

The system automatically:

- Loads previous data on startup
- Saves changes after updates
- Preserves records after closing the application

---

## 🛠 Technologies Used

- C Programming Language
- File Handling
- Structures
- Arrays
- Functions
- String Manipulation
- Searching Algorithms
- Sorting Algorithms
- Console-Based User Interface

---

## 📂 Project Structure

```text
super-shop-management-system/
│
├── src/
│   └── code.c
│
├── data/
│   ├── products.txt
│   ├── purchases.txt
│   └── sales.txt
│
├── docs/
│   ├── Project_Report.pdf
│   └── Presentation.pptx
│
├── screenshots/
│
├── README.md
└── .gitignore
```

---

## 🏗 System Modules

### Module 1: User Authentication

Responsible for:

- Owner Login
- Manager Login
- Role Verification

---

### Module 2: Product Management

Responsible for:

- Product Creation
- Product Update
- Product Removal
- Product Search

---

### Module 3: Sales & Billing

Responsible for:

- Cart Operations
- Customer Billing
- Invoice Generation
- Stock Deduction

---

### Module 4: Purchase Management

Responsible for:

- Supplier Stock Delivery
- Inventory Restocking

---

### Module 5: Reporting

Responsible for:

- Stock Reporting
- Revenue Reporting
- Sales Analysis

---

### Module 6: File Management

Responsible for:

- Saving Records
- Loading Records
- Data Recovery

---

## 🔑 Default Credentials

### Owner Account

```text
Username: owner
Password: owner123
```

### Manager Account

```text
Username: manager
Password: manager123
```

---

## ▶️ How to Run

### Compile

```bash
gcc code.c -o shop
```

### Execute

```bash
./shop
```

For Windows:

```bash
gcc code.c -o shop.exe
shop.exe
```

---

## 📋 Functional Requirements Implemented

### Product & Inventory

✅ Add Product

✅ Update Product

✅ Remove Product

✅ Search Product

✅ View Inventory

✅ Low Stock Alert

✅ Expiry Alert

---

### Sales & Billing

✅ Cart Management

✅ Stock Validation

✅ Discount Calculation

✅ Invoice Generation

✅ Checkout System

✅ Sales History Lookup

---

### Purchase Management

✅ Supplier Purchase Recording

✅ Inventory Restocking

---

### Reporting

✅ Daily Sales Report

✅ Popular Product Report

✅ Revenue Report

✅ Stock Summary Report

✅ Reorder List

---

### Security

✅ Role-Based Access

✅ Login Validation

---

### File Handling

✅ Persistent Data Storage

✅ Automatic Data Loading

✅ File Recovery

---

## 🎓 Academic Information

**Course:** Software Development Capstone Project

**Course Code:** SE 133

**Semester:** Fall 2026

**Batch:** 46

**Section:** L1

---

## 👨‍💻 Team Members

### Group 07

- Prottay Mojumder
- Taufique Mahmood Prottoy
- Ashmit Sadman Bari

---

## 📸 Project Demonstration

Repository screenshots can be added inside the `screenshots` directory and displayed below:

```md
![Login](screenshots/login.png)
![Add Product](screenshots/add-product.png)
![Invoice](screenshots/invoice.png)
```

---

## 🔮 Future Improvements

- Graphical User Interface (GUI)
- Database Integration (MySQL/MongoDB)
- Barcode Scanner Support
- Advanced Authentication System
- Sales Dashboard
- Product Image Support
- Multi-Branch Management
- Cloud Storage Integration

---

## 📄 License

This project was developed for academic and educational purposes.

---

## ⭐ Acknowledgement

Special thanks to our course instructor and department for providing the opportunity to develop this project and apply software development concepts in a real-world business scenario.

---

### Developed with ❤️ using C Programming

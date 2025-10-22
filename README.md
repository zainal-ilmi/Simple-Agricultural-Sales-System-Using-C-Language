🌾 Simple Agricultural Sales System Using C Language

A console-based inventory and sales management system for agricultural products built in C.
This program allows users to manage stock, add and delete items, sort products, and track total inventory, all stored persistently in a CSV file.

It’s a practical implementation of file handling, arrays, recursion, and structured programming in C — designed for simplicity, clarity, and educational purposes.

🧠 Overview

This project simulates a small agricultural shop system that keeps track of products (e.g., fertilizers, seeds, tools) along with their ID, name, price, and stock quantity.
Data is stored in a local file inventaris.csv for persistence between program runs.
All functionalities — from adding to sorting and deleting items — are handled through a simple menu-driven interface in the terminal.

⚙️ Core Features

🟩 1. Add Item (Tambah Barang)
- Automatically assigns a unique ID to each product.
- Prompts user input for item name, price, and stock.
- Saves all data automatically to inventaris.csv.

🟥 2. Delete Item (Hapus Barang)
- Removes an item based on its ID.
- Shifts remaining items in memory to maintain list order.
- Updates the file to keep data consistent.

🟨 3. Sort Items (Urutkan Barang)
- Allows sorting based on:
- Price (Harga)
- Stock (Stok)
- ID (ID Barang)
- Implements bubble sort algorithm for simplicity and transparency.

🧮 4. Count Total Stock (Hitung Total Stok)
- Uses recursion to calculate total stock from all listed items.
- Displays the result neatly on screen.

🧾 5. Display & Search Items (Tampilkan Barang)
- View all registered products in a formatted table.
- Search products by ID or name substring.
- Presents data clearly using formatted output.

💾 6. Persistent Storage
- Reads and writes all product data to inventaris.csv.
- Automatically loads data at program start.
- Updates the file after every change (add, delete, sort).

💡 Key Concepts Demonstrated
- Structured programming in C
- File handling (fopen, fprintf, fscanf)
- Array-based data management
- Recursive function usage
- Menu-driven console interface
- Data persistence through CSV files
- Basic algorithmic logic (sorting, searching, counting)

🔮 Future Improvements
- Add purchase and sales transaction module
- Implement user login system (admin/staff roles)
- Introduce inventory restock alerts
- Migrate data handling to binary files for efficiency
- Add price-based sales calculation (total revenue)

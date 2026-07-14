# Canteen Pre-Order System 🍔🍟

A high-performance, console-based pre-ordering application developed in native **C++**. This project solves the real-world challenge of long queue congestion in college/office canteens during rush hours. By implementing strict **Object-Oriented Programming (OOP)** architectures and robust file handling, it enables students to pre-book meals using a digital wallet while helping canteen managers streamline their operations.

---

## 🎯 The Real-World Problem & Solution
* **The Problem:** Peak hours create chaotic bottlenecks at canteen counters. Manual token tracking causes billing discrepancies, kitchen confusion, and massive student time-wastage.
* **The Solution:** This system acts as a digital bridge. Students select food items, place pre-orders using an in-app wallet, and receive unique auto-generated tokens. Canteen managers receive structured prep-lists, minimizing food waste and zeroing counter waiting times.

---

## ✨ System Features
* **Dual-Panel Operations:**
  * **Student Panel:** Register/Login, browse catalog (Veg, Non-Veg, Beverages), place time-slotted pre-orders, and check active token status.
  * **Canteen Manager (Admin) Panel:** Real-time dashboard to accept/process orders, update dynamic live stock/menus, and track daily financial billing.
* **Integrated Digital Wallet:** Built-in student digital wallet system that securely manages balances, auto-deducts amount upon order placement, and tracks user funds.
* **Smart Token & Waitlist Engine:** Advanced queue management that assigns unique processing tokens and handles high-traffic slot distribution effectively.
* **Bulletproof Error Handling:** Custom exception architectures built from scratch (e.g., `Exceptions.h`) to handle runtime anomalies, invalid inputs, and boundary errors cleanly without application crashes.
* **Persistent File I/O Storage:** Custom text-based database layer inside the `data/` directory that securely auto-saves and reloads live menus, user data, and order history across runs.

---

## 💻 Engineering with Core OOP Principles (C++)
This application is designed from the ground up utilizing strict Object-Oriented paradigms to ensure modularity and clean code standard:

| OOP Pillar | Technical Application in This Project |
| :--- | :--- |
| **Abstraction** | `FoodItem` acts as the pure abstract base class, exposing essential interfaces while hiding category-specific implementation details. |
| **Inheritance** | Highly structural hierarchy where `VegItem`, `NonVegItem`, and `Beverage` derive directly from `FoodItem` to eliminate redundant properties. |
| **Polymorphic Design** | Runtime dynamic polymorphism used across item types to calculate final prices and format printing structures cleanly using specialized pointers. |
| **Strict Encapsulation** | Sensitive states like student profiles, passwords, wallet balances, tokens, and active files are strongly guarded within private parameters, exposed securely only via calculated getters, setters, and operational managers (e.g., `CanteenManager`). |

---

## 📁 Repository Structure
```text
Canteen-Pre-order-System/
├── .vscode/                 # Pre-configured build environments
├── data/                    # Persistent Text-Based Database Storage
│   ├── menu.txt             # Live food catalogs
│   ├── orders.txt           # Consolidated order streams
│   └── students.txt         # Secure student profiles
├── include/                 # Decoupled C++ Header Components (.h)
│   ├── CanteenManager.h     # Core execution controller
│   ├── FoodItem.h           # Abstract base class
│   ├── Student.h            # Student profiles & Wallet balance management
│   ├── Order.h              # Order transactional blueprints
│   └── Exceptions.h         # Custom internal error definitions
├── src/                     # Implementation Modules (.cpp)
│   ├── main.cpp             # Central Application Bootstrapper
│   ├── CanteenManager.cpp   # Structural backend logic
│   └── Student.cpp          # Student & Wallet functional implementations
└── build.bat                # Direct automated Windows compilation script

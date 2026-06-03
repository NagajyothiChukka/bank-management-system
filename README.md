# Bank Management System

A lightweight, high-performance console application engineered in C++ using clean Object-Oriented Programming (OOP) paradigms. The system is designed using a decoupled multi-tier architecture that completely separates user interactions from underlying business logic and data persistence.

---

## 🛠️ Key Architectural Features

### 1. Multi-Tier Architecture (Separation of Concerns)
The codebase is structured into distinct architectural layers to maximize maintainability and scalability:
* **User Interface (UI) Layer (`main.cpp`):** A command-line interface (CLI) that handles standard text input/output streams (`std::cin`/`std::cout`) and drives the application workflow.
* **Business Logic Layer (`Bank` and `Account` classes):** Encapsulates the core banking operations, state management, validations, and financial transactional logic.
* **Persistence Layer:** A dedicated file-handling subsystem decoupled from application logic to manage data lifecycle operations independently.

### 2. In-Memory Data Management
Active system records are managed using **in-memory C++ Standard Template Library (STL) containers**. 
* The system utilizes a `std::vector<Account>` within volatile runtime memory (RAM) to minimize processing overhead.
* This ensures $O(1)$ to $O(N)$ high-speed data access, update, and search operations while the application lifecycle is active.

### 3. Custom Persistence Layer & Serialization
To mitigate the volatile nature of temporary RAM without introducing heavy third-party database engines, the system implements a lightweight, file-based data storage engine:
* **Data Serialization:** Built a custom serialization protocol using `std::ofstream` to flatten complex C++ runtime object states—including dynamic user transaction vectors—into a structured, comma-delimited text stream.
* **Data Deserialization:** Engineered robust parsing routines via `std::ifstream` and `std::getline` to ingest raw flat-file streams from `bank_data.txt` and accurately reconstruct class instances upon system startup.

---

## 📂 Project Directory Structure

```text
├── include/
│   ├── Account.h       # Blueprint and declarations for individual Account entities
│   └── Bank.h          # Blueprint for the overarching system coordinator (Composition)
├── src/
│   ├── Account.cpp     # Member function definitions and serialization logic
│   ├── Bank.cpp        # Business logic tracking, authentication, and collection routines
│   └── main.cpp        # Application entry point and Console CLI menu system
├── data/
│   └── bank_data.txt   # Comma-delimited flat file storage (Persistence layer destination)
└── README.md           # Project documentation
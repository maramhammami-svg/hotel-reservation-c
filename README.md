# 🏨 Hotel Reservation Management System — Mini-Project C

A console-based hotel management system developed in C as part of the Programming in C module at ENIT (2025–2026).

---

## 📋 Description

This project implements a full hotel reservation system using **linked lists**, **file persistence**, and **modular C programming**. It allows hotel staff to manage rooms, clients, and reservations through an interactive console menu.

---

## 📁 Project Structure

```
hotel-reservation-c/
│
├── main.c                      # Entry point & main menu
│
├── chambredynamique.c/h        # Room management (linked list)
├── clientdynamique.c/h         # Client management (linked list)
├── reservationdynamique.c/h    # Reservation management
├── disponibilitedynamique.c/h  # Availability checking
├── donneedynamique.c/h         # File persistence (save/load)
├── structuredynamique.h        # Shared data structures
│
├── chambre.txt                 # Rooms data file
├── client.txt                  # Clients data file
├── reservation.txt             # Reservations data file
│
└── .vscode/
    ├── launch.json
    └── tasks.json
```

---

## ⚙️ Features

- **Room Management** — Add, modify, delete, and display rooms (standard, superior, suite)
- **Client Management** — Add, modify, delete, and search clients
- **Reservations** — Create and cancel reservations with date validation
- **Availability Check** — Verify room availability for a given date range
- **Data Persistence** — All data saved to and loaded from `.txt` files on startup/exit

---

## 🗃️ Data Structures

All entities are managed using **singly linked lists**:

```c
// Room
typedef struct Chambre {
    int numero;
    char type[20];       // standard / superieure / suite
    float prix_nuit;
    int statut;          // DISPONIBLE / OCCUPEE
    struct Chambre *suivant;
} Chambre;

// Client
typedef struct Client {
    int id;
    char nom[50];
    char prenom[50];
    char telephone[15];
    struct Client *suivant;
} Client;

// Reservation
typedef struct Reservation {
    int num_reservation;
    int id_client;
    int num_chambre;
    char date_debut[11]; // jj/mm/aaaa
    char date_fin[11];
    int statut;          // EN_COURS / ANNULEE / TERMINEE
    struct Reservation *suivant;
} Reservation;
```

---

## 🚀 How to Run

### Using GCC (Linux / WSL / Terminal)

```bash
gcc main.c chambredynamique.c clientdynamique.c reservationdynamique.c disponibilitedynamique.c donneedynamique.c -o hotel
./hotel
```

### Using VS Code
Open the project folder in VS Code and use the built-in build task (`Ctrl+Shift+B`).

---

## 📌 Main Menu

```
============================
      MENU PRINCIPAL
============================
1. Gérer les chambres
2. Gérer les clients
3. Gérer les réservations
4. Vérifier disponibilité
0. Quitter
```

---

## 👩‍💻 Author

**Maram Hammami** — 1st Year IT Engineering Student, ENIT
🔗 [GitHub](https://github.com/maramhammami-svg) | [LinkedIn](https://www.linkedin.com/in/maram-hammami-7589a8391)

---

> 📚 Module: Mini-Projet Programmation en C | Encadrant: M. Anis BEN AISSA | ENIT 2025–2026

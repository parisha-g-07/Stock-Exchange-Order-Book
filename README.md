# Stock-Exchange-Order-Book

A C++ based stock exchange order book simulation implementing the **Price-Time Priority** matching mechanism.

This project simulates the working of a basic stock exchange order book, where buy and sell orders are matched based on price and time priority. It uses C++ Object-Oriented Programming to manage and process orders.

## Features

- **Limit Orders:** Buy or sell orders at a specified price.
- **Market Orders:** Execute orders at the best available market prices.
- **Price Priority:** Buy orders with higher prices and sell orders with lower prices are given priority.
- **Time Priority:** Orders placed earlier are processed first when they have the same price.
- **Partial Order Execution:** Supports orders that are partially fulfilled.
- **Multi-Level Matching:** Matches an incoming order across multiple price levels.
- **Order Cancellation:** Allows users to cancel pending orders using their order ID and side.
- **Order Book Display:** Displays the current buy and sell orders.

## Technologies Used

- C++
- Standard Template Library (STL)
- Maps and Queues
- Object-Oriented Programming

## Prerequisites

- A C++ compiler supporting C++17 or later (GCC or MinGW).
- Git (to clone the repository).

## How to Run

**1. Clone the repository**

```bash
git https://github.com/parisha-g-07/Stock-Exchange-Order-Book.git
```

**2. Navigate to the project directory**

```bash
cd Stock-Exchange-Order-Book
```

**3. Compile the program**

```bash
g++ -std=c++17 StockExchange.cpp -o simulator
```

**4. Run the simulator**

For Windows:

```bash
simulator.exe
```

For Linux/macOS:

```bash
./simulator
```

## How to Use

After running the program, an interactive menu is displayed.

Users can:

1. Add a new BUY or SELL order.
2. Select between LIMIT and MARKET order types.
3. Enter order details such as Order ID, Side, Price, Quantity and Timestamp.
4. Cancel an existing order using its Order ID and Side.
5. Display the current order book.
6. Exit the simulation.

## Concepts Implemented

- Object-Oriented Programming (OOP)
- Price-Time Priority Matching
- Order Matching Mechanism
- FIFO (First In, First Out) Processing
- STL Maps and Queues
- Partial Order Execution
- Limit and Market Orders

## Disclaimer

This does not connect to any real stock exchange or execute actual financial transactions.


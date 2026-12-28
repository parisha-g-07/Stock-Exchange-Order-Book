
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <functional> //comparison.
#include <algorithm> //for min().
using namespace std;

// To decide if it is BUY or SELL order.
enum class Side
{
    BUY,
    SELL
};

enum class Type
{
    LIMIT,
    MARKET
};

// Representation of an order.
class Order
{
protected:
    Type type;
    int orderId;
    Side side; //BUY or SELL.
    double price;
    int qty;
    long timestamp; //For time priority.

public:

    // Initializing.
    Order(int id, Side s, double p, int q, long time = 0, Type t = Type::LIMIT)
    {
        orderId = id;
        side = s;
        price = p;
        qty = q;
        timestamp = time;
        type = t;
    }

    // Getting functions.
    int getOrderId() 
    { return orderId; }

    Side getSide() 
    { return side; }

    double getPrice() 
    { return price; }

    int getQty() 
    { return qty; }

    long getTimestamp() 
    { return timestamp; }

    Type getType()
    { return type; }

    // Reduce quantity after a trade.
    void reduceQty(int amt)
    { qty -= amt; }

    // Display order.
    void display() 
    {
        cout << "Order Type: " << (type == Type::LIMIT ? "LIMIT" : "MARKET") << " | ";
        cout << "Order ID: " << orderId << " | Price: " << price << " | Quantity: " << qty << endl;
    }
};

// Order Book.
class OrderBook
{
private:

    // BUY orders: Descending.
    map<double, queue<Order>, greater<double>> bids;

    // SELL orders: Ascending.
    map<double, queue<Order>> asks;

    // Process BUY order.
    void processBuy(Order buyOrder)
    {
        while (buyOrder.getQty() > 0 && !asks.empty())
        {
            // Lowest SELL price.
            auto bestAsk = asks.begin();

            double sellPrice = bestAsk->first; // Refers to price (key).

            // Price-Time Priority:
            // BUY price must be >= SELL price.
            if (buyOrder.getType() == Type::LIMIT && buyOrder.getPrice() < sellPrice)
            { break; }

            queue<Order>& sellQueue = bestAsk->second; // Refers to queue (value).

            while (buyOrder.getQty() > 0 && !sellQueue.empty())
            {
                Order& sellOrder = sellQueue.front(); //First order in queue (ASK).

                int tradedQty = min(buyOrder.getQty(), sellOrder.getQty());

                cout << "\nTRADE EXECUTED\n";
                cout << "Buy Order  : " << buyOrder.getOrderId() << endl;
                cout << "Sell Order : " << sellOrder.getOrderId() << endl;
                cout << "Price      : " << sellOrder.getPrice() << endl;
                cout << "Quantity   : " << tradedQty << endl;

                // Reduce quantities.
                buyOrder.reduceQty(tradedQty);
                sellOrder.reduceQty(tradedQty);

                // Remove completely filled SELL order.
                if (sellOrder.getQty() == 0)
                { sellQueue.pop(); }
            }

            // Remove empty price level i.e. empty queue.
            if (sellQueue.empty())
            { asks.erase(bestAsk); }
        }

        // Remaining BUY quantity goes into order book (BID).
        if (buyOrder.getQty() > 0)
        {
            if(buyOrder.getType() == Type::LIMIT)
            {
                bids[buyOrder.getPrice()].push(buyOrder);
                cout << "\nBuy order added to order book.\n";
            }

            else
            {
                cout << "\nMarket order unfilled, quantity: " << buyOrder.getQty() << endl;
            }
        }
    }


    // Process SELL order.
    void processSell(Order sellOrder)
    {
        while (sellOrder.getQty() > 0 && !bids.empty())
        {
            // Highest BUY price.
            auto bestBid = bids.begin();

            double buyPrice = bestBid->first; // Refer to price (key).

            // SELL price must be <= BUY price.
            if (sellOrder.getPrice() > buyPrice && sellOrder.getType() == Type::LIMIT)
            { break; }

            queue<Order>& buyQueue = bestBid->second; // Refer to queue (value).

            while (sellOrder.getQty() > 0 && !buyQueue.empty())
            {
                Order& buyOrder = buyQueue.front(); //first order (BUY).

                int tradedQty = min(sellOrder.getQty(), buyOrder.getQty());

                cout << "\nTRADE EXECUTED\n";
                cout << "Buy Order  : " << buyOrder.getOrderId() << endl;
                cout << "Sell Order : " << sellOrder.getOrderId() << endl;
                cout << "Price      : " << buyOrder.getPrice() << endl;
                cout << "Quantity   : " << tradedQty << endl;

                // Reduce quantities.
                sellOrder.reduceQty(tradedQty);
                buyOrder.reduceQty(tradedQty);

                // Remove completely filled BUY order.
                if (buyOrder.getQty() == 0)
                { buyQueue.pop(); }
            }

            // Remove empty price level.
            if (buyQueue.empty())
            { bids.erase(bestBid); }
        }

        // Remaining SELL quantity goes into order book.
        if (sellOrder.getQty() > 0)
        {
            if(sellOrder.getType() == Type::LIMIT)
            {
                asks[sellOrder.getPrice()].push(sellOrder);
                cout << "\nSell order added to order book.\n";
            }
            else
            {
                cout << "\nMarket order unfilled, quantity: " << sellOrder.getQty() << endl;
            }
        }
    }

public:
    // Add a new order.
    void addOrder(Order order)
    {
        cout << "\nNew Order Received:\n";
        order.display();

        if (order.getSide() == Side::BUY)
        { processBuy(order); }
        else
        { processSell(order); }
    }

    
    void CancelOrder(int ID, Side s)
    {
        bool found = false;

        if (s == Side::BUY)
        {
            for (auto it = bids.begin(); it != bids.end(); )
            {
                queue<Order>& buyQueue = it->second;

                int size = buyQueue.size();

                while (size != 0)
                {
                    Order buyOrder = buyQueue.front();
                    buyQueue.pop();

                    if (buyOrder.getOrderId() == ID)
                    {
                        found = true;
                    }
                    else
                    {
                        buyQueue.push(buyOrder);
                    }

                    size--;
                }

                if (buyQueue.empty())
                it = bids.erase(it);
                else
                ++it;

                if (found)
                break;
            }
        }

        else if (s == Side::SELL)
        {
            for (auto it = asks.begin(); it != asks.end(); )
            {
                queue<Order>& sellQueue = it->second;

                int size = sellQueue.size();

                while (size != 0)
                {
                    Order sellOrder = sellQueue.front();
                    sellQueue.pop();

                    if (sellOrder.getOrderId() == ID)
                    {
                        found = true;
                    }
                    else
                    {
                        sellQueue.push(sellOrder);
                    }

                    size--;
                }

                if (sellQueue.empty())
                it = asks.erase(it);
                else
                ++it;

                if (found)
                break;
            }
        }

        if (found)
            cout << "\nOrder ID: " << ID << " has been cancelled.\n";
        else
            cout << "\nOrder ID: " << ID << " not found.\n";
    }


    // Display current order book.
    void displayOrderBook()
    {
        cout << "\n||     ORDER BOOK        ||\n";

        cout << "\nSELL ORDERS (Asks): \n";

        for (auto& level : asks)
        { cout << "Price: " << level.first << " | Orders: " << level.second.size() << endl; }

        cout << "\nBUY ORDERS (Bids): \n";

        for (auto& level : bids)
        { cout << "Price: " << level.first << " | Orders: " << level.second.size() << endl; }
    }
};

int main()
{
    OrderBook OB;

    cout << "Welcome to the Price-Time Priority Order Book Simulation!\n";
    int choice = -1;

    while (choice != 0)
    {
        cout << "Enter a number : 1 to add a new order, 2 to cancel an order, 3 to display the order book, or 0 to exit.\n";
        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                cout << "Enter order details: ID, Side (BUY/SELL), Price, Quantity, Timestamp, Type (LIMIT/MARKET):\n";
                int id, qty, timestamp;
                string sideIp, typeIp;
                double price;
                cin >> id >> sideIp >> price >> qty >> timestamp >> typeIp;
                OB.addOrder(Order(id, (sideIp == "BUY") ? Side::BUY : Side::SELL, price, qty, timestamp, (typeIp == "LIMIT") ? Type::LIMIT : Type::MARKET));
                break;
            }

            case 2:
            {
                cout << "Enter order ID and Side (BUY/SELL) to cancel:\n";
                int cancelId;
                string cancelSide;
                cin >> cancelId >> cancelSide;
                OB.CancelOrder(cancelId, (cancelSide == "BUY") ? Side::BUY : Side::SELL);
                break;
            }

            case 3:
            {
                OB.displayOrderBook();
                break;
            }

            case 0:
            {
                cout << "Exiting.\n";
                return 0;
            }

            default:
                cout << "Invalid input. Please try again.\n";
        }
    }

    return 0;
}

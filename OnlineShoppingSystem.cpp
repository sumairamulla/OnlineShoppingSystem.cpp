#include <iostream>
#include <string>
using namespace std;

// abstraction
class User {
private:
    string userId;
    string name;
    string email;

public:
    User(string userId, string name, string email) {
        this->userId = userId;
        this->name = name;
        this->email = email;
    }

    // encapsulation
    string getUserId() {
        return userId;
    }

    string getName() {
        return name;
    }

    string getEmail() {
        return email;
    }

    virtual void displayRole() = 0;
    virtual ~User() {}
};


// inheritance
class Admin : public User {
public:
    Admin(string userId, string name, string email)
        : User(userId, name, email) {}

    // polymorphism
    void displayRole() override {
        cout << "Role : Administrator" << endl;
        cout << "Admin Name : " << getName() << endl;
    }

    void manageCustomer(class Customer& customer);
};


// category
class Category {
private:
    string categoryId;
    string categoryName;
    string description;

public:
    Category(string categoryId, string categoryName, string description) {
        this->categoryId = categoryId;
        this->categoryName = categoryName;
        this->description = description;
    }

    string getCategoryName() {
        return categoryName;
    }

    void displayCategory() {
        cout << "\n----- CATEGORY DETAILS -----" << endl;
        cout << "Category ID : " << categoryId << endl;
        cout << "Category Name : " << categoryName << endl;
        cout << "Description : " << description << endl;
    }
};


// product
class Product {
private:
    string productId;
    string productName;
    string brand;
    double price;

    // object referencing
    Category* category;

public:
    Product(string productId, string productName, string brand,
            double price, Category* category) {
        this->productId = productId;
        this->productName = productName;
        this->brand = brand;
        this->price = price;
        this->category = category;
    }

    string getProductId() {
        return productId;
    }

    string getProductName() {
        return productName;
    }

    string getBrand() {
        return brand;
    }

    double getPrice() {
        return price;
    }

    Category* getCategory() {
        return category;
    }

    void displayProduct() {
        cout << "\n----- PRODUCT DETAILS -----" << endl;
        cout << "Product ID : " << productId << endl;
        cout << "Product Name : " << productName << endl;
        cout << "Brand : " << brand << endl;
        cout << "Price : Rs." << price << endl;
        cout << "Category : " << category->getCategoryName() << endl;
    }
};


// customer
class Customer : public User {
public:
    Customer(string userId, string name, string email)
        : User(userId, name, email) {}

    // polymorphism
    void displayRole() override {
        cout << "Role : Customer" << endl;
        cout << "Customer Name : " << getName() << endl;
    }

    void addToCart(Product* product, class Cart& cart);

    void placeOrder(class Order& order);

    void makePayment(class Payment& payment);

    // customer reviews product
    void reviewProduct(Product* product, class Review& review);
};


// supplier
class Supplier {
private:
    string supplierId;
    string supplierName;
    string email;
    string phone;

public:
    Supplier(string supplierId, string supplierName,
             string email, string phone) {
        this->supplierId = supplierId;
        this->supplierName = supplierName;
        this->email = email;
        this->phone = phone;
    }

    void supplyProduct(Product* product) {
        cout << "\n----- SUPPLIER -----" << endl;
        cout << "Supplier ID : " << supplierId << endl;
        cout << "Supplier Name : " << supplierName << endl;
        cout << "Supplies Product : "
             << product->getProductName() << endl;
    }
};


// vendor
class Vendor {
private:
    string vendorId;
    string vendorName;
    string email;
    string phone;

public:
    Vendor(string vendorId, string vendorName,
           string email, string phone) {
        this->vendorId = vendorId;
        this->vendorName = vendorName;
        this->email = email;
        this->phone = phone;
    }

    void sellProduct(Product* product) {
        cout << "\n----- VENDOR -----" << endl;
        cout << "Vendor ID : " << vendorId << endl;
        cout << "Vendor Name : " << vendorName << endl;
        cout << "Sells Product : "
             << product->getProductName() << endl;
    }
};


// stock
class Stock {
private:
    string stockId;
    string productId;
    int quantity;

public:
    Stock(string stockId, string productId, int quantity) {
        this->stockId = stockId;
        this->productId = productId;
        this->quantity = quantity;
    }

    void displayStock() {
        cout << "\n----- STOCK DETAILS -----" << endl;
        cout << "Stock ID : " << stockId << endl;
        cout << "Product ID : " << productId << endl;
        cout << "Quantity : " << quantity << endl;
    }
};


// cart
class Cart {
private:
    string cartId;
    string customerId;
    string date;

    // object referencing
    Product* product = nullptr;

public:
    Cart(string cartId, string customerId, string date) {
        this->cartId = cartId;
        this->customerId = customerId;
        this->date = date;
    }

    void addItem(Product* product) {
        this->product = product;
    }

    void displayCart() {
        cout << "\n----- CART DETAILS -----" << endl;
        cout << "Cart ID : " << cartId << endl;
        cout << "Customer ID : " << customerId << endl;
        cout << "Date : " << date << endl;

        if (product != nullptr) {
            cout << "Product : "
                 << product->getProductName() << endl;
            cout << "Price : Rs."
                 << product->getPrice() << endl;
        }
    }
};


// order item
class OrderItem {
private:
    string orderItemId;
    string orderId;
    int quantity;
    double price;

    // object referencing
    Product* product;

public:
    OrderItem(string orderItemId, string orderId,
              Product* product, int quantity) {
        this->orderItemId = orderItemId;
        this->orderId = orderId;
        this->product = product;
        this->quantity = quantity;
        this->price = product->getPrice();
    }

    void displayOrderItem() {
        cout << "\n----- ORDER ITEM -----" << endl;
        cout << "Order Item ID : " << orderItemId << endl;
        cout << "Order ID : " << orderId << endl;
        cout << "Product : " << product->getProductName() << endl;
        cout << "Quantity : " << quantity << endl;
        cout << "Price : Rs." << price << endl;
    }
};


// order
class Order {
private:
    string orderId;
    string customerId;
    string orderDate;
    string orderStatus;
    double amount;

    // object referencing
    OrderItem* orderItem;

public:
    Order(string orderId, string customerId,
          string orderDate, string orderStatus,
          double amount, OrderItem* orderItem) {
        this->orderId = orderId;
        this->customerId = customerId;
        this->orderDate = orderDate;
        this->orderStatus = orderStatus;
        this->amount = amount;
        this->orderItem = orderItem;
    }

    void placeOrder() {
        cout << "\n----- ORDER DETAILS -----" << endl;
        cout << "Order ID : " << orderId << endl;
        cout << "Customer ID : " << customerId << endl;
        cout << "Order Date : " << orderDate << endl;
        cout << "Order Status : " << orderStatus << endl;
        cout << "Amount : Rs." << amount << endl;

        orderItem->displayOrderItem();

        cout << "Order Placed Successfully." << endl;
    }

    double getAmount() {
        return amount;
    }

    string getOrderId() {
        return orderId;
    }
};


// payment
class Payment {
private:
    string paymentId;
    string orderId;
    double amount;
    string paymentMode;
    string paymentDate;
    string paymentStatus;

public:
    Payment(string paymentId, string orderId,
            double amount, string paymentMode,
            string paymentDate, string paymentStatus) {
        this->paymentId = paymentId;
        this->orderId = orderId;
        this->amount = amount;
        this->paymentMode = paymentMode;
        this->paymentDate = paymentDate;
        this->paymentStatus = paymentStatus;
    }

    void makePayment() {
        cout << "\n----- PAYMENT DETAILS -----" << endl;
        cout << "Payment ID : " << paymentId << endl;
        cout << "Order ID : " << orderId << endl;
        cout << "Amount : Rs." << amount << endl;
        cout << "Payment Mode : " << paymentMode << endl;
        cout << "Payment Date : " << paymentDate << endl;
        cout << "Payment Status : " << paymentStatus << endl;
    }
};


// shipment
class Shipment {
private:
    string shipmentId;
    string orderId;
    string deliveryAddress;
    string shipmentStatus;
    string shipDate;

public:
    Shipment(string shipmentId, string orderId,
             string deliveryAddress,
             string shipmentStatus, string shipDate) {
        this->shipmentId = shipmentId;
        this->orderId = orderId;
        this->deliveryAddress = deliveryAddress;
        this->shipmentStatus = shipmentStatus;
        this->shipDate = shipDate;
    }

    void shipOrder() {
        cout << "\n----- SHIPMENT DETAILS -----" << endl;
        cout << "Shipment ID : " << shipmentId << endl;
        cout << "Order ID : " << orderId << endl;
        cout << "Delivery Address : " << deliveryAddress << endl;
        cout << "Shipment Status : " << shipmentStatus << endl;
        cout << "Ship Date : " << shipDate << endl;
    }
};


// review
class Review {
private:
    string reviewId;
    int rating;
    string reviewDate;
    string reviewText;

public:
    Review(string reviewId, int rating,
           string reviewDate, string reviewText) {
        this->reviewId = reviewId;
        this->rating = rating;
        this->reviewDate = reviewDate;
        this->reviewText = reviewText;
    }

    void displayReview() {
        cout << "\n----- REVIEW DETAILS -----" << endl;
        cout << "Review ID : " << reviewId << endl;
        cout << "Rating : " << rating << "/5" << endl;
        cout << "Review Date : " << reviewDate << endl;
        cout << "Review Text : " << reviewText << endl;
    }
};


// customer methods
void Customer::addToCart(Product* product, Cart& cart) {
    cart.addItem(product);
    cout << getName() << " added "
         << product->getProductName()
         << " to cart." << endl;
}

void Customer::placeOrder(Order& order) {
    order.placeOrder();
}

void Customer::makePayment(Payment& payment) {
    payment.makePayment();
}

void Customer::reviewProduct(Product* product, Review& review) {
    cout << "\n" << getName()
         << " reviewed " << product->getProductName() << endl;
    review.displayReview();
}


// admin method
void Admin::manageCustomer(Customer& customer) {
    cout << "Admin " << getName()
         << " manages customer "
         << customer.getName() << endl;
}


// main class
int main() {

    cout << "======================================" << endl;
    cout << "       ONLINE SHOPPING SYSTEM" << endl;
    cout << "======================================" << endl;

    Admin admin(
        "A001",
        "Admin",
        "admin@gmail.com"
    );

    Customer customer(
        "C101",
        "Sumaira",
        "sumaira@gmail.com"
    );

    Category category(
        "CAT01",
        "Skincare",
        "Skin care and beauty products"
    );

    Product product(
        "P102",
        "Face Serum",
        "Dot & Key",
        699,
        &category
    );

    Supplier supplier(
        "S001",
        "ABC Suppliers",
        "abc@gmail.com",
        "9876543210"
    );

    Vendor vendor(
        "V001",
        "Dot & Key Store",
        "vendor@gmail.com",
        "9876501234"
    );

    Stock stock(
        "ST01",
        "P102",
        150
    );

    Cart cart(
        "CART101",
        "C101",
        "13-08-2026"
    );

    OrderItem orderItem(
        "OI101",
        "O101",
        &product,
        1
    );

    Order order(
        "O101",
        "C101",
        "13-08-2026",
        "Placed",
        product.getPrice(),
        &orderItem
    );

    Payment payment(
        "PAY101",
        "O101",
        order.getAmount(),
        "UPI",
        "13-08-2026",
        "Successful"
    );

    Shipment shipment(
        "SH101",
        "O101",
        "Margao, Goa",
        "Shipped",
        "13-08-2026"
    );

    Review review(
        "R101",
        5,
        "13-08-2026",
        "Excellent product!"
    );

    admin.displayRole();
    admin.manageCustomer(customer);

    cout << "\n----- CUSTOMER DETAILS -----" << endl;
    customer.displayRole();

    cout << "Customer ID : "
         << customer.getUserId() << endl;

    cout << "Email : "
         << customer.getEmail() << endl;

    category.displayCategory();

    product.displayProduct();

    supplier.supplyProduct(&product);

    vendor.sellProduct(&product);

    stock.displayStock();

    customer.addToCart(&product, cart);
    cart.displayCart();

    customer.placeOrder(order);

    customer.makePayment(payment);

    shipment.shipOrder();

    customer.reviewProduct(&product, review);

    cout << "\n======================================" << endl;
    cout << "       THANK YOU FOR SHOPPING!" << endl;
    cout << "======================================" << endl;

    return 0;
}
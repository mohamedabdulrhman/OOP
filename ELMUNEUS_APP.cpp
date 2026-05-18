#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <chrono>
#include <cstring>

using namespace std;

enum class OrderStatus {
	PENDING, PREPARING, OUT_FOR_DELIVERY, DELIVERED, CANCELLED
};

enum class UserType {
	CUSTOMER, DRIVER
};

class FoodItem {
private:

	string _itemname;
	double _price;
	int _quantity;

public:

	FoodItem() {
		this->_itemname = "";
		this->_price = 0.0;
		this->_quantity = 0;
	}

	FoodItem(string itemname, double price, int quantity) {
		this->_itemname = itemname;
		this->_price = price;
		this->_quantity = quantity;
	}

	void set_itemname(string n) {
		_itemname = n;
	}
	void set_price(double n) {
		_price = n;
	}
	void set_quantity(int n) {
		_quantity = n;
	}

	string get_itemname() const { return _itemname; }
	double get_price() const { return _price; }
	int get_quantity() const { return _quantity; }

	double calc_item_total() {
		return _quantity * _price;
	}

	void display_item() {

		cout << _itemname << " x" << _quantity << " @ " << fixed << setprecision(2) << _price << " EGP = " << fixed << setprecision(2) << calc_item_total() << " EGP" << endl;
	}
};

class User {
protected:
	string _userID;
	string _name;
	string _phone_num;
	static int _total_users;

public:
	User() {
		this->_userID = "";
		this->_name = "";
		this->_phone_num = "";
		_total_users++;
	}

	User(string userID, string name, string phone_num) {
		this->_userID = userID;
		this->_name = name;
		this->_phone_num = phone_num;
		_total_users++;
	}

	virtual void display_info() = 0;

	virtual double calc_earnings(double earning) = 0;

	static int get_total_users() { return _total_users; }
	string get_userID() { return _userID; }
	string get_name() { return _name; }
	string get_phone_num() { return _phone_num; }

	virtual ~User() {};

};

int User::_total_users = 0;

class Customer :public User {
private:
	string _delivery_address;
	int _loyalty_points;

public:
	Customer() :User() {
		this->_delivery_address = "";
		this->_loyalty_points = 0;
	}

	Customer(string userID, string name, string phone_num, string delivery_address, int loyalty_points) :User(userID, name, phone_num) {
		this->_delivery_address = delivery_address;
		this->_loyalty_points = loyalty_points;
	}

	void display_info() override {
		cout << "Customer ID: " << _userID << endl;
		cout << "Customer Name: " << _name << endl;
		cout << "Customer Phone Number: " << _phone_num << endl;
		cout << "Customer Delivery Address: " << _delivery_address << endl;
		cout << "Customer Loyalty Points: " << _loyalty_points << endl;
	};

	double calc_earnings(double earning) override {
		earning = this->_loyalty_points * 0.5;
		return earning;
	}

	void set_delivery_address(string n) {
		this->_delivery_address = n;
	}

	void set_loyalty_points(int n) {
		this->_loyalty_points = n;
	}

	string get_delivery_address() { return _delivery_address; }
	int get_loyalty_points() { return _loyalty_points; }

	Customer& operator+=(int n) {
		this->_loyalty_points += n;
		return *this;
	}
};

class Delivery_Driver :public User {
private:
	string _vehicle_type;
	int _completed_deliveries;
	double _total_earnings;

public:
	Delivery_Driver() :User() {
		this->_vehicle_type = "";
		this->_completed_deliveries = 0;
		this->_total_earnings = 0.0;
	}

	Delivery_Driver(string userID, string name, string phone_num, string vehicle_type, int completed_deliveries, double total_earnings) :User(userID, name, phone_num) {
		this->_vehicle_type = vehicle_type;
		this->_completed_deliveries = completed_deliveries;
		this->_total_earnings = total_earnings;
	}

	void display_info() override {
		cout << "Driver ID: " << _userID << endl;
		cout << "Driver Name: " << _name << endl;
		cout << "Driver Phone Number: " << _phone_num << endl;
		cout << "Driver Vehicle Type: " << _vehicle_type << endl;
		cout << "Driver Completed Deliveries: " << _completed_deliveries << endl;
		cout << "Driver Total Earnings: " << fixed << setprecision(2) << _total_earnings << endl;
		if (_completed_deliveries != 0) {
			cout << "Driver Average Earnings Per Delivery: " << fixed << setprecision(2) << (_total_earnings / _completed_deliveries) << endl;
		}
		else { cout << "NO COMPLETED DELIVERIES..." << endl; }
	};

	double calc_earnings(double earning) override {
		earning = this->_total_earnings;
		return earning;
	}

	void complete_delivery(double order_value) {
		_total_earnings += (0.15 * order_value);
	}

	Delivery_Driver& operator++() {
		++_completed_deliveries;
		return *this;
	}

	Delivery_Driver operator++(int) {
		Delivery_Driver temp = *this;
		_completed_deliveries++;
		return temp;
	}

	string get_vehicle_type() { return _vehicle_type; }
	int get_completed_deliveries() { return _completed_deliveries; }
	double get_total_earnings() { return _total_earnings; }
};

class Order {
private:
	string _orderID;
	Customer* _customer;
	Delivery_Driver* _driver;
	FoodItem* _item;
	int _item_count;
	int _capacity;
	OrderStatus _status;
	static int _total_orders;

public:
	Order() {
		this->_orderID = "";
		this->_customer = nullptr;
		this->_driver = nullptr;
		this->_capacity = 5;
		this->_item = new FoodItem[_capacity];
		this->_item_count = 0;
		this->_status = OrderStatus::PREPARING;
		this->_total_orders++;
	}

	Order(string orderID, Customer* customer) {
		this->_orderID = orderID;
		this->_customer = customer;

		this->_driver = nullptr;
		this->_capacity = 100;
		this->_item = new FoodItem[_capacity];
		this->_item_count = 0;
		this->_status = OrderStatus::PENDING;
		this->_total_orders++;
	}

	Order(const Order& other) {
		this->_orderID = other._orderID;
		this->_customer = other._customer;
		this->_driver = other._driver;
		this->_capacity = other._capacity;

		this->_item = new FoodItem[this->_capacity];
		for (int i = 0; i < other._item_count; i++)
		{
			this->_item[i] = other._item[i];
		}

		this->_item_count = other._item_count;
		this->_status = other._status;

		this->_total_orders++;
	}

	~Order() {
		delete[] _item;
	};

	void add_item(const FoodItem& item) {
		if (_item_count == _capacity)
		{
			int new_capacity = _capacity * 5;
			FoodItem* new_arr = new FoodItem[new_capacity];

			for (int i = 0; i < _item_count; i++) {
				new_arr[i] = this->_item[i];
			}
			delete[] _item;
			_item = new_arr;
			_capacity = new_capacity;
		}
		_item[_item_count] = item;
		_item_count++;
	}

	void assign_driver(Delivery_Driver* drv) {
		_driver = drv;
	}

	void update_status(OrderStatus new_status) {
		_status = new_status;

		if (_status == OrderStatus::DELIVERED) {
			double total = calc_total();

			if (_driver != nullptr) {
				_driver->complete_delivery(total); 

				++(*_driver);
			}

			if (_customer != nullptr) {
				(*_customer) += (int)total;
			}
		}
	}

	double calc_total() const {
		double total = 0;
		for (int i = 0; i < _item_count; i++) {
			total += _item[i].calc_item_total();
		}
		return total;
	}

	void display_order() const {
		cout << "===============================" << endl;
		cout << endl;
		cout << "Order Details :-" << endl;
		cout << endl;
		cout << "===============================" << endl;
		cout << "Order ID : " << _orderID << endl;
		cout << "Order Status : ";
		switch (_status) {
		case OrderStatus::PENDING:cout << "PENDING";
			break;
		case OrderStatus::PREPARING:cout << "PREPARING";
			break;
		case OrderStatus::OUT_FOR_DELIVERY:cout << "OUT FOR DELIVERY";
			break;
		case OrderStatus::DELIVERED:cout << "DELIVERED";
			break;
		case OrderStatus::CANCELLED:cout << "CANCELLED";
			break;
		}
		cout << endl;

		if (_customer != nullptr) {
			cout << "===============================" << endl;
			_customer->display_info();
		}
		cout << "===============================" << endl;
		if (_driver != nullptr) {
			cout << "===============================" << endl;
			_driver->display_info();
		}
		cout << "===============================" << endl;
		cout << "Items Info:- " << endl;
		for (int i = 0; i < _item_count; i++) {
			cout << i + 1 << "-";
			_item[i].display_item();
		}
		cout << "Total Amount : " << fixed << setprecision(2) << calc_total() << " EGP" << endl;
	}

	static int get_total_orders() { return _total_orders; }

	string get_orderID() { return _orderID; }
	Customer* get_customer() { return _customer; }
	Delivery_Driver* get_driver() { return _driver; }
	OrderStatus get_status() { return _status; }
	int get_item_count() { return _item_count; }

	Order operator+=(const FoodItem& item) {
		add_item(item);
		return *this;
	}

	Order operator+(const Order& other) {
		string newID = _orderID + " + " + other._orderID;
		Order new_order(newID, this->_customer);

		for (int i = 0; i < this->_item_count; i++) {
			new_order.add_item(this->_item[i]);
		}
		for (int i = 0; i < other._item_count; i++) {
			new_order.add_item(other._item[i]);
		}
		return new_order;
	}

	friend ostream& operator<<(ostream& other, const Order& order) {
		other << "===============================" << endl;
		other << order._orderID << endl;
		return other;
	}

	friend void operator>(const Order& order1, const Order& order2) {
		if (order1.calc_total() > order2.calc_total()) {
			cout << "First order is more expensive than the second one..." << endl;
		}
		else {
			cout << "Second order is more expensive than the fisrt one..." << endl;
		}
	}

	FoodItem& operator[](int index) {
		if (index >= 0 && index < _item_count) {
			return _item[index];
		}
		static FoodItem dummy;  
		return dummy;
	}

	const FoodItem& operator[](int index) const {
		if (index >= 0 && index < _item_count) {
			return _item[index];
		}
		static FoodItem dummy; 
		return dummy;
	}
};
int Order::_total_orders = 0;

void save_completed_orders(Order** order, int count) {
	ofstream outfile("Completed_Orders.txt", ios::app);
	cout << "Saving completed orders..." << endl;
	for (int i = 0; i < count; i++) {
		if (order[i]->get_status() == OrderStatus::DELIVERED) {
			cout << *order[i] << endl;

			outfile << "===============================" << endl;
			outfile << "Order ID : " << order[i]->get_orderID() << endl;

			if (order[i]->get_customer() != nullptr) {
				outfile << "Customer : " << order[i]->get_customer()->get_name() << endl;
			}
			else {
				outfile << "Customer : NULL" << endl;
			}
			if (order[i]->get_driver() != nullptr) {
				outfile << "Driver : " << order[i]->get_driver()->get_name() << endl;
			}
			else {
				outfile << "Driver : NULL" << endl;
			}
			outfile << "Total : " << fixed << setprecision(2) << order[i]->calc_total() << " EGP" << endl;
			outfile << "Items:" << endl;
			for (int j = 0; j < order[i]->get_item_count(); j++) {
				outfile << j + 1 << "- " << order[i]->operator[](j).get_itemname() << " x" << order[i]->operator[](j).get_quantity()
					<< " @ " << fixed << setprecision(2) << order[i]->operator[](j).get_price()
					<< " EGP = " << fixed << setprecision(2) << order[i]->operator[](j).calc_item_total() << " EGP" << endl;
			}
			outfile << "===============================" << endl;
		}
	}
	outfile.close();
	cout << "Completed orders saved to Completed_Orders.txt" << endl;
}

void save_driver_stats(Delivery_Driver** driver, int count) {
	ofstream outfile("driver_stats.txt");
	cout << "Saving driver stats..." << endl;
	for (int i = 0; i < count; i++) {
		cout << "Driver : " << driver[i]->get_name() << endl;
		cout << "Deliveries : " << driver[i]->get_completed_deliveries() << endl;
		cout << "Earnings : " << fixed << setprecision(2) << driver[i]->get_total_earnings() << endl;

		outfile << "Driver : " << driver[i]->get_name() << endl;
		outfile << "Deliveries : " << driver[i]->get_completed_deliveries() << endl;
		outfile << "Earnings : " << fixed << setprecision(2) << driver[i]->get_total_earnings() << endl;
	}
	outfile.close();
	cout << "Driver statistics saved to driver_stats.txt" << endl;
}

const int MAX_ORDER_RECORD_ITEMS = 10;
const int FIXED_STR_SIZE = 64;

#pragma pack(push,1)
struct OrderRecord {
	char orderID[FIXED_STR_SIZE];
	char customerName[FIXED_STR_SIZE];
	char driverName[FIXED_STR_SIZE];
	int itemCount;

	char itemName[MAX_ORDER_RECORD_ITEMS][FIXED_STR_SIZE];
	double itemPrice[MAX_ORDER_RECORD_ITEMS];
	int itemQuantity[MAX_ORDER_RECORD_ITEMS];
	double totalAmount;
	int status; 
};
#pragma pack(pop)

void save_orders_to_binary(Order** orders, int count) {
	ofstream outfile("orders.dat", ios::binary | ios::trunc);
	if (!outfile) {
		cout << "Error creating binary file." << endl;
		return;
	}
	for (int i = 0; i < count; i++) {
		OrderRecord rec;
		memset(&rec, 0, sizeof(OrderRecord));
		strncpy(rec.orderID, orders[i]->get_orderID().c_str(), FIXED_STR_SIZE - 1);
		if (orders[i]->get_customer() != nullptr)
			strncpy(rec.customerName, orders[i]->get_customer()->get_name().c_str(), FIXED_STR_SIZE - 1);
		else
			strncpy(rec.customerName, "NULL", FIXED_STR_SIZE - 1);
		if (orders[i]->get_driver() != nullptr)
			strncpy(rec.driverName, orders[i]->get_driver()->get_name().c_str(), FIXED_STR_SIZE - 1);
		else
			strncpy(rec.driverName, "NULL", FIXED_STR_SIZE - 1);

		int ic = orders[i]->get_item_count();
		if (ic > MAX_ORDER_RECORD_ITEMS) ic = MAX_ORDER_RECORD_ITEMS;
		rec.itemCount = ic;
		for (int j = 0; j < ic; j++) {
			strncpy(rec.itemName[j], orders[i]->operator[](j).get_itemname().c_str(), FIXED_STR_SIZE - 1);
			rec.itemPrice[j] = orders[i]->operator[](j).get_price();
			rec.itemQuantity[j] = orders[i]->operator[](j).get_quantity();
		}
		rec.totalAmount = orders[i]->calc_total();
		rec.status = static_cast<int>(orders[i]->get_status());
		outfile.write(reinterpret_cast<char*>(&rec), sizeof(OrderRecord));
	}
	outfile.close();
	cout << "Binary orders saved to orders.dat" << endl;
}

void load_order_by_position(int position) {
	ifstream infile("orders.dat", ios::binary);
	if (!infile) {
		cout << "Binary file not found." << endl;
		return;
	}

	infile.seekg(0, ios::end);
	streampos fileSize = infile.tellg();
	int recordSize = sizeof(OrderRecord);
	int totalRecords = (int)(fileSize / recordSize);
	if (position < 0 || position >= totalRecords) {
		cout << "Invalid position. There are " << totalRecords << " records." << endl;
		infile.close();
		return;
	}
	auto t1 = chrono::high_resolution_clock::now();
	infile.seekg(position * recordSize, ios::beg);
	OrderRecord rec;
	infile.read(reinterpret_cast<char*>(&rec), sizeof(OrderRecord));
	auto t2 = chrono::high_resolution_clock::now();
	infile.close();

	cout << "Loaded record at position " << position << ":" << endl;
	cout << "Order ID: " << rec.orderID << endl;
	cout << "Customer Name: " << rec.customerName << endl;
	cout << "Driver Name: " << rec.driverName << endl;
	cout << "Items (" << rec.itemCount << "):" << endl;
	for (int i = 0; i < rec.itemCount; i++) {
		cout << i + 1 << "- " << rec.itemName[i]
			<< " x" << rec.itemQuantity[i]
			<< " @ " << fixed << setprecision(2) << rec.itemPrice[i]
			<< " EGP = " << fixed << setprecision(2) << (rec.itemPrice[i] * rec.itemQuantity[i]) << " EGP" << endl;
	}
	cout << "Total: " << fixed << setprecision(2) << rec.totalAmount << " EGP" << endl;
	cout << "Status: ";
	switch (rec.status) {
	case 0: cout << "PENDING"; break;
	case 1: cout << "PREPARING"; break;
	case 2: cout << "OUT_FOR_DELIVERY"; break;
	case 3: cout << "DELIVERED"; break;
	case 4: cout << "CANCELLED"; break;
	default: cout << "UNKNOWN"; break;
	}
	cout << endl;

	auto duration = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
	cout << "Time taken to retrieve (microseconds): " << duration << endl;
}

void binary_file_statistics() {
	ifstream infile("orders.dat", ios::binary);
	if (!infile) {
		cout << "Binary file not found." << endl;
		return;
	}
	infile.seekg(0, ios::end);
	streampos fileSize = infile.tellg();
	int recordSize = sizeof(OrderRecord);
	int totalRecords = (int)(fileSize / recordSize);
	cout << "Total binary records: " << totalRecords << endl;
	infile.close();
}

int main()
{
	Customer customer[10];
	Delivery_Driver driver[10];
	Order order[10];
	int choice = 0;
	int customers_num = 0, drivers_num = 0, orders_num = 0;

	do {
		cout << "\n==============================================" << endl;
		cout << "      ELMENUS MANAGEMENT SYSTEM " << endl;
		cout << "==============================================" << endl;
		cout << "  USER MANAGEMENT :-" << endl;
		cout << "  1. Register New Customer" << endl;
		cout << "  2. Register New Delivery Driver" << endl;
		cout << "----------------------------------------------" << endl;
		cout << "  ORDER MANAGEMENT :-" << endl;
		cout << "  3. Create New Order" << endl;
		cout << "  4. Add Items to Order" << endl;
		cout << "  5. Assign Driver to Order" << endl;
		cout << "  6. Update Order Status" << endl;
		cout << "  7. Display Order Details" << endl;
		cout << "----------------------------------------------" << endl;
		cout << "  INFORMATION & REPORTS :-" << endl;
		cout << "  8. Display Customer Information" << endl;
		cout << "  9. Display Driver Information" << endl;
		cout << " 10. Compare Two Orders by Total" << endl;
		cout << " 11. Display System Statistics" << endl;
		cout << "----------------------------------------------" << endl;
		cout << "  FILE OPERATIONS :-" << endl;
		cout << " 12. Save Completed Orders to File" << endl;
		cout << " 13. Save Driver Statistics to File" << endl;
		cout << "----------------------------------------------" << endl;
		cout << "  BONUS FEATURES :-" << endl;
		cout << " 14. [BONUS] Save Orders to Binary File" << endl;
		cout << " 15. [BONUS] Load Order by Position (O(1))" << endl;
		cout << " 16. [BONUS] Binary File Statistics" << endl;
		cout << "----------------------------------------------" << endl;
		cout << " 17. Exit System" << endl;
		cout << "==============================================" << endl;

		cout << "Enter Your Choice : ";
		if (!(cin >> choice)) {

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid input. Please enter a number." << endl;
			continue;
		}

		if (choice == 1) {
			string c_name, c_id, c_address, c_phone;
			int c_loyalty;
			cout << "Enter Customer ID: ";
			cin >> c_id;
			cout << "Enter Customer Name: ";
			cin >> c_name;
			cout << "Enter Customer Phone Number: ";
			cin >> c_phone;
			cout << "Enter Customer Address: ";
			cin >> c_address;
			cout << "Enter Customer Loyalty Points: ";
			while (!(cin >> c_loyalty)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer for loyalty points: ";
			}

			customer[customers_num] = Customer(c_id, c_name, c_phone, c_address, c_loyalty);
			customers_num++;
			cout << "Customer Registered Successfully!" << endl;
		}

		else if (choice == 2) {
			string d_name, d_id, d_vehicle, d_phone;
			int d_completed;
			double d_earnings;
			cout << "Enter Driver ID: ";
			cin >> d_id;
			cout << "Enter Driver Name: ";
			cin >> d_name;
			cout << "Enter Driver Phone Number: ";
			cin >> d_phone;
			cout << "Enter Driver Vehicle Type: ";
			cin >> d_vehicle;
			cout << "Enter Driver Completed Deliveries: ";
			while (!(cin >> d_completed)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer for completed deliveries: ";
			}
			cout << "Enter Driver Total Earnings: ";
			while (!(cin >> d_earnings)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter number for total earnings: ";
			}
			driver[drivers_num] = Delivery_Driver(d_id, d_name, d_phone, d_vehicle, d_completed, d_earnings);
			drivers_num++;
			cout << "Driver Registered Successfully!" << endl;
		}

		else if (choice == 3) {
			if (customers_num == 0) {
				cout << "No customers registered yet...Please register a customer first." << endl;
				continue;
			}
			string o_id;
			int c_index;
			cout << "Enter Order ID: ";
			cin >> o_id;
			cout << "Select Customer by Index (0 to " << customers_num - 1 << "): ";
			while (!(cin >> c_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (c_index < 0 || c_index >= customers_num) {
				cout << "Invalid Customer Index!" << endl;
				continue;
			}
			order[orders_num] = Order(o_id, &customer[c_index]);
			orders_num++;
			cout << "Order Created Successfully!" << endl;
		}

		else if (choice == 4) {
			if (orders_num == 0) {
				cout << "No orders created yet...Please create an order first." << endl;
				continue;
			}
			int o_index;
			string item_name;
			double item_price;
			int item_quantity;
			cout << "Select Order by Index (0 to " << orders_num - 1 << "): ";
			while (!(cin >> o_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (o_index < 0 || o_index >= orders_num) {
				cout << "Invalid Order Index!" << endl;
				continue;
			}
			cout << "Enter Item Name: ";
			cin >> item_name;
			cout << "Enter Item Price: ";
			while (!(cin >> item_price)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter number for price: ";
			}
			cout << "Enter Item Quantity: ";
			while (!(cin >> item_quantity)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer for quantity: ";
			}
			FoodItem new_item(item_name, item_price, item_quantity);
			order[o_index] += new_item;
			cout << "Item Added Successfully!" << endl;
		}

		else if (choice == 5) {
			if (orders_num == 0) {
				cout << "No orders created yet...Please create an order first." << endl;
				continue;
			}
			if (drivers_num == 0) {
				cout << "No drivers registered yet...Please register a driver first." << endl;
				continue;
			}
			int o_index, d_index;
			cout << "Select Order by Index (0 to " << orders_num - 1 << "): ";
			while (!(cin >> o_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (o_index < 0 || o_index >= orders_num) {
				cout << "Invalid Order Index!" << endl;
				continue;
			}
			cout << "Select Driver by Index (0 to " << drivers_num - 1 << "): ";
			while (!(cin >> d_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (d_index < 0 || d_index >= drivers_num) {
				cout << "Invalid Driver Index!" << endl;
				continue;
			}
			order[o_index].assign_driver(&driver[d_index]);
			cout << "Driver Assigned Successfully!" << endl;
		}

		else if (choice == 6) {
			if (orders_num == 0) {
				cout << "No orders created yet...Please create an order first." << endl;
				continue;
			}
			int o_index, status_choice;
			cout << "Select Order by Index (0 to " << orders_num - 1 << "): ";
			while (!(cin >> o_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (o_index < 0 || o_index >= orders_num) {
				cout << "Invalid Order Index!" << endl;
				continue;
			}
			cout << "Select New Status: 1. PENDING 2. PREPARING 3. OUT_FOR_DELIVERY 4. DELIVERED 5. CANCELLED: ";
			while (!(cin >> status_choice)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer for status: ";
			}
			switch (status_choice) {
			case 1:order[o_index].update_status(OrderStatus::PENDING);
				break;
			case 2:order[o_index].update_status(OrderStatus::PREPARING);
				break;
			case 3:order[o_index].update_status(OrderStatus::OUT_FOR_DELIVERY);
				break;
			case 4:order[o_index].update_status(OrderStatus::DELIVERED);
				break;
			case 5:order[o_index].update_status(OrderStatus::CANCELLED);
				break;
			default:cout << "Invalid Status Choice!" << endl;
				continue;
			}
			cout << "Order Status Updated Successfully!" << endl;
		}

		else if (choice == 7) {
			if (orders_num == 0) {
				cout << "No orders created yet...Please create an order first." << endl;
				continue;
			}
			int o_index;
			cout << "Select Order by Index (0 to " << orders_num - 1 << "): ";
			while (!(cin >> o_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (o_index < 0 || o_index >= orders_num) {
				cout << "Invalid Order Index!" << endl;
				continue;
			}
			order[o_index].display_order();
		}

		else if (choice == 8) {
			if (customers_num == 0) {
				cout << "No customers registered yet...Please register a customer first." << endl;
				continue;
			}
			int c_index;
			cout << "Select Customer by Index (0 to " << customers_num - 1 << "): ";
			while (!(cin >> c_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (c_index < 0 || c_index >= customers_num) {
				cout << "Invalid Customer Index!" << endl;
				continue;
			}
			customer[c_index].display_info();
		}

		else if (choice == 9) {
			if (drivers_num == 0) {
				cout << "No drivers registered yet...Please register a driver first." << endl;
				continue;
			}
			int d_index;
			cout << "Select Driver by Index (0 to " << drivers_num - 1 << "): ";
			while (!(cin >> d_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (d_index < 0 || d_index >= drivers_num) {
				cout << "Invalid Driver Index!" << endl;
				continue;
			}
			driver[d_index].display_info();
		}

		else if (choice == 10) {
			if (orders_num < 2) {
				cout << "Not enough orders to compare...Please create more orders first." << endl;
				continue;
			}
			int o1_index, o2_index;
			cout << "Select First Order by Index (0 to " << orders_num - 1 << "): ";
			while (!(cin >> o1_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (o1_index < 0 || o1_index >= orders_num) {
				cout << "Invalid Order Index!" << endl;
				continue;
			}
			cout << "Select Second Order by Index (0 to " << orders_num - 1 << "): ";
			while (!(cin >> o2_index)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer index: ";
			}
			if (o2_index < 0 || o2_index >= orders_num) {
				cout << "Invalid Order Index!" << endl;
				continue;
			}
			order[o1_index] > order[o2_index];
		}

		else if (choice == 11) {
			cout << "Total Users: " << User::get_total_users() << endl;
			cout << "Total Orders: " << Order::get_total_orders() << endl;
		}

		else if (choice == 12) {
			if (orders_num == 0) {
				cout << "No orders to save." << endl;
			}
			else {
				Order* ptrs[10];
				for (int i = 0; i < orders_num; i++) ptrs[i] = &order[i];
				save_completed_orders(ptrs, orders_num);
			}
		}
		else if (choice == 13) {
			if (drivers_num == 0) {
				cout << "No drivers to save." << endl;
			}
			else {
				Delivery_Driver* dptrs[10];
				for (int i = 0; i < drivers_num; i++) dptrs[i] = &driver[i];
				save_driver_stats(dptrs, drivers_num);
			}
		}

		else if (choice == 14) {
			if (orders_num == 0) {
				cout << "No orders to save to binary." << endl;
			}
			else {
				Order* ptrs[10];
				for (int i = 0; i < orders_num; i++) ptrs[i] = &order[i];
				save_orders_to_binary(ptrs, orders_num);
			}
		}

		else if (choice == 15) {
			cout << "Enter record position (0-based): ";
			int pos;
			while (!(cin >> pos)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid input. Enter integer position: ";
			}
			load_order_by_position(pos);
		}

		else if (choice == 16) {
			binary_file_statistics();
		}

	} while (choice != 17);

	cout << "Exiting system...\nBye Bye" << endl;

}
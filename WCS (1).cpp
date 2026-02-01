#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <sstream>
#include <string>
#include <cstdlib>
using namespace std;

//Day 1: Structs

struct Product
{
    int productID;
    char name[50];
    int quantity;
    float price;
    char location[100];

    Product* next;
};

struct Transaction
{
	int productID;
	int changeQty;
	char type[10];
	Transaction* next;
};

Product* head = NULL;
Product* Tail = NULL;
Transaction* tHead = NULL;

void mainMenu();
void crudMenu();
void addProduct();
void viewProducts();
void updateProduct();
void deleteProduct();

Product* searchProduct(int id);
bool isDuplicateID(int id);

void clearScreen();
void pauseScreen();
void drawLine();
void printHeader(const char* title);

void stockMenu();
void stockIn();
void stockOut();
void viewTransactions();
void logTransaction(int id, int qty, const char* type);

void saveProductsToFile();
void loadProductsFromFile();
void saveTransactionsToFile();
void loadTransactionsFromFile();

void reportMenu();
void reportTotalProducts();
void reportLowStock();
void reportInventoryValue();
void reportByLocation();

int main()
{
    
    loadProductsFromFile();
    loadTransactionsFromFile();
    
    mainMenu();
    
    saveProductsToFile();
    saveTransactionsToFile();
    return 0;
}

//Main Menu Structure

void mainMenu()
{
    int choice = -1;
    while (choice != 0)
{
        system("cls");
        system("color A");

        cout<<"=================================================\n";
        cout<<"         Warehouse Stock Control System        "<<endl;
        cout<<"=================================================\n";
		cout<<"\n1. Add Product"<<endl;
        cout<<"\n2. View Product"<<endl;
        cout<<"\n3. Update Product"<<endl;
        cout<<"\n4. Delete Product"<<endl;
        cout<<"\n5. Stock In / Stock Out"<<endl;
        cout<<"\n6. Report"<<endl;
        cout<<"\n7. Exit (press 0)"<<endl;
        
        cout<<"Enter Choice: "<<endl;
        cin>>choice;
        
        switch(choice)
        {
        	case 1:
        		crudMenu();
        		break;
        	case 2:
        		viewProducts();
        		break;
        	case 3:
        		updateProduct();
        		break;
        	case 4:
        		deleteProduct();
        		break;
        	case 5:
        		stockMenu();
        		break;
        	case 6:
        		reportMenu();
        		break;
        	case 0:
        		cout<<"\nExiting Program"<<endl;
        		break;
        	default:
        		cout<<"\nInvalid Choice";
		}
	
    }
}


void printSpacer(int n)
{
    for(int i=0;i<n;i++)
        cout<<"\n";
}

// CRUD MENU (for direct testing ) 
void crudMenu()
{
	int choice= -1;

	while(choice !=0)
	{
		clearScreen();
		printHeader("                  PRODUCT MANAGEMENT");
		cout<<"1. Add Product"<<endl;
		cout<<"2. View Product(s)"<<endl;
		cout<<"3. Update Products"<<endl;
		cout<<"4. Delete Product"<<endl;
		cout<<"0. Return to Main Menu"<<endl;
		drawLine();
		cout<<"Enter Choice: ";
		cin>> choice;
		
		switch(choice)
		{
			case 1:
				addProduct();
				break;
			case 2:
				viewProducts();
				break;
			case 3:
				updateProduct();
				break;
			case 4:
				deleteProduct();
				break;
			case 0:
				cout<<"\nReturning to Main Menu"<<endl; pauseScreen();
				break;
			default:
				cout<<"\nInvalid"<<endl;
				pauseScreen();
		}
	}
}
// Adding Product
void addProduct()
{
	int quantity;
		clearScreen();
		printHeader("                  ADD NEW PRODUCT");
		
		Product* newNode = new Product;
		if(newNode==NULL)
		{
			cout<<"Memory allocation cannot be done"<<endl;
			pauseScreen();
			return;
		}
		cout<<"Enter Product ID: ";
		cin>>newNode->productID;
		if(isDuplicateID(newNode->productID))
		{
			cout<<"\nError: Product ID already exists in Warehouse"<<endl;
			delete newNode;
			pauseScreen();
			return;
		}
		
		cin.ignore(1000, '\n');
		cout<<"Enter Product Name: ";
		cin.getline(newNode->name,50);
		
		cout<<"Enter Quantity: ";
		cin>>newNode->quantity;
		
		if(quantity <= 0) {
    cout << "Quantity must be positive!" << endl;
    pauseScreen();
    return;
}
		
		cout<<"Enter Price: ";
		cin>>newNode->price;
		
		cin.ignore(1000, '\n');
		cout<<"Enter Location: ";
		cin.getline(newNode->location,100);
		
		newNode->next = NULL;
		
		if(head==NULL)
		{
			head= Tail = newNode;
		}
		else
		{
		Tail->next = newNode;
		Tail = newNode;
	}
	
	cout<<"\nProduct Added Successfully"<<endl;
	pauseScreen();
}

// View Product
void viewProducts()
{
	clearScreen();
	printHeader("                  VIEW PRODUCTS LIST");
	
	if(head==NULL)
	{
		cout<<"No Product to display!";
		pauseScreen();
		return;
	}
	Product* temp=head;
	int count = 0;
	
	cout<<left<<setw(10)<<"ID"<<setw(25)<<"Name"<<setw(10)<<"Qty"<<setw(12)<<"Price"<<setw(20)<<"Location"<<endl;
	drawLine();
	
	while(temp !=NULL)
	{
		cout<<left<<setw(10)<<temp->productID
			<<setw(25)<<temp->name
			<<setw(10)<<temp->quantity
			<<setw(12)<<temp->price
			<<setw(20)<<temp->location<<endl;
		
		temp = temp->next;
		count++;
		
		if(count % 5==0)
		{
			pauseScreen();
			clearScreen();
			printHeader("VIEW PRODUCTS - CONTINUED");
			cout<<left<<setw(10)<<"ID"<<setw(25)<<"Name"<<setw(10)<<"Qty"<<setw(12)<<"Price"<<setw(20)<<"Location"<<endl;
			drawLine();
		}
	}
	
	cout<<"\nEnd Of List"<<endl;
	pauseScreen();
}

// update Product
void updateProduct()
{
	int quantity;
	clearScreen();
	printHeader("                  UPDATE PRODUCT DETAILS");
	
	if(head==NULL)
	{
		cout<<"No Products to update!"<<endl;
		pauseScreen();
		return;
	}
	
	int id;
	cout<<"Enter Product ID to update: ";
	cin>> id;
	
	Product* target = searchProduct(id);
	if(target==NULL)
	{
		cout<<"\nProduct not found!"<<endl;
		pauseScreen();
		return;
	}
	
	cin.ignore(1000, '\n');
	cout<<"Enter New Name: ";
	cin.getline(target->name,50);
	
	cout<<"Enter New Quatity: ";
	cin>>target->quantity;
	
	if(quantity <= 0) {
    cout << "Quantity must be positive!" <<endl;
    pauseScreen();
    return;
}
	
	cout<<"Enter New Price: ";
	cin>>target->price;
	
	cin.ignore(1000, '\n');
	cout<<"Enter New Location: ";
	cin.getline(target->location,100);
	
	cout<<"\nProduct Updated Successfully";
	pauseScreen();
}

// Del Product
void deleteProduct()
{
	clearScreen();
	printHeader("                  DELETE PRODUCT");
	
	if(head==NULL)
	{
		cout<<"No products to delete!"<<endl;
		pauseScreen();
		return;
	}
	
	int id;
	cout<<"Enter Product ID to delete: ";
	cin>>id;
	
	if(head->productID == id)
	{
		Product* delNode = head;
		head = head->next;
		if(head==NULL) Tail=NULL;
		delete delNode;
		cout<<"\nSuccess! Product Deleted Successfully.";
		pauseScreen();
		return;
	}
	
	Product* prev = head;
	Product* curr = head->next;
	while(curr !=NULL)
	{
		if(curr->productID == id)
		{
			prev->next = curr->next;
			if(curr==Tail) Tail=prev;
			delete curr;
			cout<<"\nSuccess! Product Deleted Successfully. ";
			pauseScreen();
			return;
		}
		prev = curr;
		curr = curr->next;
	}
	
	cout<<"\nProduct Not Found ";
	pauseScreen();
}
	
// Search Product
Product* searchProduct(int id)
{
	Product* temp = head;
	while(temp!=NULL)
	{
		if(temp->productID==id)
		return temp;
		temp=temp->next;
	}
	return NULL;
}


bool isDuplicateID(int id)

{
	Product* temp = head;
	while(temp!=NULL)
	{
		if(temp->productID==id) return true;
		temp=temp->next;
	}
	return false;
}

void clearScreen()
{
	system("cls");
	system("color A");
}

void pauseScreen()
{
	cout<<"\nPress any key to continue..";
	system("pause");
}

void drawLine()
{
	cout<<"------------------------------------------------------------"<<endl;
}
	
void printHeader(const char* title)
{
	cout<<"============================================================="<<endl;
	cout<<" "<<title<<"\n";
	cout<<"=============================================================\n"<<endl;
}

void viewProductFiltered(){
	int choice;
	cout<<"Filter Products ?\n1. All\n2. Low Stock (<10)\nEnter choice: ";
	cin>> choice;
	Product* temp = head;
	cout<< left<<setw(10)<<"ID"<<setw(25)<<"Name"<<setw(10)<<"Qty"<<setw(12)<<"Price"<<setw(20)<<"Location\n";
	drawLine();
	while(temp)
	{
		if(choice==1 || (choice==2 && temp->quantity<10)){
			cout<<left<<setw(10)<<temp->productID
				<<setw(25)<<temp->name
				<<setw(10)<<temp->quantity
				<<setw(12)<<temp->price
				<<setw(20)<<temp->location<<endl;
		}
		temp = temp->next;
	}
	pauseScreen();
}

// Stock Menu
void stockMenu()
{
	int choice = -1;
	while(choice !=0)
	{
		clearScreen();
		printHeader("STOCK MANAGEMENT");
		
		cout<<"1. Stock In"<<endl;
		cout<<"2. Stock Out"<<endl;
		cout<<"3. View Transaction"<<endl;
		cout<<"4. Back to Main Menu"<<endl;
		drawLine();
		cout<<"Enter Choice: ";
		cin>>choice;
		
		switch(choice)
		{
			case 1:
				stockIn();
				break;
			case 2:
				stockOut();
				break;
			case 3:
				viewTransactions();
				break;
			case 4:
				return;
			default:
				cout<<"\nInvalid Choice";
				pauseScreen();
		}
	}
}

//Stock In
void stockIn()
{
	clearScreen();
	printHeader("STOCK IN");
	
	int id, qty;
	cout<<"Enter Product ID: ";
	cin>>id;
	
	Product* p = searchProduct(id);
	if(p == NULL)
	{
		cout<<"\nProduct not found!!"<<endl;
		pauseScreen();
		return;
	}
	
	cout<<"Enter Quantity of Product to ADD: ";
	cin>>qty;
	
	if(qty <= 0)
	{
		cout<<"Invalid quantity ( Quantity less than 0 cannot be add )";
		pauseScreen();
		return;
	}
	
	p->quantity += qty;
	logTransaction(id, qty, "IN" );
	
	cout<<"\n Stock updates Successfully!"<<endl;
	pauseScreen();
}

//Stock Out
void stockOut()
{
    clearScreen();
    printHeader("STOCK OUT");

    int id, qty;
    cout<<"Enter Product ID: ";
    cin>>id;

    Product* p = searchProduct(id);
    if(p == NULL)
    {
        cout<<"\nProduct not found!";
        pauseScreen();
        return;
    }

    cout<<"Enter Quantity to REMOVE: ";
    cin>>qty;

    if(qty <= 0 || qty > p->quantity)
    {
        cout<<"\nInvalid quantity or insufficient stock!";
        pauseScreen();
        return;
    }

    p->quantity -= qty;
    logTransaction(id, qty, "OUT");

    cout<<"\nStock updated successfully!";
    pauseScreen();
}

// Transaction
void logTransaction(int id, int qty, const char* type)

{
    Transaction* t = new Transaction;
    t->productID = id;
    t->changeQty = qty;
    strcpy(t->type, type);
    t->next = NULL;

    if(tHead == NULL)
        tHead = t;
    else
    {
        Transaction* temp = tHead;
        while(temp->next != NULL)
            temp = temp->next;
        temp->next = t;
    }
}

void viewTransactions()
{
    clearScreen();
    printHeader("STOCK TRANSACTION HISTORY");

    if(tHead == NULL)
    {
        cout<<"No transactions recorded!";
        pauseScreen();
        return;
    }

    cout<<left<<setw(15)<<"Product ID"
        <<setw(15)<<"Type"
        <<setw(15)<<"Quantity"<<endl;
    drawLine();

    Transaction* temp = tHead;
    while(temp != NULL)
    {
        cout<<left<<setw(15)<<temp->productID
            <<setw(15)<<temp->type
            <<setw(15)<<temp->changeQty<<endl;
        temp = temp->next;
    }

    pauseScreen();
}

// save product to file
void saveProductsToFile()
{
	ofstream fout("products.txt");
	Product* temp = head;
	
	while(temp !=NULL)
	{
		fout << temp->productID <<"~"
			 << temp->name<<"~"
			 << temp->quantity<<"~"
			 << temp->price <<"~"
			 << temp->location<<endl;
			 
		temp = temp->next;
	}
	fout.close();
}

//load products from file
void loadProductsFromFile()
{
	ifstream fin("products.txt");
	if(!fin)
	return;
	
	string line;
	while(getline(fin, line))
	{
		Product* temp = new Product;
		temp->next = NULL;
		
		size_t pos = 0;
		string token;
		int field = 0;
		
		while((pos = line.find("~")) != string::npos)
		{
			token = line.substr(0, pos);
			switch(field)
			{
				case 0:
					temp->productID = atoi(token.c_str());
					break;
				case 1:
					strncpy(temp->name, token.c_str(), sizeof(temp->name));
					temp->name[sizeof(temp->name)-1]= '\0';
					break;
				case 2:
					temp->quantity = atoi(token.c_str());
					break;
				case 3:
					temp->price = atof(token.c_str());
					break;
			}
			line.erase(0, pos + 1);
			field++;
		}
		strncpy(temp->location, line.c_str(), sizeof(temp->location));
		temp->location[sizeof(temp->location)-1]='\0';
		
		if(head == NULL)
			head = Tail = temp;
		else
		{
			Tail->next = temp;
			Tail = temp;
		}
		
	}
	fin.close();
}

// save transactions
void saveTransactionsToFile()
{
	ofstream fout("transactions.dat", ios::binary);
	if(!fout)
	return;
	
	Transaction* temp = tHead;
	while(temp != NULL)
	{
		fout.write((char*)temp, sizeof(Transaction));
		temp = temp->next;
	}
	fout.close();
}

//load transactions
void loadTransactionsFromFile()
{
	ifstream fin("transactions.dat", ios::binary);
	if(!fin)
	return;
	
	Transaction temp;
	while(fin.read((char*)&temp, sizeof(Transaction)))
	{
		Transaction* newNode = new Transaction;
		*newNode = temp;
		newNode->next = NULL;
		
		if(tHead == NULL)
			tHead = newNode;
		else
		{
			Transaction* t = tHead;
			while(t->next !=NULL)
			t= t->next;
			t->next= newNode;
		}
	}
	fin.close();
}

// Report Menu Function
void reportMenu()
{
	int choice = -1;
	while(choice !=0)
	{
		clearScreen();
		printHeader("         REPORT MODULE");
		
		cout<<"1. Total Products Count"<<endl;
		cout<<"2. Low Stock Report"<<endl;
		cout<<"3. Total Inventory Value"<<endl;
		cout<<"4. Location-wise Report"<<endl;
		
		drawLine();
		cout<<"Enter Choice: ";
		cin>>choice;
		
		switch(choice)
		{
			case 1:
				reportTotalProducts();
				break;
			case 2:
				reportLowStock();
				break;
			case 3:
				reportInventoryValue();
				break;
			case 4:
				reportByLocation();
				break;
			default:
				cout<<"Invalid Choice";
				pauseScreen();
		}
	}
}

void reportTotalProducts()
{
	clearScreen();
	printHeader("      TOTAL PRODUCTS REPORT");
	
	int count = 0;
	Product* temp = head;
	
	while(temp)
	{
		count++;
		temp = temp->next;
		
	}
	cout<<"Total number of Products: "<<count<<endl;
	pauseScreen();
	
}

// Low stock
void reportLowStock()
{
	clearScreen();
	printHeader("        LOW STOCK REPORT");
	
	Product* temp = head;
	bool found = false;
	
	cout<<left<<setw(10)<<"ID"<<setw(25)<<"Name"<<setw(10)<<"Qty"<<endl;
	drawLine();
	
	while(temp)
	{
		if(temp->quantity < 10)
		{
			cout<<setw(10)<<temp->productID
				<<setw(25)<<temp->name
				<<setw(10)<<temp->quantity<<endl;
			found = true;
		}
		temp = temp->next;
	}
	
	if(!found)
		cout<<"No low stock items found. "<<endl;
	pauseScreen();
}

void reportInventoryValue()
{
	clearScreen();
	printHeader("       TOTAL INVENTORY VALUE");
	
	float totalValue = 0;
	Product* temp = head;
	
	while(temp)
	{
		totalValue += temp->quantity * temp->price;
		temp = temp->next;
	}
	
	cout<<"Toatal Inventory Worth = Rs. "<<fixed<<setprecision(2)<<totalValue<<endl;
	pauseScreen();
}

void reportByLocation()
{
	clearScreen();
	printHeader("       LOCATION WISE REPORT");
	
	char loc[100];
	cin.ignore(1000, '\n');
	cout<<"Enter location keyword: ";
	cin.getline(loc,100);
	
	Product* temp = head;
	bool found = false;
	
	while(temp)
	{
	char tempLoc[100], inputLoc[100];
	strcpy(tempLoc, temp->location);
	strcpy(inputLoc, loc);
	
	if(strstr(strlwr(tempLoc), strlwr(inputLoc)))
		{
			cout<<"ID: "<<temp->productID
				<<" | "<<temp->name
				<<" | Qty: "<<temp->quantity
				<<" | Location: "<<temp->location<<endl;
			found = true;
		}
		temp = temp->next;
	}
	if(!found)
	cout<<"No Porducts found at this location."<<endl;
	pauseScreen();
}


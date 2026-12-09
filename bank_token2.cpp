include <iostream>
#include <stack>
using namespace std;

int main()
{
	stack<int> customers;
	int token;
	

	// Store token numbers of 5 served customers
	cout << "Enter token numbers of 5 served customers:" << endl;

	for (int i = 1; i <= 5; i++)
	{
	    cout << "Enter token number for customer " << i << ": ";
	    cin >> token;
	
	    customers.push(token);
	}

	// Display service history in reverse order
	cout << "\nCustomer Service History:" << endl;
	cout << "Most recently served customers first:" << endl;

	while (!customers.empty())
	{
	    cout << "Token Number: " << customers.top() << endl;
	    customers.pop();
	}

	return 0;
}

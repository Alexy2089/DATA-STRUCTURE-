include <iostream>
#include <queue>
using namespace std;

int main()
{
	queue<int> tokens;
	int choice;
	int tokenNumber = 100;


	do
	{
	    cout << "\n===== BANK TOKEN SYSTEM =====" << endl;
	    cout << "1. Issue a Token" << endl;
	    cout << "2. Display All Tokens" << endl;
	    cout << "3. Serve a Customer" << endl;
	    cout << "4. Exit" << endl;
	
	    cout << "Enter your choice: ";
	    cin >> choice;

	    switch (choice)
	    {
	        case 1:
	            tokenNumber++;
 		        tokens.push(tokenNumber);

  	            cout << "Token issued successfully!" << endl;
  	            cout << "Your token number is: "
 	                << tokenNumber << endl;
 	            break;

    	    case 2:
        	    if (tokens.empty())
        	    {
	                cout << "No customers are waiting." << endl;
	            }
	            else
	            {
	                queue<int> temp = tokens;
	
	                cout << "Waiting customer tokens:" << endl;
	
	                while (!temp.empty())
	                {
	                    cout << temp.front() << endl;
		                    temp.pop();
    	            }
    	        }
	            break;

	        case 3:
	            if (tokens.empty())
	            {
	                cout << "No customers to serve." << endl;
	            }
	            else
	            {
	                cout << "Serving customer with token number: "
	                     << tokens.front() << endl;
	
	                tokens.pop();
	                cout << "Customer served successfully!" << endl;
	            }
	            break;

	        case 4:
	            cout << "Exiting Bank Token System." << endl;
	            break;
	
	        default:
	            cout << "Invalid choice! Please try again." << endl;
	    }
	
	} while (choice != 4);
	
	return 0;
}

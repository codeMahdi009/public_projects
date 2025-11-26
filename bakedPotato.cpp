#include <iostream>
using namespace std;


char userChoice();		// Function prototype to get a 'yes' or 'no' from the user
void toppingsMenu (int &toppingChoice, struct menu &cost);	// Function prototype  for toppings menu
void extrasMenu (int &extrasChoice, struct menu &cost);	// Function prototype for extras menu
struct menu {
	double price;	// stores the total price value
	menu() : price(0.0) {}	// To assign initial price to 0
};

int main () {
	double creditBalance = 0.0;	// Variable to store the users credit balance
	double costSmall = 5.0;		
	double costMedium = 8.50;	
	double costLarge = 10.25;	

	// Infinite loop for the main menu
	for (;;) { 
		int mainChoice;	
		double addCredits = 0.0;	// Variable to store the amount of credits to add
		int orderChoice;	
		struct menu cost;	// Structure to store toppings price
		int toppingCost = 0;		// Variable for user input in topping's menu function
		int extraCost = 0;			// Variable for user input in extra's menu function

			//main menu display
			cout<<"------------------------------"<<endl;
			cout << "Hot Potato" << endl;
			cout<<"------------------------------"<<endl;
			cout << "MAIN MENU" << endl;
			cout << "\t1. Add Credits " << "(current credits = " << creditBalance << ")" << endl;
			cout << "\t2. New Order" << endl;
			cout << "\t0. Exit" << "\n\n";
			cout << "Please enter a number: " ;
				cin >> mainChoice;
		//First option - Adding credits to user credit balance
		if (mainChoice == 1) {
			cout<<"------------------------------"<<endl;
			cout << "Current credits = " << creditBalance << endl;
			cout << "Would you like to add credits?" << endl;
				
				// if the user wants to add credits
				char choice = toupper(userChoice());	// Calling choice function
				if (choice == 'Y') {
					cout<<"------------------------------"<<endl;
					cout << "Please enter how many credit you would like to add to your balance: ";
					cin >> addCredits;
		
					// update the user's credit balance
					creditBalance += addCredits;
				}
				// if the user does not want to add credits
				else if (choice == 'N') {
					cout << "Back to Main menu..." << endl;	
				}
				// error response
				else {
					cout << "Invalid answer"<< endl;
				}
		}
		// Second option - Creating a new order
		if (mainChoice == 2) {
			cout<<"------------------------------"<<endl;
			cout<<"NEW ORDER - Select size \t[Current balance = "<<creditBalance<<" credits]"<<endl;
			cout<<"Please choose from the following options: "<<endl;
			cout<<"\t1. Small   ["<<costSmall<<" credits]"<<endl;
			cout<<"\t2. Medium  ["<<costMedium<<" credits]"<<endl;
			cout<<"\t3. Large   ["<<costLarge<<" credits]"<<endl;
			cout<<"\t0. Return to Main Menu"<<endl;
			cout<<"------------------------------"<<endl;
			cout<<"Please enter a number: " ;
				cin>>orderChoice;
			// Calculation of price for user's potato size
			if (orderChoice == 1) {
				cost.price += costSmall;
				cout<<"Your have selected a small baked potato"<<endl;
				cout<<"------------------------------"<<endl;
			}
			else if (orderChoice == 2) {
				cost.price += costMedium;
				cout<<"Your have selected a medium  baked potato"<<endl;
				cout<<"------------------------------"<<endl;
			}
			else if (orderChoice == 3) {
				cost.price += costLarge;
				cout<<"Your have selected a large baked potato"<<endl;
				cout<<"------------------------------"<<endl;
			}	
			else if (orderChoice == 0) {
				cout<<"Back to Main menu..."<<endl;
				break;
			}
			else if (orderChoice < 0) {
				cout<<"Invalid answer, Try again."<<endl;
			}
			// error response
			else {
				cout<<"Invalid answer"<<endl;
			}
			toppingsMenu(toppingCost, cost);	// Calling topping's function
			
			// infinity loop to allow user to add as many toppings as they like
			for (;;) {
				cout<<"Would you like to add additional toppings? "<<endl;
				char choice = toupper(userChoice());	// Calling choice function
				if (choice == 'Y') {
					toppingsMenu(toppingCost, cost);	// Calling toppings function	
				}
				else if (choice == 'N') {
					break;
				}
				// error response
				else {
					cout<<"Invalid answer"<<endl;
				}
			}

			// Infinity loop to allow user to add as many extra's as they like
			for (;;) {
			cout<<"Would you like to order anything from the Extra's menu? "<<endl;
				char choice = toupper(userChoice());	// Calling choice function
				if (choice== 'Y') {
					extrasMenu(extraCost, cost);		// Calling Extra's function
				}
				else if (choice == 'N') {
					break;
				}
				// error response
				else {
					cout<<"Invalid answer"<<endl;
				}
			}

			// Inifinity loop to allow user to add anything else they want
			for (;;) {
				cout<<"Would you like to add anything else? "<<endl;
				char choice = toupper(userChoice());	// Calling choice function
				if (choice== 'Y') {
					extrasMenu(extraCost, cost);		// Calling Extra's function
				}
				else if (choice == 'N') {
					break;
				}
				// error response
				else {
					cout<<"Invalid answer"<<endl;
				}
			}
			cout<<"------------------------------"<<endl;
			cout<<"Available Balance  = "<<creditBalance<<" credits"<<endl;
			cout<<"Order price = "<<cost.price<<" credits"<<endl;
			cout<<"------------------------------"<<endl;

			// Condition to help user add credits if insufficient
			if (cost.price > creditBalance) {
				while (creditBalance <= cost.price) {
					cout<<"You have insufficient credits available. You require "<<cost.price-creditBalance<<" credits."<<endl;
					cout<<"Would you like to add more credits?"<<endl;
					char choice = toupper(userChoice());	// Calling choice function
					if (choice == 'Y') {
						cout<<"Please enter how many credit you would like to add to your balance: ";
						cin>>addCredits;
						creditBalance += addCredits;	// Adds credits to existing counter
					}
					else if (choice == 'N') { 
						cout<<"Back to main menu..."<<endl;	
						break;
					}
					// error response
					else {
						cout<<"Invalid answer"<<endl;
					}
				}
			}
			if (creditBalance >= cost.price) {
        				cout << "Sufficient credits, Order Proceeding..." << endl;
					creditBalance -= cost.price;
					cout<<"Your new balance = "<<creditBalance<<" credits"<<endl;
					cout<<"------------------------------"<<endl;
   			}
			cout<<"Would you like to place another order?"<<endl;
			char choice = toupper(userChoice());	// Calling choice function
				if (choice == 'Y') {
					cout<<"Back to main menu..."<<endl;	
				}
				else if (choice == 'N') {
					cout<<"Thank you, Goodbye!"<<endl;
					break;
				}
				// error response
				else {
					cout<<"Invalid answer"<<endl;
				}
		}
		// Last option - exit program
		if (mainChoice == 0) {
			break;// Exits infinity loop and ends the program
		} 
		// error response
		if (mainChoice < 0) {
			cout<<"Invalid number, Try again..."<<endl;
		}
	} 
}

// Function that prompts the user to enter 'Y' for yes or 'N' for no
char userChoice () {
	char a;		// Variable to store user response
	cout << "Please enter 'Y' for yes and 'N' for no: ";
	cin >> a;
	return a;	// Return user response
}

// Function to output toppings list and get users choice
void toppingsMenu (int &toppingChoice, struct menu &cost) {
	
	// Variables to assign topping prices
	double cheeseP = 1.00;	
	double butterP = 0.40;	
	double garlicP = 0.50;	
	double beansP = 0.75;	
	double curryP = 1.20;	
	double mushroomsP = 0.80;	
	double onionP = 0.40;	
	double extraP = 1.50;	
	
	// Toppings menu layout
	cout<<"\t1. Cheese		["<<cheeseP<<" credits]"<<endl;
	cout<<"\t2. Butter		["<<butterP<<" credits]"<<endl;
	cout<<"\t3. Garlic Butter	["<<garlicP<<" credits]"<<endl;
	cout<<"\t4. Beans		["<<beansP<<" credits]"<<endl;
	cout<<"\t5. Curry Sauce		["<<curryP<<" credits]"<<endl;
	cout<<"\t6. Mushrooms		["<<mushroomsP<<" credits]"<<endl;
	cout<<"\t7. Onions		["<<onionP<<" credits]"<<endl;
	cout<<"\t8. Extra Cheese	["<<extraP<<" credits]"<<endl;
	cout<<"\t0. Return to Main menu"<<endl;
	cout<<"------------------------------"<<endl;
	cout<<"Please enter a number: ";
		cin>>toppingChoice;
		// Switch case condition for adding toppings price list 
		switch(toppingChoice) {
		case 1:
			cost.price += cheeseP;
			cout<<"You have added cheese to your baked potato.";
			break;		
		case 2:
			cost.price +=  butterP;
			cout<<"You have added butter to your baked potato.";
			break;	
		case 3:
			cost.price += garlicP;
			cout<<"You have added garlic butter to your baked potato.";
			break;	
		case 4:
			cost.price += beansP;
			cout<<"You have added beans to your baked potato.";
			break;	
		case 5:
			cost.price += curryP;
			cout<<"You have added curry sauce to your baked potato.";
			break;	
		case 6:
			cost.price += mushroomsP;
			cout<<"You have added mushrooms to your baked potato.";
			break;
		case 7:
			cost.price += onionP;
			cout<<"You have added onions to your baked potato.";
			break;	
		case 8:
			cost.price += extraP;
			cout<<"You have added extra cheese to your baked potato.";
			break;	
		case 0:
			cout<<"Back to Main menu..."<<endl;
			break;	
		default:		
			cout<<"Invalid answer"<<endl;
		}
		cout<<"Your current price is: "<<cost.price<<" credits.\n";
		cout<<"------------------------------"<<endl;
}

// Function to output menu list and get users choice
void extrasMenu (int &extrasChoice, struct menu &cost) {
	
	// Variables to assign  extra's prices 
	double saladP = 1.50;	
	double hotdogP = 4.00;	
	double drinkP = 1.20;	
	double waterP = 0.80;	
	double teaP = 1.00;	
	double coffeeP = 1.20;	
	
	// Extra's menu layout
	cout<<"\t1. Salad Box			["<<saladP<<" credits]"<<endl;
	cout<<"\t2. Hot Dog			["<<hotdogP<<" credits]"<<endl;
	cout<<"\t3. Can of Fizzy Drink		["<<drinkP<<" credits]"<<endl;
	cout<<"\t4. Bottle of Water		["<<waterP<<" credits]"<<endl;
	cout<<"\t5. Tea				["<<teaP<<" credits]"<<endl;
	cout<<"\t6. Coffee			["<<coffeeP<<" credits]"<<endl;
	cout<<"\t0. Return to Main menu"<<endl;
	cout<<"------------------------------"<<endl;
	cout<<"Please enter a number: ";
		cin>>extrasChoice;
		// Switch case condition for adding toppings price list
		switch(extrasChoice) {
		case 1:
			cost.price += saladP;
			cout<<"You have added Salad Box to your baked potato.";
			break;		
		case 2:
			cost.price +=  hotdogP;
			cout<<"You have added Hot Dog to your baked potato.";
			break;	
		case 3:
			cost.price += drinkP;
			cout<<"You have added Can of Fizzy Drink to your baked potato.";
			break;	
		case 4:
			cost.price += waterP;
			cout<<"You have added Bottle of water to your baked potato.";
			break;	
		case 5:
			cost.price += teaP;
			cout<<"You have added Tea to your baked potato.";
			break;	
		case 6:
			cost.price += coffeeP;
			cout<<"You have added Coffee to your baked potato.";
			break;
		case 0:
			cout<<"Back to Main menu..."<<endl;
			break;	
		default:		
			cout<<"Invalid answer"<<endl;
		}
		cout<<"Your current price is: "<<cost.price<<" credits.\n";
		cout<<"------------------------------"<<endl;
}

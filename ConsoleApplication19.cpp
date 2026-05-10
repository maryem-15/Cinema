#include <iostream> 
using namespace std;
#include <string>
#include <fstream>
class customer {
private:

	string name;
	string email;
	
public:
	
	void setname(string n) {
		name = n;
	}
	void setemail(string e) {
		email = e;
	}



	string  getname() const { return name; }
	string getemail() const { return email; }
	
		

		void saveToFile(fstream& file) {
			//fstream file(filename, ios::out);  // ios::out for writing
			if (file) {
				file << name << endl;
				file << email << endl;
			}
		}

		void loadFromFile(fstream &file) {
			//fstream file(filename, ios::in);   // ios::in for reading
			if (file) {
				getline(file, name);
				getline(file, email);
			}
		}
	
};

class Seats {
private:
	const int ROWS = 9;
	const int COLS = 9;
	int seatArray[9][9];
	int prices[9][9];

public:

	Seats() {
		for (int i = 0;i < 9;i++) {
			for (int j = 0;j < 9;j++) {

				seatArray[i][j] = 0;
				prices[i][j] = 100 - i * 10;
			}
		}

	}
	void displaySeats() {


		for (int col = 1; col <= COLS; ++col) {
			cout << " " << col << " ";  // Adds spacing between numbers
		}
		cout << "\n";

		// Print each row
		for (int row = 0; row < ROWS; ++row) {
			cout << static_cast<int>(1 + row) << " ";
			for (int col = 0; col < COLS; ++col) {
				if (seatArray[row][col] == 1) {
					cout << "[X]";
				}
				else {
					cout << "[ ]";
				}
			}
			cout << "($" << prices[row][0] << ")" << "\n";
		}



	}

	bool bookSeat(int row, int col)
	{
		bool res = false;
		if (row < 9 && col < 9 && seatArray[row][col] == 0) {
			seatArray[row][col] = 1;
			res = true;
		}
		return res;
	}




	bool freeSeat(int row, int col) {
		bool res = false;
		if (row < 9 && col < 9 && seatArray[row][col] == 1) {
			seatArray[row][col] = 0;
			res = true;
		}
		return res;

	}

	bool isAvailable(int row, int col) {
		bool res = false;
		if (row < 9 && col < 9 && seatArray[row][col] == 0) {

			res = true;
		}
		return res;
	}

	int  getPrice(int row, int col) {
		int res = 0;
		if (row < 9 && col < 9) {

			res = prices[row][col];
		}
		return res;
	}
	void saveToFile(fstream &file) const { //const string &filename
		//fstream file(filename, ios::out);
		for (int i = 0; i < ROWS; i++) {
			for (int j = 0; j < COLS; j++) {
				file << seatArray[i][j] << " ";
			}
			file << endl;
		}
	}

	void loadFromFile(const string&filename) {
		fstream file(filename, ios::in);
		for (int i = 0; i < ROWS; i++) {
			for (int j = 0; j < COLS; j++) {
				file >> seatArray[i][j];
			}
		}
	}

};

enum Genre {
	ACTION,
	COMEDY,
	DRAMA,
	HORROR
};
class Movie {
private:
	string movie;
	Genre genre;  
	
	int relaseyear;
	float duration;
	float startingtime;
	Seats seats;
	int tickets ;
	int ticketCount[9];       
	float ticketMoney[9];

public:
	Movie(string m , Genre g , int d, float du , float s){
		movie = m;
		relaseyear = d;
		genre = g;
		startingtime = s;
		duration = du;

	}

	string genreName(Genre g) const {
		switch (g) {
		case ACTION: return "Action";
		case COMEDY: return "Comedy";
		case DRAMA: return "Drama";
		case HORROR: return "Horror";
		default: return "Unknown";
		}
	}
	void Display(int num) const {
		cout << "(" << num << ") " << movie << ":" << genreName(genre)
			<< ": " << relaseyear << ": " << duration << ": " << startingtime << endl;
	}

	void DisplaySeats() {
		seats.displaySeats();
	}

	void bookSeat(int row, int col) {
		seats.bookSeat(row, col);
		
			
			///	int price = seats.getPrice(row, col);
				//sellTicket(price);
			
			
		
		
	}

	void cancelSeat(int row, int col) {
		seats.freeSeat(row, col);
	}

	string getMovie() const { return movie; }
	Genre getGenre() const { return genre; }
	int getDate() const { return relaseyear; }
	float getDue() const { return duration; }
	float getstart()const{return startingtime;
}
	////void sellTicket(int price) {
	//	int index = (100 - price) / 10; // Convert price to array index
	//	if (index >= 0 && index < 9) {
	//		ticketCount[index]++;
	//		ticketMoney[index] += price;
	//	}
	//}
	///void generateReport() {
	//	cout << "=== " << movie << " Report ==="<<endl;
	//	cout << "Genre: " << getGenre()<<endl;
	//	cout << "Year: " << relaseyear<<endl;
	//	cout << "Duration: " << duration << " hours"<<endl;

	//	cout << "Ticket Sales:"<<endl;
	//	cout << "Price Number Money"<<endl;
	//	

	//	int totalTickets = 0;
	//	int totalMoney = 0;

		/*for (int i = 0; i < 9; i++) {
			int price = 100 - (i * 10);
			if (ticketCount[i] > 0) {
				cout << "\n$" << price << "\t" << ticketCount[i]
					<< "\t$" << ticketMoney[i];
					totalTickets += ticketCount[i];
					for (int i = 0; i < 9; i++) {
						int price = 100 - (i * 10);
						if (ticketCount[i] > 0) {
							cout << "\n$" << price << "\t" << ticketCount[i]
								<< "\t$" << ticketMoney[i];
								totalTickets += ticketCount[i];
								totalMoney += ticketMoney[i];
						}
					}

					cout << "\n---------------------";
					cout << "\nTOTAL:\t" << totalTickets << "\t$" << totalMoney;
					cout << "\n=====================\n";
			}
		}*/
	

	void saveToFile(const string &filename) {
		fstream file(filename, ios::out);
		//file << movie << endl;
		//file << genreName(genre) << endl;  // Using your existing function
		//file << relaseyear << endl;
		//file << duration << endl;
		seats.saveToFile(file);
	}

	void loadFromFile(const string &filename) {
		fstream file(filename, ios::in);
		//getline(file, movie);

		//string genreStr;
		//getline(file, genreStr);

		//// Convert string back to enum
		//if (genreStr == "Action") genre = ACTION;
		//else if (genreStr == "Comedy") genre = COMEDY;
		//else if (genreStr == "Drama") genre = DRAMA;
		//else if (genreStr == "Horror") genre = HORROR;
		//else genre = ACTION;  // Default value

		//file >> relaseyear >> duration;
		//file.ignore();  // Skip newline

		seats.loadFromFile(filename);
	}
};

//void showReports(Movie* movies, int count) {
//	cout << "\nMOVIE REPORTS\n";
//	cout << "============\n";
//	for (int i = 0; i < count; i++) {
//		movies[i].generateReport();
//	}
//}

void DisplayMovies(Movie* movies, int num) {
	for (int i = 0;i < num;i++) {
		movies[i].Display(i+1);
	}


}

//

class Reservation {
private:
	/*int orderId;*/
	customer Customer;
	Movie* movie;

	int seatRows[9];
	int seatCols[9];
	int seatCount = 0;
	int totalCost=0;
	int prices[9];
	int id;
	//string email;

public:
	//Re/*servation() {


	void setReservation(int i, customer cust, Movie* m) {
		id = i;
		Customer = cust;
		movie = m;
		//email = cust.getemail();


	}
	
	void addSeat(int row, int col, int price) {
		seatRows[seatCount] = row;
		seatCols[seatCount] = col;
		prices[seatCount] = price;
		seatCount++;

	}
	int gettotalcost() {
		totalCost = 0;
		for (int i = 0;i < seatCount;i++) {
			totalCost += prices[i];
		}
		return totalCost;
	}
	void cancelSeat(int row, int col) {
		movie->cancelSeat(row, col);
	}
	void cancelAll() {
		for (int i = 0;i < seatCount;i++) {
			cancelSeat(seatRows[i], seatCols[i]);
			prices[i] = 0;

		}
		seatCount = 0;
		totalCost = 0;
	}
	void displayReservation() {
		cout << "order id = " << id <<endl<< "film name: " << movie->getMovie() << endl << " name : " << Customer.getname() << endl << "email :" << Customer.getemail() << endl;

		for (int i = 0;i < seatCount;i++) {
			cout << "seat (" << seatRows[i] + 1 << "," << seatCols[i] + 1 << ")" << "price: " << prices[i] << endl;

		}
		cout << "totalcost : " << totalCost << endl;

	}
	void cancelSpecificSeat(int row, int col) {
		
		cancelSeat(row, col);

		
		for (int i = 0; i < seatCount; i++) {
			if (seatRows[i] == row && seatCols[i] == col) {
	
				for (int j = i; j < seatCount - 1; j++) {
					seatRows[j] = seatRows[j + 1];
					seatCols[j] = seatCols[j + 1];
					prices[j] = prices[j + 1];
				}
				seatCount--;
				break;
			}
		}
		
		totalCost = gettotalcost();
	}
	int getid() {
		return id;
	}
	string getemail() {
		return Customer.getemail();//email;
	}
	void saveToFile(fstream &file) {
		//fstream file(filename, ios::out);
		file << id << endl;
		Customer.saveToFile(file);
		file << movie->getMovie() << endl;
		file << seatCount << endl;
		for (int i = 0; i < seatCount; i++) {
			file << seatRows[i] << " " << seatCols[i] << " " << prices[i] << endl;
		}
	}

	void loadFromFile(fstream &file, Movie* movies, int movieCount) {
		//fstream file(filename, ios::in);
		file >> id;
		file.ignore();
		Customer.loadFromFile(file);
		string movieName;
		getline(file, movieName);

		for (int i = 0; i < movieCount; i++) {
			if (movies[i].getMovie() == movieName) {
				movie = &movies[i];
				break;
			}
		}

		file >> seatCount;
		file.ignore();
		for (int i = 0; i < seatCount; i++) {
			file >> seatRows[i] >> seatCols[i] >> prices[i];
			movie->bookSeat(seatRows[i], seatCols[i]);
		}
		totalCost = gettotalcost();
	}
};


class Reservations {
private:
	Reservation* list;
	int count = 0;
public:
	Reservations() {

		list = new Reservation[243];
	}

	void addReservation(Reservation* R) {
		list[count++] = *R;

	}

	void displayreservation(int id) {
		for (int i = 0;i < count;i++) {
			if (list[i].getid() == id) {
				list[i].displayReservation();
			}
		}
	}
	bool checkemail(string email) {
		bool check = false;
		for (int i = 0;i < count;i++) {
			string resMail = list[i].getemail();
			if (resMail == email) {
				check = true;
				break;
			}

		}
		return check;

	}
	int getCount() const { return count; }
	Reservation& getReservation(int index) { return list[index]; }

	void caneclReservation(int id) {
		for (int i = 0;i < count;i++) {
			if (list[i].getid() == id) {
				list[i].cancelAll();
			}
		}
	}
	void sepecific_cancelation(int id, int row, int col) {
		for (int i = 0; i < count; i++) {
			if (list[i].getid() == id) {
				list[i].cancelSpecificSeat(row - 1, col - 1); // Adjust to 0-based index
			}
		}
	}
	void saveToFile(fstream &file) {
		//fstream file(filename, ios::out);
		file << count << endl;
		for (int i = 0; i < count; i++) {
			list[i].saveToFile(file);
		}
	}

	void loadFromFile(fstream  &file, Movie* movies, int movieCount) {
		//fstream file(filename, ios::in);
		file >> count;
		file.ignore();
		for (int i = 0; i < count; i++) {
			list[i].loadFromFile(file, movies, movieCount);
		}
	}

	


};

void saveAllData(Movie* movies, int movieCount, Reservations& RS) {
	//fstream movieFile("C:\\project semester 2\\movies.txt", ios::out);
	//if (movieFile.is_open()) {
	//	movieFile << movieCount << endl;  // Save number of movies first
	//	for (int i = 0; i < movieCount; i++) {
	//		movies[i].saveToFile("C:\\project semester 2\\movie_" + to_string(i) + ".txt");
	//	}
	//	movieFile.close();
	//}

	fstream resFile("C:\\project semester 2\\reservations.txt", ios::out);
	if (resFile.is_open()) {
		RS.saveToFile(resFile);
		resFile.close();
	}
}

void loadAllData(Movie* movies, int& movieCount, Reservations& RS, int& id) {
	//fstream movieFile("C:\\project semester 2\\movies.txt", ios::in);
	//if (movieFile.is_open()) {
	//	movieFile >> movieCount;
	//	movieFile.ignore();
	//	for (int i = 0; i < movieCount; i++) {
	//		movies[i].loadFromFile("movie_" + to_string(i) + ".txt");
	//	}
	//	movieFile.close();
	//}

	fstream resFile("C:\\project semester 2\\reservations.txt", ios::in);
	if (resFile.is_open()) {
		RS.loadFromFile(resFile, movies, movieCount);
		resFile.close();

		// Fix variable name from 'Id' to 'id'
		int maxId = 100;
		for (int i = 0; i < RS.getCount(); i++) {
			if (RS.getReservation(i).getid() > maxId) {
				maxId = RS.getReservation(i).getid();
			}
		}
		id = maxId;  // Use the parameter name 'id'
	}
}


int main() {
	customer Customer;
	Reservations RS;
	Seats s;
	int price=0;
	int total=0;
	int id = 100;
	int idperson;
	Reservation* R;
	R = new Reservation;

	/*R = new Reservation;*/
	const int NUM_MOVIES = 3;
	Movie movies[NUM_MOVIES] = {
		Movie("The Matrix", DRAMA, 1999, 2.16f,5),//, "18:00", 5, 6
		Movie("Inception", ACTION, 2010, 2.28f,5),//, "21:00", 5, 6
		Movie("The Shawshank Redemption", DRAMA, 1994, 2.22f,5)//, "15:30", 5, 6
	};
	int movieCount = NUM_MOVIES;  // Add this line
	loadAllData(movies, movieCount, RS, id);
	;

	int choice;
	//Reservation* currentReservation = nullptr;

	do {
		cout << "\nCINEMA TICKET RESERVATION SYSTEM\n";
		cout << "1. Browse Movies\n";
		cout << "2. View Seats for a Movie\n";
		cout << "3. log in" << endl;
		cout << "4. Exist" << endl;
		cout << "Enter your choice: ";
		cin >> choice;

		try {
			switch (choice) {
			case 1: {
				DisplayMovies(movies, NUM_MOVIES);
				break;
			}

			case 2: {
				int movieChoice;
				DisplayMovies(movies, NUM_MOVIES);
				cout << "Select a movie (1-" << NUM_MOVIES << "): ";
				cin >> movieChoice;

				if (movieChoice < 1 || movieChoice > NUM_MOVIES) {
					throw out_of_range("Invalid movie selection");
				}

				movies[movieChoice - 1].DisplaySeats();
				break;
			}
			case 3:
			{

				
				string name, email;
				int movieChoice;
				int row, coulmn, numof;
				cin.ignore();
				cout << "Please enter your name: ";
				getline(cin, name);

				cout << "Please enter your email: ";
				getline(cin, email);

				// Basic validation
				if (name.empty()) {
					cout << "Name cannot be empty!" << endl;
					break;

				}

				if (email.find('@') == string::npos) {
					cout << "Invalid email format (missing @)" << endl;
					break;
				}


				int checking;
				checking = RS.checkemail(email);
				if (checking == 1) {



					cout << "1. Show Reservation\n";
					cout << "2. Cancel Reservation\n";
					cin >> choice;
					switch (choice) {
					case 1:{
						cout << "please enter your id: " << endl;
						cin >> idperson;
						RS.displayreservation(idperson);
						break;
					}
					{
					case 2: {
						
						
						int cancel;
						cout << "you want cancel all or 1 if all enter 0 else enter num of seats you want to cancel" << endl;
						cin >> cancel;
						cout << "please enter your id " << endl;
						cin >> idperson;
						if (cancel == 0) {
							RS.caneclReservation(idperson);
						}
						else {
							for (int i = 0;i < cancel;i++) {
								cin >> row;
								cin >> coulmn;
								RS.sepecific_cancelation(idperson, row, coulmn);
								
							}

							RS.displayreservation(idperson);

						}

					}

					}
					}
				}
				else {
					R = new Reservation;
					cout << "\nThank you, " << name
						<< ". We'll contact you at " << email << endl;



					Customer.setname(name);
					Customer.setemail(email);
					id += 1;
					DisplayMovies(movies, NUM_MOVIES);
					cout << "Select a movie (1-" << NUM_MOVIES << "): ";
					cin >> movieChoice;
					cout << "please select a seat " << endl;
					movies[movieChoice - 1].DisplaySeats();

					R->setReservation(id, Customer, &movies[movieChoice - 1]);

					cout << "enter num of seats you want 1:9:  " << endl;
					cin >> numof;
					cout << "now enter rows and cols you want : " << endl;
					if (numof < 9) {
						for (int i = 0;i < numof;i++) {
							cin >> row;
							cin >> coulmn;
							movies[movieChoice - 1].bookSeat(row - 1, coulmn - 1);

							price = s.getPrice(row - 1, coulmn - 1);
							R->addSeat(row - 1, coulmn - 1, price);
							total = R->gettotalcost();
						}
						char confirm;
						cout << "Order id : " << id << "  ,the total cost is : $ " << total << ", please confirm y / n : ";
						cin >> confirm;
						if (confirm == 'y') {
							RS.addReservation(R);
						}
						else {
							R->cancelAll();
							delete R;
						}

						break;
					}

				}
			}

			




			
			}
		}

		catch (const exception& e) {
			cerr << "Error: " << e.what() << "\n";
		}
	} while (choice <= 4);

	cout << "Thank you";
	saveAllData(movies, movieCount, RS);
}

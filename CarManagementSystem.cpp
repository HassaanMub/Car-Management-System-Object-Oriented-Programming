#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#define NOMINMAX
#include <windows.h>
#include "cars.h"
#include <fstream>
#include <sstream>
#include <limits>
using namespace std;

//GLobal Vars
const int YEAR = 2026;
const string FILE_PATH = "carMangaementCPP.txt";

class Car {
private:
    //Car Attributes
    string brand, model, color;
    int year;
    float price;
public:
    //Setters
    void setBrand(string b) { brand = b; }
    void setModel(string m) { model = m; }
    void setColor(string c) { color = c; }
    void setYear(int y) { year = y; }
    void setPrice(float p) { price = p; }
    
    //Getters
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    string getColor() const { return color; }
    int getYear() const { return year; }
    float getPrice() const { return price; }
    
    //Parameterized Constructor
    Car(string b, string m, string c, int y, float p) {
        setBrand(b);
        setModel(m);
        setColor(c);
        setYear(y);
        setPrice(p);
    }
    
    //Copy Constructor
    Car(const Car& other){
        this->brand = other.brand;
        this->model = other.model;
        this->color = other.color;
        this->year = other.year;
        this->price = other.price;
    }
};

//Transforms strings to all lowercase
string transformToLowercase(string lc){
    transform(lc.begin(), lc.end(), lc.begin(), ::tolower);
    return lc;
}
// Change Console Color
void setColor(int color){
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
    /*
    black = 0
    blue = 1
    green = 2
    cyan = 3
    red = 4
    magenta = 5
    brown = 6
    light gray = 7
    dark gray = 8
    light blue = 9
    light green = 10
    light cyan = 11
    light red = 12
    light magenta = 13
    yellow = 14
    white = 15
    */
}
class CarManager{
    
    private:
        vector<Car> cars;
    
    public:
        // Print Car Records
        void printCar(const Car& car){
            setColor(15);
            cout<<"Brand: "<<car.getBrand()<<endl;
            cout<<"Model: "<<car.getModel()<<endl;
            cout<<"Color: "<<car.getColor()<<endl;
            cout<<"Year: "<<car.getYear()<<endl;
            cout<<"Price: $"<<car.getPrice()<<endl;
            cout<<"------------\n";
            setColor(7);
        }
        // Checking if Brand is Valid
        bool isValidCar(string b){
            string lb = transformToLowercase(b);
            for(const string& brand : carBrands){
                if(lb == transformToLowercase(brand)){
                    return true;
                }
            }
            return false;
        }
        //Load From File
        void loadFromFile() {
            ifstream fin(FILE_PATH);
            string line;
            
            while (getline(fin, line)) {  
                if (line.empty()) continue;
                string b = line;
                string m, c;
                int y;
                float p;
                getline(fin, m);
                getline(fin, c);
                getline(fin, line); 
                y = stoi(line);
                getline(fin, line);
                p = stof(line);
                Car temp(b, m, c, y, p);
                cars.push_back(temp);
            }
            fin.close();
        }
        // Save To File
        void saveToFile(){
            ofstream fout(FILE_PATH);
            for(Car& car: cars){
                fout << car.getBrand() << '\n';
                fout << car.getModel() << '\n';
                fout << car.getColor() << '\n';
                fout << car.getYear() << '\n';
                fout << car.getPrice() << '\n';
                fout << '\n'; 
            }
            fout.close();
        }
        // Adding Record
        void addRecord(){
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            // Vars
            string b, m, c;
            int y;
            float p;
            
            while(true){
                cout << "Enter Brand: ";
                getline(cin, b);
                if(isValidCar(b)){
                    break;
                } else {
                    setColor(4);
                    cout<<"Invalid Brand, Enter Again!\n";
                    setColor(7);
                }
            }

            cout << "Enter Model: ";
            getline(cin, m);

            cout << "Enter Color: ";
            getline(cin, c);

            while(true){
                cout << "Enter Year: ";
                cin >> y;
                if(y <= YEAR){
                    break;
                } else {
                    setColor(4);
                    cout<<"Invalid Year, Enter Again!\n";
                    setColor(7);
                }
            }

            while(true){
                cout << "Enter Price: ";
                cin >> p;
                if(p > 0){
                    break;
                } else {
                    setColor(4);
                    cout<<"Invalid Price!\n";
                    setColor(7);
                }
            }

            //(ID, Brand, Model, Color, Year, Price)
            Car temp(b, m, c, y, p);
            cars.push_back(temp);
            return;
        }
        // Display All Records
        void showAllRec() {
            setColor(9);
            cout<<"Total Records: "<<cars.size()<<endl;
            for (int i = 0; i < cars.size(); i++) {
                printCar(cars[i]);
            }
            setColor(7);
        }
        // Editing Records
        void editRecord() {
            if(cars.empty()){
                setColor(4);
                cout<<"No Records Available\n";
                setColor(7);
                return;
            }
            string sb, sm;
            cout<<"Search Brand: ";
            cin>>sb;
            cout<<"Search Model: ";
            cin>>sm;
            //Concert Search Input to lowercase
            sb = transformToLowercase(sb);
            sm = transformToLowercase(sm);
            for(int i = 0; i < cars.size(); i++){
                //Make lowercase COPIES of stored values
                string carBrand = transformToLowercase(cars[i].getBrand());
                string carModel = transformToLowercase(cars[i].getModel());
                if(sb == carBrand && sm == carModel){
                    setColor(2);
                    cout<<"\nRecord Found! Enter New Details;\n";
                    setColor(7);
                    string nb, nm, nc;
                    int ny;
                    float np;
                    // Display Old Record
                    setColor(10);
                    cout<<"Old Brand: "<<cars[i].getBrand()<<endl;
                    cout<<"Old Model: "<<cars[i].getModel()<<endl;
                    cout<<"Old Color: "<<cars[i].getColor()<<endl;
                    cout<<"Old Year: "<<cars[i].getYear()<<endl;
                    cout<<"Old Price: "<<cars[i].getPrice()<<endl;
                    cout<<"------------\n";
                    setColor(7);
                    // Edit New Record
                    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    while(true){
                        cout << "Enter New Brand: ";
                        getline(cin, nb);
                        if(isValidCar(nb)){
                            break;
                        } else {
                            setColor(4);
                            cout<<"Invalid Brand, Enter Again!\n";
                            setColor(7);
                        }
                    }

                    cout<<"Enter New Model: ";
                    cin>>nm;

                    cout<<"Enter New Color: ";
                    cin>>nc;

                    while(true){
                        cout << "Enter New Year: ";
                        cin >> ny;
                        if(ny <= YEAR){
                            break;
                        } else {
                            setColor(4);
                            cout<<"Invalid Year, Enter Again!\n";
                            setColor(7);
                        }
                    }
                    while(true){
                        cout << "Enter New Price: ";
                        cin >> np;
                        if(np > 0){
                            break;
                        } else {
                            setColor(4);
                            cout<<"Invalid Price!\n";
                            setColor(7);
                        }
                    }
                    //Replace with New Values
                    cars[i].setBrand(nb);
                    cars[i].setModel(nm);
                    cars[i].setColor(nc);
                    cars[i].setYear(ny);
                    cars[i].setPrice(np);
                    setColor(2);
                    cout<<"\nRecord Updated!\n";
                    setColor(7);
                    return;
                }
            }
            setColor(4);
            cout<<"Record Not Found!\n";
            setColor(7);
        }
        // Searching Records
        void searchRecord(){
            string sb, sm;
            // Search by Brand and Model
            cout<<"Enter Brand: ";
            cin>>sb;
            cout<<"Enter Model: ";
            cin>>sm;

            //Converting Input to Lowercase
            sb = transformToLowercase(sb);
            sm = transformToLowercase(sm);

            bool found = false; // Flag Variable
            for(int i = 0; i < cars.size(); i++){
                // Making Copies of Stored Values then Converting to Lowercase
                string carBrand = transformToLowercase(cars[i].getBrand()); 
                string carModel = transformToLowercase(cars[i].getModel());
                if(sb == carBrand && sm == carModel){
                    if(!found){
                        setColor(2);
                        cout<<"\nRecord Found!\n";
                        setColor(7);
                    }
                    printCar(cars[i]);
                    found = true;
                }
            }
            if(!found){
                setColor(4);
                cout<<"Record Not Found!\n";
                setColor(7);
            }
        }
        // Deleting Records
        void deleteRecord(){
            // Check if vector is empty
            if(cars.empty()){
                setColor(4);
                cout<<"No Records Available\n";
                setColor(7);
                return;
            }
            string sb, sm;
            // Search by Brand & Model
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            while(true){
                cout << "Enter Brand: ";
                getline(cin, sb);
                if(isValidCar(sb)){
                    break;
                } else {
                    setColor(4);
                    cout<<"Invalid Brand, Enter Again!\n";
                    setColor(7);
                }
            }
            cout<<"Enter Model: ";
            cin>>sm;
            // Converting Input to Lowercase
            sb = transformToLowercase(sb);
            sm = transformToLowercase(sm);

            for(int i = 0; i < cars.size(); i++){
                // Converting Stored Values to Lowercase
                string carBrand = transformToLowercase(cars[i].getBrand()); 
                string carModel = transformToLowercase(cars[i].getModel());

                if(sb == carBrand && sm == carModel){
                    // Display Record
                    setColor(2);
                    cout<<"\nRecord Found!\n";
                    setColor(7);
                    printCar(cars[i]);

                    // Confirmation of Deletion
                    int confirm;
                    setColor(14);
                    cout<<"Press 1 to Confirm Delete\n";
                    cout<<"Press 2 to Go Back\n";
                    cout<<"Enter Choice: ";
                    setColor(7);
                    cin>>confirm;
                    switch(confirm){
                        case 1:
                            cars.erase(cars.begin() + i);
                            setColor(2);
                            cout<<"Record Delete Successfully!\n";
                            setColor(7);
                            break;
                        case 2:
                            setColor(4);
                            cout<<"Deletion Cancelled\n";
                            setColor(7);
                            break;
                    }
                    return;
                }
            }
            setColor(4);
            cout<<"Record Not Found!\n";
            setColor(7);
        }
        // Filtering Through Records
        void filterRecords(){
            int pmax, pmin;
            string c;
            string m;
            int y1, y2;
            int ch;
            do{
                cout<<"Press 1 to Filter by Price\n";
                cout<<"Press 2 to Filter by Color\n";
                cout<<"Press 3 to Filter to Brand\n";
                cout<<"Press 4 to Filter by Model\n";
                cout<<"Press 5 to Filter by Year\n";
                cout<<"Press 6 to Go Back\n";
                cout<<"Enter Choice: ";
                cin>>ch;
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                switch(ch){
                    case 1: {
                        cout<<"Enter Min Price: ";
                        cin>>pmin;
                        cout<<"Enter Max Price: ";
                        cin>>pmax;
                        for(int i = 0; i < cars.size(); i++){
                            if(cars[i].getPrice() >= pmin && cars[i].getPrice() <= pmax){
                                printCar(cars[i]);
                            }
                        }
                        break;
                    }
                    case 2:{
                        cout<<"Enter Color: ";
                        getline(cin, c);
                        for(int i = 0; i < cars.size(); i++){
                            if(transformToLowercase(c) == transformToLowercase(cars[i].getColor())){
                                printCar(cars[i]);
                            }
                        }
                        break;
                    }
                    case 3:{
                        int nb = 0;
                        cout<<"Enter Number of Brands to Filter: ";
                        cin>>nb;
                        vector <string> fb(nb);
                        for(int j = 0; j < nb; j++){
                            while(true){
                                cout<<"Enter Brand "<<j+1<<": ";
                                getline(cin,fb[j]);
                                if(isValidCar(fb[j])){
                                    break;
                                } else {
                                    setColor(4);
                                    cout<<"Invalid Brand! Try Again\n";
                                    setColor(7);
                                }
                            }
                        }
                        for(int i = 0; i < cars.size();i++){
                            for(int j = 0; j < nb; j++){
                                if(transformToLowercase(cars[i].getBrand()) ==
                                transformToLowercase(fb[j])){    
                                    printCar(cars[i]);
                               }
                            }
                        }
                        break;
                    }
                    case 4:{
                        cout<<"Enter Model: ";
                        getline(cin, m);
                        string lm = transformToLowercase(m);
                        for(int k = 0; k < cars.size(); k++){
                            if(lm == transformToLowercase(cars[k].getModel())){
                                printCar(cars[k]);
                            }
                        }
                        break;
                    }
                    case 5:{
                        cout<<"Enter year 1: ";
                        cin>>y1;
                        cout<<"Enter year 2: ";
                        cin>>y2;
                        for(int l = 0; l < cars.size(); l++){
                            if(cars[l].getYear() >= y1 && cars[l].getYear() <= y2){
                                printCar(cars[l]);
                            }
                        }
                        break;
                    }
                    case 6:{
                        cout<<"\tMain Menu\n";
                        break;
                    }
                    default:
                        setColor(4);
                        cout<<"Invalid Choice Enter Again\n";
                        setColor(7);
                        break;
                }
            }while(ch != 6);
        }
};
int main() {
    //Local Vars
    int ch;
    CarManager manager;
    manager.loadFromFile();
    setColor(7);
    cout<<"\tWelcome To Car Showroom Management System\n";
    do {
        cout << "Press 1 to Add Record\n";
        cout << "Press 2 to Edit Record\n";
        cout << "Press 3 to View All Records\n";
        cout << "Press 4 to Search Records\n";
        cout << "Press 5 to Filter Records\n";
        cout << "Press 6 to Delete Records\n";
        cout << "Press 7 to Exit\n";
        cout << "Enter Choice: ";
        cin >> ch;
        switch (ch) {
        case 1:
            manager.addRecord();
            manager.saveToFile();
            break;
        case 2:
            manager.editRecord();
            manager.saveToFile();
            break;
        case 3:
            manager.showAllRec();
            break;
        case 4:
            manager.searchRecord();
            break;
        case 5:
            manager.filterRecords();
            break;
        case 6:
            manager.deleteRecord();
            manager.saveToFile();
            break;
        case 7:
            setColor(4);
            manager.saveToFile();
            cout<<"\nExiting...";
            setColor(7);
            break;
        default:
            setColor(4);
            cout << "Invalid Input! Try Again\n";
            setColor(7);
            break;
        }
    } while (ch != 7);
    return 0;
}
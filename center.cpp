#include <iostream>
#include <string>
#include <windows.h>
#include <stdexcept>
#include <fstream>
#include <cctype>
#include <cstdlib>
#include <vector>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <clocale>
#include <map>
using namespace std;

using Matrix = vector<vector<string>>;
        // Global Variables
template<typename val>
val user_input; // holds the user data after it has been correctly assigned to its data type

Matrix in_matrix, stat_matrix, rot_matrix, exp_matrix;
//constant variables
const int NAME = 0,STOCK = 1, PRICE = 2, EXPIRATION_DATE = 2, DATE_AND_TIME = 3;
const string INVENTORY = "../data/Inventory.txt", SOLD = "../data/Sold.txt", EXP = "../data/Expiration.txt", ROT = "../data/Expired.txt";
const string currency = " ETB";
char const KEY = 'Q';
int const min_stock = 10;
int const graph = 5;

        //Class and structure
class ConsoleColor{
public:
    static void blue(){cout<<"\033[34m";}
    static void cyan(){cout<<"\033[36m";}
    static void yellow(){cout<<"\033[33m";}
    static void green(){cout<<"\033[32m";}
    static void red(){cout<<"\033[31m";}
    static void reset_color(){cout<<"\033[0m";}
};
struct product{
    string name;
    double price;
    int stock;
};
struct log_data{
    string val1;
    string val2;
    string val3;
    string val4;
};

        //Function prototypes
    //main functions
void main_menu();
void seller();
void inventory();
void statistics();
void settings();
void help();

    //Sub functions
//Authentication functions
void password();
void encrypt(string&);


//Helper functions
void clear_screen();
void date_normalize(string &date);
void display(const Matrix&, string);
void display_graph(int, string name = "", int width = 4,int height = 10);
void exp_deduction(string, int);
void exp_name_update(string, string);
void fileset(const Matrix&, string);
void logger(log_data,string);
void memory(Matrix&, string);
void redundancy(Matrix&,string);
void remove_expired();
void sorter(Matrix&, string);
void title(string);
bool date_check(const string&);
bool deleter(string, Matrix&, string);
bool display_close_options(string name, Matrix matrix);
bool optioncheck();
int date_rating(string);
int mapper(string);
int search(string, const Matrix&);
string capitalize(string);
string cleaner(string);
string double_to_string(double);
string day_of_week(int,int,int);
string to_lower(string);

//Input Checkers
void input(int, string question = "", string text = "");
string input_validation(string,int,bool&);

//Clear the console
void clear_screen(){
    system("cls"); //clear the console
}



int main(){
    do{
        setlocale(LC_ALL, ""); //the function applies to all(LC_ALL) the default("") locale settings, from ASCII to UNICODE
        main_menu();
        clear_screen();
        remove_expired();
        switch(user_input<int>){
            case 1:{
                seller(); break;
            }
            case 2:{
                password();
                clear_screen();
                inventory(); break;
            }
            case 3:{
                password();
                clear_screen();
                statistics(); break;
            }
            case 4:{
                settings(); break;
            }
            case 5:{
                help(); break;
            }
            case 0:{
                ConsoleColor::yellow();
                cout<<"\nProgram terminated\n\n\n";
                ConsoleColor::reset_color();
                return 0;
            }
            default:{
                cout<<"system error";
                return 1;
            }
        }
    }while(true);
    return 0;
}
void main_menu(){
    do{
        clear_screen();
        title("Pharmacy Inventory and Sales Management System");
        cout<<"                Main Menu\n\n";
        ConsoleColor::green();
        cout<<"       [1] Retailer page\n";
        cout<<"       [2] Inventory manager\n";
        cout<<"       [3] Statistic Dashboard\n";
        cout<<"       [4] Settings\n";
        cout<<"       [5] Help\n";
        cout<<"       [0] Exit   :";
        ConsoleColor::reset_color();
        input(1,"", "The options are 1, 2, 3, 4, 5 and 0 \n");
        if(user_input<int> >= 0 && user_input<int> < 6) break;
        else{
            clear_screen();
            ConsoleColor::red();
            cout<<"The value you submitted is out of range, please only enter 0, 1, 2, 3, 4 or 5\n\n";
        }
    }while(true);
}
void seller(){
    vector<string> sold;
    vector<int> stock;
    do{
        bool esc_check = false;
        sold={};
        stock={};
        string name;
        int quantity,index;
        title("Retailer Page");
        input(1,"How many products to be sold?");
        int repeat = user_input<int>;
        if(repeat == 0){clear_screen();break;}
        for(int i = 0; i < repeat; i++){
            input(5,"Enter the name of product (to exit, enter [,])");
            if(user_input<string> == ","){
                repeat = i;
                break;
            }
            esc_check = true;
            name = cleaner(user_input<string>);

            index = search(name,in_matrix);
            if(index == -1){
                if(display_close_options(name,in_matrix)){i--;continue;}
                clear_screen();
                ConsoleColor::red();
                cout<<"There is no product with that name\n";
                ConsoleColor::reset_color();
                if(optioncheck()){i--;continue;}
                else{repeat--;i--;continue;}
            }
            cout<<in_matrix[index][NAME]<<": "<<in_matrix[index][PRICE]<<currency<<endl;
            if(stoi(in_matrix[index][STOCK]) == 0){
                clear_screen();
                ConsoleColor::red();
                cout<<"Product is out of stock\n";
                ConsoleColor::reset_color();
                if(optioncheck()){i--;continue;}
                else{repeat--;i--;continue;}
            }
            do{
                input(1,"Enter Quantity to be sold");
                if(user_input<int> > stoi(in_matrix[index][STOCK])){
                    clear_screen();
                    ConsoleColor::red();
                    cout<<"There isn't enough "<<name<<" in stock\n";
                    cout<<"Currently in stock: "<<stoi(in_matrix[index][STOCK])<<endl<<endl;
                    ConsoleColor::yellow();
                    cout<<"Enter a new value or enter [0] to return\n";
                    ConsoleColor::reset_color();
                }
                else if(user_input<int> < 0){
                    clear_screen();
                    ConsoleColor::red();
                    cout<<"Negative number is not a valid input\n";
                    ConsoleColor::yellow();
                    cout<<"\nEnter a new value or enter [0] to return\n";
                    ConsoleColor::reset_color();
                }
                else{break;}
            }while(true);
            clear_screen();

            memory(exp_matrix,"exp_matrix");
            name = capitalize(name);
            exp_deduction(name,user_input<int>);

            quantity = stoi(in_matrix[index][STOCK]);
            quantity = quantity - user_input<int>;
            in_matrix[index][STOCK] = to_string(quantity);
            fileset(in_matrix, "in_matrix");
            stock.push_back(user_input<int>);
            sold.push_back(name);
        }
        ConsoleColor::yellow();
        double total = 0;
        for(int i = 0; i<repeat;i++){
            int index = search(sold[i],in_matrix);
            total += (stod(in_matrix[index][PRICE]) * stock[i]);
            cout<<"::::::Item ["<<i+1<<"]"<<endl;
            cout<<"Individual: ";
            cout<<sold[i]<<" | Cost: "<<stoi(in_matrix[index][PRICE])<<currency<<" | ";
            cout<<"Quantity: "<<stock[i]<<endl;
            cout<<"Total: "<<stod(in_matrix[index][PRICE]) * stock[i]<<currency<<endl;
            log_data log = {in_matrix[index][NAME],to_string(stock[i]),in_matrix[index][PRICE]};
            if(stock[i] > 0){
                logger(log,"stat_matrix");
            }
        }
        if(repeat == 0){return;}
        if(repeat>0){
            ConsoleColor::blue();
            time_t now = time(0);
            cout<<ctime(&now)<<endl;
            ConsoleColor::reset_color();
            cout<<"=================================================";
            cout<<endl<<"Total Cost of products: "<<total<<currency<<endl<<endl;
            input(3,"[X] To exit\n[Any letter] To continue");
            if(tolower(user_input<char>) == 'x'){return;}
            user_input<string> = ""; // clearing the variable to prevent the second if
            clear_screen();
        }
        if(user_input<string> == "," && esc_check){
            input(3,"[X] To exit\n[Any letter] To continue");
            if(tolower(user_input<char>) == 'x'){return;}
            clear_screen();
        }
        else if(user_input<string> == "," && !esc_check){return;}
    }while(true);
}

void inventory(){
    do{
        memory(in_matrix,"in_matrix");
        do{
            title("Inventory Tab");
            ConsoleColor::green();
            cout<<"[1] View Inventory\n";
            cout<<"[2] Add Product\n";
            cout<<"[3] Update Product\n";
            cout<<"[4] Remove Product\n";
            cout<<"[5] Manage Expired product\n";
            cout<<"[0] Return to main\n";
            ConsoleColor::reset_color();
            input(1," ","The options are 1, 2, 3, 4, 5 and 0 \n");
            if(user_input<int> >= 0 && user_input<int> < 6) break;
            else{
                clear_screen();
                ConsoleColor::red();
                cout<<"The value you submitted is out of range, please only enter 0, 1, 2, 3, 4 or 5\n\n";
            }
        }while(true);

        clear_screen();
        switch(user_input<int>){
            case 0:{
                return;
            }
            case 1:{
                sorter(in_matrix, "in_matrix");
                display(in_matrix, "in_matrix");
                cout<<endl<<endl<<endl;
                break;
            }
            case 2:{
                input(1,"How many products do you want to add?");
                int repeat = user_input<int>;
                clear_screen();
                for(int i=0;i<repeat;i++){
                    escape:
                    int valid;
                    product item;
                    bool add_check = false;
                    input(5,"Enter the Name of the Product(Enter [,] to stop)");
                    item.name = user_input<string>;
                    if(item.name == ","){clear_screen();break;}
                    item.name = cleaner(user_input<string>);
                    while(true){
                        input(2,"Enter the Price of the Product", "Price");
                        if(user_input<double> < 0){
                            cout<<"Invalid input, Negative values can't be used\n";
                        }
                        else{break;}
                    }
                    item.price = user_input<double>;

                    while(true){
                        input(1,"Enter the Quantity of the item","Quantity");
                        if(user_input<int> < 0){
                            cout<<"Invalid input, Negative values can't be used\n";
                        }
                        else{break;}
                    }
                    item.stock = user_input<int>;

                    string input_date;
                    time_t current_time = time(0);
                    string current_time_str = ctime(&current_time);
                    while(true){
                        string temp_date;
                        ConsoleColor::yellow();
                        cout<<"Enter the Expiration date\n";
                        ConsoleColor::green();
                        cout<<"dd/mm/yyyy: ";
                        ConsoleColor::reset_color();
                        getline(cin,input_date);
                        for(char c:input_date){   //removes the spaces from the string
                            if(c == ' '){continue;}
                            else if(c == ','){temp_date += '/';}
                            else{temp_date += c;}
                        }
                        input_date = temp_date;
                        if(date_check(input_date)){
                            date_normalize(input_date);
                            if(date_rating(input_date) < date_rating(current_time_str)){
                                ConsoleColor::red();
                                cout<<"Product Already Expired,\n";
                                ConsoleColor::reset_color();
                                if(optioncheck()){continue;}
                                else{
                                    i--;
                                    clear_screen();
                                    goto escape;
                                }
                            }
                            add_check = true;// Checks if an item is added
                            break;
                        }
                    }
                    clear_screen();
                    valid = search(item.name,in_matrix); //return the index of the value or -1 if nonexistent
                    if(add_check && (valid < 0 || stod(in_matrix[valid][PRICE]) == item.price)){
                        ConsoleColor::cyan();
                        cout<<left<<endl<<setw(20)<<"Name"<<setw(20)<<"Price"<<setw(20)<<"Quantity";
                        ConsoleColor::yellow();
                        cout<<left<<endl<<setw(20)<<item.name<<setw(20)<<item.price<<setw(20)<<item.stock<<endl;
                        ConsoleColor::reset_color();
                    }
                    if(valid>=0 && add_check){
                            if(stod(in_matrix[valid][PRICE]) != item.price){
                                clear_screen();
                                ConsoleColor::red();
                                cout<<"The product you submitted already exists in the inventory\n"<<endl;
                                ConsoleColor::reset_color();
                                i--;
                                goto escape;
                            }
                            else{
                                in_matrix[valid][STOCK] = to_string((stoi(in_matrix[valid][STOCK]) + item.stock));  // saves the formatted string
                                fileset(in_matrix, "in_matrix");
                                log_data log_list{item.name,to_string(item.stock),input_date};
                                logger(log_list,"exp_matrix");
                            }
                    }
                    else if(valid<0 && add_check){
                            log_data log_list = {item.name,to_string(item.stock),double_to_string(item.price)};
                            logger(log_list,"in_matrix");
                            log_list = {item.name,to_string(item.stock),input_date};
                            logger(log_list,"exp_matrix");
                    }
                }
                if(repeat == 0){clear_screen();}
                break;
            }
            case 3:{
                string name;
                char choice;
                while(true){
                    input(5,"Which product do you want to update?");
                    name = cleaner(user_input<string>);
                    if(search(name, in_matrix) < 0){
                        if(display_close_options(name,in_matrix)){continue;}
                    }
                    break;
                }
                string prev_name = name;
                int index = search(name, in_matrix);
                if(index>=0){
                cout<<"Select the character corresponding to the value you want to edit\n";
                    do{
                        input(3,"[a] Name\n[b] Price\n[c] Both\n");
                        choice = user_input<char>;
                        choice = to_lower(choice + string(""))[0];
                        if(choice == 'a'||choice=='b'||choice=='c'||choice=='d'){
                            break;
                        }
                        else{
                            ConsoleColor::red();
                            cout<<"Invalid input, Try again\n";
                            ConsoleColor::reset_color();
                        }
                    }while(true);
                    switch(choice){
                        case 'a':{
                            input(5,"Enter the new name");
                            name = cleaner(user_input<string>);
                            in_matrix[index][NAME]=name;
                            clear_screen();
                            ConsoleColor::cyan();
                            cout<<":::::::::::Name Updated:::::::::::\n";
                            ConsoleColor::reset_color();
                            exp_name_update(name,prev_name);
                            break;                        }
                        case 'b':{
                            while(true){
                                input(2,"Enter the new price");
                                if(user_input<double> < 0){
                                    cout<<"Invalid input, Negative value can't be used for price\n";
                                    continue;
                                }
                                else{
                                    break;
                                }
                            }
                            double price = user_input<double>;
                            name = double_to_string(price);

                            in_matrix[index][PRICE] = name;
                            clear_screen();
                            ConsoleColor::cyan();
                            cout<<":::::::::::Price Updated:::::::::::\n";
                            ConsoleColor::reset_color();
                            break;
                        }
                        case 'c':{
                            input(5,"Enter the new name");
                            name = cleaner(user_input<string>);
                            in_matrix[index][NAME]=name;
                            exp_name_update(name,prev_name);

                            while(true){
                                input(2,"Enter the new price");
                                if(user_input<double> < 0){
                                    cout<<"Invalid input, Negative value can't be used for price\n";
                                    continue;
                                }
                                else{
                                    break;
                                }
                            }
                            name = double_to_string(user_input<double>);
                            in_matrix[index][PRICE]=name;

                            clear_screen();
                            ConsoleColor::cyan();
                            cout<<"ALL VALUES HAVE BEEN UPDATED SUCCESSFULLY\n";
                            ConsoleColor::reset_color();
                            break;
                        }
                    }
                    fileset(in_matrix,"in_matrix");
                }
                else{
                    cout<<"There is no product with that name\n";
                }
                break;
            }
            case 4:{
                input(1,"How many products do you want to remove?");
                int repeat = user_input<int>;
                for(int i=0;i<repeat;i++){
                    input(5,"Enter the name of the product to be removed (Enter to [,] to stop)");
                    string name = user_input<string>;
                    if(name == ","){clear_screen();break;}
                    name = cleaner(name);
                    if(search(name, in_matrix) < 0){
                        if(display_close_options(name,in_matrix)){i--;continue;}
                    }
                    deleter(name,exp_matrix,"exp_matrix");
                    if(!deleter(name,in_matrix,"in_matrix")){
                        i--;
                        continue;
                    }
                }
                break;
            }
            case 5:{
                do{
                    display(rot_matrix, "rot_matrix");
                    input(3,"\nDo you want to clear the data base? (y/n)", "(y/n)");
                    if(tolower(user_input<char>) != 'y' && tolower(user_input<char>) != 'n'){
                        clear_screen();
                        ConsoleColor::red();
                        cout<<"Invalid input, enter y or n\n";
                        ConsoleColor::reset_color();
                    }
                }while(tolower(user_input<char>) != 'y' && tolower(user_input<char>) != 'n');
                if(tolower(user_input<char>) == 'y'){
                    ofstream file(ROT);
                    file<<"";
                    file.close();
                }
                clear_screen();
            }
        }
    }while(true);
}

void statistics(){
        vector<string> names;
        vector<int> quantity;
        while(true){
            clear_screen();
            quantity = {};
            names = {};
            title("Statistics Page");
            ConsoleColor::green();
            cout<<"[1] Items Out-Of-Stock\n";
            cout<<"[2] Low Stock item\n";
            cout<<"[3] Top Products\n";
            cout<<"[4] Total Items Sold\n" ;// raw data divided per day
            cout<<"[5] General Stat\n"; // number of products, number of items sold, gross profit, best seller
            cout<<"[6] Expiration log\n";
            cout<<"[7] Yearly sales graph\n";
            cout<<"[0] Exit";
            ConsoleColor::reset_color();
            do{
                input(1," ");
                if(user_input<int> > 7 || user_input<int> < 0){
                    cout<<"Invalid input, please select one from the options above\n";
                }
            }while(user_input<int> > 7 || user_input<int> < 0);
            int option = user_input<int>;

            clear_screen();
            switch(option){
                case 0:{return;}
                case 1:{
                    memory(in_matrix,"in_matrix");
                    for(vector<string> row : in_matrix){
                        if(stoi(row[STOCK]) == 0){
                            names.push_back(row[NAME]);
                        }
                    }
                    if(names.size() == 0){
                        ConsoleColor::yellow();
                        cout<<"No item is Out-Of-Stock\n";
                        ConsoleColor::reset_color();
                    }
                    else{
                        for(int i = 0 ; i<names.size();i++){
                            cout<<"["<<i+1<<"] "<<names[i]<<endl;
                        }
                    }
                    input(4,"\nPress Enter to exit");
                    break;
                }
                case 2:{
                    memory(in_matrix,"in_matrix");
                    for(vector<string> row : in_matrix){
                        if(stoi(row[STOCK]) < min_stock && stoi(row[STOCK]) != 0){
                            names.push_back(row[NAME]);
                            quantity.push_back(stoi(row[STOCK]));
                        }
                    }
                    if(names.size() == 0){
                        ConsoleColor::yellow();
                        cout<<"No item is in Low Stock\n";
                        ConsoleColor::reset_color();
                    }
                    else{
                        for(int i = 0; i<names.size();i++){
                            cout<<"["<<i+1<<"] "<<names[i]<<"\t"<<"Quantity = "<<quantity[i]<<endl;
                        }
                    }
                    input(4,"\nPress Enter to exit");
                    break;
                }
                case 3:{
                    title("Top 5 highest sold Medication");
                    cout<<"\n\n";
                    memory(stat_matrix,"stat_matrix");
                    redundancy(stat_matrix,"stat_matrix");
                    if(stat_matrix.size() == 0){
                        cout<<"No item in store\n";
                        input(4,"\nPress Enter to exit");
                        break;
                    }
                    Matrix diagram = {};
                    int large = 0,index = 0,repeat = graph;
                    if(graph>stat_matrix.size()){repeat = stat_matrix.size();}
                    for(int i = 0; i<repeat; i++){
                        large=0;
                        index=0;
                        for(int j =0; j<stat_matrix.size();j++){
                            vector<string> row = stat_matrix[j];
                            if(stoi(row[STOCK])> large){
                                large = stoi(row[STOCK]);
                                index = j;
                            }
                        }
                        diagram.push_back(stat_matrix[index]); //Stores the most sold items
                        stat_matrix.erase(stat_matrix.begin()+index);
                    }
                    memory(stat_matrix,"stat_matrix");

                    double scale = (stoi(diagram[NAME][STOCK])/25.0);
                    for(int i=0; i<diagram.size();i++){
                        cout<<left<<setw(15)<<capitalize(diagram[i][NAME])<<"  ";
                        for(int j=0; j<stoi(diagram[i][STOCK])/scale;j++){
                            wcout << L'\u2588';
                        }
                        cout<<"  ("<<diagram[i][STOCK]<<")";
                        cout<<"\n\n";
                    }
                    input(4,"\nPress Enter to exit");
                    break;
                }
                case 4:{
                    int i = 0, width = 16;
                    memory(stat_matrix,"stat_matrix");
                    cout<<left<<setw(width/2)<<" "<<setw(width)<<"Item"<<setw(width)<<"Quantity"<<setw(width)<<"Price"<<setw(width)<<"Date and Time\n";
                    cout<<"\n";
                    for(const vector<string> row : stat_matrix){
                        ++i;
                        string rol_num = ("[" + to_string (i) + "]");
                        cout<<left<<setw((width+6)/2)<<rol_num;
                        for(string element : row){
                            cout<<left<<setw(width)<<element;
                        }
                        cout<<"\n";
                    }
                    input(4,"\nPress Enter to exit");
                    break;
                }
                case 5:{
                    memory(stat_matrix,"stat_matrix");
                    int sum = 0;
                    for(const vector<string> row : stat_matrix){
                        sum += stoi(row[STOCK]);
                    }
                    cout<<"\nTotal number of medications sold = "<<sum<<endl;
                    sum = 0;
                    for(const vector<string> row : stat_matrix){
                        sum += (stoi(row[STOCK]) * stod(row[PRICE]));
                    }
                    cout<<"Total Gross = "<<sum<<currency<<endl;
                    memory(rot_matrix,"rot_matrix");
                    cout<<"Total Uncleared Expired Products = "<<rot_matrix.size()<<endl;
                    cout<<"===============================================\n";
                    input(4,"\nPress Enter to exit");
                    break;
                    }
                case 6:{
                    memory(exp_matrix,"exp_matrix");
                    redundancy(exp_matrix,"exp_matrix");
                    display(exp_matrix,"exp_matrix");
                    input(4,"\nPress Enter to exit");
                    break;
                }
                case 7:{
                    while(true){
                        int width,height,year;
                        string name;
                        input(1,"Enter the Year u would like to check (enter 0 to quit)","YYYY");
                        year = user_input<int>;
                        if(year == 0){break;}
                        ConsoleColor::yellow();
                        cout<<"Would you like to see the stats of all the items or specific items?\n";
                        ConsoleColor::reset_color();
                        while(true){
                            input(3,"[a] All items\n[b] Specific items\n", "(a/b)");
                            if(tolower(user_input<char>) == 'a' || tolower(user_input<char>) == 'b'){break;}
                            else{cout<<"Please Enter a or b\n";}
                        }
                        if(tolower(user_input<char> == 'a' )){
                            clear_screen();
                            cout<<"ALL"<<endl;
                            display_graph(year);
                            input(3,"Would you like to adjust the scale of the graph? (y/n)","(y/n)");
                            clear_screen();
                            if(tolower(user_input<char>) == 'y'){
                                while(true){
                                    input(1,"Enter Width scale (4 - 10)","Enter in the range of 4 to 10");
                                    width = user_input<int>;
                                    if(width > 10 || width <4){cout<<"value out of range\n";}
                                    else{break;}
                                }
                                while(true){
                                    input(1,"Enter Height scale (4 - 50)","Enter in the range of 4 to 50");
                                    height = user_input<int>;
                                    if(width > 50 || width <4){cout<<"value out of range\n";}
                                    else{break;}
                                }
                                clear_screen();
                                cout<<"ALL\n";
                                display_graph(year,"",width,height);
                                input(4,"press Enter to conitnue");
                                clear_screen();
                            }
                            else{break;}
                        }
                        else{
                            memory(stat_matrix,"stat_matrix");
                            while(true){
                                input(5,"Enter the name of the product");
                                name = cleaner(user_input<string>);
                                if(search(name, stat_matrix)<0){
                                    if(display_close_options(name,stat_matrix)){continue;}
                                }
                                break;
                            }
                            name = capitalize(user_input<string>);
                            clear_screen();
                            cout<<name<<endl;
                            display_graph(year,name);
                            input(3,"Would you like to adjust the scale of the graph? (y/n)","(y/n)");
                            clear_screen();
                            if(tolower(user_input<char>) == 'y'){
                                while(true){
                                    input(1,"Enter Width scale (4 - 10)","Enter in the range of 4 to 10");
                                    width = user_input<int>;
                                    if(width > 10 || width <4){cout<<"value out of range\n";}
                                    else{break;}
                                }
                                while(true){
                                    input(1,"Enter Height scale (4 - 50)","Enter in the range of 4 to 50");
                                    height = user_input<int>;
                                    if(width > 50 || width <4){cout<<"value out of range\n";}
                                    else{break;}
                                }
                                clear_screen();
                                cout<<name<<endl;
                                display_graph(year,name,width,height);
                                input(4,"press Enter to conitnue");
                                clear_screen();
                            }
                            else{break;}
                        }
                    }
                }
            }
        }
}

void settings(){
    do{
        title("Settings");
        input(1,"[1] Change password\n[2] About;\n[0] Exit","Enter 1, 2 or 3");
        string val,check;
        clear_screen();
        switch(user_input<int>){
            case 1:{
                password();
                do{
                    cout<<"Enter a new password: ";
                    getline(cin, val);
                    if(val.size() < 7){
                        ConsoleColor::red();
                        cout<<"The password is to weak, enter atleast 7 characters\n";
                        ConsoleColor::reset_color();
                        continue;
                    }
                    cout<<"Confirm password: ";
                    getline(cin,check);
                    if(val == check){
                        encrypt(val);
                        break;
                    }
                    else{
                        clear_screen();
                        ConsoleColor::red();
                        cout<<"The values you entered dont't match, try again\n";
                        ConsoleColor::reset_color();
                    }
                }while(true);
                clear_screen();
                ConsoleColor::cyan();
                cout<<"\t<Password Has Been Updated>\n";
                ConsoleColor::reset_color();

                ofstream code("../data/password.dat", ios::binary);
                code.write(val.c_str() , val.size());
                code.close();
                break;
            }
            case 2:{
                title("Pharmacy Inventory and Sales Management System");

                cout<<"Version: 1.0\nDate Produced: December 2025\nDevelopers: \n\n";
                ConsoleColor::yellow();
                cout<<"     Abigel Tigiste       UGR/3979/17\n";
                cout<<"     Biniyam Worku        UGR/2056/17\n";
                cout<<"     Genet Mulubrhan      UGR/5489/17\n";
                cout<<"     Nahom Daniel         UGR/7397/17\n";
                cout<<"     Yared Alemayehu      UGR/9191/17\n\n\n";
                ConsoleColor::cyan();
                cout<<"This Pharmacy Management System manages medication inventory, retail dispensing, and\n";
                cout<<"sales statistics. It maintains a master database of medications with non-redundant information\n";
                cout<<"containing name, price, and total quantity, while a separate batch database tracks individual\n";
                cout<<"stock batches with expiration dates. The system supports adding new stock, selling medications using\n";
                cout<<"a FEFO (First-Expire, First-Out) strategy, removing expired products, and generating summaries\n";
                cout<<"of sales and inventory, ensuring accurate stock management and realistic pharmacy operations.\n";
                ConsoleColor::reset_color();
                input(4,"\n\nPress Enter to exit","or press enter");
                clear_screen();
                break;
            }
            case 0:{
            clear_screen();
            return;
            }
        }
    }while(true);
}

void help(){
    title("Help");
    cout << "Pharmacy Inventory Management System\n\n";
    cout << "This application is designed to manage pharmacy stock by tracking\n";
    cout << "medicine quantity, prices, expiry dates, and all inventory actions.\n\n";

    cout << "------------------------------------------------\n";
    cout << "DEFAULT PASSWORD\n";
    cout << "!!IMPORTANT!!\n";
    cout << "The application comes with a default password:\n\n";
    cout << "   [  password ]\n\n";
    cout << "You MUST change this password immediately after first login\n";
    cout << "to protect unauthorized access to inventory and sales data.\n";
    cout << "------------------------------------------------\n\n";

    cout << "MAIN FEATURES\n";
    cout << "- Add new medicines to inventory\n";
    cout << "- Sell medicines (expired items cannot be sold)\n";
    cout << "- Automatically detect expired medicines\n";
    cout << "- Rotate near-expiry stock\n";
    cout << "- Log all actions (Inventory, Sold, Expiration date, Rotated/Expired)\n\n";

    cout << "PHARMACY RULES\n";
    cout << "- Expired medicines are automatically blocked from sale\n";
    cout << "- Near-expiry medicines are flagged for rotation\n";
    cout << "- Every action is recorded with date and time\n";
    cout << "- Stock changes are permanent once logged\n\n";

    cout << "IMPORTANT NOTES\n";
    cout << "- Always enter correct expiry dates (DD/MM/YYYY)\n";
    cout << "- Do NOT delete or modify log files manually\n";
    cout << "- Check expired stock regularly and clear file after removal\n";
    cout << "- Keep backups of inventory files\n\n";

    cout << "For safe operation:\n";
    cout << "- Change the default password\n";
    cout << "- Review logs frequently\n";
    cout << "- Follow expiry warnings carefully\n\n";

    cout << "================================================\n";
    input(4,"\nPress Enter to exit");
}
string capitalize(string value){
    value = to_lower(value);
    value[0] = toupper(value[0]);
    return value;
}
string cleaner(string input){ // replace commas with space and remove extra spaces
    string output;
    int check1 = 0;
    for(char c:input){
        if(check1 && c == ' '){
            continue;
        }
        else if(c==' '){
            check1=1;
            output += c;
        }
        else{
            check1 = 0;
            output += c;
        }
    }
    while(!output.empty() && output.front() == ' ') //remove leading spaces
        output.erase(output.begin());
    while(!output.empty() && output.back() == ' ')   //remove trailing spaces
        output.pop_back();
    return output;
}
bool date_check(string const &date){
    bool flag = false;
    if(date.size() != 10){
        cout<<"Please make sure to fill the given slot properly (add zeros if necessary)\n";return false;
    }
    else if(date[2] != '/' || date[5] != '/'){
        cout<<"Make sure to put [/] in the correct position\n";return false;
    }
    string part[] = {date.substr(0,2),date.substr(3,2),date.substr(6,4)};
    for(string portion:part){
        input_validation(portion,1,flag);
    }
    if(!flag){cout<<"Make sure to enter only numbers\n";return false;}
    else if(stoi(part[0]) > 31 || stoi(part[0]) < 1){cout<<"Invalid date\n";return false;}
    else if(stoi(part[1]) > 12 || stoi(part[1]) < 1){cout<<"Invalid date\n";return false;}
    input_validation(part[2],1,flag);
    return true;
}
void date_normalize(string &date){
    string month[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
    string part[] = {date.substr(0,2),date.substr(3,2),date.substr(6,4)};
    string new_date = day_of_week(stoi(part[0]),stoi(part[1]),stoi(part[2]));
    new_date += " ";
    new_date += month[stoi(part[1])-1];
    new_date += " ";
    new_date += part[0];
    new_date += " 00:00:00 ";
    new_date += part[2];
    date = new_date;
}
string day_of_week(int day, int month, int year) {
    if (month < 3) {
        month += 12;
        year -= 1;
    }
    int a = year % 100,b = year / 100;
    int f = day + 13*(month+1)/5 + a + a/4 + b/4 + 5*b;
    int date_of_week = f % 7;   // 0 = Saturday, 1 = Sunday, ..., 6 = Friday

    string days[] = {"Sat","Sun","Mon","Tue","Wed","Thu","Fri"};
    return days[date_of_week];
}
int date_rating(string date){
    vector<string> dates = {};
    map<string, string> dict = {
        {"Jan", "01"},{"Feb", "02"},{"Mar","03"},{"Apr","04"},
        {"May","05"},{"Jun","06"},{"Jul","07"},{"Aug","08"},
        {"Sep","09"},{"Oct","10"},{"Nov","11"},{"Dec","12"}
    };
    string word;

    istringstream separate(date);
    while(separate>>word){
        dates.push_back(word);
    }
    word = {};
    word += dates[4];
    word += dict[dates[1]];
    if(dates[2].size() == 1){word = word + "0" + dates[2];}
    else{word += dates[2];}
    int num = stoi(word);
    return num;
}
void display(const Matrix& matrix,string variant){
    int index = mapper(variant);
    string names[4][4] = {
        {"Name","Quantity","Price",""}, //in_matrix
        {"Name","Quantity","Price","Date and time"}, // stat_matrix
        {"Name","Quantity","Expiration date",""}, //exp_matrix
        {"Name","Quantity","Expiration date",""} //rot_matrix
    };
    string titles[4] = {"Inventory","Sales log","Expiration log","Expired Products"};
    title(titles[index]);
    cout << left << setw(30) << names[index][0]
         << setw(15) << names[index][1]
         << setw(15) << names[index][2]
         << setw(15) << names[index][3] <<"\n";
    ConsoleColor::yellow();
    if(index == 3){ConsoleColor::red();}
    cout<<left<<"\n";
    for (int i = 0; i < matrix.size(); i++) {
        int width = 15;
        for (int j = 0; j < matrix[i].size(); j++) {
            if(j == 0){   // align columns
                cout << left << setw(width*2) << matrix[i][j];
            }
            else{
                cout << left << setw(width) << matrix[i][j];
            }
        }
        cout << endl;
    }
    ConsoleColor::reset_color();
}
bool display_close_options(string name,Matrix matrix){
    vector<string> closest = {};
    vector<char> c_name = {};
    if(name.size()<1){return false;}
    for(char i: name){
        c_name.push_back(i);
    }
    int req = name.size()/2 + name.size()/4;  //self made requirement boundary
    if(name.size() <= 2){req = 1;}
    for(int i = 0; i<5;i++){
        for(int k = 0; k<matrix.size();k++){
            int rating = 0;
            vector<char> data_name = {};
            for(char each: matrix[k][NAME]){
                data_name.push_back(each);
            }
            if(tolower(c_name[0]) != tolower(data_name[0])){rating-= 1;}
            if(name.size() < matrix[k][NAME].size() / 1.5){rating--;}

            for(char val:c_name){
                for(int j= 0; j<data_name.size();j++){
                    if(tolower(val) == tolower(data_name[j])){
                        rating++;
                        data_name.erase(data_name.begin()+j);
                        break;
                    }
                }
            }
            if(rating >= req){
                closest.push_back(matrix[k][NAME]);
                matrix.erase(matrix.begin() + k);
                break;
            }
            if(rating < req && matrix.size()==k+1 && i == 0){
                return false;
            }
        }
    }
    for(string each: closest){
        bool turn = false;
        for(int k = 0; k<closest.size();k++){
            if(each == closest[k]){
                if(turn){closest.erase(closest.begin() + k); k--;}
                turn = true;
            }
        }
    }
    if(closest.size()>0){
        clear_screen();
        ConsoleColor::yellow();
        cout<<"Did you mean....\n"<<endl;
        for(string each:closest){
            cout<<each<<endl;
            cout<<"--------------------------------------\n";
        }
        ConsoleColor::reset_color();
    }
    return true;
}
void display_graph(int year, string name, int width,int height){
    memory(stat_matrix,"stat_matrix");
    string months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun","Jul","Aug","Sep","Oct","Nov","Dec"};

    string month = {}, stat_year = {};
    vector<string> dates;
    int points[12] = {0};
    for(int i=0; i<12; i++){
        for(int j=0; j<stat_matrix.size();j++){
            dates = {};
            string word, date = stat_matrix[j][3];
            istringstream separate(date);
            while(separate>>word){
                dates.push_back(word);
            }
            month = dates[1];
            stat_year = dates[4];

            if(name == ""){
                if(months[i] == month && stoi(stat_year) == year){
                    points[i] += stoi(stat_matrix[j][STOCK]);
                }
            }
            else{
                if(months[i] == month && stoi(stat_year) == year && stat_matrix[j][NAME] == name){
                    points[i] += stoi(stat_matrix[j][STOCK]);
                }
            }
        }
    }
    int detail = height;
    int detail_w = width;
    int largest = 0;
    vector<int> row_data = {};

    for(int i=0;i<12;i++){  //identify largest value
        if(largest < points[i]){
            largest = points[i];
        }
    }
    double scaler = static_cast<double>(largest)/detail;
    if(scaler == 0){scaler = 1;}
    row_data.push_back(largest);
    for(int i = 0; i<detail-1;i++){
        row_data.push_back(row_data[i] - largest/detail);
    }
    row_data.push_back(0);
    for(int &i:points){  //scaling the values to be in range of detail
        i = static_cast<int>(i/scaler)+1;
    }
    for(int i =0; i<detail+1;i++){
        ConsoleColor::cyan();
        cout<<right<<setw(6)<<row_data[i];
        ConsoleColor::blue();
        cout<<"|";
        ConsoleColor::yellow();
        for(int j =0; j<12;j++){
            if(points[j] == detail+1 - i){
                for(int space = 0; space<detail_w-1;space++){cout<<" ";}
                cout<<"*";
            }
            else{
                for(int space = 0; space<detail_w;space++){cout<<" ";}
            }

        }
        cout<<"\n";
    }
    ConsoleColor::blue();
    cout<<"|";
    for(int i = 0; i<detail_w*12 + 6;i++){cout<<"-";}
    cout<<"\n";
    ConsoleColor::cyan();
    for(int i = 0;i<detail_w + 5;i++){cout<<" ";}
    for(int i = 0; i<12;i++){cout<<left<<setw(detail_w)<<months[i];}
    cout<<"\n";
    ConsoleColor::yellow();
    cout<<endl<<"                  "<<year<<endl<<endl;
    ConsoleColor::reset_color();
}
bool deleter(string value, Matrix &matrix, string variant){
    bool check = false;
    for(int i=0; i<matrix.size();i++){
        int index = search(value, matrix);
        if(variant == "in_matrix"  && !check){
            if(index >= 0){
                cout<<"Product has been removed\n";
            }
            else{cout<<"The product was not found\n";}
        }
        if(index >= 0){
            matrix.erase(matrix.begin()+index);
            check = true;
        }
        else{break;}
    }
    fileset(matrix, variant);
    if(check){return true;}
    else{return false;}
}
string double_to_string(double price){
    ostringstream out;
    out<<price;
    return out.str();
}
void encrypt(string& password){
    for(char& c: password){
        c = c ^ KEY;
    }
}
void exp_deduction(string name, int quantity){
    //default minimums
    int best_index = -1;
    int best_date  = INT_MAX;

    for (int i = 0; i < exp_matrix.size(); i++) {
        if (exp_matrix[i][NAME] == name && stoi(exp_matrix[i][STOCK]) > 0) {
            int rating = date_rating(exp_matrix[i][EXPIRATION_DATE]);
            if (rating < best_date) {
                best_date  = rating;
                best_index = i;
            }
        }
    }
    if (best_index == -1) return;  // nothing left to deduct

    int available = stoi(exp_matrix[best_index][STOCK]);
    if (available >= quantity) {exp_matrix[best_index][STOCK] = to_string(available - quantity);}
    else {
        exp_matrix.erase(exp_matrix.begin() + best_index);
        exp_deduction(name, quantity - available);
        return;
    }
    fileset(exp_matrix,"exp_matrix");
}

void exp_name_update(string new_name, string old_name){
    memory(exp_matrix,"exp_matrix");
    int i=0;
    for(vector<string> row:exp_matrix){
        if(row[0] == old_name){
            exp_matrix[i][0] = new_name;
        }
        i++;
    }
    fileset(exp_matrix,"exp_matrix");
}
void fileset(const Matrix& matrix, string variant){
    int index = mapper(variant);
    ofstream file;
    switch(index){
        case 0:{file.open(INVENTORY);break;}
        case 1:{file.open(SOLD);break;}
        case 2:{file.open(EXP);break;}
        case 3:{file.open(ROT);break;}
    }
    if(!file){
        cout<<"System Error";
        exit(1);
    }
    int j=0;
    for(vector<string> row : matrix){
        for(string element : row){
            file<<element;
            if(j<row.size()-1){file<<',';}  //put comma after the elements except the last one
            j++;
        }
        j=0;
        file<<'\n';
    }
    file.close();
}
void input(int code,string question, string text){
    // checker guide:- 1 for int, 2 for double, 3 for char, 4 for skip, 5 for string;
    if(!question.empty()){
        ConsoleColor::green();
        cout<<question<<endl<<" : ";
        ConsoleColor::reset_color();
    }
    string value, clean_value; // value with no spaces;
    string message;
    bool flag = 0;
    do{
        clean_value = "";
        getline(cin,value);
        if(code == 4){return;}
        if(code == 5){
            user_input<string> = value;
            return;
        }
        for(char c : value){
            if(c != ' '){clean_value += c;}
        }
        message = input_validation(clean_value, code, flag);
        if(!flag){
            ConsoleColor::red();
            cout<<message;
            ConsoleColor::green();
            cout<<text<<":";
            ConsoleColor::reset_color();
        }
    }while(!flag);
    return;
}
string input_validation(string input, int code, bool &flag){
    if(code == 1){
        int integer;
        try{
            integer = stoi(input);
            bool check = true;
            while(input.length()>1 && check){
                check = false;
                if(input[0] == '0'){
                    input.erase(0,1);
                    check = true;
                }
            }
            if(input.length()!= to_string(integer).length())
                {throw runtime_error("");}
            flag = 1;
            user_input<int> = integer;
        }catch(...){
            return "Please enter an integer number\n";
        }
    }
    else if(code == 2){
        double fraction;
        try{
            fraction = stod(input);
            string placeholder = double_to_string(fraction);
            if(input.length()!= placeholder.length())
                {throw runtime_error("");}
            flag = 1;
            user_input<double> = fraction;
        }catch(...){
            return "Please enter a float number(decimal number)\n";
        }
    }
    else if(code == 3){
        try{
            int x = stoi(input);
            return "Enter a character letter, not a number\n";

        }
        catch(...){
            if(input.length() > 1){return "Please enter a single character\n";}
            else{
                flag=1;
                user_input<char> = input[0];
            }
        }
    }
    else{
        cout<<"System Error";
        exit(1);
    }
    return "";
}
void logger(log_data item, string variant){
    time_t now = time(0);
    string text_time = ctime(&now);
    int index = mapper(variant);
    if (!text_time.empty() && text_time.back() == '\n') {
        text_time.pop_back();
    }
    if(index == 1){
        item.val4 = text_time;
    }
    else{item.val4 = "";}
    ofstream file;
    switch(index){
        case 0:{file.open(INVENTORY, ios::app);break;}
        case 1:{file.open(SOLD, ios::app);break;}
        case 2:{file.open(EXP, ios::app);break;}
        case 3:{file.open(ROT, ios::app);break;}
    }
    file<<capitalize(item.val1)<<","<<item.val2<<","<<item.val3;
    if(item.val4.size() > 0){
        file<<","<<item.val4;
    }
    file<<"\n";
}
bool optioncheck(){
    do{
        input(3,"[Y] To Retry\n[X] To Exit","Enter Y to retry or X to exit");
        if(tolower(user_input<char>) == 'y'|| tolower(user_input<char>) == 'x'){
            if(tolower(user_input<char>) == 'y' ){
                clear_screen();
                return true;
            }
            else{
                return false;
            }
        }
        else{
            clear_screen();
            ConsoleColor::red();
            cout<<"Invalid input\n\n";
            ConsoleColor::reset_color();
        }
    }while(true);
}
void password(){
    int i = 5;
    clear_screen();
    string val;
    ifstream code("../data/password.dat", ios::binary);
    code.seekg(0,ios::end);
    unsigned int length = code.tellg();
    code.seekg(0,ios::beg);
    string password(length, '\0');
    code.read(&password[0],length);  //pull the password from the database
    ConsoleColor::green();
    cout<<"Enter Password\n";
    cout<<" : ";
    ConsoleColor::reset_color();
    code.close();

    do{     //validate user password
        i--;
        getline(cin,val);
        encrypt(val);
        if(val == password){
            return;
        }
        else{
            cout<<"Incorrect\n"<<i<<" tries remaining\n : ";
        }
    }while(i>0);

    clear_screen();
    input(4,"No more tries, Press enter to terminate program");
    exit(0);
}
int mapper(string name){
    map<string, int> index = {
        {"in_matrix",0},{"stat_matrix",1},{"exp_matrix",2},{"rot_matrix",3}
    };
    return index[name];
}
void memory(Matrix& matrix, string variant){
    int index = mapper(variant);
    ifstream file;
    switch(index){
        case 0:{file.open(INVENTORY);break;}
        case 1:{file.open(SOLD);break;}
        case 2:{file.open(EXP);break;}
        case 3:{file.open(ROT);break;}
    }
    if(!file){
        cout<<"System Error";
        exit(1);
    }
    string line;
    matrix = {};  // clear global matrix

    while (getline(file, line)) {
        vector<string> row;
        istringstream elements(line);
        string field;
        while (getline(elements, field, ',')) {  // split line by comma
            row.push_back(field);
        }
        matrix.push_back(row);
    }
    file.close();
}
void redundancy(Matrix &matrix,string variant ){
    int id = 0,sum = 0;
    string name = {}, date = {};
    sorter(matrix, variant);
    for(int i=0; i<matrix.size();i++){
        if(variant == "exp_matrix"){
            if(matrix[i][NAME] == name && matrix[i][EXPIRATION_DATE] == date){
                sum = stoi(matrix[i][STOCK]) + stoi(matrix[id][STOCK]);
                matrix[id][STOCK] = to_string(sum);
                matrix.erase(matrix.begin()+ i);
                i--;
            }
            else{
                name = matrix[i][NAME];
                date = matrix[i][EXPIRATION_DATE];
                id = i;
            }
        }
        else if(variant == "stat_matrix"){
            if(matrix[i][NAME] == name){
                sum = stoi(matrix[i][STOCK]) + stoi(matrix[id][STOCK]);
                matrix[id][STOCK] = to_string(sum);
                matrix.erase(matrix.begin()+ i);
                i--;
        }
            else{
                name = matrix[i][NAME];
                id = i;
            }
        }
    }
}
void remove_expired(){
    memory(in_matrix, "in_matrix");
    memory(exp_matrix, "exp_matrix");

    time_t value = time(0);
    string now_time = ctime(&value);
    int now = date_rating(now_time); //store the current time as an integer value

    for (int i = 0; i < exp_matrix.size(); ) {
        int exp_date = date_rating(exp_matrix[i][EXPIRATION_DATE]);

        if (exp_date < now) {
            string name = exp_matrix[i][NAME];
            int quantity = stoi(exp_matrix[i][STOCK]);

            // deduct from main inventory
            for (int j = 0; j < in_matrix.size(); j++) {
                if (in_matrix[j][0] == name) {
                    int result = stoi(in_matrix[j][2]) - quantity;
                    in_matrix[j][2] = to_string(result);
                    break;
                }
            }
            //save the expired product in expired_database
            log_data log_list{name, to_string(quantity),exp_matrix[i][EXPIRATION_DATE]};
            logger(log_list,"rot_matrix");
            // remove expired batch from expiration_database
            exp_matrix.erase(exp_matrix.begin() + i);
        } else {
            i++;
        }
    }
    fileset(in_matrix, "in_matrix");
    fileset(exp_matrix, "exp_matrix");
}
int search(string name, const Matrix &matrix){
    int i = 0;
    for(vector<string> row: matrix){
        if(to_lower(row[NAME]) == to_lower(name)){
            return i;
        }
        i++;
    }
    return -1;//indicates that the file doesn't exist
}
void sorter(Matrix &matrix, string variant){
    vector<string> temp;
    int flag;
    do{
        flag = 0;
        for(int i=1;i<matrix.size();i++){
            for(int j=0;j<matrix[i][NAME].size();j++){
                if(tolower(matrix[i-1][NAME][j]) > tolower(matrix[i][NAME][j])){
                    temp = matrix[i-1];
                    matrix[i-1] = matrix[i];
                    matrix[i] = temp;
                    flag = 1;
                    break;
                }
                else if(tolower(matrix[i-1][NAME][j]) < tolower(matrix[i][NAME][j])){
                    break;
                }
            }
        }
    }while(flag);
}
void title(string topic){
    int length = 50;
    ConsoleColor::blue();
    for(int i=0;i<length;i++) {cout<<"=";}cout<<endl;
    ConsoleColor::cyan();
    for(int i=0;i<(length - topic.size())/2;i++){cout<<" ";}
    cout<<topic<<endl;
    ConsoleColor::blue();
    for(int i=0;i<length;i++){cout<<"=";}cout<<endl;
    cout<<endl;
    ConsoleColor::reset_color();
}
string to_lower(string s){
    string holder = {};
    for(char c:s){holder += tolower(c);}
    return holder;
}










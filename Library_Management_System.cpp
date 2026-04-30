#include <iostream>
#include <fstream>
#include <iomanip>
#include <string.h>

using namespace std;

class Book {
    char bno[6];
    char bname[50];
    char aname[20];
    int tokens; // 0 if issued, 1 if available

public:
    void create_book() {
        cout << "\nEnter Book Number: "; cin >> bno;
        cout << "Enter Book Name: "; cin.ignore(); cin.getline(bname, 50);
        cout << "Enter Author Name: "; cin.getline(aname, 20);
        tokens = 1; 
        cout << "\n\nBook Created...";
    }

    void show_book() const {
        cout << "\nBook Number: " << bno;
        cout << "\nBook Name: " << bname;
        cout << "\nAuthor Name: " << aname;
        cout << "\nStatus: " << (tokens == 1 ? "Available" : "Issued");
    }

    char* retbno() { return bno; }
    int rettokens() { return tokens; }
    void set_token(int t) { tokens = t; }
};

// Function to write book record
void write_book() {
    Book bk;
    bk.create_book();
    ofstream outFile("library.dat", ios::binary | ios::app);
    outFile.write(reinterpret_cast<char*>(&bk), sizeof(Book));
    outFile.close();
}

// Function to search/issue/return
void modify_book_status(char n[], int mode) {
    bool found = false;
    Book bk;
    fstream File("library.dat", ios::binary | ios::in | ios::out);
    
    while (File.read(reinterpret_cast<char*>(&bk), sizeof(Book)) && found == false) {
        if (strcmp(bk.retbno(), n) == 0) {
            if (mode == 1) { // Search/Display
                bk.show_book();
            } else if (mode == 2) { // Issue
                if(bk.rettokens() == 1) {
                    bk.set_token(0);
                    cout << "\nBook Issued Successfully";
                } else cout << "\nBook is already issued!";
            } else if (mode == 3) { // Return
                bk.set_token(1);
                cout << "\nBook Returned Successfully";
            }
            
            if (mode > 1) {
                int pos = -1 * static_cast<int>(sizeof(bk));
                File.seekp(pos, ios::cur);
                File.write(reinterpret_cast<char*>(&bk), sizeof(Book));
            }
            found = true;
        }
    }
    File.close();
    if (found == false) cout << "\nBook does not exist";
}

int main() {
    int ch;
    char num[6];
    do {
        cout << "\n\n\tLIBRARY MANAGEMENT SYSTEM";
        cout << "\n\t01. ADD NEW BOOK";
        cout << "\n\t02. SEARCH BOOK";
        cout << "\n\t03. ISSUE BOOK";
        cout << "\n\t04. RETURN BOOK";
        cout << "\n\t05. EXIT";
        cout << "\n\n\tSelect Option (1-5): "; cin >> ch;

        switch (ch) {
            case 1: write_book(); break;
            case 2: cout << "\nEnter Book No: "; cin >> num;
                    modify_book_status(num, 1); break;
            case 3: cout << "\nEnter Book No: "; cin >> num;
                    modify_book_status(num, 2); break;
            case 4: cout << "\nEnter Book No: "; cin >> num;
                    modify_book_status(num, 3); break;
            case 5: exit(0);
        }
    } while (ch != 5);
    return 0;
}
#include <iostream>
#include <cstring> 

using namespace std;


class Media {
protected:
    char title[50];
    char publicationDate[20];
    int uniqueID;
    char publisher[50];
    bool isCheckedOut;

public:
    Media(const char* t, const char* date, int id, const char* pub)
        : uniqueID(id), isCheckedOut(false) {
        strcpy(title, t);
        strcpy(publicationDate, date);
        strcpy(publisher, pub);
    }

    virtual void displayInfo() {
        cout << "Title: " << title << endl;
        cout << "Publication Date: " << publicationDate << endl;
        cout << "Unique ID: " << uniqueID << endl;
        cout << "Publisher: " << publisher << endl;
        cout << "Checked Out: " << (isCheckedOut ? "Yes" : "No") << endl;
    }

    void checkOut() {
        if (!isCheckedOut) {
            isCheckedOut = true;
            cout << title << " has been checked out." << endl;
        } else {
            cout << title << " is already checked out." << endl;
        }
    }

    void returnItem() {
        if (isCheckedOut) {
            isCheckedOut = false;
            cout << title << " has been returned." << endl;
        } else {
            cout << title << " was not checked out." << endl;
        }
    }

   
    bool searchByTitle(const char* t) {
        return strcmp(title, t) == 0;
    }

    bool searchByYear(const char* year) {
        return strcmp(publicationDate, year) == 0;
    }
};


class Book : public Media {
private:
    char author[50];
    char ISBN[20];
    int numberOfPages;

public:
    Book(const char* t, const char* date, int id, const char* pub,
         const char* auth, const char* isbn, int pages)
        : Media(t, date, id, pub), numberOfPages(pages) {
        strcpy(author, auth);
        strcpy(ISBN, isbn);
    }

    void displayInfo() override {
        Media::displayInfo();
        cout << "Author: " << author << endl;
        cout << "ISBN: " << ISBN << endl;
        cout << "Number of Pages: " << numberOfPages << endl;
    }

    bool searchByAuthor(const char* auth) {
        return strcmp(author, auth) == 0;
    }
};

class DVD : public Media {
private:
    char director[50];
    int duration; 
    char rating[10];

public:
    DVD(const char* t, const char* date, int id, const char* pub,
        const char* dir, int dur, const char* rate)
        : Media(t, date, id, pub), duration(dur) {
        strcpy(director, dir);
        strcpy(rating, rate);
    }

    void displayInfo() override {
        Media::displayInfo();
        cout << "Director: " << director << endl;
        cout << "Duration: " << duration << " minutes" << endl;
        cout << "Rating: " << rating << endl;
    }
};


class CD : public Media {
private:
    char artist[50];
    int numberOfTracks;
    char genre[30];

public:
    CD(const char* t, const char* date, int id, const char* pub,
       const char* art, int tracks, const char* g)
       : Media(t, date, id, pub), numberOfTracks(tracks) {
        strcpy(artist, art);
        strcpy(genre, g);
    }

    void displayInfo() override {
        Media::displayInfo();
        cout << "Artist: " << artist << endl;
        cout << "Number of Tracks: " << numberOfTracks << endl;
        cout << "Genre: " << genre << endl;
    }
};


class Magazine : public Media {
private:
    int issueNumber;

public:
    Magazine(const char* t, const char* date, int id, const char* pub,
             int issue)
        : Media(t, date, id, pub), issueNumber(issue) {}

    void displayInfo() override {
        Media::displayInfo();
        cout << "Issue Number: " << issueNumber << endl;
    }
};

int main() {
   
    Book b1("C++ Basics", "2023", 101, "TechPub", "John Doe", "12345", 300);
    DVD d1("Matrix", "1999", 201, "Warner Bros", "The Wachowskis", 136, "R");
    CD c1("Thriller", "1982", 301, "Epic", "Michael Jackson", 9, "Pop");
    Magazine m1("National Geographic", "2026", 401, "NatGeo", 3);

    cout << "--- Book Info ---" << endl;
    b1.displayInfo();
    cout << "\n--- DVD Info ---" << endl;
    d1.displayInfo();
    cout << "\n--- CD Info ---" << endl;
    c1.displayInfo();
    cout << "\n--- Magazine Info ---" << endl;
    m1.displayInfo();

    cout << "\nChecking out the book..." << endl;
    b1.checkOut();
    b1.displayInfo();

    cout << "\nReturning the book..." << endl;
    b1.returnItem();
    b1.displayInfo();

    return 0;
}
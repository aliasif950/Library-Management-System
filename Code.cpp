#include <iostream>
#include <fstream>
using namespace std;

class Book
{
private:
    int id;
    char title[100];
    char author[100];
    char category[50];
    bool issued;

public:

    Book()
    {
        id = 0;
        title[0] = '\0';
        author[0] = '\0';
        category[0] = '\0';
        issued = false;
    }

    void addBook()
    {
        cout << endl;
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 100);

        cout << "Enter Author Name: ";
        cin.getline(author, 100);

        cout << "Enter Category: ";
        cin.getline(category, 50);

        issued = false;
    }

    void displayBook()
    {
        cout << "Book ID: " << id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Category: " << category << endl;

        if (issued)
            cout << "Status: Issued" << endl;
        else
            cout << "Status: Available" << endl;

        cout << "------------------------------------" << endl;
    }

    int getID()
    {
        return id;
    }

    bool getIssued()
    {
        return issued;
    }

    void issueBook()
    {
        issued = true;
    }

    void returnBook()
    {
        issued = false;
    }

    void writeToFile()
    {
        ofstream file("books.txt", ios::app);

        file << id << endl;
        file << title << endl;
        file << author << endl;
        file << category << endl;
        file << issued << endl;

        file.close();
    }

    void writeTemporary(ofstream& file)
    {
        file << id << endl;
        file << title << endl;
        file << author << endl;
        file << category << endl;
        file << issued << endl;
    }

    bool readFromFile(ifstream& file)
    {
        if (!(file >> id))
            return false;

        file.ignore();

        file.getline(title, 100);
        file.getline(author, 100);
        file.getline(category, 50);
        file >> issued;
        file.ignore();

        return true;
    }

    void setData(int bookID, const char bookTitle[], const char bookAuthor[],
        const char bookCategory[], bool bookIssued)
    {
        id = bookID;

        int i = 0;

        while (bookTitle[i] != '\0' && i < 99)
        {
            title[i] = bookTitle[i];
            i++;
        }
        title[i] = '\0';

        i = 0;

        while (bookAuthor[i] != '\0' && i < 99)
        {
            author[i] = bookAuthor[i];
            i++;
        }
        author[i] = '\0';

        i = 0;

        while (bookCategory[i] != '\0' && i < 49)
        {
            category[i] = bookCategory[i];
            i++;
        }
        category[i] = '\0';

        issued = bookIssued;
    }
};


class Member
{
private:
    int memberID;
    char name[100];
    char phone[30];

public:

    Member()
    {
        memberID = 0;
        name[0] = '\0';
        phone[0] = '\0';
    }

    void addMember()
    {
        cout << endl;
        cout << "Enter Member ID: ";
        cin >> memberID;
        cin.ignore();

        cout << "Enter Member Name: ";
        cin.getline(name, 100);

        cout << "Enter Phone Number: ";
        cin.getline(phone, 30);
    }

    void displayMember()
    {
        cout << "Member ID: " << memberID << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "------------------------------------" << endl;
    }

    int getID()
    {
        return memberID;
    }

    void writeToFile()
    {
        ofstream file("members.txt", ios::app);

        file << memberID << endl;
        file << name << endl;
        file << phone << endl;

        file.close();
    }

    bool readFromFile(ifstream& file)
    {
        if (!(file >> memberID))
            return false;

        file.ignore();

        file.getline(name, 100);
        file.getline(phone, 30);

        return true;
    }
};


void addBook()
{
    Book book;

    book.addBook();

    ofstream checkFile("books.txt", ios::app);
    checkFile.close();

    book.writeToFile();

    cout << endl;
    cout << "Book added successfully." << endl;
}


void displayAllBooks()
{
    ifstream file("books.txt");

    if (!file)
    {
        cout << endl;
        cout << "No books found." << endl;
        return;
    }

    Book book;
    bool found = false;

    cout << endl;
    cout << "========== ALL BOOKS ==========" << endl;

    while (book.readFromFile(file))
    {
        book.displayBook();
        found = true;
    }

    file.close();

    if (!found)
        cout << "No books found." << endl;
}


void searchBook()
{
    ifstream file("books.txt");

    if (!file)
    {
        cout << endl;
        cout << "No books found." << endl;
        return;
    }

    int searchID;

    cout << endl;
    cout << "Enter Book ID to search: ";
    cin >> searchID;

    Book book;
    bool found = false;

    while (book.readFromFile(file))
    {
        if (book.getID() == searchID)
        {
            cout << endl;
            cout << "Book Found" << endl;
            cout << "------------------------------------" << endl;
            book.displayBook();

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << endl << "Book not found." << endl;
}


void issueBook()
{
    ifstream file("books.txt");

    if (!file)
    {
        cout << endl;
        cout << "No books found." << endl;
        return;
    }

    int searchID;

    cout << endl;
    cout << "Enter Book ID to issue: ";
    cin >> searchID;

    Book books[100];
    int count = 0;
    bool found = false;

    while (count < 100 && books[count].readFromFile(file))
    {
        if (books[count].getID() == searchID)
        {
            found = true;

            if (books[count].getIssued())
            {
                cout << endl;
                cout << "Book is already issued." << endl;
            }
            else
            {
                books[count].issueBook();

                cout << endl;
                cout << "Book issued successfully." << endl;
            }
        }

        count++;
    }

    file.close();

    if (!found)
    {
        cout << endl;
        cout << "Book not found." << endl;
        return;
    }

    ofstream tempFile("temp.txt");

    for (int i = 0; i < count; i++)
    {
        books[i].writeTemporary(tempFile);
    }

    tempFile.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");
}


void returnBook()
{
    ifstream file("books.txt");

    if (!file)
    {
        cout << endl;
        cout << "No books found." << endl;
        return;
    }

    int searchID;

    cout << endl;
    cout << "Enter Book ID to return: ";
    cin >> searchID;

    Book books[100];
    int count = 0;
    bool found = false;

    while (count < 100 && books[count].readFromFile(file))
    {
        if (books[count].getID() == searchID)
        {
            found = true;

            if (!books[count].getIssued())
            {
                cout << endl;
                cout << "Book is not currently issued." << endl;
            }
            else
            {
                books[count].returnBook();

                cout << endl;
                cout << "Book returned successfully." << endl;
            }
        }

        count++;
    }

    file.close();

    if (!found)
    {
        cout << endl;
        cout << "Book not found." << endl;
        return;
    }

    ofstream tempFile("temp.txt");

    for (int i = 0; i < count; i++)
    {
        books[i].writeTemporary(tempFile);
    }

    tempFile.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");
}


void deleteBook()
{
    ifstream file("books.txt");

    if (!file)
    {
        cout << endl;
        cout << "No books found." << endl;
        return;
    }

    int deleteID;

    cout << endl;
    cout << "Enter Book ID to delete: ";
    cin >> deleteID;

    Book books[100];
    int count = 0;
    bool found = false;

    while (count < 100 && books[count].readFromFile(file))
    {
        if (books[count].getID() == deleteID)
        {
            found = true;
        }

        count++;
    }

    file.close();

    if (!found)
    {
        cout << endl;
        cout << "Book not found." << endl;
        return;
    }

    ofstream tempFile("temp.txt");

    for (int i = 0; i < count; i++)
    {
        if (books[i].getID() != deleteID)
        {
            books[i].writeTemporary(tempFile);
        }
    }

    tempFile.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    cout << endl;
    cout << "Book deleted successfully." << endl;
}


void addMember()
{
    Member member;

    member.addMember();
    member.writeToFile();

    cout << endl;
    cout << "Member added successfully." << endl;
}


void displayMembers()
{
    ifstream file("members.txt");

    if (!file)
    {
        cout << endl;
        cout << "No members found." << endl;
        return;
    }

    Member member;
    bool found = false;

    cout << endl;
    cout << "========== ALL MEMBERS ==========" << endl;

    while (member.readFromFile(file))
    {
        member.displayMember();
        found = true;
    }

    file.close();

    if (!found)
        cout << "No members found." << endl;
}


void displayIssuedBooks()
{
    ifstream file("books.txt");

    if (!file)
    {
        cout << endl;
        cout << "No books found." << endl;
        return;
    }

    Book book;
    bool found = false;

    cout << endl;
    cout << "========== ISSUED BOOKS ==========" << endl;

    while (book.readFromFile(file))
    {
        if (book.getIssued())
        {
            book.displayBook();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "No books are currently issued." << endl;
}


void displayMenu()
{
    cout << endl;
    cout << "====================================" << endl;
    cout << "       LIBRARY MANAGEMENT SYSTEM" << endl;
    cout << "====================================" << endl;
    cout << "1. Add Book" << endl;
    cout << "2. Display All Books" << endl;
    cout << "3. Search Book" << endl;
    cout << "4. Issue Book" << endl;
    cout << "5. Return Book" << endl;
    cout << "6. Delete Book" << endl;
    cout << "7. Add Member" << endl;
    cout << "8. Display Members" << endl;
    cout << "9. Display Issued Books" << endl;
    cout << "0. Exit" << endl;
    cout << "====================================" << endl;
    cout << "Enter your choice: ";
}


int main()
{
    int choice;

    do
    {
        displayMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            displayAllBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            issueBook();
            break;

        case 5:
            returnBook();
            break;

        case 6:
            deleteBook();
            break;

        case 7:
            addMember();
            break;

        case 8:
            displayMembers();
            break;

        case 9:
            displayIssuedBooks();
            break;

        case 0:
            cout << endl;
            cout << "Thank you for using the Library Management System." << endl;
            break;

        default:
            cout << endl;
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
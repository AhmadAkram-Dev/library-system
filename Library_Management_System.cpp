#include<iostream>
#include<string>
#include<cstring>
#include<limits>
#include<fstream>
#include<sstream>
#include<iomanip>
#include<vector>
#include<algorithm>
#include<cstdio>

using namespace std;

const size_t TITLE_WIDTH = 50;
const size_t AUTHOR_WIDTH = 40;
const size_t ID_WIDTH = 15;
const size_t CATEGORY_WIDTH = 20;
const size_t COPY_WIDTH = 3;
const size_t STATUS_WIDTH = 13;
const size_t NAME_WIDTH = 30;
const size_t CONTACT_WIDTH = 15;
const size_t PIN_WIDTH = 10;
const size_t COPYID_WIDTH = 18;


string convertToLower(string str)
{
    for(size_t i = 0; i < str.length(); i++)
    {
        if(str[i] >= 'A' && str[i] <= 'Z')
        {
            str[i] = str[i] + 32;
        }
    }
    return str;
}

string trim(const string &str)
{
    size_t first = str.find_first_not_of(" \t\r\n");
    if(first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

string padRight(string s, size_t width)
{
    if(s.length() < width)
    {
        s += string(width - s.length(), ' ');
    }
    else if(s.length() > width)
    {
        s = s.substr(0, width);
    }
    return s;
}

string fixedWidth(int number, int width = COPY_WIDTH)
{
    stringstream ss;
    ss << setw(width) << setfill('0') << number;
    return ss.str();
}


void ensureFileExists(const string& filename)
{
    ifstream test(filename);
    if(!test.is_open())
    {
        ofstream create(filename);
        create.close();
    }
    test.close();
}


bool isValidString(const string& input, const string& fieldName, size_t maxLen, string& errorMsg)
{
    string trimmed = trim(input);

    if(trimmed.empty())
    {
        errorMsg = fieldName + " cannot be empty!";
        return false;
    }

    if(trimmed.length() > maxLen)
    {
        errorMsg = fieldName + " is too long! Maximum " + to_string(maxLen) + " characters.";
        return false;
    }

    if(trimmed.find('\t') != string::npos)
    {
        errorMsg = fieldName + " cannot contain tabs!";
        return false;
    }

    return true;
}

string getValidatedString(const string& prompt, const string& fieldName, size_t maxLen)
{
    string input;
    string errorMsg;

    while(true)
    {
        cout << prompt;
        getline(cin, input);

        if(isValidString(input, fieldName, maxLen, errorMsg))
        {
            return trim(input);
        }

        cout << "\nInvalid Input: " << errorMsg << "\nPlease try again.\n" << endl;
    }
}

string getValidatedContact()
{
    string input;

    while(true)
    {
        cout << "Enter Member Contact_Number: ";
        getline(cin, input);

        string trimmed = trim(input);

        if(trimmed.empty())
        {
            cout << "\nInvalid Input: Contact number cannot be empty!\nPlease try again.\n" << endl;
            continue;
        }

        if(trimmed.length() > CONTACT_WIDTH)
        {
            cout << "\nInvalid Input: Contact number is too long! Maximum " << CONTACT_WIDTH << " characters.\nPlease try again.\n" << endl;
            continue;
        }

        if(trimmed.find('\t') != string::npos)
        {
            cout << "\nInvalid Input: Contact number cannot contain tabs!\nPlease try again.\n" << endl;
            continue;
        }

        bool validChars = true;
        for(char c : trimmed)
        {
            if(!isdigit(c) && c != ' ' && c != '+' && c != '-' && c != '(' && c != ')')
            {
                validChars = false;
                break;
            }
        }

        if(!validChars)
        {
            cout << "\nInvalid Input: Contact number can only contain digits, spaces, +, -, (, )!\nPlease try again.\n" << endl;
            continue;
        }

        return trimmed;
    }
}

string getValidatedPIN()
{
    string input;

    while(true)
    {
        cout << "Enter Pin: ";
        getline(cin, input);

        string trimmed = trim(input);

        if(trimmed.empty())
        {
            cout << "\nInvalid Input: PIN cannot be empty!\nPlease try again.\n" << endl;
            continue;
        }

        if(trimmed.length() < 3)
        {
            cout << "\nInvalid Input: PIN must be at least 3 characters!\nPlease try again.\n" << endl;
            continue;
        }

        if(trimmed.length() > PIN_WIDTH)
        {
            cout << "\nInvalid Input: PIN is too long! Maximum " << PIN_WIDTH << " characters.\nPlease try again.\n" << endl;
            continue;
        }

        if(trimmed.find('\t') != string::npos)
        {
            cout << "\nInvalid Input: PIN cannot contain tabs!\nPlease try again.\n" << endl;
            continue;
        }

        return trimmed;
    }
}


class Book
{
private:
    string bookTitle;
    string authorName;
    string category;
    string bookID;
    string numberOFcopies;
    string status;

protected:
    fstream bookFile;
    fstream bookCopies;

    void openFile(fstream &file, const string &filename, ios::openmode mode)
    {
        // Defensive fix: several call chains (e.g. isBookAvalaible -> isBookBorrow ->
        // updateBookCopyStatus, or registerMember -> setMember) reuse the same shared
        // fstream member while it is already open. Calling open() on an already-open
        // fstream is unreliable across platforms and can leave a stale/locked handle
        // on the file, which later causes remove()/rename() on that file (used when
        // rewriting bookcopies.txt, MembersRecordFile.txt, etc.) to silently fail.
        // Always close first so every open() call starts from a clean state.
        if(file.is_open())
        {
            file.close();
        }
        file.clear();

        file.open(filename, mode);
        if(file.is_open())
        {
            // cout << "\nFile Open successfully!\n" << endl;
            file.clear();
        }
        else
        {
            cout << "Failed to open file: " << filename << endl;
        }
    }


    string generateIDs(string bookID, int copyNumber)
    {
        return bookID + '-' + to_string(copyNumber);
    }

    void setBook(string title, string author, string ID, string Category, int Copies, string Status)
    {
        openFile(bookFile, "bookFile.txt", ios::out | ios::app | ios::binary);
        openFile(bookCopies, "bookcopies.txt", ios::out | ios::app | ios::binary);

        bookTitle = padRight(title, TITLE_WIDTH);
        authorName = padRight(author, AUTHOR_WIDTH);
        bookID = padRight(ID, ID_WIDTH);
        category = padRight(Category, CATEGORY_WIDTH);
        numberOFcopies = fixedWidth(Copies);
        status = padRight(Status, STATUS_WIDTH);

        bookFile.clear();
        bookCopies.clear();

        bookFile.seekp(0, ios::end);
        bookCopies.seekp(0, ios::end);

        if(bookFile.is_open() && bookCopies.is_open())
        {
            bookFile << bookTitle << "\t" << authorName << "\t" << bookID << "\t"
                     << category << "\t" << numberOFcopies << "\t" << status << endl;

            for(int i = 0; i < Copies; i++)
            {
                string copyID = padRight(generateIDs(trim(ID), i + 1), COPYID_WIDTH);
                string paddedBookID = padRight(ID, ID_WIDTH);
                bookCopies << paddedBookID << "\t" << copyID << "\t" << status << endl;
            }
        }
        else
        {
            cout << "Files are not Open!" << endl;
        }

        bookFile.flush();
        bookCopies.flush();

        bookFile.close();
        bookCopies.close();
    }

    void getBooks()
    {
        if(bookFile.is_open() && bookCopies.is_open())
        {
            bookFile.seekg(0, ios::end);
            cout << "\tBooks" << endl;
            if(bookFile.tellg() == 0)
            {
                cout << "Empty Record!" << endl;
            }
            else
            {
                string line;
                bookFile.seekg(0);
                cout << "Book_Title\t Author_Name\t BOOK_ID\t Category\t Copies\t Status" << endl;
                while(getline(bookFile, line))
                {
                    cout << line << endl;
                }
            }
        }
        else
        {
            cout << "Files are not Open" << endl;
        }
    }
};

class Member : public Book
{
private:
    string memberName;
    string memberContactNumber;
    string memberID;
    int bookCount = 0;
    string memberLoginPin;

protected:
    fstream membersDetailFile;
    fstream membersRecord;
    string currentMemberID;

public:
    template<typename T>
    void isInputValid(T& userInput, string message)
    {
        cout << message;
        while(!(cin >> userInput))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid Choice! \nPlease Enter Again\n" << message << endl;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    template<typename T>
    string getSpecificEntity(T record, int entityNumber, char stopChar = '\n')
    {
        string temp = "";
        string getEntity;
        stringstream ss(record);

        for(int i = 0; i < entityNumber; i++)
        {
            getline(ss, temp, '\t');
        }
        getline(ss, getEntity, stopChar);
        return getEntity;
    }

    void setMember(string name, string contact, string ID, string pin)
    {
        openFile(membersDetailFile, "MembersFile.txt", ios::app);
        memberID = padRight(ID, ID_WIDTH);
        memberName = padRight(name, NAME_WIDTH);
        memberContactNumber = padRight(contact, CONTACT_WIDTH);
        memberLoginPin = padRight(pin, PIN_WIDTH);

        if(membersDetailFile.is_open())
        {
            membersDetailFile.seekp(0, ios::end);
            membersDetailFile << memberID << "\t" << memberName << "\t"
                              << memberContactNumber << "\t" << memberLoginPin << endl;
        }
        membersDetailFile.close();
    }

    int getMemberBookCount()
    {
        if(!membersRecord.is_open()) return 0;

        membersRecord.clear();
        membersRecord.seekg(0, ios::beg);

        string line;
        int count = 0;
        while(getline(membersRecord, line))
        {
            if(trim(line).empty()) continue;
            string ID = convertToLower(trim(getSpecificEntity(line, 0, '\t')));
            if(convertToLower(currentMemberID) == ID)
            {
                count++;
            }
        }
        return count;
    }

    bool isMemberEligible()
    {
        int count = getMemberBookCount();
        return count < 3;
    }

    void updateBookCopyStatus(string copyID, string newStatus)
    {
        ensureFileExists("bookcopies.txt");
        openFile(bookCopies, "bookcopies.txt", ios::in | ios::out | ios::binary);

        if(!bookCopies.is_open()) return;

        string line;
        bookCopies.seekg(0);
        while(true)
        {
            streampos updateline = bookCopies.tellg();
            if(!getline(bookCopies, line))
            {
                break;
            }
            if(trim(line).empty()) continue;
            string currentCopyID = trim(getSpecificEntity(line, 1, '\t'));
            if(convertToLower(currentCopyID) == convertToLower(copyID))
            {
                string bookID = getSpecificEntity(line, 0, '\t');
                string paddedStatus = padRight(newStatus, STATUS_WIDTH);
                bookCopies.seekp(updateline);
                bookCopies << bookID << "\t" << padRight(copyID, COPYID_WIDTH) << "\t" << paddedStatus << endl;
                bookCopies.flush();
                break;
            }
        }
        bookCopies.close();
    }

    void isBookBorrow(string Book, fstream& bookFile, string bookCopyID)
    {
        string line;
        string B_title;
        string B_authorName;
        string B_category;
        string B_ID;
        string B_Copies;
        string B_status;

        if(bookFile.is_open())
        {
            while(true)
            {
                int choice;
                string borrowBookTitle = trim(getSpecificEntity(Book, 0, '\t'));
                isInputValid(choice, "Do you want to Borrow \"" + borrowBookTitle + "\"? \n1.Yes \n2.No \nChoose option(1 or 2) :");

                if(choice == 1)
                {
                    bool isEligible = isMemberEligible();
                    if(isEligible)
                    {
                        if(membersRecord.is_open() && membersDetailFile.is_open())
                        {
                            bookFile.seekg(0);
                            while(true)
                            {
                                streampos updateline = bookFile.tellg();
                                if(!getline(bookFile, line))
                                {
                                    break;
                                }
                                else
                                {
                                    if(Book == line)
                                    {
                                        stringstream ss(line);
                                        getline(ss, B_title, '\t');
                                        getline(ss, B_authorName, '\t');
                                        getline(ss, B_ID, '\t');
                                        getline(ss, B_category, '\t');
                                        getline(ss, B_Copies, '\t');
                                        getline(ss, B_status);
                                        B_status = trim(B_status);

                                        int temp = stoi(trim(B_Copies));
                                        if(temp < 1)
                                        {
                                            cout << "No copies available!" << endl;
                                            break;
                                        }
                                        temp = temp - 1;
                                        string copiesWithFixWidth = fixedWidth(temp);

                                        if(temp < 1)
                                        {
                                            B_status = padRight("not_Available", STATUS_WIDTH);
                                        }
                                        else
                                        {
                                            B_status = padRight("Available", STATUS_WIDTH);
                                        }

                                        bookFile.seekp(updateline);
                                        bookFile << B_title << "\t" << B_authorName << "\t" << B_ID << "\t"
                                                 << B_category << "\t" << copiesWithFixWidth << "\t" << B_status << endl;
                                        bookFile.flush();

                                        int properBookCount = getMemberBookCount() + 1;

                                        membersRecord.clear();
                                        membersRecord.seekp(0, ios::end);
                                        membersRecord << padRight(currentMemberID, ID_WIDTH) << "\t"
                                                      << padRight(bookCopyID, COPYID_WIDTH) << "\t"
                                                      << B_title << "\t" << B_authorName << "\t"
                                                      << B_category << "\t" << fixedWidth(properBookCount) << endl;
                                        membersRecord.flush();

                                        updateBookCopyStatus(bookCopyID, "not_Available");

                                        cout << "Book Borrow Successfully!" << endl;
                                        break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                    else
                    {
                        cout << "You reached the maximum limit of Borrow!" << endl;
                        break;
                    }
                }
                else if(choice == 2)
                {
                    cout << "You Select NO" << endl;
                    break;
                }
                else
                {
                    cout << "Invalid Choice!\n Please Select Option 1 or 2" << endl;
                }
            }
        }
    }

    void isBookAvalaible(string bookDetails, fstream& bookFile)
    {
        string B_Copies = trim(getSpecificEntity(bookDetails, 4, '\t'));
        int copies = stoi(B_Copies);

        if(copies < 1)
        {
            cout << "Book is currently not available!" << endl;
        }
        else
        {
            ensureFileExists("bookcopies.txt");
            openFile(bookCopies, "bookcopies.txt", ios::in | ios::out | ios::binary);

            vector<string> BookCopies;
            if(bookCopies.is_open())
            {
                string line;
                string book_ID = trim(getSpecificEntity(bookDetails, 2, '\t'));
                bookCopies.seekg(0);
                while(getline(bookCopies, line))
                {
                    if(trim(line).empty()) continue;
                    string copyFileID = trim(getSpecificEntity(line, 0, '\t'));
                    if(book_ID == copyFileID)
                    {
                        BookCopies.push_back(line);
                    }
                }
            }

            if(BookCopies.empty())
            {
                cout << "Book not Available!" << endl;
            }
            else
            {
                bool isFound = false;
                string BookCopy = "";
                for(size_t i = 0; i < BookCopies.size(); i++)
                {
                    BookCopy = BookCopies[i];
                    string givenStatus = trim(getSpecificEntity(BookCopy, 2, '\t'));
                    string copyID = trim(getSpecificEntity(BookCopy, 1, '\t'));
                    if(givenStatus == "Available")
                    {
                        isFound = true;
                        isBookBorrow(bookDetails, bookFile, copyID);
                        break;
                    }
                }
                if(!isFound)
                {
                    cout << "Book not Available!" << endl;
                }
            }
            bookCopies.close();
        }
    }

    void printBook(string record, int num = 6)
    {
        for(int i = 0; i < num; i++)
        {
            string temp = trim(getSpecificEntity(record, i, '\t'));
            cout << left << setw(20) << temp;
        }
        cout << endl;
    }

    void searchByTitle(fstream& bookFile, string expectedTitle, bool isLibrarianCall = false)
    {
        string line;
        bool isBook = false;
        string bookTitle = "";

        if(bookFile.is_open())
        {
            bookFile.seekg(0);
            while(getline(bookFile, line))
            {
                if(trim(line).empty()) continue;
                stringstream ss(line);
                getline(ss, bookTitle, '\t');

                if(convertToLower(trim(expectedTitle)) == convertToLower(trim(bookTitle)))
                {
                    isBook = true;
                    break;
                }
            }
        }

        if(isBook)
        {
            if(isLibrarianCall)
            {
                printHeader();
                printBook(line);
            }
            else
            {
                printHeader();
                printBook(line);
                isBookAvalaible(line, bookFile);
            }
        }
        else
        {
            cout << "Book not Found!" << endl;
        }
    }

    string searchByID(fstream& file, string expectedID, bool returnCall = false, bool isLibrarianCall = false, bool suppressDisplay = false)
    {
        string line = "";
        bool isBook = false;
        string bookID = "";

        if(file.is_open())
        {
            file.clear();
            file.seekg(0, ios::beg);
            while(getline(file, line))
            {
                if(trim(line).empty()) continue;
                if(returnCall)
                {
                    bookID = trim(getSpecificEntity(line, 1, '\t'));
                }
                else
                {
                    bookID = trim(getSpecificEntity(line, 2, '\t'));
                }

                if(convertToLower(trim(expectedID)) == convertToLower(bookID))
                {
                    isBook = true;
                    break;
                }
            }

            if(returnCall || isLibrarianCall)
            {
                if(isBook)
                {
                    return line;
                }
                else
                {
                    return "false";
                }
            }
            else
            {
                if(isBook)
                {
                    if(!suppressDisplay)
                    {
                        printHeader();
                        printBook(line);
                    }
                    isBookAvalaible(line, file);
                    return "true";
                }
                else
                {
                    cout << "Book not Found!" << endl;
                    return "false";
                }
            }
        }
        return "false";
    }

    void searchByAuthor(fstream& bookFile, string expectedAuthor, bool isLibrarianCall = false)
    {
        string line = "";
        string author = "";
        bool isFound = false;
        vector<string> authorBooks;

        if(bookFile.is_open())
        {
            bookFile.seekg(0);
            while(getline(bookFile, line))
            {
                if(trim(line).empty()) continue;
                author = trim(getSpecificEntity(line, 1, '\t'));
                if(convertToLower(author) == convertToLower(trim(expectedAuthor)))
                {
                    isFound = true;
                    authorBooks.push_back(line);
                }
            }
        }

        if(isFound)
        {
            if(isLibrarianCall)
            {
                printHeader();
                for(size_t i = 0; i < authorBooks.size(); i++)
                {
                    printBook(authorBooks[i]);
                }
            }
            else
            {
                printHeader();
                for(size_t i = 0; i < authorBooks.size(); i++)
                {
                    printBook(authorBooks[i]);
                }

                int choice;
                isInputValid(choice, "Do you want to borrow any book! \n1.Yes \n2.No \nChoose (1 or 2): ");

                if(choice == 1)
                {
                    string ID = getValidatedString("Enter Book ID: ", "Book ID", ID_WIDTH);
                    string result = searchByID(bookFile, ID, false, false, true);
                    if(result == "false")
                    {
                        cout << "Book not Found!" << endl;
                    }
                }
            }
        }
        else
        {
            cout << "Author not Found!" << endl;
        }
    }

    void searchBook()
    {
        ensureFileExists("bookFile.txt");
        ensureFileExists("bookcopies.txt");
        ensureFileExists("MembersFile.txt");
        ensureFileExists("MembersRecordFile.txt");

        openFile(bookFile, "bookFile.txt", ios::in | ios::out | ios::binary);
        openFile(bookCopies, "bookcopies.txt", ios::in | ios::out | ios::binary);
        openFile(membersDetailFile, "MembersFile.txt", ios::in | ios::out);
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);

        int choice;
        isInputValid(choice, "1.Search by Title\n 2.Search by Author\n Choose option ('1' or '2')");

        string B_title;
        string B_authorName;

        switch(choice)
        {
            case 1:
            {
                B_title = getValidatedString("Enter Book Title: ", "Book title", TITLE_WIDTH);
                searchByTitle(bookFile, B_title, false);
                break;
            }
            case 2:
            {
                B_authorName = getValidatedString("Enter Author Name: ", "Author name", AUTHOR_WIDTH);
                searchByAuthor(bookFile, B_authorName);
                break;
            }
            default:
            {
                cout << "Invalid Choice!" << endl;
                break;
            }
        }
        bookFile.close();
        bookCopies.close();
        membersDetailFile.close();
        membersRecord.close();
    }

    void setBookCopies(string ID)
    {
        ensureFileExists("bookFile.txt");
        openFile(bookFile, "bookFile.txt", ios::in | ios::out | ios::binary);
        string line;
        string B_title;
        string B_authorName;
        string B_category;
        string B_ID;
        string B_Copies;
        string B_status;

        if(bookFile.is_open())
        {
            bookFile.clear();
            bookFile.seekg(0);
            while(true)
            {
                streampos updateline = bookFile.tellg();
                if(!getline(bookFile, line))
                {
                    break;
                }
                else
                {
                    if(trim(line).empty()) continue;
                    string bookID = convertToLower(trim(getSpecificEntity(line, 2, '\t')));
                    if(convertToLower(trim(ID)) == bookID)
                    {
                        stringstream ss(line);
                        getline(ss, B_title, '\t');
                        getline(ss, B_authorName, '\t');
                        getline(ss, B_ID, '\t');
                        getline(ss, B_category, '\t');
                        getline(ss, B_Copies, '\t');
                        getline(ss, B_status);
                        B_status = trim(B_status);

                        int temp = stoi(trim(B_Copies));
                        temp = temp + 1;
                        string updateCopies = fixedWidth(temp);

                        if(stoi(updateCopies) > 0)
                        {
                            B_status = padRight("Available", STATUS_WIDTH);
                        }

                        bookFile.seekp(updateline);
                        bookFile << B_title << "\t" << B_authorName << "\t" << B_ID << "\t"
                                 << B_category << "\t" << updateCopies << "\t" << B_status << endl;
                        bookFile.flush();
                        break;
                    }
                }
            }
        }
        bookFile.close();
    }

    void cleanMemberRecords(const string& copyID)
    {
        ensureFileExists("MembersRecordFile.txt");
        fstream tempMember;
        tempMember.open("tempMember.txt", ios::out | ios::trunc);
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);

        if(membersRecord.is_open() && tempMember.is_open())
        {
            string line;
            membersRecord.seekg(0);
            while(getline(membersRecord, line))
            {
                if(trim(line).empty()) continue;
                string recordCopyID = trim(getSpecificEntity(line, 1, '\t'));
                if(recordCopyID != trim(copyID))
                {
                    tempMember << line << endl;
                }
            }
            membersRecord.close();
            tempMember.close();
            remove("MembersRecordFile.txt");
            rename("tempMember.txt", "MembersRecordFile.txt");
        }
    }

    void updateBorrowCounts()
    {
        ensureFileExists("MembersRecordFile.txt");
        fstream tempFile;
        tempFile.open("tempCount.txt", ios::out | ios::trunc);
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);

        if(membersRecord.is_open() && tempFile.is_open())
        {
            vector<string> memberRecords;
            string line;
            membersRecord.seekg(0);
            while(getline(membersRecord, line))
            {
                if(trim(line).empty()) continue;
                string recordMemberID = convertToLower(trim(getSpecificEntity(line, 0, '	')));
                if(recordMemberID == convertToLower(currentMemberID))
                {
                    memberRecords.push_back(line);
                }
                else
                {
                    tempFile << line << endl;
                }
            }

            for(size_t i = 0; i < memberRecords.size(); i++)
            {
                stringstream ss(memberRecords[i]);
                string r_memberID, r_bookID, r_title, r_author, r_category, r_count;
                getline(ss, r_memberID, '	');
                getline(ss, r_bookID, '	');
                getline(ss, r_title, '	');
                getline(ss, r_author, '	');
                getline(ss, r_category, '	');
                getline(ss, r_count);

                string newCount = fixedWidth(static_cast<int>(i + 1));
                tempFile << r_memberID << "	" << r_bookID << "	" << r_title << "	"
                         << r_author << "	" << r_category << "	" << newCount << endl;
            }

            membersRecord.close();
            tempFile.close();
            remove("MembersRecordFile.txt");
            rename("tempCount.txt", "MembersRecordFile.txt");
        }
    }

    void returnBook()
    {
        ensureFileExists("MembersRecordFile.txt");
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);

        membersRecord.seekg(0, ios::end);
        if(membersRecord.tellg() == 0)
        {
            cout << "Empty Record!" << endl;
            membersRecord.close();
            return;
        }

        bool hasBorrowed = false;
        membersRecord.clear();
        membersRecord.seekg(0, ios::beg);
        string checkLine;
        while(getline(membersRecord, checkLine))
        {
            if(trim(checkLine).empty()) continue;
            string ID = convertToLower(trim(getSpecificEntity(checkLine, 0, '\t')));
            if(convertToLower(currentMemberID) == ID)
            {
                hasBorrowed = true;
                break;
            }
        }
        membersRecord.close();

        if(!hasBorrowed)
        {
            cout << "You have no borrowed books." << endl;
            return;
        }

        ensureFileExists("bookFile.txt");
        ensureFileExists("MembersFile.txt");
        ensureFileExists("MembersRecordFile.txt");
        ensureFileExists("bookcopies.txt");

        openFile(membersDetailFile, "MembersFile.txt", ios::in | ios::out);
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);
        openFile(bookCopies, "bookcopies.txt", ios::in | ios::out | ios::binary);

        fstream tempFile;
        tempFile.open("tempFile.txt", ios::out | ios::trunc);

        fstream tempMember;
        tempMember.open("tempMember.txt", ios::out | ios::trunc);

        if(membersRecord.is_open() && bookCopies.is_open())
        {
            string returnID = "";
            string book = "";
            string copyID = "";

            returnID = getValidatedString("Enter Book Copy_ID (e.g., The-1-1): ", "Copy ID", COPYID_WIDTH);
            book = searchByID(bookCopies, returnID, true);

            if(book != "false")
            {
                string bookID = trim(getSpecificEntity(book, 0, '\t'));
                copyID = trim(getSpecificEntity(book, 1, '\t'));
                string currentStatus = trim(getSpecificEntity(book, 2, '\t'));

                if(currentStatus == "not_Available")
                {
                    // Edge case fix: make sure the copy being returned actually belongs
                    // to the member who is currently logged in. Without this check, any
                    // logged-in member could return (and clear the record of) a copy
                    // borrowed by someone else just by knowing its Copy_ID.
                    string member = "";
                    string MemberBookid = "";
                    string recordOwnerID = "";
                    bool isMember = false;

                    membersRecord.clear();
                    membersRecord.seekg(0);
                    while(getline(membersRecord, member))
                    {
                        if(trim(member).empty()) continue;
                        MemberBookid = trim(getSpecificEntity(member, 1, '\t'));
                        if(MemberBookid == copyID)
                        {
                            recordOwnerID = convertToLower(trim(getSpecificEntity(member, 0, '\t')));
                            isMember = true;
                            break;
                        }
                    }

                    if(isMember && recordOwnerID != convertToLower(trim(currentMemberID)))
                    {
                        cout << "You cannot return a book copy that was not borrowed by you!" << endl;
                        tempFile.close();
                        tempMember.close();
                        remove("tempFile.txt");
                        remove("tempMember.txt");
                        membersRecord.close();
                        bookCopies.close();
                        membersDetailFile.close();
                        return;
                    }

                    setBookCopies(bookID);

                    string updateRecord = padRight(bookID, ID_WIDTH) + "\t"
                                        + padRight(copyID, COPYID_WIDTH) + "\t"
                                        + padRight("Available", STATUS_WIDTH);

                    bookCopies.clear();
                    bookCopies.seekg(0);
                    string line = "";
                    while(getline(bookCopies, line))
                    {
                        if(trim(line).empty()) continue;
                        if(book != line)
                        {
                            tempFile << line << endl;
                        }
                        else
                        {
                            tempFile << updateRecord << endl;
                        }
                    }

                    bookCopies.close();
                    tempFile.close();
                    if(remove("bookcopies.txt") != 0)
                    {
                        cout << "Warning: could not remove old bookcopies.txt (it may still be in use)." << endl;
                    }
                    if(rename("tempFile.txt", "bookcopies.txt") != 0)
                    {
                        cout << "Warning: failed to save updated bookcopies.txt! The copy status may not have been updated." << endl;
                    }

                    // Only rebuild MembersRecordFile.txt (via remove+rename) when we actually
                    // found and are removing a matching record. Previously, if isMember was
                    // false, tempMember stayed empty but the code still replaced
                    // MembersRecordFile.txt with it, wiping out every member's borrow records.
                    if(isMember)
                    {
                        string line = "";
                        membersRecord.seekg(0);
                        while(getline(membersRecord, line))
                        {
                            if(trim(line).empty()) continue;
                            if(member != line)
                            {
                                tempMember << line << endl;
                            }
                        }
                    }

                    membersRecord.close();
                    tempMember.close();
                    if(isMember)
                    {
                        remove("MembersRecordFile.txt");
                        rename("tempMember.txt", "MembersRecordFile.txt");
                    }
                    else
                    {
                        // No matching borrow record was found for this copy, even though
                        // its status was not_Available. Don't touch MembersRecordFile.txt
                        // (tempMember is empty here, and replacing the real file with it
                        // would silently erase every member's borrow history).
                        remove("tempMember.txt");
                        cout << "Note: copy status was reset, but no matching borrow record was found." << endl;
                    }

                    updateBorrowCounts();
                    cout << "Book Returned Successfully!" << endl;
                }
                else
                {
                    cout << "This copy is already available!" << endl;
                }
            }
            else
            {
                membersRecord.clear();
                membersRecord.seekg(0);
                string memberLine;
                bool foundInRecord = false;
                string targetLine;
                string targetBookID;

                while(getline(membersRecord, memberLine))
                {
                    if(trim(memberLine).empty()) continue;
                    string recordCopyID = trim(getSpecificEntity(memberLine, 1, '\t'));
                    if(convertToLower(recordCopyID) == convertToLower(trim(returnID)))
                    {
                        foundInRecord = true;
                        targetLine = memberLine;
                        targetBookID = recordCopyID;
                        size_t lastDash = targetBookID.rfind('-');
                        if(lastDash != string::npos)
                        {
                            targetBookID = targetBookID.substr(0, lastDash);
                        }
                        break;
                    }
                }

                if(foundInRecord)
                {
                    setBookCopies(targetBookID);

                    string line = "";
                    membersRecord.seekg(0);
                    while(getline(membersRecord, line))
                    {
                        if(trim(line).empty()) continue;
                        if(targetLine != line)
                        {
                            tempMember << line << endl;
                        }
                    }

                    membersRecord.close();
                    tempMember.close();
                    remove("MembersRecordFile.txt");
                    rename("tempMember.txt", "MembersRecordFile.txt");

                    updateBorrowCounts();
                    cout << "Book copy was removed by librarian. Record cleared!" << endl;
                }
                else
                {
                    cout << "ID does not Found" << endl;
                }
            }
        }
        else
        {
            cout << "Files are not Open!" << endl;
        }

        membersDetailFile.close();
    }

    void ViewBorrowedBooks()
    {
        ensureFileExists("MembersRecordFile.txt");
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);
        membersRecord.seekg(0, ios::end);
        if(membersRecord.tellg() == 0)
        {
            cout << "Empty Record!" << endl;
        }
        else
        {
            vector<string> borrowbooks;

            if(membersRecord.is_open())
            {
                membersRecord.clear();
                membersRecord.seekg(0, ios::beg);
                string line = "";

                while(getline(membersRecord, line))
                {
                    if(trim(line).empty()) continue;
                    string ID = convertToLower(trim(getSpecificEntity(line, 0, '\t')));
                    if(convertToLower(currentMemberID) == ID)
                    {
                        borrowbooks.push_back(line);
                    }
                }

                if(!borrowbooks.empty())
                {
                    printHeader(true);
                    for(size_t i = 0; i < borrowbooks.size(); i++)
                    {
                        printBook(borrowbooks[i]);
                    }
                }
                else
                {
                    cout << "You have no borrowed books." << endl;
                }
            }
            else
            {
                cout << "File is not Open!" << endl;
            }
        }
        membersRecord.close();
    }

    void printHeader(bool isViewBorrowBooksMethodCall = false)
    {
        if(isViewBorrowBooksMethodCall)
        {
            cout << left << setw(20) << "Member_ID" << left << setw(20) << "Book_ID"
                 << left << setw(20) << "Book_Title" << left << setw(20) << "Book_AuthorName"
                 << left << setw(20) << "Book_Category" << left << setw(21) << "Number of borrowBooks" << endl;
        }
        else
        {
            cout << left << setw(20) << "Book_Title" << left << setw(20) << "Author_Name"
                 << left << setw(20) << "Book_ID" << left << setw(20) << "Category"
                 << left << setw(20) << "Number of Copies" << left << setw(5) << "status" << endl;
        }
    }

    bool Login(fstream& file)
    {
        bool isFound = false;
        if(file.is_open())
        {
            file.seekg(0, ios::end);
            if(file.tellg() == 0)
            {
                cout << "Empty Record!" << endl;
                return false;
            }
            else
            {
                cout << "____Login____" << endl;

                string ID;
                cout << "Enter ID: ";
                getline(cin, ID);
                string userInPutID = convertToLower(trim(ID));

                string Pin;
                cout << "Enter Pin: ";
                getline(cin, Pin);
                string userInputPin = convertToLower(trim(Pin));

                cout << endl;

                string line = "";
                file.seekg(0);
                while(getline(file, line))
                {
                    if(trim(line).empty()) continue;
                    string pin = convertToLower(trim(getSpecificEntity(line, 3)));
                    string memID = convertToLower(trim(getSpecificEntity(line, 0, '\t')));

                    if(userInputPin == pin && userInPutID == memID)
                    {
                        isFound = true;
                        currentMemberID = memID;
                        break;
                    }
                }
            }

            if(isFound)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            cout << "File is not Open!" << endl;
        }
        return false;
    }

public:
    void memberMenu()
    {
        ensureFileExists("MembersFile.txt");
        openFile(membersDetailFile, "MembersFile.txt", ios::in | ios::out | ios::app);

        bool isMemberFound = Login(membersDetailFile);
        bool isMainMenu = false;

        if(isMemberFound)
        {
            while(true)
            {
                int choice;
                isInputValid(choice, "____Member_Menu___\n 1.Search Book\n 2.View Borrow Books\n 3.Return Book\n 4.Main Menu\n Select Option among (1,2,3,4)\n");
                switch(choice)
                {
                    case 1:
                        searchBook();
                        break;
                    case 2:
                        ViewBorrowedBooks();
                        break;
                    case 3:
                        returnBook();
                        break;
                    case 4:
                        isMainMenu = true;
                        break;
                    default:
                        cout << "Invalid choice!" << endl;
                        break;
                }

                if(isMainMenu)
                {
                    break;
                }
            }
        }
        else
        {
            cout << "Member not Found!" << endl;
        }

        membersDetailFile.close();
    }
};

class Librarian : public Member
{
private:
    string librarianName;
    string librarianContactNumber;
    string librarianID;
    string librarianLoginPin;

protected:
    fstream LibrarianFile;

public:
    Librarian()
    {
        setLibrarian();
    }

protected:
    void setLibrarian()
    {
        ensureFileExists("librarianFile.txt");
        openFile(LibrarianFile, "librarianFile.txt", ios::in | ios::out | ios::app);

        if(LibrarianFile.is_open())
        {
            LibrarianFile.seekg(0, ios::end);
            if(LibrarianFile.tellg() == 0)
            {
                librarianName = "admin";
                librarianContactNumber = "12345123456";
                librarianID = generateID(LibrarianFile, librarianName, true);
                librarianLoginPin = "24623";

                LibrarianFile << padRight(librarianID, ID_WIDTH) << "\t"
                              << padRight(librarianName, NAME_WIDTH) << "\t"
                              << padRight(librarianContactNumber, CONTACT_WIDTH) << "\t"
                              << padRight(librarianLoginPin, PIN_WIDTH) << endl;
            }
        }

        LibrarianFile.close();
    }

    template<typename T>
    string generateID(T& file, string bookTitle, bool isRegisterMemberCall = false)
    {
        bookTitle.erase(remove(bookTitle.begin(), bookTitle.end(), ' '), bookTitle.end());

        string line = "";
        string previousID = "";
        string num = "";
        string previousIDIndex = "";

        string ID = bookTitle.substr(0, 3);

        file.clear();
        file.seekg(0, ios::end);

        if(file.tellg() == 0)
        {
            num = "1";
        }
        else
        {
            file.clear();
            file.seekg(0, ios::beg);

            while(getline(file, line))
            {
                if(trim(line).empty()) continue;
                if(isRegisterMemberCall)
                {
                    previousID = trim(getSpecificEntity(line, 0, '\t'));
                }
                else
                {
                    previousID = trim(getSpecificEntity(line, 2, '\t'));
                }
            }

            size_t pos = previousID.find('-');

            if(pos != string::npos)
            {
                previousIDIndex = previousID.substr(pos + 1);
                num = to_string(stoi(previousIDIndex) + 1);
            }
            else
            {
                num = "1";
            }
        }

        string result = ID + "-" + num;
        return result;
    }

    void setStatus(string& status)
    {
        int choice;
        bool isValid = false;

        while(true)
        {
            isInputValid(choice, "___setBookstatus___\n1.Available \n2.not_Available \nPlease Select option(1 or 2)\n");

            switch(choice)
            {
                case 1:
                    isValid = true;
                    status = "Available";
                    break;
                case 2:
                    isValid = true;
                    status = "not_Available";
                    break;
                default:
                    isValid = false;
                    cout << "Invalid Choice" << endl;
                    break;
            }

            if(isValid)
            {
                break;
            }
        }
    }

    void addBook()
    {
        string bookTitle = getValidatedString("Enter Book_Title: ", "Book title", TITLE_WIDTH);
        string bookAuthor = getValidatedString("Enter Author Name: ", "Author name", AUTHOR_WIDTH);
        string category = getValidatedString("Enter Book Category: ", "Category", CATEGORY_WIDTH);

        ensureFileExists("bookFile.txt");
        openFile(bookFile, "bookFile.txt", ios::in | ios::out | ios::app);
        string bookId = generateID(bookFile, bookTitle);
        bookFile.close();

        int numberOfCopies;
        isInputValid(numberOfCopies, "how many copies are available in Library :");
        while(numberOfCopies < 0)
        {
            cout << "Copies cannot be negative!" << endl;
            isInputValid(numberOfCopies, "how many copies are available in Library :");
        }

        string bookStatus;
        setStatus(bookStatus);

        setBook(bookTitle, bookAuthor, bookId, category, numberOfCopies, bookStatus);
        cout << "\n____Book Added____" << endl;
    }

    void cleanMemberRecordsByBookID(const string& bookID)
    {
        ensureFileExists("MembersRecordFile.txt");
        fstream tempMember;
        tempMember.open("tempMember.txt", ios::out | ios::trunc);
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);

        if(membersRecord.is_open() && tempMember.is_open())
        {
            string line;
            membersRecord.seekg(0);
            while(getline(membersRecord, line))
            {
                if(trim(line).empty()) continue;
                string copyID = trim(getSpecificEntity(line, 1, '\t'));
                size_t lastDash = copyID.rfind('-');
                string recordBookID = copyID;
                if(lastDash != string::npos)
                {
                    recordBookID = copyID.substr(0, lastDash);
                }
                if(recordBookID != trim(bookID))
                {
                    tempMember << line << endl;
                }
            }
            membersRecord.close();
            tempMember.close();
            remove("MembersRecordFile.txt");
            rename("tempMember.txt", "MembersRecordFile.txt");
        }
    }

    void cleanMemberRecordsByCopyID(const string& copyID)
    {
        ensureFileExists("MembersRecordFile.txt");
        fstream tempMember;
        tempMember.open("tempMember.txt", ios::out | ios::trunc);
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);

        if(membersRecord.is_open() && tempMember.is_open())
        {
            string line;
            membersRecord.seekg(0);
            while(getline(membersRecord, line))
            {
                if(trim(line).empty()) continue;
                string recordCopyID = trim(getSpecificEntity(line, 1, '\t'));
                if(recordCopyID != trim(copyID))
                {
                    tempMember << line << endl;
                }
            }
            membersRecord.close();
            tempMember.close();
            remove("MembersRecordFile.txt");
            rename("tempMember.txt", "MembersRecordFile.txt");
        }
    }

    void viewBookCopies()
    {
        ensureFileExists("bookFile.txt");
        ensureFileExists("bookcopies.txt");
        openFile(bookFile, "bookFile.txt", ios::in | ios::out);
        openFile(bookCopies, "bookcopies.txt", ios::in | ios::out);

        if(bookFile.is_open() && bookCopies.is_open())
        {
            bookFile.seekg(0, ios::end);
            if(bookFile.tellg() == 0)
            {
                cout << "Empty Record!" << endl;
                bookFile.close();
                bookCopies.close();
                return;
            }

            string bookID = getValidatedString("Enter Book ID: ", "Book ID", ID_WIDTH);
            string searchID = convertToLower(trim(bookID));

            string line;
            bool bookFound = false;
            string bookRecord = "";

            bookFile.seekg(0);
            while(getline(bookFile, line))
            {
                if(trim(line).empty()) continue;
                string currentID = convertToLower(trim(getSpecificEntity(line, 2, '\t')));
                if(currentID == searchID)
                {
                    bookFound = true;
                    bookRecord = line;
                    break;
                }
            }

            if(!bookFound)
            {
                cout << "Book not Found!" << endl;
                bookFile.close();
                bookCopies.close();
                return;
            }

            cout << "\n___Book Details___" << endl;
            printHeader();
            printBook(bookRecord);

            cout << "\n___Copies___" << endl;
            cout << left << setw(20) << "Copy_ID" << left << setw(20) << "Status" << endl;

            bookCopies.seekg(0);
            bool hasCopies = false;
            while(getline(bookCopies, line))
            {
                if(trim(line).empty()) continue;
                string currentBookID = convertToLower(trim(getSpecificEntity(line, 0, '\t')));
                if(currentBookID == searchID)
                {
                    hasCopies = true;
                    string copyID = trim(getSpecificEntity(line, 1, '\t'));
                    string status = trim(getSpecificEntity(line, 2, '\t'));
                    cout << left << setw(20) << copyID << left << setw(20) << status << endl;
                }
            }

            if(!hasCopies)
            {
                cout << "No copies found for this book." << endl;
            }
        }
        else
        {
            cout << "Files are not open!" << endl;
        }

        bookFile.close();
        bookCopies.close();
    }

    void deleteAllCopies()
    {
        fstream tempFile;
        tempFile.open("tempFile.txt", ios::out | ios::trunc);

        fstream tempBookFile;
        tempBookFile.open("tempBookFile.txt", ios::out | ios::trunc);

        ensureFileExists("bookFile.txt");
        ensureFileExists("bookcopies.txt");
        openFile(bookFile, "bookFile.txt", ios::in | ios::out | ios::binary);
        openFile(bookCopies, "bookcopies.txt", ios::in | ios::out | ios::binary);

        bookFile.clear();
        bookCopies.clear();

        bool isAvailable = false;
        string notAvailableBook = "";
        vector<string> copies;

        if(bookFile.is_open() && bookCopies.is_open())
        {
            string ID = getValidatedString("Enter Book ID: ", "Book ID", ID_WIDTH);

            string book = searchByID(bookFile, ID, false, true);

            if(book == "false")
            {
                cout << "Book not Found" << endl;
            }
            else
            {
                string line = "";
                bookCopies.seekg(0);

                while(getline(bookCopies, line))
                {
                    if(trim(line).empty()) continue;
                    string bookId = trim(getSpecificEntity(line, 0, '\t'));
                    if(convertToLower(bookId) == convertToLower(trim(ID)))
                    {
                        string bookStatus = trim(getSpecificEntity(line, 2, '\t'));
                        if(bookStatus == "not_Available")
                        {
                            notAvailableBook = line;
                            isAvailable = false;
                            break;
                        }
                        else
                        {
                            copies.push_back(line);
                            isAvailable = true;
                        }
                    }
                }

                if(isAvailable)
                {
                    if(copies.empty())
                    {
                        cout << "Error: No copies found for this Book ID in bookcopies.txt" << endl;
                    }
                    else
                    {
                        if(tempFile.is_open())
                        {
                            bookCopies.clear();
                            bookCopies.seekg(0, ios::beg);

                            string line = "";
                            while(getline(bookCopies, line))
                            {
                                if(trim(line).empty()) continue;
                                bool shouldKeep = true;
                                for(size_t i = 0; i < copies.size(); i++)
                                {
                                    if(convertToLower(trim(line)) == convertToLower(trim(copies[i])))
                                    {
                                        shouldKeep = false;
                                        break;
                                    }
                                }
                                if(shouldKeep)
                                    tempFile << line << '\n';
                            }

                            tempFile.flush();

                            string book1stCopy = copies[0];
                            string originalID = trim(getSpecificEntity(book1stCopy, 0, '\t'));

                            bookFile.seekg(0, ios::beg);
                            string Line = "";
                            while(getline(bookFile, Line))
                            {
                                if(trim(Line).empty()) continue;
                                string BookID = convertToLower(trim(getSpecificEntity(Line, 2, '\t')));
                                if(convertToLower(originalID) != BookID)
                                {
                                    tempBookFile << Line << endl;
                                }
                            }
                            tempBookFile.flush();

                            tempFile.close();
                            bookCopies.close();
                            tempBookFile.close();
                            bookFile.close();

                            remove("bookcopies.txt");
                            rename("tempFile.txt", "bookcopies.txt");
                            remove("bookFile.txt");
                            rename("tempBookFile.txt", "bookFile.txt");

                            cleanMemberRecordsByBookID(originalID);

                            cout << "____Book_Deleted____" << endl;
                        }
                        else
                        {
                            cout << "Temp File is not Open!" << endl;
                        }
                    }
                }
                else
                {
                    if(!notAvailableBook.empty())
                    {
                        string occupiedCopyID = trim(getSpecificEntity(notAvailableBook, 1, '\t'));
                        cout << "Can't Delete! One or more copies are currently borrowed by members." << endl;
                        cout << "Occupied Copy ID: " << occupiedCopyID << endl;
                    }
                    else
                    {
                        cout << "Can't Delete! One or more copies are currently borrowed by members." << endl;
                    }
                }
            }
        }
        else
        {
            cout << "Files are not open!" << endl;
        }
    }

    void deleteSpecificCopy()
    {
        fstream tempFile;
        tempFile.open("tempFile.txt", ios::out | ios::trunc);

        fstream tempBookFile;
        tempBookFile.open("tempBookFile.txt", ios::out | ios::trunc);

        ensureFileExists("bookFile.txt");
        ensureFileExists("bookcopies.txt");
        openFile(bookFile, "bookFile.txt", ios::in | ios::out | ios::binary);
        openFile(bookCopies, "bookcopies.txt", ios::in | ios::out | ios::binary);

        if(bookCopies.is_open() && bookFile.is_open())
        {
            bool isFound = false;
            string ID = getValidatedString("Enter Copy_ID (e.g., The-1-1): ", "Copy ID", COPYID_WIDTH);

            string book = "";
            bookCopies.seekg(0);
            while(getline(bookCopies, book))
            {
                if(trim(book).empty()) continue;
                string copyID = trim(getSpecificEntity(book, 1, '\t'));
                if(convertToLower(trim(ID)) == convertToLower(copyID))
                {
                    isFound = true;
                    break;
                }
            }

            if(isFound)
            {
                // Check if the copy is borrowed
                string copyStatus = trim(getSpecificEntity(book, 2, '\t'));
                if(copyStatus == "not_Available")
                {
                    cout << "Cannot delete this copy! It is currently borrowed by a member." << endl;
                    bookCopies.close();
                    tempFile.close();
                    bookFile.close();
                    tempBookFile.close();
                    remove("tempFile.txt");
                    remove("tempBookFile.txt");
                    return;
                }

                string line = "";
                bookCopies.seekg(0);
                while(getline(bookCopies, line))
                {
                    if(trim(line).empty()) continue;
                    if(convertToLower(trim(book)) != convertToLower(trim(line)))
                    {
                        tempFile << line << endl;
                    }
                }

                string bookId = trim(getSpecificEntity(book, 0, '\t'));
                string deletedCopyID = trim(getSpecificEntity(book, 1, '\t'));

                string Line = "";
                bool isIdFound = false;

                bookFile.seekg(0);
                while(getline(bookFile, Line))
                {
                    if(trim(Line).empty()) continue;
                    string bookID = convertToLower(trim(getSpecificEntity(Line, 2, '\t')));
                    if(convertToLower(bookId) == bookID)
                    {
                        isIdFound = true;
                        break;
                    }
                }

                bookFile.seekg(0);
                string record = "";

                if(isIdFound)
                {
                    while(getline(bookFile, record))
                    {
                        if(trim(record).empty()) continue;
                        if(Line != record)
                        {
                            tempBookFile << record << endl;
                        }
                        else
                        {
                            stringstream ss(record);
                            string r_title, r_author, r_id, r_cat, r_copies, r_status;
                            getline(ss, r_title, '\t');
                            getline(ss, r_author, '\t');
                            getline(ss, r_id, '\t');
                            getline(ss, r_cat, '\t');
                            getline(ss, r_copies, '\t');
                            getline(ss, r_status);

                            int newCopies = stoi(trim(r_copies)) - 1;
                            if(newCopies < 0) newCopies = 0;
                            string newCopiesStr = fixedWidth(newCopies);
                            string newStatus = padRight("Available", STATUS_WIDTH);
                            if(newCopies == 0)
                            {
                                newStatus = padRight("not_Available", STATUS_WIDTH);
                            }

                            tempBookFile << r_title << "\t" << r_author << "\t" << r_id << "\t"
                                        << r_cat << "\t" << newCopiesStr << "\t" << newStatus << endl;
                        }
                    }
                }

                bookCopies.close();
                tempFile.close();
                remove("bookcopies.txt");
                rename("tempFile.txt", "bookcopies.txt");

                bookFile.close();
                tempBookFile.close();
                remove("bookFile.txt");
                rename("tempBookFile.txt", "bookFile.txt");

                cleanMemberRecordsByCopyID(deletedCopyID);

                cout << "_____Delete_BookCopy____" << endl;
            }
            else
            {
                cout << "ID not Found !" << endl;
            }
        }
        else
        {
            cout << "Files are not Open!" << endl;
        }
    }

    void DeleteBook()
    {
        ensureFileExists("bookFile.txt");
        fstream checkFile;
        checkFile.open("bookFile.txt", ios::in);
        if(checkFile.is_open())
        {
            checkFile.seekg(0, ios::end);
            if(checkFile.tellg() == 0)
            {
                cout << "Empty Record! No books to remove." << endl;
                checkFile.close();
                return;
            }
            checkFile.close();
        }

        int choice;
        isInputValid(choice, "___DELETE MENU___\n1.Delete Specific Copy \n2.Delete All Copies of particular Book \nSelect(1 or 2): ");

        switch(choice)
        {
            case 1:
                deleteSpecificCopy();
                break;
            case 2:
                deleteAllCopies();
                break;
            default:
                cout << "Invalid Choice!" << endl;
                break;
        }
    }

    void viewAllBooks()
    {
        ensureFileExists("bookFile.txt");
        openFile(bookFile, "bookFile.txt", ios::in | ios::out);

        if(bookFile.is_open())
        {
            bookFile.seekg(0, ios::end);
            cout << "\tBooks" << endl;
            if(bookFile.tellg() == 0)
            {
                cout << "Empty Record!" << endl;
            }
            else
            {
                string line;
                bookFile.seekg(0);
                printHeader();
                while(getline(bookFile, line))
                {
                    if(trim(line).empty()) continue;
                    printBook(line);
                }
            }
        }
        else
        {
            cout << "Files are not Open" << endl;
        }

        bookFile.close();
    }

    void searchBook()
    {
        ensureFileExists("bookFile.txt");
        ensureFileExists("bookcopies.txt");
        openFile(bookFile, "bookFile.txt", ios::in | ios::out);
        openFile(bookCopies, "bookcopies.txt", ios::in | ios::out);

        int choice;
        isInputValid(choice, "1.Search by Author\n 2.Search by ID\n 3.Search by Title\n Choose option ('1' , '2' or '3'): ");

        switch(choice)
        {
            case 1:
            {
                string Author = getValidatedString("Enter Author: ", "Author name", AUTHOR_WIDTH);
                searchByAuthor(bookFile, Author, true);
                break;
            }
            case 2:
            {
                string Id = getValidatedString("Enter book_ID: ", "Book ID", ID_WIDTH);
                string book = searchByID(bookFile, Id, false, true);

                if(book == "false")
                {
                    cout << "Book not Found!" << endl;
                }
                else
                {
                    printBook(book);
                }
                break;
            }
            case 3:
            {
                string title = getValidatedString("Enter Book_Title: ", "Book title", TITLE_WIDTH);
                searchByTitle(bookFile, title, true);
                break;
            }
            default:
            {
                cout << "Invalid Choice!" << endl;
                break;
            }
        }

        bookFile.close();
        bookCopies.close();
    }

    void viewAllMembers()
    {
        ensureFileExists("MembersFile.txt");
        openFile(membersDetailFile, "MembersFile.txt", ios::in | ios::out);
        if(membersDetailFile.is_open())
        {
            string line = "";
            membersDetailFile.seekg(0, ios::end);

            if(membersDetailFile.tellg() == 0)
            {
                cout << "Empty Record!" << endl;
            }
            else
            {
                membersDetailFile.seekg(0);
                cout << left << setw(20) << "Member_ID" << left << setw(20) << "Name"
                     << left << setw(20) << "Contact" << left << setw(20) << "PIN" << endl;
                while(getline(membersDetailFile, line))
                {
                    if(trim(line).empty()) continue;
                    printBook(line, 4);
                }
            }
        }
        membersDetailFile.close();
    }

    void viewSpecificMember()
    {
        ensureFileExists("MembersFile.txt");
        ensureFileExists("MembersRecordFile.txt");
        openFile(membersDetailFile, "MembersFile.txt", ios::in | ios::out);
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);

        if(membersDetailFile.is_open() && membersRecord.is_open())
        {
            membersDetailFile.seekg(0, ios::end);
            if(membersDetailFile.tellg() == 0)
            {
                cout << "Empty Record! No members registered." << endl;
                membersDetailFile.close();
                membersRecord.close();
                return;
            }
            membersDetailFile.clear();
            membersDetailFile.seekg(0, ios::beg);

            string ID = getValidatedString("Enter Member_ID: ", "Member ID", ID_WIDTH);
            string Member_ID = convertToLower(trim(ID));

            bool isFound = false;
            string line = "";

            membersDetailFile.seekg(0);
            while(getline(membersDetailFile, line))
            {
                if(trim(line).empty()) continue;
                string memberID = convertToLower(trim(getSpecificEntity(line, 0, '\t')));
                if(Member_ID == memberID)
                {
                    cout << "___Member_Details___" << endl;
                    cout << "Member ID: " << trim(getSpecificEntity(line, 0, '\t')) << endl;
                    cout << "Name: " << trim(getSpecificEntity(line, 1, '\t')) << endl;
                    cout << "Contact: " << trim(getSpecificEntity(line, 2, '\t')) << endl;
                    cout << "PIN: " << trim(getSpecificEntity(line, 3, '\t')) << endl;
                    isFound = true;
                    break;
                }
            }

            if(isFound)
            {
                bool hasRecords = false;
                string Line = "";
                membersRecord.seekg(0);
                while(getline(membersRecord, Line))
                {
                    if(trim(Line).empty()) continue;
                    string MemberID = convertToLower(trim(getSpecificEntity(Line, 0, '\t')));
                    if(Member_ID == MemberID)
                    {
                        if(!hasRecords)
                        {
                            printHeader(true);
                            hasRecords = true;
                        }
                        printBook(Line);
                    }
                }
                if(!hasRecords)
                {
                    cout << "No borrowed books for this member." << endl;
                }
            }
            else
            {
                cout << "Member Not Found" << endl;
            }
        }
        else
        {
            cout << "Files are not open!" << endl;
        }

        membersDetailFile.close();
        membersRecord.close();
    }

    void registerMember()
    {
        ensureFileExists("MembersFile.txt");
        openFile(membersDetailFile, "MembersFile.txt", ios::in | ios::out | ios::app);
        if(membersDetailFile.is_open())
        {
            string name = getValidatedString("Enter Member Name: ", "Member name", NAME_WIDTH);
            string ContactNumber = getValidatedContact();
            string MemberID = generateID(membersDetailFile, name, true);
            string pin = getValidatedPIN();

            setMember(name, ContactNumber, MemberID, pin);
            cout << "Member Added Successfully!" << endl;
        }
        else
        {
            cout << "File is not Open!" << endl;
        }

        membersDetailFile.close();
    }

    bool hasBorrowedBooks(const string& memberID)
    {
        ensureFileExists("MembersRecordFile.txt");
        fstream recordFile;
        recordFile.open("MembersRecordFile.txt", ios::in);

        if(recordFile.is_open())
        {
            string line;
            while(getline(recordFile, line))
            {
                if(trim(line).empty()) continue;
                string recordMemberID = convertToLower(trim(getSpecificEntity(line, 0, '\t')));
                if(recordMemberID == convertToLower(trim(memberID)))
                {
                    recordFile.close();
                    return true;
                }
            }
            recordFile.close();
        }
        return false;
    }

    void removeMember()
    {
        ensureFileExists("MembersFile.txt");
        ensureFileExists("MembersRecordFile.txt");

        fstream checkFile;
        checkFile.open("MembersFile.txt", ios::in);
        if(checkFile.is_open())
        {
            checkFile.seekg(0, ios::end);
            if(checkFile.tellg() == 0)
            {
                cout << "Empty Record! No members to remove." << endl;
                checkFile.close();
                return;
            }
            checkFile.close();
        }

        fstream tempMemberFile;
        tempMemberFile.open("tempMemberFile.txt", ios::out | ios::trunc);

        fstream tempRecordFile;
        tempRecordFile.open("tempRecordFile.txt", ios::out | ios::trunc);

        openFile(membersDetailFile, "MembersFile.txt", ios::in | ios::out);
        openFile(membersRecord, "MembersRecordFile.txt", ios::in | ios::out);

        if(membersDetailFile.is_open())
        {
            string ID = getValidatedString("Enter Member ID to Remove: ", "Member ID", ID_WIDTH);
            string targetID = convertToLower(trim(ID));

            bool isFound = false;
            string line = "";

            membersDetailFile.seekg(0);
            while(getline(membersDetailFile, line))
            {
                if(trim(line).empty()) continue;
                string memberID = convertToLower(trim(getSpecificEntity(line, 0, '\t')));
                if(targetID == memberID)
                {
                    isFound = true;
                }
                else
                {
                    tempMemberFile << line << endl;
                }
            }

            if(isFound)
            {
                if(hasBorrowedBooks(targetID))
                {
                    cout << "Cannot remove member! Member has borrowed books that must be returned first." << endl;
                    membersDetailFile.close();
                    tempMemberFile.close();
                    remove("tempMemberFile.txt");
                    if(membersRecord.is_open()) membersRecord.close();
                    tempRecordFile.close();
                    remove("tempRecordFile.txt");
                    return;
                }

                if(membersRecord.is_open())
                {
                    string recordLine;
                    membersRecord.seekg(0);
                    while(getline(membersRecord, recordLine))
                    {
                        if(trim(recordLine).empty()) continue;
                        string recordMemberID = convertToLower(trim(getSpecificEntity(recordLine, 0, '\t')));
                        if(recordMemberID != targetID)
                        {
                            tempRecordFile << recordLine << endl;
                        }
                    }
                    membersRecord.close();
                    tempRecordFile.close();
                    remove("MembersRecordFile.txt");
                    rename("tempRecordFile.txt", "MembersRecordFile.txt");
                }

                membersDetailFile.close();
                tempMemberFile.close();
                remove("MembersFile.txt");
                rename("tempMemberFile.txt", "MembersFile.txt");

                cout << "____Member_Removed____" << endl;
            }
            else
            {
                cout << "Member Not Found!" << endl;
                membersDetailFile.close();
                tempMemberFile.close();
                remove("tempMemberFile.txt");
                if(membersRecord.is_open()) membersRecord.close();
                tempRecordFile.close();
                remove("tempRecordFile.txt");
            }
        }
        else
        {
            cout << "File is not Open!" << endl;
        }
    }

public:
    void librarianMenu()
    {
        ensureFileExists("librarianFile.txt");
        openFile(LibrarianFile, "librarianFile.txt", ios::in | ios::out);
        bool isFound = Login(LibrarianFile);
        bool isExit = false;

        if(isFound)
        {
            int choice;

            while(true)
            {
                isInputValid(choice, "____Librarian_Menu____\n 1.Add Book\n 2.Remove Book\n 3.View All Books\n 4.View Book Copies\n 5.View Specific Member\n 6.View All Members\n 7.Search Book\n 8.Register Member\n 9.Remove Member\n 10.Exit\n Select option among(1__10): ");

                switch(choice)
                {
                    case 1:
                        addBook();
                        break;
                    case 2:
                        DeleteBook();
                        break;
                    case 3:
                        viewAllBooks();
                        break;
                    case 4:
                        viewBookCopies();
                        break;
                    case 5:
                        viewSpecificMember();
                        break;
                    case 6:
                        viewAllMembers();
                        break;
                    case 7:
                        searchBook();
                        break;
                    case 8:
                        registerMember();
                        break;
                    case 9:
                        removeMember();
                        break;
                    case 10:
                        isExit = true;
                        break;
                    default:
                        cout << "Invalid Choice!" << endl;
                        break;
                }

                if(isExit)
                {
                    break;
                }
            }
        }
        else
        {
            cout << "Librarian not Found!" << endl;
        }

        LibrarianFile.close();
    }
};

template<typename T>
void inputData(T& choice, string message)
{
    cout << message << endl;
    while(!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid Choice! \nPlease Enter Again\n" << message << endl;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main()
{
    Member member;
    Librarian librarian;

    bool isExit = false;
    int choice;

    while(true)
    {
        inputData(choice, "____Main_Menu____\n 1.Librarian Mode\n 2.Member Mode\n 3.Exit\n Select Option(1, 2 or 3): ");

        switch(choice)
        {
            case 1:
                librarian.librarianMenu();
                break;
            case 2:
                member.memberMenu();
                break;
            case 3:
                isExit = true;
                break;
            default:
                cout << "Invalid Choice!" << endl;
                break;
        }

        if(isExit)
        {
            break;
        }
    }

    cout << "____Shut_Down___" << endl;
    return 0;
}

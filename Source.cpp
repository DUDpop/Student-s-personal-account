#include <iostream>
#include <sqlite3.h>
#include <string>
#include <cstring> 
#include <ctime>  
#include <iomanip>
#include <vector>
#include <algorithm>
#include <sstream>


using namespace std;

int x = 0;

void menu()
{
    cout << "1) Profile" << endl
         << "2) Orvi" << endl
         << "3) Rating" << endl
         << "4) Exams" << endl
         << "5) Group" << endl
         << "6) Activity" << endl
         << "7) Library" << endl
         << "0) Exit" << endl
         << "Your choise: ";
    cin >> x;
    system("cls");
}

static int callback(void* NotUsed, int argc, char** argv, char** azColName) {
    for (int i = 0; i < argc; i++) {
        cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << endl;
    }
    cout << endl;
    return 0;
}

bool printProfile(const string& dbPath) {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;

    rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    string sql = "SELECT * FROM profile";

    rc = sqlite3_exec(db, sql.c_str(), callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

bool printORVI(const string& dbPath) {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;

    rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    string sql = "SELECT * FROM orvi";

    rc = sqlite3_exec(db, sql.c_str(), callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

bool printRating(const string& dbPath) {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;

    rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    string sql = "SELECT * FROM rating";

    rc = sqlite3_exec(db, sql.c_str(), callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

bool printExams(const string& dbPath) {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;

    rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    char** result;
    int nRow, nCol;
    
    string sql = "SELECT * FROM exams";
    rc = sqlite3_get_table(db, sql.c_str(), &result, &nRow, &nCol, &zErrMsg);
    
    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return false;
    }

    if (nRow == 0) {
        cout << "No exam data found." << endl;
        sqlite3_free_table(result);
        sqlite3_close(db);
        return true;
    }
    vector<int> gradeColumnIndices;
    for (int i = 0; i < nCol; i++) {
        string colName = result[i];
        string colLower = colName;
        transform(colLower.begin(), colLower.end(), colLower.begin(), ::tolower);
        if (colLower.find("id") == string::npos && 
            colLower.find("name") == string::npos &&
            colLower.find("student") == string::npos &&
            colLower.find("имя") == string::npos &&
            colLower.find("фамилия") == string::npos &&
            colLower.find("subject") == string::npos &&
            colLower.find("предмет") == string::npos) {
            gradeColumnIndices.push_back(i);
        }
    }

    vector<double> allGrades;

    for (int i = 0; i < nRow; i++) {
        for (int j = 0; j < nCol; j++) {
            int index = (i + 1) * nCol + j;
            cout << result[j] << ": " << (result[index] ? result[index] : "NULL") << endl;
            
            bool isGradeColumn = false;
            for (int gradeColIdx : gradeColumnIndices) {
                if (j == gradeColIdx) {
                    isGradeColumn = true;
                    break;
                }
            }
            
            if (isGradeColumn && result[index]) {
                char* endPtr;
                double grade = strtod(result[index], &endPtr);
                if (*endPtr == '\0' && grade >= 0 && grade <= 100) {
                    allGrades.push_back(grade);
                }
            }
        }
        cout << endl;
    }

    cout << "\n========================================" << endl;
    if (!allGrades.empty()) {
        double sum = 0.0;
        for (double grade : allGrades) {
            sum += grade;
        }
        double average = sum / allGrades.size();
        
        cout << "Average Grade: " << fixed << setprecision(2) << average << endl;
    } else {
        cout << "Average Grade: No numeric grades found" << endl;
    }
    cout << "========================================" << endl << endl;

    sqlite3_free_table(result);
    sqlite3_close(db);
    return true;
}

bool printGroup(const string& dbPath) {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;
    int sortChoice = 0;
    
    cout << "\n========================================" << endl;
    cout << "Sort students by surname:" << endl;
    cout << "1) Alphabetical order (A-Z)" << endl;
    cout << "2) Reverse alphabetical order (Z-A)" << endl;
    cout << "3) No sorting" << endl;
    cout << "========================================" << endl;
    cout << "Your choice: ";
    cin >> sortChoice;
    system("cls");

    rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    string sql = "SELECT * FROM group_members";
    
    sqlite3_stmt* stmt_info;
    rc = sqlite3_prepare_v2(db, "PRAGMA table_info(group_members)", -1, &stmt_info, nullptr);
    vector<string> columnNames;
    if (rc == SQLITE_OK) {
        while (sqlite3_step(stmt_info) == SQLITE_ROW) {
            const char* colName = (const char*)sqlite3_column_text(stmt_info, 1);
            if (colName) {
                columnNames.push_back(string(colName));
            }
        }
        sqlite3_finalize(stmt_info);
    }
    
    string surnameField = "";
    for (const string& col : columnNames) {
        string colLower = col;
        transform(colLower.begin(), colLower.end(), colLower.begin(), ::tolower);
        if (colLower.find("surname") != string::npos || 
            colLower.find("last_name") != string::npos ||
            colLower.find("family_name") != string::npos ||
            colLower.find("фамилия") != string::npos ||
            colLower == "surname" ||
            colLower == "lastname") {
            surnameField = col;
            break;
        }
    }
    
    if (surnameField.empty() && columnNames.size() > 1) {
        surnameField = columnNames[1];
    }

    if (!surnameField.empty() && (sortChoice == 1 || sortChoice == 2)) {
        if (sortChoice == 1) {
            sql += " ORDER BY \"" + surnameField + "\" COLLATE NOCASE ASC";
        } else {
            sql += " ORDER BY \"" + surnameField + "\" COLLATE NOCASE DESC";
        }
    }

    rc = sqlite3_exec(db, sql.c_str(), callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

bool printActivity(const string& dbPath) {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;

    rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    string sql = "SELECT * FROM activity";

    rc = sqlite3_exec(db, sql.c_str(), callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

bool printLibraryData(const string& dbPath) {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;

    rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    string sql = "SELECT * FROM library";
    rc = sqlite3_exec(db, sql.c_str(), callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        cerr << "SQL error (select): " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

bool addBookOrder(const string& dbPath, const string& bookName) {
    sqlite3* db;
    char* zErrMsg = 0;
    int rc;

    rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc) {
        cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    string sql = "INSERT INTO library (book_name, status) VALUES (?, ?)";
    sqlite3_stmt* stmt;
    rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        cerr << "SQL error (prepare): " << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        return false;
    }

    rc = sqlite3_bind_text(stmt, 1, bookName.c_str(), -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK) {
        cerr << "SQL error (bind 1): " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return false;
    }

    rc = sqlite3_bind_text(stmt, 2, "not received", -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK) {
        cerr << "SQL error (bind 2): " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return false;
    }


    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "SQL error (step): " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return false;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return true;
}

int main() {
    setlocale(LC_ALL, "ru");
    string dbPath = "iis.db";
    string bookName;

    int y = 0;  int enter_login = 0;  int pass = 0;
    int login = 34880070;  int password = 333;
        
    while (login != enter_login || password != pass) {
        cout << "Enter login: " << endl;    cin >> enter_login; system("cls");
        cout << "Enter password: " << endl; cin >> pass;    system("cls");
        if (login != enter_login || password != pass) {
            cout << "data doesn't match" << endl;
            system("pause");
            system("cls");
            }
        else {
            cout << "Welcome back Pelesa K.D." << endl; system("pause"); system("cls");
        }
        }

    menu();

    while (x != 0)
    {
        switch (x) {
        case 1:
            system("cls");
            printProfile(dbPath);
            system("pause");
            system("cls");
            menu();
            break;

        case 2:
            system("cls");
            printORVI(dbPath);
            system("pause");
            system("cls");
            menu();
            break;

        case 3:
            system("cls");
            printRating(dbPath);
            system("pause");
            system("cls");
            menu();
            break;

        case 4:
            system("cls");
            printExams(dbPath);
            system("pause");
            system("cls");
            menu();
            break;

        case 5:
            system("cls");
            printGroup(dbPath);
            system("pause");
            system("cls");
            menu();
            break;

        case 6:
            system("cls");
            printActivity(dbPath);
            system("pause");
            system("cls");
            menu();
            break;

        case 7:
            system("cls");
            printLibraryData(dbPath);
            cout << "Would you like to order a book? (1 - yes/0 - no)";
            cin >> y;
            if (y == 1) {
                string bookName;
                system("cls");
                cout << "Enter book to order  ";
                getline(cin >> ws, bookName);


                if (addBookOrder(dbPath, bookName)) {
                    system("cls");
                    cout << "Book order added successfully!" << endl;
                    cout << "The book is waiting" << endl;
                    system("pause");
                }
            }
                system("cls");
                printLibraryData(dbPath);
                system("pause");
                system("cls");
                menu();
                break;
            case 0:
                system("pause");
                system("cls");
                menu();
                break;
            
            break;
        }
    }
    return 0;
}
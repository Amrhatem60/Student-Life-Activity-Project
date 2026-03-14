/*------------------------------------------------------------/
-- > Project Name : Student Life Analysis
-- > The propose of the program : 
/*-------------------------------------------------------------*/ 


#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>
#include <limits>
#include <set>
#include <algorithm>
using namespace std;

// Colors , iam get this colors from chat gpt to use it in cout of our data to give it a better style in console
#define RESET  "\033[0m" // to reset the color after use it , to avoid any mistake in color style of our code
#define GREEN  "\033[32m" 
#define YELLOW "\033[33m"  
#define CYAN   "\033[36m"
#define MAGENTA "\033[35m"
#define WHITE  "\033[37m"
#define BLUE   "\033[34m"
#define RED    "\033[31m"
#define BRIGHT_RED     "\033[91m"
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_BLUE    "\033[94m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_WHITE   "\033[97m"
#define DARK_GRAY "\033[90m"
#define BOLD      "\033[1m"   
#define UNDERLINE "\033[4m"      

// decleration & intilization the constant variable 
const int NUM_WEEKS = 16; 


// Struct , one of data structure to make an object of activity include activity ( name , type , week , number of hours)
// iam used this type of data structure to increase performance and speed of the program...
struct Activity 
{
    string name;
    string type;
    int week;
    int hours;
};


// Function to clear input buffer of cin if data entered inside it is wrong and return it clean
void clearInputBuffer()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return;
}




// 3 Input Functions helpers, to use it in Add_Activity function

string activityNameInput( const string& msg ) {
    string s;
    bool valid;

    do {
        valid = true;
        cout << msg;
        getline(cin, s);

        if (s.empty()) {
            cout << RED << "Invalid, Activity name can't be empty \n" << RESET;
            valid = false;
            continue;
        }

        for (char c : s) {
            if (!isalpha(c) && c != ' ') {
                cout << RED << "Invalid input, Activity name must String only \n" << RESET;
            
                clearInputBuffer();
                valid = false;
                break;
            }
        }

    } while (!valid);

    return s;
}


string activityTypeInput(const string& msg) {
    string m;
    bool valid;

    do {
        valid = true;
        cout << msg;
        getline(cin, m);

        if (m.empty()) {
            cout << RED << "Invalid, Activity type can't be empty \n" << RESET;
            valid = false;
            continue;
        }

        for (char c : m) {
            if (!isalpha(c) && c != ' ') {
                cout << RED << "Invalid input, Activity type must String only \n" << RESET;
                clearInputBuffer();
                valid = false;
                break;
            }
        }

    } while (!valid);

    return m;
}




int weekInput( const string &msg , int mn , int mx ) {
    int x;
    while (true) {
        cout << msg;
        cin >> x;
        if ( x >= mn && x <= mx ) {
            clearInputBuffer();
            return x;        
        }
        cout << RED << "invalid input, week must be integer & in range [ 1 - 16 ]\n" << RESET;
        clearInputBuffer();
    }
}

int hoursInput( const string &msg ) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && x > 0 ) {
            clearInputBuffer();
            return x;
        }
        cout << RED << "Invalid input, duration must be integer & positive \n" << RESET;
        clearInputBuffer();
    }
}

int multipleActivity( const string &msg ) { ///// test
    int u;
    while (true) {
        cout << msg;
        if (cin >> u && u > 0 ) {
            clearInputBuffer();
            return u;
        }
        cout << RED << "Invalid input, Number must be integer & positive \n" << RESET;
        clearInputBuffer();
    }
}

// function to add activity and saved entered data inside container ( vector ) called activities..
// we use vector because this container is daynamic array and can change in size easily and we can add or erase any data inside it easily 

void addActivity( vector < Activity > &activities ) {
    cout << BLUE << "\n Add Your Activity Here : \n" << RESET;
    clearInputBuffer();
    string name = activityNameInput( " - Enter Activity Name : " );
    string type = activityTypeInput( " - Enter Activity Type : " );
    int week = weekInput(" - Enter Week in range [ 1 , 16 ] : ", 1 , NUM_WEEKS);
    int hours = hoursInput(" - Enter Duration : ");

    activities.push_back( { name , type , week , hours } );
    // we use push_back to add activity data at the end of container ( vector )

    cout << GREEN << "Great! Activity Added Successfully.. \n" << RESET;
}

// Function to Show activities table, display the table of activity you entered 
void showActivityTable( const vector < Activity > &activities ) {
    if ( activities.empty() ) {
        cout << YELLOW << "\n No Activities added & available in the program, Return to the menu \n" << RESET;
        return;
    }

    cout << "\n--------------------------------------------\n";
    cout << BOLD << CYAN;
    cout << "ACTIVITIES TABLE\n";
    
    
    cout << GREEN
         << setw(5)  << left << "ID"
         << setw(25) << left << "Name"
         << setw(15) << left << "Type"
         << setw(6)  << left << "Week"
         << setw(6)  << left << "Hours"
         << RESET << endl;

    cout << WHITE << "\n-------------------------------------------------------------- \n" << RESET;

    for (int i = 0; i < activities.size(); i++) {
        cout << YELLOW << setw(5) << left << i+1 << RESET
             << WHITE
             << setw(25) << left << activities[i].name
             << setw(15) << left << activities[i].type
             << setw(6)  << left << activities[i].week
             << setw(6)  << left << activities[i].hours
             << RESET << endl;
    }
    cout << "\n--------------------------------------------\n";
}
void activityAdminAnalysis(const vector<Activity> &activities) {
    
    // To check if there's activity found to continue or not
    if (activities.empty()) {
        cout << YELLOW << "\n No Activities added & available in the program, Return to the menu \n" << RESET;
        return;
    }


    cout << CYAN << "\n Analysis of activities here : \n" << RESET;

    // This part to calculate Activity per type
    map <string, int> typeCount;
    for (const auto a : activities) 
    {
        typeCount[a.type]++;
    }
    cout << MAGENTA << "\n Activities / Type : \n" << RESET;
    for (const auto &pair : typeCount) {
        cout << " - " << pair.first << ": " << pair.second << endl;
    }


    // to calculate total hours of all activity 
    int totalHours = 0;
    for (const auto a : activities) 
    {
        totalHours += a.hours;
    }
    cout << MAGENTA << "\n Total Hours of all activities : \n" << RESET
         << " - " << totalHours << endl;


    // To determine busiest week with activity and weeks with no activity
    set <int> activeWeeks;
    const int totalWeeks = 16;
    for (const auto a : activities) 
    { 
        activeWeeks.emplace(a.week);
    }

    cout << MAGENTA << "\n Weeks with activities : \n" << RESET;
    for ( auto Week : activeWeeks ) {
        cout << " - Week " << Week << endl;
    }
    
    cout << MAGENTA << "\n Empty weeks (no activities) : \n" << RESET;
    for (int i = 1; i <= totalWeeks; i++) {
        if (activeWeeks.find(i) == activeWeeks.end()) {
            cout << " - Week " << i << endl;
        }
    }

} 

// =============================================================================================
void activityStudentAnalysis(const vector<Activity> &activities) {
    
    // To check if there's activity found to continue or not
    if (activities.empty()) {
        cout << YELLOW << "\n No Activities added & available in the program, Return to the menu \n" << RESET;
        return;
    }
    

    cout << CYAN << "\n Analysis of activities here : \n" << RESET;



    // This part to calculate Activity per type
    map <string, int> typeCount;
    for (const auto a : activities) 
    {
        typeCount[a.type]++;
    }
    cout << MAGENTA << "\n Activities / Type : \n" << RESET;
    for (const auto &pair : typeCount) {
        cout << " - " << pair.first << ": " << pair.second << endl;
    }


    // to calculate total hours of all activity 
    int totalHours = 0;
    for (const auto a : activities) 
    {
        totalHours += a.hours;
    }
    cout << MAGENTA << "\n Total Hours of all activities : \n" << RESET
         << " - " << totalHours << endl;


    map <string, int> count;
    map <string, double> scoreCount = {
        {"Study", 6},
        {"Tech", 2},
        {"Sport", 1},
        {"Fun", 1},
        {"Trip", 3},
        {"Academic", 6},
        {"Sports", 1},
        {"Workshop", 5},
        {"Culture", 3},
        {"Gym", 3}

    };

    double score = 0;

    for (const auto& activity : activities) {
        score += scoreCount[activity.type];
    }

    cout << MAGENTA << "\n Productivity Score:  " << RESET << score << endl;

    if (score >= 20)
        cout << "Status: Highly Productive\n";
    else if (score >= 10)
        cout << "Status: Medium Productivity\n";
    else
        cout << "Status: Low Productivity\n";

    

    for (const auto activity : activities) {
        count[activity.type]++;
    }

    cout << MAGENTA << "\n Life Balance Report :" << RESET << endl;

    if ( count["Study"] > count["Fun"] + count["Sport"] || count["Academic"] > count["Sports"] + count["Trip"] )
        cout << "- Too much study / Academic, poor balance\n";

    if (count["Sport"] == 0 && count["Sports"] == 0 && count["Gym"] == 0)
        cout << "- No physical activities detected\n";

    if (count["Fun"] == 0 && count["Sports"] == 0 && count["Trip"] == 0)
        cout << "- No entertainment activities detected\n";
       

    for (const auto activity : activities) {
        count[activity.type]++;
    }

    cout << MAGENTA << "\nSmart Recommendations :" << RESET << endl;

    if (count["Sport"] == 0 && count["Fun"] == 0 && count["Sports"] == 0 && count["Trip"] == 0 && count["Gym"] == 0 )
            cout << "- Take breaks to reduce stress and for better health \n" 
                 << "- we suggested to take breaks to reduce stress and participate in fun & sports activity\n" 
                 << "- For ex: Football - Gym , or any sports activity for better health\n";
}

void Show_Title() {
    cout << BOLD << DARK_GRAY;
    cout << "====================================\n";
    cout << "      STUDENT LIFE ANALYSIS SYSTEM   \n";
    cout << "====================================\n";
    cout << RESET;
}


void showMenu() {
    cout << MAGENTA << "\n Choose From Here :  \n" << RESET;
    cout << BOLD <<  "  To add activities, Type [1] \n" << RESET;
    cout << BOLD << "  To display table of activities , Type [2] \n " << RESET;
    cout << BOLD << " To analyze activities, Type [3]" << RESET << DARK_GRAY << " [ For Admin Only ]\n" << RESET ;
    cout << BOLD << "  To analyze activities, Type [4]" << RESET << DARK_GRAY << " [ For Students ]\n"<< RESET ;
    cout <<  "  [0]" << BOLD <<  " Terminate The Program" << RESET << YELLOW << " [ Exit from program & delete all data ]\n" << RESET;
}




int main() {
    vector <Activity> activities;
    int choice;

    while (true) {
        Show_Title();
        showMenu();
        cout << BLUE << "\n Enter choice : ";
        cin >> choice;
        clearInputBuffer();

        switch (choice) {
            case 1: {
                int n = multipleActivity( " How many activities you want to add ? ");
                clearInputBuffer();
                for (int i = 0; i < n; i++)
                {
                    addActivity(activities);
                }
                break;
            }
            case 2:
                showActivityTable(activities);
                break;
            case 3:
                activityAdminAnalysis(activities);
                break;
            case 4:
                activityStudentAnalysis(activities);
                break;    
            case 0:
                cout << GREEN << "The program is terminate...\n" << RESET;
                return 0;
            default:
                cout << RED << "Invalid choice, please choose valid input \n" << RESET;
        }
    }
             return 0;
}

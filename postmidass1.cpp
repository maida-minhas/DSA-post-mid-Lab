#include <iostream>
#include <limits>
#include <vector>
#include <string>
using namespace std;

class ItemType {
    string flightID;
    string destination;
    string departureTime;
    string status;
    double duration;
    string arrival;
    string date;
public:
    ItemType() {
        flightID = "";
        destination = "";
        departureTime = "";
        status = "";
        duration = 0;
        arrival="";
        date="";
    }

    ItemType(string fID, string dest, string dTime, string stat, double dur, string arr,string d) {
        flightID = fID;
        destination = dest;
        departureTime = dTime;
        status = stat;
        duration = dur;
        arrival=arr;
        date=d;
    }
        bool containsOnlyLetters(const string& str) {
        for(char c : str) {
            if(!isalpha(c) && c != ' ') return false;
        }
        return true;
    }

    bool isValidTimeFormat(const string& time) {
        if(time.length() != 4) return false;
        for(char c : time) {
            if(!isdigit(c)) return false;
        }
        int hours = stoi(time.substr(0, 2));
        int minutes = stoi(time.substr(2, 2));
        if (hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59){
            return true;
        }
        else {
            return false;
        }
    }
     void setDuration(double hours) {  
        if(hours > 0) {
            duration = static_cast<int>(hours * 60);  
        } else {
            cout << "Error: Duration must be positive!" << endl;
        }
    }

    void setFlightID(string fID) {
        if(fID.length() <= 10) {
            flightID = fID;
        } else {
            cout << "Error: Flight ID too long!" << endl;
        }
    }
    void setDestination(string dest) { 
        if(containsOnlyLetters(dest)) {
            destination = dest;
        } else {
            cout << "Error: Destination should contain only letters!" << endl;
        }
    }
    void setDepartureTime(string dTime) {
        if(isValidTimeFormat(dTime)) {
            departureTime = dTime;
        } else {
            cout << "Error: Invalid time format! Use HHMM" << endl;
        }
    }
    void setStatus(string temp) {
        string upperTemp = "";
        for(char c : temp) {
            upperTemp += toupper(c);
        }
        if(upperTemp == "DEPARTED" || upperTemp == "DELAYED" || upperTemp == "LANDED" || 
            upperTemp == "UNKNOWN" || upperTemp == "CANCELLED") {
            status = upperTemp;
        } else {
            cout << "Error: Invalid status!" << endl;
        status = "UNKNOWN";
        }
    }

    void setArrival(string arr ) {
        if(isValidTimeFormat(arr)) {
            arrival = arr;
        } else {
            cout << "Error: Invalid time format! Use HHMM" << endl;
        }
    }
    void setDate(string d ) {
        if(d.length() == 10 && d[4] == '-' && d[7] == '-') {
            date = d;
        } else {
            cout << "Error: Date must be YYYY-MM-DD!" << endl;
        }
    }

    string getFlightID() const { return flightID; }
    string getDestination() const { return destination; }
    string getDepartureTime() const { return departureTime; }
    string getStatus() const { return status; }
    double getDurationInHours() const{
        return static_cast<double>(duration)/60.0;
    }
    int getDuration() const { return duration; }
    string getArrival() const {return arrival; }
    string getDate() const {return date; }

    friend istream& operator>>(istream& is, ItemType& item);
    friend ostream& operator<<(ostream& os, const ItemType& item);

    bool operator==(const ItemType& other) const {
        return flightID == other.flightID;
    }
    bool operator!=(const ItemType& other) const {
        return flightID != other.flightID;
    }
    bool operator>(const ItemType& other) const {
        return flightID > other.flightID;
    }
    bool operator<(const ItemType& other) const {
        return flightID < other.flightID;
    }
    bool sameDestination(const ItemType& a, const ItemType& b) {
    if (a.getDestination() == b.getDestination()){
        return true;
    }
    else {
        return false;
    }
    }
    bool sameDate(const ItemType& a, const ItemType& b) {
    if (a.getDate() == b.getDate()){
        return true;
    }
    else {
        return false;
    }
    }
    string checkStatus(ItemType& item){
    string status = item.getStatus();
 
    string upperStatus = "";
    for(char c : status) {
        upperStatus += toupper(c);
    }
    if(upperStatus == "DEPARTED") {
        return "Departed";
    }
    if(upperStatus == "LANDED") { 
        return "Landed";
    }
    if(upperStatus == "DELAYED") {
        return "Delayed";
    }
    if(upperStatus == "CANCELLED") {
        return "Cancelled";
    }
    if(upperStatus == "UNKNOWN") {
        return "Unknown";
    }
    return "Status Unknown";
}
    string CalculateETA(ItemType x){
        string str;
        str=x.getDepartureTime();
        if (str.empty() || x.getDuration() <= 0) {
        return "Invalid data";
    }
        int hours=stoi(str.substr(0,2));
        int minutes=stoi(str.substr(2,2));
        hours=hours*60;
        int eta=hours+minutes+x.getDuration();
        int newHours=(eta/60)%24;
        int newMins=eta%60;
        int Eta=(newHours*100)+newMins;
        string ETA = to_string(Eta);
        if (ETA.length() < 4) {
        ETA = string(4 - ETA.length(), '0') + ETA;
        }
        return ETA;
    }
};

istream& operator>>(istream& is, ItemType& item) {
    string temp;
    int tempInt;
    double tempDouble;

    while(true) {
        cout << "Enter Flight ID (max 10 characters): ";
        is >> temp;
        if(temp.length() <= 10) {
            item.setFlightID(temp);
            break;
        }
        cout << "Error: Flight ID too long! Max 10 characters.\n";
    }
    while(true) {
        cout << "Enter Destination (letters only): ";
        is >> temp;
        bool valid = true;
        for(char c : temp) {
            if(!isalpha(c)) {
                valid = false;
                break;
            }
        }
        if(valid) {
            item.setDestination(temp);
            break;
        }
        cout << "Error: Destination should contain only letters!\n";
    }
    while(true) {
        cout << "Enter Departure Time (HHMM): ";
        is >> temp;
        if(temp.length() == 4) {
            bool valid = true;
            for(char c : temp) if(!isdigit(c)) valid = false;
            if(valid) {
                int h = stoi(temp.substr(0,2));
                int m = stoi(temp.substr(2,2));
                if(h >= 0 && h <= 23 && m >= 0 && m <= 59) {
                    item.setDepartureTime(temp);
                    break;
                }
            }
        }
        cout<<"Invalid Format! Enter Again"<<endl;
    }
    while(true) {
        cout << "Enter Status : ";
        is >> temp;
        if(temp == "Departed" || temp == "DEPARTED" || temp == "Delayed" || temp == "DELAYED"|| temp == "Landed" || temp == "LANDED" ||
            temp == "Unknown" || temp == "UNKNOWN" || temp == "Cancelled" || temp == "CANCELLED") {
            item.setStatus(temp);
            break;
        }
        cout << "Error: Invalid status! Only use: Departed, Landed, Delayed, Cancelled, Unknown \n";
    }
    while(true) {
        cout << "Enter Duration (hours): ";  
        if(is >> tempDouble) {
            if(tempDouble > 0) {
                item.setDuration(tempDouble);  
                break;
            } else {
                cout << "Error: Duration must be positive!\n";
            }
        } else {
            cout << "Error: Please enter a valid number!\n";
            is.clear();
            is.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    while(true) {
        cout << "Enter Arrival Time (HHMM): ";
        is >> temp;
        if(temp.length() == 4) {
            bool valid = true;
            for(char c : temp) {
                if(!isdigit(c)) {
                    valid = false;
                    break;
                }
            }
            if(valid) {
                int hours = stoi(temp.substr(0, 2));
                int minutes = stoi(temp.substr(2, 2));
                if(hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59) {
                    item.setArrival(temp);
                    break;
                }
            }
        }
        cout << "Error: Invalid time format! Use HHMM (0000-2359)\n";
    }
    while(true) {
        cout << "Enter Date (YYYY-MM-DD): ";
        is >> temp;
        if(temp.length() == 10 && temp[4] == '-' && temp[7] == '-') {
            item.setDate(temp);
            break;
        }
        cout << "Error: Date must be in YYYY-MM-DD format!\n";
    }

    return is;
}

ostream& operator<<(ostream& os, const ItemType& item) {
    os << "Flight ID: " << item.flightID << "\n"
       << "Destination: " << item.destination << "\n"
       << "Departure Time: " << item.departureTime << "\n"
       << "Status: " << item.status << "\n"
       << "Duration: " << item.getDurationInHours() << " hours (" << item.duration << " minutes)\n"
       <<"Scheduled Arrival: "<<item.arrival <<"\n"
       <<"Date: "<<item.date<<"\n";
    return os;
}

struct Node {
    ItemType key;
    Node* Parent;
    Node* Left;
    Node* Right;
    Node() : key("","","","",0,"",""), Parent(nullptr), Left(nullptr), Right(nullptr) {}
    Node(ItemType k) : key(k), Parent(nullptr), Left(nullptr), Right(nullptr) {}

};
class Hotel { //CLASS FOR SURPRISE FEATURE-Allows passenger to book a ride in advance(at their destination) 
    string hotelName;
    string city;
    int availableRooms;
    double pricePerNight;
public:
    Hotel () : hotelName(""), city(""), availableRooms(0), pricePerNight(0.0) {}
    Hotel( string name, string c, int rooms, double price) 
        : hotelName(name), city(c), availableRooms(rooms), pricePerNight(price) {}
    string getHotelName() const { return hotelName; }
    string getCity() const { return city; }
    int getAvailableRooms() const { return availableRooms; }
    double getPricePerNight() const { return pricePerNight; }
    
    void bookRoom() { 
        if(availableRooms > 0) 
        {availableRooms--;} 
    }
    
    friend ostream& operator<<(ostream& os, const Hotel& hotel) {
        os << "Hotel: " << hotel.hotelName << " | City: " << hotel.city 
           << " | Rooms: " << hotel.availableRooms << " | Price: $" << hotel.pricePerNight;
        return os;
    }
    friend istream& operator>>(istream& is, Hotel& hotel) {
        cout << "Enter Hotel Name: ";
        is.ignore();
        getline(is, hotel.hotelName);
        cout << "Enter City: ";
        getline(is, hotel.city);
        cout << "Enter Available Rooms: ";
        is >> hotel.availableRooms;
        cout << "Enter Price Per Night: $";
        is >> hotel.pricePerNight;
        return is;
    }
};
class BSTree {
    public:
    Node* root;
    BSTree(){
        root=nullptr;
    }
    ~BSTree(){
        DeleteTree(root);
    }
    void DeleteTree(Node* x) {
        if (x != nullptr) {
            DeleteTree(x->Left);
            DeleteTree(x->Right);
            delete x;
        }
    }
    void clear() {
        DeleteTree(root);
        root = nullptr;
    }
    Node* Minimum(Node* x){
        while (x->Left!=NULL){
            x=x->Left;
        }
        return x;
    }
    Node* Maximum(Node* x){
        while (x->Right!=nullptr){
            x=x->Right;
        }
        return x;
    }
    Node* Successor(Node* x){
        if (x->Right!=nullptr){
            return Minimum(x->Right);
        }
        Node* y=x->Parent;
        while (y!=NULL and x==y->Right) {
            x=y;
            y=y->Parent;
        }
        return y;
    }
    Node* Predecessor(Node* x) {
    if (x->Left != nullptr) {
        return Maximum(x->Left);
    }
    Node* y = x->Parent;
    while (y != nullptr && x == y->Left) {
        x = y;
        y = y->Parent;
    }
    return y;
    }
    void Insert(ItemType k){
    Node* z= new Node;
    z->key=k;
    Node* y=NULL;
    Node* x=root;
    while (x!=NULL){
        y=x;
        if (z->key<x->key) {
            x=x->Left;
        }
        else {
            x=x->Right;
        }
    } 
    
    z->Parent=y;
    if (y==NULL)
    {
        root=z;
    }
    else if (z->key<y->key) {
        y->Left=z;
    }
    else {
        y->Right=z;
    }
    cout << "Flight " << k.getFlightID() << " inserted successfully!" << endl;
    }
    
    void Transplant(Node* u, Node* v){
        if (u->Parent == nullptr){
            root = v;
        }
        else if(u == u->Parent->Left){
            u->Parent->Left = v;
        }
        else {
            u->Parent->Right = v;
        }
        if (v != nullptr) {
            v->Parent = u->Parent;    
        }
    }

    void DeleteItem(ItemType k){
        Node* z=Search(root,k);
        if (z == nullptr) {
        cout << "Item not found in tree!" << endl;
        return;
        }
        if (z->Left==NULL){
            Transplant(z,z->Right);
        }
        else if (z->Right==NULL){
            Transplant(z,z->Left);
        }
        else {
            Node* y=Minimum(z->Right);
                if (y->Parent!=z->Right) {
                    Transplant(y,y->Right);
                    y->Right=z->Right;
                    y->Right->Parent=y;
                }
            Transplant(z,y);
            y->Left=z->Left;
            y->Left->Parent=y;   
        }
        delete z;
    }
    Node* Search(Node* x,ItemType k){
        while (x!=NULL && k!=x->key){
            if (k<x->key){
                x=x->Left;
            }
            else {
                x=x->Right;
            }
        }
        return x;
    }

    void Inorder(Node* x){
        if (x!=NULL){
            Inorder(x->Left);
            cout<<"------------------"<<endl;
            cout<<x->key;
            Inorder(x->Right);
        }
    }
    void Display() {
        if (root==NULL) {
            cout<<"Empty List"<<endl;
        }
        else {
        cout<<"---FLIGHT INFORMATION---"<<endl;
        Inorder(root);
        }
    }
    
    vector<ItemType> Comparison;
    vector<vector<ItemType>> groups; 
    void collectAll(Node* x) {
        if (x != NULL) {
            collectAll(x->Left);
            Comparison.push_back(x->key);
            collectAll(x->Right);
        }
    }
    
    void DestinationComparison(){
    ItemType* start = Comparison.data();
    ItemType* end = Comparison.data() + Comparison.size();
    for (int i=0; i<Comparison.size() ;i++){
        vector<ItemType> TempVector;
        string target=Comparison[i].getDestination();
        ItemType* cmp=&Comparison[0];
        while (cmp<end){
            if (cmp->getDestination()==target){
                TempVector.push_back(*cmp);
            }
            cmp++;
        }
        bool found=false;
        for (int j = 0; j < groups.size(); j++) {
            if (groups[j][0].getDestination() == target) {
            found = true;
            break;  
        }
        }

        if (!found) {
            groups.push_back(TempVector);
        }
    }
    }
    vector<vector<ItemType>> statusGroups; 
    void StatusComparison(){
    ItemType* start = Comparison.data();
    ItemType* end = Comparison.data() + Comparison.size();
    for (int i=0; i<Comparison.size() ;i++){
        vector<ItemType> TempVector;
        string target=Comparison[i].getStatus();  
        ItemType* cmp=&Comparison[0];
        while (cmp<end){
            if (cmp->getStatus()==target){  
                TempVector.push_back(*cmp);
            }
            cmp++;
        }
        bool found=false;
        for (int j = 0; j < statusGroups.size(); j++) {
            if (statusGroups[j][0].getStatus() == target) {  
            found = true;
            break;  
        }
        }

        if (!found) {
            statusGroups.push_back(TempVector);
        }
    }
    }
    vector<vector<ItemType>> DateGroups;
    void DateComparison(){               // SURPRISE FEATURE-We can search flights by date
    ItemType* start = Comparison.data();
    ItemType* end = Comparison.data() + Comparison.size();
    for (int i=0; i<Comparison.size() ;i++){
        vector<ItemType> TempVector;
        string target=Comparison[i].getDate();
        ItemType* cmp=&Comparison[0];
        while (cmp<end){
            if (cmp->getDate()==target){
                TempVector.push_back(*cmp);
            }
            cmp++;
        }
        bool found=false;
        for (int j = 0; j < DateGroups.size(); j++) {
            if (DateGroups[j][0].getDate() == target) {
            found = true;
            break;  
        }
        }

        if (!found) {
            DateGroups.push_back(TempVector);
        }
    }
    }
    vector <Hotel> hotels;
    vector<Hotel> findHotelsInCity(string city) {
        vector<Hotel> result;
        for(int i = 0; i < hotels.size(); i++) {
            if(hotels[i].getCity() == city) {
                result.push_back(hotels[i]);
            }
        }
        return result;
    }
    
    void displayAllHotels() {
        if(hotels.empty()) {
            cout << "No hotels in system." << endl;
            return;
        }
        for(int i = 0; i < hotels.size(); i++) {
            cout << i+1 << ". " << hotels[i] << endl;
        }
    }
};
int main() {
    BSTree flightTree;
    int choice;
    
    cout << "===== FLIGHT RESERVATION DIRECTORY ====="<<endl;

    do {
        cout << "\n1. Add New Flight" << endl;
        cout << "2. Delete Flight" << endl;
        cout << "3. Search Flight" << endl;
        cout << "4. Display All Flights" << endl;
        cout << "5. Search Flights by Date" << endl;
        cout << "6. Search Flights by Destination"  << endl; //Surprise Feature
        cout << "7. Group Flights by Destination" << endl;
        cout << "8. Group Flights by Status" << endl;
        cout << "9. Calculate ETA for a Flight" << endl;
        cout<< "10. View The Most Popular Destination"<<endl;
        cout<<"11. Access The Hotel Management System"<<endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: {
                ItemType newFlight;
                cin >> newFlight;
                if(flightTree.Search(flightTree.root, newFlight) != nullptr) {
                    cout << "Error: Flight ID " << newFlight.getFlightID() << " already exists!\n";
                    break;
                }
                flightTree.Insert(newFlight);
                break;
            }
            
            case 2: {
                string flightID;
                cout << "Enter Flight ID to delete: ";
                cin >> flightID;
                ItemType searchItem(flightID, "", "", "", 0, "", "");
                flightTree.DeleteItem(searchItem);
                cout<<"Flight "<<flightID<<" has been Deleted!"<<endl;
                break;
            }
            
            case 3: {
                string flightID;
                cout << "Enter Flight ID to search: ";
                cin >> flightID;
                ItemType searchItem(flightID, "", "", "", 0, "", "");
                Node* found = flightTree.Search(flightTree.root, searchItem);
                if (found != nullptr) {
                    cout << "Flight found:" << endl;
                    cout << found->key;
                } else {
                    cout << "Flight not found!" << endl;
                }
                break;
            }
            
            case 4: {
                flightTree.Display();
                break;
            }
            
            case 5: {
                string date;
                cout << "Enter date to search flights (YYYY-MM-DD): ";
                cin >> date;
    
                flightTree.Comparison.clear();
                flightTree.collectAll(flightTree.root);
    
                bool foundFlights = false;
                cout << "\n--- FLIGHTS ON " << date << " ---" << endl;
    
            for(int i = 0; i < flightTree.Comparison.size(); i++) {
                if (flightTree.Comparison[i].getDate() == date) {
                    foundFlights = true;
                    cout << "Flight ID: " << flightTree.Comparison[i].getFlightID() 
                    << " | To: " << flightTree.Comparison[i].getDestination()
                    << " | Departure: " << flightTree.Comparison[i].getDepartureTime()
                    << " | Status: " << flightTree.Comparison[i].getStatus() << endl;
                }
            }
    
            if (!foundFlights) {
            cout << "No flights found for date: " << date << endl;
            }
            break;
        }
            case 6: {
                string destination;
                cout << "Enter destination to search: ";
                cin >> destination;
    
                flightTree.Comparison.clear();
                flightTree.collectAll(flightTree.root);
    
                bool foundFlights = false;
                cout << "\n--- ALL FLIGHTS TO " << destination << " ---" << endl;
    
                for(int i = 0; i < flightTree.Comparison.size(); i++) {
                    if (flightTree.Comparison[i].getDestination() == destination) {
                    foundFlights = true;
                    cout << "Flight ID: " << flightTree.Comparison[i].getFlightID() 
                    << " | Date: " << flightTree.Comparison[i].getDate()
                    << " | Departure: " << flightTree.Comparison[i].getDepartureTime()
                    << " | Arrival: " << flightTree.Comparison[i].getArrival()
                    << " | Status: " << flightTree.Comparison[i].getStatus() << endl;
                }
            }
    
            if (!foundFlights) {
                cout << "No flights found to destination: " << destination << endl;
            }
            break;
            }
            
            case 7: {
                flightTree.Comparison.clear();
                flightTree.groups.clear();
                flightTree.collectAll(flightTree.root);
                flightTree.DestinationComparison();
                
                cout << "\n---FLIGHTS GROUPED BY DESTINATION---" << endl;
                for(int i = 0; i < flightTree.groups.size(); i++) {
                    cout << "\nDestination: " << flightTree.groups[i][0].getDestination() << endl;
                    for(int j = 0; j < flightTree.groups[i].size(); j++) {
                        cout << " - " << flightTree.groups[i][j].getFlightID() 
                             << " at " << flightTree.groups[i][j].getDepartureTime() << endl;
                    }
                }
                break;
            }
            
            case 8: {
                flightTree.Comparison.clear();
                flightTree.statusGroups.clear();
                flightTree.collectAll(flightTree.root);
                flightTree.StatusComparison();
                
                cout << "\n---FLIGHTS GROUPED BY STATUS---" << endl;
                for(int i = 0; i < flightTree.statusGroups.size(); i++) {
                    cout << "\nStatus: " << flightTree.statusGroups[i][0].getStatus() << endl;
                    for(int j = 0; j < flightTree.statusGroups[i].size(); j++) {
                        cout << " - " << flightTree.statusGroups[i][j].getFlightID() 
                             << " to " << flightTree.statusGroups[i][j].getDestination() << endl;
                    }
                }
                break;
            }
            
            case 9: {
                string flightID;
                cout << "Enter Flight ID to calculate ETA: ";
                cin >> flightID;
                ItemType searchItem(flightID, "", "", "", 0, "", "");
                Node* found = flightTree.Search(flightTree.root, searchItem);
                if (found != nullptr) {
                    string eta = found->key.CalculateETA(found->key);
                    string scheduledArrival = found->key.getArrival();
        
                    cout << "Scheduled Arrival: " << scheduledArrival << endl;
                    cout << "Estimated Arrival: " << eta << endl;
                    int scheduled = stoi(scheduledArrival);
                    int estimated = stoi(eta);
                    if (estimated < scheduled) {
                        cout << "Status: EARLY (Arriving earlier than Scheduled)" << endl;
                    } else if (estimated == scheduled) {
                        cout << "Status: ON TIME" << endl;
                    } else {
                        cout << "Status: LATE (Arriving Later than Scheduled)" << endl;
                    }
                    } 
                else {
                    cout << "Flight not found!" << endl;
                }
            
            break;
            }
            case 10: {
                flightTree.Comparison.clear();
                flightTree.groups.clear();
                flightTree.collectAll(flightTree.root);
                flightTree.DestinationComparison();
    
                if (flightTree.groups.empty()) {
                cout << "No flights available!" << endl;
                break;
                }

                int maxIndex = 0;
                int maxFlights = flightTree.groups[0].size();
    
                for(int i = 1; i < flightTree.groups.size(); i++) {
                if (flightTree.groups[i].size() > maxFlights) {
                    maxFlights = flightTree.groups[i].size();
                    maxIndex = i;
                }
                }
    
                cout << "\n--- MOST POPULAR DESTINATION ---" << endl;
                cout << flightTree.groups[maxIndex][0].getDestination() << endl;
                cout << "Number of flights: " << maxFlights << endl;
                cout << "Flights to this destination:" << endl;
    
                for(int j = 0; j < flightTree.groups[maxIndex].size(); j++) {
                    cout << "   - " << flightTree.groups[maxIndex][j].getFlightID() 
                    << " on " << flightTree.groups[maxIndex][j].getDate() << endl;
                }
            break;
            }
            case 11: {
                int hotelChoice;
                cout << "\n--- HOTEL MANAGEMENT SYSTEM ---" << endl;
                cout << "1. Search Hotels for Passenger" << endl;
                cout << "2. Add New Hotel To the System" << endl;
                cout << "3. View All Hotels" << endl;
                cout << "4. Hotel Booking for Passenger" << endl;
                cout << "Enter choice: ";
                cin >> hotelChoice;
    
            if(hotelChoice == 1) {
                string destination;
                cout << "Enter passenger's destination: ";
                cin.ignore();
                getline(cin, destination);
        
                vector<Hotel> availableHotels = flightTree.findHotelsInCity(destination);
        
                if(availableHotels.empty()) {
                    cout << "No hotels found in " << destination << endl;
                    cout << "Tip: Use option 2 to add hotels for this city" << endl;
                } else {
                    cout << "\n--- AVAILABLE HOTELS IN " << destination << " ---" << endl;
                for(int i = 0; i < availableHotels.size(); i++) {
                    cout << i+1 << ". " << availableHotels[i] << endl;
                }
                }
            }
            else if(hotelChoice == 2) {
                cout << "\n--- ADD NEW HOTEL ---" << endl;
                Hotel newHotel;
                cin >> newHotel;
                flightTree.hotels.push_back(newHotel);
                cout << " Hotel successfully added to system!" << endl;
            }
            else if(hotelChoice == 3) {
                cout << "\n--- ALL HOTELS IN SYSTEM ---" << endl;
            if(flightTree.hotels.empty()) {
                cout << "No hotels in system yet." << endl;
            } else {
                for(int i = 0; i < flightTree.hotels.size(); i++) {
                    cout << i+1 << ". " << flightTree.hotels[i] << endl;
                }
            }
            }
            else if(hotelChoice == 4) {
                string destination;
                cout << "Enter passenger's destination: ";
                cin.ignore();
                getline(cin, destination);
        
                vector<Hotel> availableHotels = flightTree.findHotelsInCity(destination);
        
                if(availableHotels.empty()) {
                    cout << "No hotels in " << destination << ". Please add hotels first." << endl;
                } else {
                    cout << "\n--- BOOK HOTEL IN " << destination << " ---" << endl;
                for(int i = 0; i < availableHotels.size(); i++) {
                    cout << i+1 << ". " << availableHotels[i] << endl;
                }
            
                int bookChoice;
                cout << "Select hotel to book: ";
                cin >> bookChoice;
            
                if(bookChoice > 0 && bookChoice <= availableHotels.size()) {
                    cout << "BOOKING CONFIRMED!" << endl;
                    cout << "Hotel: " << availableHotels[bookChoice-1].getHotelName() << endl;
                    cout << "City: " << availableHotels[bookChoice-1].getCity() << endl;
                    cout << "Price: $" << availableHotels[bookChoice-1].getPricePerNight() << "/night" << endl;
                    cout << "Passenger can contact hotel directly for check-in." << endl;
                }
                }
                }
            else {
            cout << "Invalid choice!" << endl;
            }
            break;
            }
            case 0: {
                cout << "Exiting..." << endl;
                break;
            }
            
            default: {
                cout << "Invalid choice!" << endl;
                break;
            }
        }
        
    } while (choice != 0);

    return 0;
}

/*
Name: Nguyễn Huỳnh Minh Tuyết 
ID:24110144
Project: Public Transportation Station Management System
*/

#include<iostream>
#include<vector>
using namespace std;

class Station{
    protected:
    string name;
    string location;
    string type;
    vector<string>schedule; // danh sách các chuyến đi/đến theo lịch trình

    public:
    Station(string n, string loca, string t){
        name=n;
        location=loca;
        type=t;
    }
    
    //thêm lịch trình
    void addSchedule(const string& entry) {
        schedule.push_back(entry);
    }

    //xóa lịch trình 
    void removeSchedule(const string& entry) {
        for(auto it = schedule.begin(); it != schedule.end(); ++it) {
            if(*it == entry) {
                schedule.erase(it);
                break;
            }
        }
    }

    void setName(string n){name=n;}
    void setLocation(string loca){location=loca;}
    void setType(string t){type=t;}
    string getName() const {return name;}
    string getLocation() const {return location;}
    string getType() const {return type;}

    // Getter for schedule
    const vector<string>& getSchedule() const { return schedule; }

};

class Vehicle{
    protected:
    string route; // tuyến đường
    string capacity; // sức chứa 
    string status; // trạng thái hoạt động đúng h/ trễ giờ
    double avgSpeed;

    public:
    Vehicle(string r, string c, string s){
        route=r;
        capacity=c;
        status=s;
    }

    virtual double caculateTravelTime(double distance) const {
        if(avgSpeed <= 0) return -1; // Tránh chia cho 0 hoặc tốc độ âm
        return distance / avgSpeed; // Thời gian = quãng đường / tốc độ
    }

    void setRoute(string r){route=r;}
    void setCapacity(string c){capacity=c;}
    void setStatus(string s){status=s;}
    string getRoute() const {return route;}
    string getCapacity() const {return capacity;}
    string getStatus() const {return status;}
};

class ExpressBus: public Vehicle {
    protected:
    int fewerStops;
    public:
    ExpressBus(string r, string c, string s, int fs) : Vehicle(r, c, s){
        fewerStops=fs;
    }

    // Trường hợp bus đi nhanh hơn so với bus thông thường
    double caculateTravelTime(double distance) const override{
        double normalTime= Vehicle::caculateTravelTime(distance);
        return normalTime*0.8;
    }

};

class Passengers{
    protected:
    string name;
    string ID;
    string ticketID;
    public:
    Passengers(string n, string id, string tid){
        name=n;
        ID=id;
        ticketID=tid;
    }

    void setName(string n){name=n;}
    void setID(string id){ID=id;}
    void setTicketID(string tid){ticketID=tid;}
    string getName() const {return name;}
    string getID() const {return ID;}
    string getTicketID() const {return ticketID;}
};

class Operation{
    private:
    vector<Station> stations;
    vector<Vehicle> vehicles;
    vector<Passengers> passengers;
    public:

    void addStation (const Station& s){
        stations.push_back(s);
    }
    void addVehicle (const Vehicle& v){
        vehicles.push_back(v);
    }
    void addPassengers (const Passengers& p){
        passengers.push_back(p);
    }

    //lên lịch đến/đi cho phương tiện 
    void scheduleVehicle(const string& vehicleRoute, const string& StationName, const string& time){
        //Tìm phương tiện theo tuyến đường đã định
        bool vehicleFound=false;
        for(Vehicle&v: vehicles){
            if(v.getRoute()==vehicleRoute){
                vehicleFound=true;
                break;
            }
        }
        // trường hơp phương tiện không tìm thấy trên tuyến đường đã định
        if(!vehicleFound){
            cout<<"Vehicle with route "<<vehicleRoute<<" not found!"<<endl;
            return;
        }

        // tìm station
        for(Station& s: stations) {
            if(s.getName()==StationName){
                string scheduleEntry="Vehicle " + vehicleRoute+ " scheduled at " + time;
                s.addSchedule(scheduleEntry);
                return;
            }
        }
        cout<<"Station "<<StationName<<" not found!"<<endl;
    }



    //Book vé
    void bookTicket(const string& passengerID, const string& ticketID){
        for(Passengers& s: passengers){
            if(s.getID() == passengerID){
                s.setTicketID(ticketID);
                cout<<"Ticket "<<ticketID<<" booked for passenger "<<passengerID<<endl;
            }
        }
    }

    // hủy vé
    void cancleTicket(const string& passengerID){
        for(Passengers& s: passengers){
            if(s.getID() == passengerID){
                s.setTicketID("");
                cout<<"Ticket canceled for passenger "<<passengerID<<endl;
            }
        }
    }


    //Hiển thị thông tin hành khách
    void displayPassengerInfo(const string& passengerID){
        for(const Passengers& p : passengers){
            if(p.getID() == passengerID){
                cout<<"Passenger Info:"<<endl;
                cout<<"Name: "<<p.getName()<<endl;
                cout<<"ID: "<<p.getID()<<endl;
                cout<<"Ticket ID: "<<p.getTicketID()<<endl;
                break;
            }
        }
    }

    //Hiển thị thông tin trạm
    void displayStationInfo(const string& stationName){
        for(const Station& s : stations){
            if(s.getName() == stationName){
                cout<<"Station Info:"<<endl;
                cout<<"Name: "<<s.getName()<<endl;
                cout<<"Schedule:"<<endl;
                for(const string& entry : s.getSchedule()){
                    cout<<"- "<<entry<<endl;
                }
                break;
            }
        }
        
    }

    void displayAllStations(){
        cout<<"All Stations:"<<endl;
        for(const Station& s : stations){
            cout<<"Name: "<<s.getName()<<", Location: "<<s.getLocation()<<", Type: "<<s.getType()<<endl;
            cout<<"Schedule:"<<endl;
            for(const string& entry : s.getSchedule()){
                cout<<"- "<<entry<<endl;
            }
            cout<<"---------------------"<<endl;
        }
    }


};

int main() {
    Operation ops;

    // Thêm trạm
    Station s1("Central Station", "Downtown", "Train");
    Station s2("City Bus Stop", "Uptown", "Bus");
    ops.addStation(s1);
    ops.addStation(s2);

    // Thêm phương tiện
    Vehicle v1("Route 1", "50 seats", "On Time");
    ExpressBus v2("Express Route A", "40 seats", "On Time", 5);
    ops.addVehicle(v1);
    ops.addVehicle(v2);

    // Thêm hành khách
    Passengers p1("Alice", "P001", "");
    Passengers p2("Bob", "P002", "");
    ops.addPassengers(p1);
    ops.addPassengers(p2);

    // Lên lịch cho phương tiện
    ops.scheduleVehicle("Route 1", "City Bus Stop", "10:00 AM");
    ops.scheduleVehicle("Express Route A", "Central Station", "11:00 AM");

    // Đặt vé cho hành khách
    ops.bookTicket("P001", "TICKET123");
    ops.bookTicket("P002", "TICKET456");

    // Hiển thị thông tin trạm
    ops.displayStationInfo("Central Station");

    // Hiển thị thông tin hành khách
    ops.displayPassengerInfo("P001");

    // Hủy vé cho hành khách
    ops.cancleTicket("P002");

    // Hiển thị tất cả trạm
    ops.displayAllStations();

    return 0;
}
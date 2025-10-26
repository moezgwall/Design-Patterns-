#include <iostream>
#include <string>
#include <mutex>
#include <vector>
#include <thread>
#include <memory>

// i tired to use smart pointer for example 
// std:shared_ptr<DBmanager> instead 
// but it cause problems
// like std::make_shared cannot access the DBmanger private
// constructor
// i didn't find any solution for this 


class DBmanager{
    private:
    bool isConnected;
    static DBmanager* instance;
    static std::mutex mtx;
    std::vector<std::string> queryLog;
    private:
    // constructor
    DBmanager() : isConnected(true){}
    // deleting the copy constructor
    DBmanager(const DBmanager&) = delete;
    // deleting the = operator
    DBmanager& operator=(const DBmanager&) = delete;
    public:

    static DBmanager* getInstance(){
        if (!instance){
            std::lock_guard<std::mutex> lock(mtx);
            instance = new DBmanager();

        }

        return instance;
    }

    void executeQuery(const std::string& sql) {
        std::lock_guard<std::mutex> lock(mtx); // Thread-safe execution
        if (!isConnected) {
            std::cout << "Error: Database not connected!" << std::endl;
            return;
        }
        queryLog.push_back(sql);
        std::cout << "[DB] Executing query: " << sql << std::endl;
    }

    void showQueryLog() {
        std::lock_guard<std::mutex> lock(mtx);
        std::cout << "\n--- Query Log ---" << std::endl;
        for (const auto& q : queryLog) {
            std::cout << q << std::endl;
        }
        std::cout << "-----------------" << std::endl;
    }

    void disconnect() {
        std::lock_guard<std::mutex> lock(mtx);
        if (isConnected) {
            isConnected = false;
            std::cout << "DatabaseManager disconnected." << std::endl;
        }
    }

    void reconnect() {
        std::lock_guard<std::mutex> lock(mtx);
        if (!isConnected) {
            isConnected = true;
            std::cout << "DatabaseManager reconnected." << std::endl;
        }
    }



};

    DBmanager* DBmanager::instance = nullptr;
    std::mutex DBmanager::mtx;


void client(int id) {
    auto db = DBmanager::getInstance();
    db->executeQuery("SELECT * FROM users WHERE id = " + std::to_string(id));
}

int main() {
    std::thread t1(client, 1);
    std::thread t2(client, 2);
    std::thread t3(client, 3);

    t1.join();
    t2.join();
    t3.join();

    DBmanager::getInstance()->showQueryLog();
    DBmanager::getInstance()->disconnect();

    return 0;
}





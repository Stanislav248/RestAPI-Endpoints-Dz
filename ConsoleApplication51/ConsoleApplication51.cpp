#include <iostream>
#include "httplib.h"
#include <shlobj.h>
using namespace httplib;

class Car {
private:
    std::string Company;
    std::string Model;
    std::string Year;
public:
    Car(std::string company, std::string model, std::string year) {
        Company = company;
        Model = model;
        Year = year;
    }

    std::string GetCompany() {
        return Company;
    }

    std::string GetModel() {
        return Model;
    }

    std::string GetYear() {
        return Year;
    }
};
int main()
{
    Server server;
    server.Get("/Car", [](const Request& req, Response& res) {
        std::cout << req.method << std::endl;
        std::cout << req.path << std::endl;
        std::cout << req.version << std::endl;

        if (!req.has_param("Company") || !req.has_param("Model") || !req.has_param("Year")) {
            res.set_content("not enough parameters in the url", "text/plain");
            return;
        }
        else {
            std::string Company = req.get_param_value("Company");
            std::string Model = req.get_param_value("Model");
            std::string Year = req.get_param_value("Year");
            Car obj(Company, Model, Year);
            res.set_content("Company: " + obj.GetCompany() + ", Model: " + obj.GetModel() + ", Year: " + obj.GetYear(), "text/plain");
        }
        });

    std::cout << "Started local server with port 8080" << std::endl;
    server.listen("0.0.0.0", 8080);
}
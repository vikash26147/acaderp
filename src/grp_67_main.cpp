// Group 67

#include "exceptions/grp_67_ErpException.h"
#include "parser/grp_67_CommandParser.h"
#include "services/grp_67_Registrar.h"
#include <exception>
#include <iostream>
#include <string>
#include <vector>

int main() {
    Registrar registrar;
    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(std::cin, line)) {
        ++lineNumber;
        if (CommandParser::isIgnored(line)) continue;
        try {
            const auto tokens = CommandParser::tokenize(line);
            if (tokens.empty()) continue;
            const std::string command = tokens.front();
            const std::vector<std::string> args(tokens.begin() + 1, tokens.end());
            if (command == "PROGRAM") registrar.configure(args);
            else if (command == "COURSE") registrar.addCourse(args);
            else if (command == "STUDENT") registrar.addStudent(args);
            else if (command == "REGISTER") registrar.registerCourse(args);
            else if (command == "GRADE") registrar.submitGrade(args);
            else if (command == "CONVERT") registrar.convertThesis(args);
            else if (command == "GPA") {
                if (args.size() != 1) throw ParseException("GPA requires one roll number");
                std::cout << registrar.gpa(args[0]) << '\n';
            } else if (command == "AVG") {
                if (args.size() != 1) throw ParseException("AVG requires one roll number");
                std::cout << registrar.average(args[0]) << '\n';
            } else if (command == "ELIGIBLE") {
                std::cout << registrar.eligible(args) << '\n';
            } else if (command == "GRAD") {
                if (args.size() != 1) throw ParseException("GRAD requires one roll number");
                std::cout << registrar.graduation(args[0]) << '\n';
            } else if (command == "TRANSCRIPT") {
                if (args.size() != 1) throw ParseException("TRANSCRIPT requires one roll number");
                std::cout << registrar.transcript(args[0]) << '\n';
            } else throw ParseException("Unknown command: " + command);
        } catch (const ErpException& error) {
            std::cout << "ERROR " << lineNumber << ' ' << error.code() << '\n';
            std::cerr << error.what() << '\n';
        } catch (const std::exception& error) {
            std::cerr << "FATAL " << error.what() << '\n';
            return 2;
        }
    }
    return 0;
}

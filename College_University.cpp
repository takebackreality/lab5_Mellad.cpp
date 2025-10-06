// Lab 5: College-University Joint Project Management

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

class CollegeStudent;
class GraduateStudent;
class Project;

class Student {
protected:
    std::string id;
    std::string name;
    std::string school;
    std::string phone;

public:
    Student() = default;
    Student(std::string id, std::string name, std::string school, std::string phone)
        : id(id), name(name), school(school), phone(phone) {}
    virtual ~Student() {}

    virtual void display() const {
        std::cout << "ID: " << id << ", Name: " << name << ", School: " << school << ", Phone: " << phone;
    }

    std::string getName() const {
        return name;
    }

    void inputBaseData() {
        std::cin >> id >> name >> school >> phone;
    }
};

class CollegeStudent : public Student {
private:
    std::string major;
    int year;
    double gpa;
    int initialWorkload;
    int currentWorkload;

public:
    CollegeStudent() : initialWorkload(0), currentWorkload(0) {}

    void inputCollegeData() {
        std::cin >> major >> year >> gpa >> initialWorkload >> currentWorkload;
    }

    void setInitialWorkload(int iwl) { initialWorkload = iwl; }
    void setCurrentWorkload(int cwl) {
        if (cwl >= 0 && cwl <= initialWorkload) {
            currentWorkload = cwl;
        } else {
            std::cout << "Warning: Current workload for " << name << " is invalid. Setting to 0." << std::endl;
            currentWorkload = 0;
        }
    }

    int getInitialWorkload() const { return initialWorkload; }
    int getCurrentWorkload() const { return currentWorkload; }

    double getCompletionPercentage() const {
        if (initialWorkload == 0) return 0.0;
        return (static_cast<double>(currentWorkload) / initialWorkload) * 100.0;
    }

    void display() const override {
        Student::display();
        std::cout << std::endl;
        std::cout << "      Major: " << major << ", Year: " << year << ", GPA: " << std::fixed << std::setprecision(2) << gpa
                  << ", Initial Workload: " << initialWorkload << ", Current Workload: " << currentWorkload;
    }
};

class GraduateStudent : public Student {
private:
    std::string researchDirection;
    std::string advisor;
    int year;
    int initialWorkload;
    int currentWorkload;

public:
    GraduateStudent() : initialWorkload(0), currentWorkload(0) {}

    void inputGradData() {
        std::cin >> researchDirection >> advisor >> year >> initialWorkload >> currentWorkload;
    }

    void setInitialWorkload(int iwl) { initialWorkload = iwl; }
    void setCurrentWorkload(int cwl) {
        if (cwl >= 0 && cwl <= initialWorkload) {
            currentWorkload = cwl;
        } else {
            std::cout << "Warning: Current workload for " << name << " is invalid. Setting to 0." << std::endl;
            currentWorkload = 0;
        }
    }

    int getInitialWorkload() const { return initialWorkload; }
    int getCurrentWorkload() const { return currentWorkload; }
    std::string getResearchDirection() const { return researchDirection; }

    double getCompletionPercentage() const {
        if (initialWorkload == 0) return 0.0;
        return (static_cast<double>(currentWorkload) / initialWorkload) * 100.0;
    }

    void display() const override {
        Student::display();
        std::cout << std::endl;
        std::cout << "      Research Direction: " << researchDirection << ", Advisor: " << advisor << ", Year: " << year
                  << ", Initial Workload: " << initialWorkload << ", Current Workload: " << currentWorkload;
    }
};

class Project {
private:
    std::string projectID;
    std::string projectName;
    std::string startDate;
    std::string endDate;
    double completionPercentage;
    GraduateStudent leader;
    CollegeStudent members[2];

public:
    void inputProject() {
        std::cout << "Enter Project info (ID, Name, StartDate, EndDate): ";
        std::cin >> projectID >> projectName >> startDate >> endDate;

        std::cout << "Enter Graduate Student info (ID, Name, School, Phone, ResearchDir, Advisor, Year): ";
        leader.inputBaseData();
        leader.inputGradData();
        int tempIWL, tempCWL;
        std::cin >> tempIWL >> tempCWL;

        std::cout << "Enter College Student 1 info (ID, Name, School, Phone, Major, Year, GPA): ";
        members[0].inputBaseData();
        members[0].inputCollegeData();
        std::cin >> tempIWL >> tempCWL;

        std::cout << "Enter College Student 2 info (ID, Name, School, Phone, Major, Year, GPA): ";
        members[1].inputBaseData();
        members[1].inputCollegeData();
        std::cin >> tempIWL >> tempCWL;

        setInitialWorkloads();

        leader.setCurrentWorkload(0);
        members[0].setCurrentWorkload(0);
        members[1].setCurrentWorkload(0);
        calculateCompletionPercentage();
    }

    void setInitialWorkloads() {
        int igwl, icswl1, icswl2;
        while (true) {
            std::cout << "Enter initial workloads (Grad, CS1, CS2) - must sum to 100: ";
            std::cin >> igwl >> icswl1 >> icswl2;
            if (igwl + icswl1 + icswl2 == 100) {
                leader.setInitialWorkload(igwl);
                members[0].setInitialWorkload(icswl1);
                members[1].setInitialWorkload(icswl2);
                break;
            } else {
                std::cout << "Error: Workloads do not sum to 100. Please try again." << std::endl;
            }
        }
    }

    void updateWorkloads() {
        int cgwl, ccswl1, ccswl2;
        std::cout << "Enter current completed workloads (Grad, CS1, CS2): ";
        std::cin >> cgwl >> ccswl1 >> ccswl2;

        leader.setCurrentWorkload(cgwl);
        members[0].setCurrentWorkload(ccswl1);
        members[1].setCurrentWorkload(ccswl2);

        calculateCompletionPercentage();
        std::cout << "Workloads updated. Project " << projectID << " is now " << completionPercentage << "% complete." << std::endl;
    }

    void calculateCompletionPercentage() {
        completionPercentage = leader.getCurrentWorkload() + members[0].getCurrentWorkload() + members[1].getCurrentWorkload();
    }

    std::string getProjectID() const { return projectID; }
    double getCompletionPercentage() const { return completionPercentage; }
    bool isComplete() const { return completionPercentage >= 100.0; }

    void displayProject() const {
        std::cout << "\n===== Project " << projectID << " Info =====" << std::endl;
        std::cout << "Name: " << projectName << std::endl;
        std::cout << "Start: " << startDate << ", End: " << endDate << std::endl;
        std::cout << "Leader (Grad): " << leader.getName() << std::endl;
        std::cout << "Competition Category: " << leader.getResearchDirection() << std::endl;
        std::cout << "Project Progress: " << completionPercentage << "%" << std::endl;

        std::cout << "\n--- Graduate Student Info ---" << std::endl;
        leader.display();
        std::cout << "\n\n--- College Student 1 Info ---" << std::endl;
        members[0].display();
        std::cout << "\n\n--- College Student 2 Info ---" << std::endl;
        members[1].display();
        std::cout << "\n==============================\n" << std::endl;
    }
};

void displayMenu() {
    std::cout << "====== Project Management Menu ======" << std::endl;
    std::cout << "1. Input projects" << std::endl;
    std::cout << "2. Display project info by ID" << std::endl;
    std::cout << "3. Update workloads for a project" << std::endl;
    std::cout << "4. Count completed projects" << std::endl;
    std::cout << "5. Exit" << std::endl;
    std::cout << "===================================" << std::endl;
    std::cout << "Enter choice: ";
}

void inputProjects(std::vector<Project>& projects) {
    int n;
    std::cout << "How many projects would you like to input? ";
    std::cin >> n;
    for (int i = 0; i < n; ++i) {
        std::cout << "\n--- Inputting Data for Project " << i + 1 << " ---" << std::endl;
        Project newProject;
        newProject.inputProject();
        projects.push_back(newProject);
    }
}

void displayProjectByID(const std::vector<Project>& projects) {
    std::string id;
    std::cout << "Enter Project ID to display: ";
    std::cin >> id;
    bool found = false;
    for (const auto& project : projects) {
        if (project.getProjectID() == id) {
            project.displayProject();
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "Project with ID '" << id << "' not found." << std::endl;
    }
}

void updateWorkloadsByID(std::vector<Project>& projects) {
    std::string id;
    std::cout << "Enter Project ID to update: ";
    std::cin >> id;
    bool found = false;
    for (auto& project : projects) {
        if (project.getProjectID() == id) {
            project.updateWorkloads();
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "Project with ID '" << id << "' not found." << std::endl;
    }
}

void countCompletedProjects(const std::vector<Project>& projects) {
    int count = 0;
    std::cout << "\n--- Completed Projects ---" << std::endl;
    for (const auto& project : projects) {
        if (project.isComplete()) {
            count++;
            project.displayProject();
        }
    }
    if (count == 0) {
        std::cout << "No projects have been completed yet." << std::endl;
    }
    std::cout << "Total number of completed projects: " << count << std::endl;
}

int main() {
    std::vector<Project> projects;
    int choice;

    while (true) {
        displayMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number." << std::endl;
            continue;
        }

        switch (choice) {
            case 1:
                inputProjects(projects);
                break;
            case 2:
                displayProjectByID(projects);
                break;
            case 3:
                updateWorkloadsByID(projects);
                break;
            case 4:
                countCompletedProjects(projects);
                break;
            case 5:
                std::cout << "Exiting program. Goodbye!" << std::endl;
                return 0;
            default:
                std::cout << "Invalid choice. Please enter a number between 1 and 5." << std::endl;
                break;
        }
        std::cout << std::endl;
    }

    return 0;
}

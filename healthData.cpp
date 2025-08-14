#include <string>
using namespace std;
#include <vector>
#include <map>
#include <iostream>

struct groupData {
    string name; // Group name
    double diabetes_amount; // Amount of diabetes in each group
    double access_score; // Can the patient access healthcare services 
    double score_highsess; // High economic status within each group
    double score_lowsess; // low economic status within each group
    double monthly_income; // Average monthly income for the group
};

class healthData {
private:
    vector<string>income_levels = {"Low income", "Medium income", "High income"}; // Categories for income levels
    vector<double>monthly_income = {2000.0, 4500.0, 6000.0}; // Monthly income with respect to income levels
    double insulin_cost = 500.0; // base cost fot insulin

    map<string, double> country_insulin_costs = { 
        {"UK", 560.0}, {"Canada", 75.0}, {"Belgium", 85.0}, {"Australia", 100}
    }; // efficient method to look up insulin costs for different countries

    vector<double> price_increase = {100.0, 200.0, 300.0, 400.0};
    vector<double> demand = {110.0, 107.0, 104.0, 101.0}; // Demand values corresponding to price increase

    vector<string> races = {"White", "Black", "Hispanic", "Asian"};

    vector<double> high_access = {0.98, 0.92, 0.87, 0.81};
    vector<double> low_access = {0.38, 0.31, 0.26, 0.21};

    vector<double> wellbeing_scores = {70.0, 90.0}; // Represents the different conditions pertaining to high access and low access

    vector<double> cost_before_subsidy = {2500.00, 1500.00, 1000.00};
    vector<double> subsidy_amount = {1000.0, 500.0, 0};

    vector<groupData> population_groups;
public:
    healthData() {
    
    }
    const vector<string> & getIncomeLevels() { 
            return income_levels;
    }
    const vector<double> & getMonthlyIncomeThresholds() {
        return monthly_income;
    }
    double getInsulinBaseCost() const {
        return insulin_cost;
    }
    const vector<double>& getCostBeforeSubsidy() {
        return cost_before_subsidy;
    }
    const vector<double>& getSubsidyAmount() {
        return subsidy_amount;
    }
vector<double> calculateRelativeBurden() const {
    vector<double> burden;
    for (int i = 0; i < monthly_income.size(); i++) {
        burden.push_back(insulin_cost / monthly_income[i] * 100.0);
    }
    return burden;
}

vector<double> calculateInsulateCostAfterSubsidy() const {
    vector<double> cost_after;

    for (int i = 0; i < cost_before_subsidy.size(); i++) {
        cost_after.push_back(cost_before_subsidy[i] - subsidy_amount[i]);
    }
    return cost_after;
};

void addGroup(const groupData& newGroup) {
    population_groups.push_back(newGroup);
}

groupData* findGroup(const string& name) {
    for(auto& group: population_groups) {
        if (group.name == name) {
            return &group;
        }
    }
    return nullptr;
}

double CalculateAverageAccessScore() {
    if (population_groups.empty()) {
        return 0.0;
    }
    double totalScore = 0.0;
    for (const auto& group: population_groups) {
        totalScore += group.access_score;
    }
    return totalScore / population_groups.size();
}

};

int main() {
    healthData data;

    cout << "---Relative burden of Insulin Cost ---" << endl;
    vector<double> burden = data.calculateRelativeBurden();
    for (size_t i = 0; i < data.getMonthlyIncomeThresholds().size(); i++) {
        cout << data.getIncomeLevels()[i] << " (Income: $" << data.getMonthlyIncomeThresholds()[i] << "): " << burden[i] << "%" << endl;
    }
    cout << endl;

    cout << "---Insulin Cost After Subsidy---" << endl;
    vector<double> costsAfterSubsidy = data.calculateInsulateCostAfterSubsidy();

    for (size_t i =0; i < costsAfterSubsidy.size(); i++) {
        cout << "Cost before subsidy: $" << data.getCostBeforeSubsidy()[i]
        << ", Subsidy amount: $" << data.getSubsidyAmount()[i]
        << ", Cost after subsidy: $" << costsAfterSubsidy[i] << endl;
    }
}
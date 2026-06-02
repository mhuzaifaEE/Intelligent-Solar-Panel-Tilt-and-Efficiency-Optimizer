#include <iostream>
#include <fstream> 
#include <string>
#include <iomanip> 
#include <cmath>   

using namespace std;

class SolarPanel {
private:
    string modelName;
    double area;       
    double efficiency; 

public:
    SolarPanel(string name, double a, double eff) {
        modelName = name;
        area = a;
        efficiency = eff;
    }

    double calculatePower(double irradiance, double sunAngle) {
        // Convert degrees to radians: rad = deg * (PI / 180)
        double rad = sunAngle * (3.14159265358979323846 / 180.0);
        return area * efficiency * irradiance * cos(rad);
    }

    string getModel() { return modelName; }
};

double findBestAngle(double sunPosition) {
    return sunPosition * 0.5; 
}

int main() {
    SolarPanel myPanel("EcoWatt-X1", 2.0, 0.20);

    double hourlyIrradiance[12] = {100, 250, 400, 600, 850, 950, 1000, 900, 700, 450, 200, 50};
    double totalStatic = 0, totalOptimized = 0;

    // Try to open the file
    ofstream report("SolarReport.txt");
    
    // Check if file failed; if so, we will use 'cout' as our output stream
    bool useFile = true;
    if (!report) {
        cout << "!! Note: Could not create file. Printing to console instead !!\n" << endl;
        useFile = false;
    }

    // This helper pointer lets us switch between file and console
    ostream &out = (useFile) ? report : cout;

    out << "SOLAR OPTIMIZATION REPORT - " << myPanel.getModel() << endl;
    out << "----------------------------------------------------" << endl;
    out << "Hour | Irradiance | Static(W) | Optimized(W) | Gain" << endl;
    out << "----------------------------------------------------" << endl;

    for (int i = 0; i < 12; i++) {
        int hour = i + 7; 
        
        double staticP = myPanel.calculatePower(hourlyIrradiance[i], 45.0);
        double bestA = findBestAngle(hourlyIrradiance[i] / 10.0); 
        double optimP = myPanel.calculatePower(hourlyIrradiance[i], bestA);

        double gain = optimP - staticP;
        totalStatic += staticP;
        totalOptimized += optimP;

        out << setw(4) << hour << ":00 | " 
            << setw(10) << hourlyIrradiance[i] << " | "
            << setw(9) << fixed << setprecision(2) << staticP << " | "
            << setw(12) << optimP << " | "
            << setw(6) << gain << "W" << endl;
    }

    double boost = ((totalOptimized - totalStatic) / totalStatic) * 100;

    out << "----------------------------------------------------" << endl;
    out << "Total Static Energy: " << totalStatic << " Wh" << endl;
    out << "Total Optimized Energy: " << totalOptimized << " Wh" << endl;
    out << "Efficiency Boost: " << boost << "%" << endl;

    if (useFile) {
        report.close();
        cout << "Simulation Complete. Report saved to 'SolarReport.txt'." << endl;
    }

    return 0;
}
